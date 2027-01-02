#include "net/home_world.hpp"

#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

int main() {
  florr::client::net::HomeWorld world;
  std::string hex;
  while (std::cin >> hex) {
    std::vector<std::byte> packet;
    for (std::size_t index = 0; index < hex.size(); index += 2)
      packet.push_back(static_cast<std::byte>(std::stoul(hex.substr(index, 2), nullptr, 16)));
    const auto result = world.apply_snapshot(packet);
    if (!result.complete()) return 2;
    const auto counts = world.debug_entity_counts();
    std::cout << '[' << counts.created << ',' << counts.changed << ','
              << counts.deleted << ',' << counts.unknown << ',' << counts.total << "]\n";
  }
}
