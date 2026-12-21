#include "app/session.hpp"
#include "test_world.hpp"
#include "auth/passkey.hpp"
#include "core/hash.hpp"
#include "store/guests.hpp"
#include "wire/identity.hpp"
#include "wire/passkey.hpp"
#include "wire/requests.hpp"

#include <openssl/evp.h>
#include <openssl/x509.h>

#include <chrono>
#include <filesystem>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <string>

namespace auth = florr::auth;
namespace wire = florr::wire;
namespace client_command = wire::protocol::client_command;
namespace server_command = wire::protocol::server_command;
namespace {
void require(bool condition, const char* message) {
  if (!condition) {
    throw std::runtime_error(message);
  }
}
template <class F>
void rejects(F&& operation) {
  bool rejected{};
  try {
    operation();
  } catch (const std::exception&) {
    rejected = true;
  }
  require(rejected, "Invalid authentication data was accepted");
}
const auto config = auth::PasskeyConfig::for_origin("http://localhost:8490");
std::string client_data(const auth::Bytes& challenge, std::string type = "webauthn.get") {
  return "{\"type\":\"" + type + "\",\"challenge\":\"" + auth::base64url(challenge) +
         "\",\"origin\":\"http://localhost:8490\",\"crossOrigin\":false}";
}
auth::Bytes digest(std::string_view text) {
  auth::Bytes result(32);
  unsigned size{};
  require(EVP_Digest(text.data(), text.size(), result.data(), &size, EVP_sha256(), nullptr) == 1,
          "Hash failed");
  return result;
}
struct Credential {
  std::unique_ptr<EVP_PKEY, decltype(&EVP_PKEY_free)> key{nullptr, EVP_PKEY_free};
  auth::Bytes spki;
  std::int32_t algorithm;
  explicit Credential(std::int32_t alg) : algorithm(alg) {
    key.reset(alg == -7 ? EVP_PKEY_Q_keygen(nullptr, nullptr, "EC", "prime256v1")
                        : EVP_PKEY_Q_keygen(nullptr, nullptr, "RSA", 2048));
    require(bool(key), "Keygen failed");
    spki.resize(static_cast<std::size_t>(i2d_PUBKEY(key.get(), nullptr)));
    auto* out = spki.data();
    require(i2d_PUBKEY(key.get(), &out) > 0, "SPKI failed");
  }
  auth::Bytes sign(const auth::Bytes& authenticator_data, std::string_view json) const {
    std::unique_ptr<EVP_MD_CTX, decltype(&EVP_MD_CTX_free)> context(EVP_MD_CTX_new(),
                                                                    EVP_MD_CTX_free);
    require(EVP_DigestSignInit(context.get(), nullptr, EVP_sha256(), nullptr, key.get()) == 1,
            "Signer init failed");
    const auto hash = digest(json);
    require(EVP_DigestSignUpdate(context.get(), authenticator_data.data(),
                                 authenticator_data.size()) == 1 &&
                EVP_DigestSignUpdate(context.get(), hash.data(), hash.size()) == 1,
            "Signer update failed");
    std::size_t size{};
    require(EVP_DigestSignFinal(context.get(), nullptr, &size) == 1, "Signature size failed");
    auth::Bytes result(size);
    require(EVP_DigestSignFinal(context.get(), result.data(), &size) == 1, "Signature failed");
    result.resize(size);
    return result;
  }
};
auth::Bytes blob(const auth::Bytes& bytes) {
  return wire::Writer{}.varuint(static_cast<std::uint32_t>(bytes.size())).append(bytes).bytes;
}
auth::Bytes registration(const Credential& credential, const auth::Bytes& id,
                         const auth::Bytes& challenge) {
  const auto algorithm = static_cast<std::uint32_t>(-credential.algorithm) * 2 - 1;
  return blob(wire::Writer{}
                  .append(blob(id))
                  .varuint(algorithm)
                  .append(blob(credential.spki))
                  .cstring(client_data(challenge, "webauthn.create"))
                  .bytes);
}
auth::Bytes assertion(const Credential& credential, const auth::Bytes& id,
                      const auth::Bytes& challenge, std::string_view handle,
                      std::uint32_t counter) {
  auto data = digest(config.rp_id);
  data.insert(data.end(),
              {1, static_cast<std::uint8_t>(counter >> 24),
               static_cast<std::uint8_t>(counter >> 16), static_cast<std::uint8_t>(counter >> 8),
               static_cast<std::uint8_t>(counter)});
  const auto json = client_data(challenge);
  return blob(wire::Writer{}
                  .cstring(json)
                  .append(blob(data))
                  .append(blob(credential.sign(data, json)))
                  .cstring(handle)
                  .append(blob(id))
                  .bytes);
}
struct Client {
  florr::app::Session session;
  wire::Codec codec;
  std::uint32_t sequence{};
  std::string token;
  auth::Bytes initial_challenge;
  explicit Client(florr::app::Sessions& sessions, std::string_view bearer = "") : session(sessions) {
    const auto hello = wire::Writer{}
                           .u8(wire::protocol::transport::guest_hello)
                           .cstring(wire::identity_build)
                           .cstring(bearer)
                           .cstring(wire::identity_build)
                           .bytes;
    const auto result = session.receive(codec.encode_client(hello));
    require(!result.close && result.frames.size() == 3, "Guest hello failed");
    const auto commands = decode(result.frames.front());
    wire::Reader reader(commands);
    (void)reader.varuint();
    require(reader.varuint() == server_command::identity, "Guest identity missing");
    token = reader.cstring(128);
    for (const auto command : {server_command::profile, server_command::initialize,
                               server_command::settings}) {
      (void)reader.varuint();
      require(reader.varuint() == command, "Initial account command missing");
      (void)reader.take(reader.varuint());
    }
    (void)reader.varuint();
    require(reader.varuint() == server_command::passkey_challenge,
            "Initial native Passkey challenge missing");
    const auto initial = reader.take(reader.varuint());
    initial_challenge.assign(initial.begin(), initial.end());
    require(initial_challenge.size() == 32 && reader.empty(),
            "Initial native Passkey challenge has an invalid boundary");
    for (std::size_t i = 1; i < result.frames.size(); ++i) {
      (void)codec.decode_server(result.frames[i]);
    }
  }
  auth::Bytes decode(const auth::Bytes& frame) {
    const auto logical = codec.decode_server(frame);
    wire::Reader envelope(logical);
    require(envelope.u8() == wire::protocol::transport::server_reliable && envelope.varuint() == 0,
            "Unexpected reliable envelope");
    const auto bytes = envelope.take(envelope.remaining());
    auth::Bytes body(bytes.begin(), bytes.end());
    for (std::size_t i = 0; i < body.size(); ++i) {
      body[i] ^= wire::reliable_payload_key[i & 255];
    }
    return body;
  }
  auth::Bytes request(std::initializer_list<std::pair<std::uint32_t, auth::Bytes>> requests) {
    wire::Writer body;
    for (const auto& [command, payload] : requests) {
      body.varuint(++sequence).varuint(command).append(payload);
    }
    for (std::size_t i = 0; i < body.bytes.size(); ++i) {
      body.bytes[i] ^= wire::reliable_payload_key[i & 255];
    }
    const auto frame = wire::Writer{}
                           .u8(wire::protocol::transport::client_reliable)
                           .varuint(0)
                           .append(body.bytes)
                           .bytes;
    const auto result = session.receive(codec.encode_client(frame));
    require(!result.close && result.frames.size() == 1, "Authentication request failed");
    return decode(result.frames.front());
  }
  auth::Bytes challenge(bool initialize = false) {
    const auto response = initialize ? request({{client_command::initialize_reply, blob({1, 2, 3})},
                                                {client_command::passkey_challenge, {}}})
                                     : request({{client_command::passkey_challenge, {}}});
    wire::Reader reader(response);
    (void)reader.varuint();
    require(reader.varuint() == server_command::passkey_challenge, "Challenge command missing");
    const auto bytes = reader.take(reader.varuint());
    require(bytes.size() == 32 && reader.empty(), "Invalid challenge bytes");
    return {bytes.begin(), bytes.end()};
  }
};
std::uint32_t first_command(const auth::Bytes& response) {
  wire::Reader reader(response);
  (void)reader.varuint();
  return reader.varuint();
}
void wire_tests() {
  Credential key(-257);
  const auth::Bytes id{0, 1, 2, 255};
  const auto challenge = auth::Challenge::create().consume();
  const auto create = registration(key, id, challenge);
  const auto parsed_create = wire::parse_passkey_create(create);
  require(parsed_create.credential_id == id && parsed_create.public_key == key.spki &&
              parsed_create.algorithm == -257,
          "Registration wire fields changed");
  const auto get = assertion(key, id, challenge, "public-user", 1);
  const auto parsed_get = wire::parse_passkey_get(get);
  require(parsed_get.credential_id == id && parsed_get.user_handle == "public-user" &&
              parsed_get.authenticator_data.size() == 37,
          "Assertion wire fields changed");
  for (std::size_t size = 0; size < create.size(); ++size) {
    rejects([&] { (void)wire::parse_passkey_create({create.data(), size}); });
  }
  for (std::size_t size = 0; size < get.size(); ++size) {
    rejects([&] { (void)wire::parse_passkey_get({get.data(), size}); });
  }
  auto trailing = create;
  trailing.push_back(0);
  rejects([&] { (void)wire::parse_passkey_create(trailing); });
  trailing = get;
  trailing.push_back(0);
  rejects([&] { (void)wire::parse_passkey_get(trailing); });
  rejects([&] { (void)wire::parse_passkey_create(wire::Writer{}.varuint(16385).bytes); });
  rejects([&] { (void)wire::parse_passkey_get(wire::Writer{}.varuint(16385).bytes); });
}
void session_tests(const std::filesystem::path& path) {
  florr::store::Guests guests(path);
  auto world = florr::test::empty_world();
  florr::app::Sessions sessions(guests, &world, "passkey-test", nullptr, config);
  Credential key(-7);
  const auto id = auth::Challenge::create().bytes;
  Client creator(sessions);
  require(first_command(creator.request({{client_command::initialize, {}}})) ==
              server_command::profile,
          "Guest login did not restore the native account profile after preconnection");
  const auto challenge = creator.initial_challenge;
  const auto create = registration(key, id, challenge);
  require(first_command(creator.request({{client_command::passkey_create, create}})) ==
                  server_command::profile &&
              guests.has_passkey(creator.token),
          "Native enrollment did not link the current account");
  require(first_command(creator.request({{client_command::passkey_create, create}})) ==
              server_command::passkey_failed,
          "Enrollment challenge was reused");
  Client refreshed(sessions, creator.token);
  require(first_command(refreshed.request({{client_command::initialize, {}}})) ==
                  server_command::profile &&
              refreshed.session.account() == creator.session.account(),
          "Registered guest refresh did not restore its account profile");
  Client returning(sessions);
  const auto guest_account = returning.session.account();
  const auto handle = florr::core::sha256_hex("passkey-user/1:" + creator.token);
  auto login_challenge = returning.initial_challenge;
  require(login_challenge != challenge, "Initial Passkey challenge was shared across accounts");
  const auto wrong = assertion(key, id, login_challenge, "wrong-user", 1);
  require(first_command(returning.request({{client_command::passkey_get, wrong}})) ==
                  server_command::passkey_failed &&
              returning.session.account() == guest_account &&
              guests.passkey(auth::base64url(id))->sign_count == 0,
          "Wrong resident handle authenticated or advanced the counter");
  login_challenge = returning.challenge();
  const auto empty_handle = assertion(key, id, login_challenge, "", 1);
  require(first_command(returning.request({{client_command::passkey_get, empty_handle}})) ==
                  server_command::passkey_failed &&
              returning.session.account() == guest_account,
          "Discoverable credential authenticated without its resident handle");
  // Resetting native authentication causes an initialization reply before the next challenge.
  login_challenge = returning.challenge(true);
  const auto get = assertion(key, id, login_challenge, handle, 1);
  const auto response = returning.request({{client_command::passkey_get, get}});
  require(first_command(response) == server_command::identity &&
              returning.session.account() == creator.session.account() &&
              guests.passkey(auth::base64url(id))->sign_count == 1,
          "Verified login did not restore the credential owner's account");
  wire::Reader identity(response);
  (void)identity.varuint();
  (void)identity.varuint();
  require(identity.cstring(128) == creator.token, "Login persisted the wrong account bearer");
  require(first_command(returning.request({{client_command::passkey_get, get}})) ==
              server_command::passkey_failed,
          "Assertion challenge was reused");
  (void)returning.challenge();
  require(first_command(returning.request({{client_command::passkey_get, get}})) ==
                  server_command::passkey_failed &&
              guests.passkey(auth::base64url(id))->sign_count == 1,
          "Old assertion accepted under a new challenge");
}
void assertion_tests(std::int32_t algorithm) {
  Credential credential(algorithm);
  auto challenge = auth::Challenge::create().consume();
  auto json = client_data(challenge);
  auto data = digest(config.rp_id);
  data.insert(data.end(), {1, 0, 0, 0, 1});
  auto signature = credential.sign(data, json);
  const auto verify = [&](std::uint32_t previous = 0) {
    return auth::verify_assertion(config, challenge, credential.spki, algorithm, json, data,
                                  signature, previous);
  };
  require(verify() == 1, "Valid signed assertion failed");
  rejects([&] { (void)verify(1); });
  rejects([&] { (void)verify(2); });
  signature[0] ^= 1;
  rejects([&] { (void)verify(); });
  signature[0] ^= 1;
  data[0] ^= 1;
  signature = credential.sign(data, json);
  rejects([&] { (void)verify(); });
  data[0] ^= 1;
  data[32] = 0;
  signature = credential.sign(data, json);
  rejects([&] { (void)verify(); });
  data[32] = 1;
  data[36] = 0;
  signature = credential.sign(data, json);
  require(verify() == 0, "Authenticators without a counter must work");
  rejects([&] { (void)verify(1); });
  json = client_data(challenge, "webauthn.create");
  signature = credential.sign(data, json);
  rejects([&] { (void)verify(); });
  json = client_data(challenge);
  json.replace(json.find("localhost:8490"), 14, "evil.test:8490");
  signature = credential.sign(data, json);
  rejects([&] { (void)verify(); });
  json = client_data(challenge);
  json.replace(json.find("false"), 5, "true");
  signature = credential.sign(data, json);
  rejects([&] { (void)verify(); });
  json = client_data(challenge);
  signature = credential.sign(data, json);
  challenge[0] ^= 1;
  rejects([&] { (void)verify(); });
  challenge[0] ^= 1;
  json = client_data(challenge, "webauthn.create");
  auth::verify_registration(config, challenge, credential.spki, algorithm, json);
  rejects([&] { auth::verify_registration(config, challenge, credential.spki, 123, json); });
  rejects([&] {
    auth::verify_registration(config, challenge, credential.spki, algorithm == -7 ? -257 : -7,
                              json);
  });
  credential.spki.push_back(0);
  rejects([&] { auth::verify_registration(config, challenge, credential.spki, algorithm, json); });
}
void store_tests(const std::filesystem::path& path) {
  std::string token;
  {
    florr::store::Guests guests(path);
    token = guests.identify("").token;
    const auto other = guests.identify("").token;
    const auto version = guests.profile_version(token);
    require(!guests.has_passkey(token), "Fresh account has no Passkey");
    require(guests.add_passkey({"credential", token, "public-key", "public-user-id", -7, 0}),
            "Credential registration failed");
    require(guests.has_passkey(token) && !guests.has_passkey(other) &&
                guests.profile_version(token) == version + 1,
            "Registration updates the owner's profile");
    require(!guests.add_passkey({"credential", other, "replacement", "other-user", -7, 0}),
            "Duplicate credentials cannot move accounts or replace keys");
    require(guests.advance_passkey_counter("credential", 0, 1), "Counter update failed");
    require(!guests.advance_passkey_counter("credential", 0, 2) &&
                !guests.advance_passkey_counter("credential", 1, 1),
            "Counter replay accepted");
  }
  florr::store::Guests reopened(path);
  const auto saved = reopened.passkey("credential");
  require(saved && saved->account == token && saved->public_key == "public-key" &&
              saved->user_handle == "public-user-id" && saved->sign_count == 1,
          "Credential and counter must survive restart");
}
}  // namespace

int main() {
  const auto path =
      std::filesystem::temp_directory_path() /
      ("world-passkey-test-" + auth::base64url(auth::Challenge::create().bytes) + ".sqlite");
  try {
    assertion_tests(-7);
    assertion_tests(-257);
    wire_tests();
    auto once = auth::Challenge::create();
    (void)once.consume();
    rejects([&] { (void)once.consume(); });
    auto expired = auth::Challenge::create();
    rejects([&] { (void)expired.consume(expired.issued + std::chrono::minutes(3)); });
    rejects([] { (void)auth::PasskeyConfig::for_origin("http://evil.test"); });
    rejects([] { (void)auth::unbase64url("bad="); });
    rejects([] { (void)auth::unbase64url("AB"); });
    store_tests(path);
    session_tests(path);
    std::filesystem::remove(path);
    std::cout << "Passkey cryptography, challenge and storage tests passed\n";
    return 0;
  } catch (const std::exception& error) {
    std::filesystem::remove(path);
    std::cerr << error.what() << '\n';
    return 1;
  }
}
