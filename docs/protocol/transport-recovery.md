# Previous-build connection and reliable transport recovery evidence

This disassembly and its function numbers retain the previous build's identity.
For the current build, use [transport.md](transport.md), [codec.md](codec.md), and
the [pooled resume ordering audit](../../reference/367f7f58/evidence/client-update/pooled-resume-order-audit.md).
The current server keeps projection-bearing snapshots on one publisher and
establishes a replay/rebuild barrier before a pooled socket takes over.

This document is pinned to client build
`b7216fcfdce20df7d438dec9bec4a7284e66f6f3`. Wasm SHA-256 is
`5bd99d3ef8e20d6ca7fb61dcee4368373d8615cbf5526e541240ebe67e034633`;
JavaScript SHA-256 is
`6c48dd11aeedd5747fc9b90fb3927e2e43c92fb5b5f8eafb021e58274d541415`.
The evidence below comes from this frozen Wasm and original-client consumption
of locally generated server frames. It is not an official-server gameplay
capture. Function numbers refer only to this build.

## Layer order

One physical WebSocket binary message carries one codec frame. Each physical
socket has its own codec state. The send path is `f3994 -> table[1523]`; receive
is `f3335 -> table[1524] -> f3333 -> f3332 -> f3331 -> f1609`. See
[codec.md](codec.md) for the reversible outer byte transform and independently
replayed fixtures.

`f1609` handles the optional compression envelope before forwarding to the
logical consumer. S→C opcode 2 is an envelope containing a little-endian u32
uncompressed length followed by an LZ4-style block. Its decompressed bytes are
passed recursively through the same receive function. A server must not send a
bare opcode-2 request ACK: that would enter the decompressor.

`f1609` also emits receipts on the physical socket before application parsing.
The group receive callback is `f3319 -> f1931 -> f1609` with its physical-receipt
flag disabled. The final application callback is `f4027` through table entry
6693 at vtable address 4340452.

## Identification and connection resume

All strings in this table are NUL-terminated UTF-8 byte strings. The logical
opcode is shown before the outer codec transform.

| Direction | Opcode | Fields | Current evidence |
| --- | --- | --- | --- |
| C→S | 48 | build string, persisted `cp6_player_id`, build string | `f3328`; both build strings are the pinned 40-byte build |
| S→C | 3 | connection token string | `f3319` stores it in group+120 |
| C→S | 49 | connection token string | `f3328`, when physical socket+108 is nonempty |
| S→C | 0 | disconnect reason varuint | `f4027`; reason 4 is `kProtocolError`, reason 10 is `kServerError` |

The connection token in opcode 3 is separate from the account credential
written by reliable command 8. It exists in group memory, whereas command 8
writes `cp6_player_id` to browser local storage. `f1202` creates replacement or
additional physical sockets with fresh codec state and the group connection
token: `f3319` stores it at group+120, then `f1202` copies that string into a
new physical socket+108, which `f3328` reads for opcode 49. The current group
permits up to five physical sockets and distributes
queued frames among open sockets. A resume implementation must bind these
sockets to one logical session; issuing a new independent world for each
opcode-49 socket is incorrect. An empty connection token prevents this pooling
and recovery path.

The historical local `Sessions` registry implemented this shared logical state, with
an independent Codec for each physical socket. An opcode-49 join retains the
epoch, world tick, request ACK and reliable command sequence; it returns a
newer empty snapshot and does not repeat identity/profile commands or full
entity creation. The oldest active physical socket publishes the single
20 Hz world stream; publisher ownership passes to the next socket on close.
Native tests exercise pooled request deduplication, all-socket disconnect and
resume, and rejection of an unknown token or a sixth physical socket. The
historical `W1-reconnect` case passed independently: after normal
close 1000 it emits opcode 49 with the same connection token, keeps its
persisted account identity and ACK, resumes advancing ticks, and does not
reload or repeat accepted startup effects. The historical report path is
`reports/local/w1-reconnect/report.json`. Use `session-reconnect` to retest
transport on the selected client and `world-reconnect` to retest a playing life.

The registry retains disconnected groups for five minutes and limits its
size to 1024 groups. These are explicit local limits, not recovered official
server policy. A host restart discards connection tokens; the separate
persisted account credential remains usable through opcode 48.

Disconnect reasons 0 and 1 can enter the client's version/reload branch; local
protocol rejection uses the confirmed reason 4. Unknown disconnect enums are
printed as `NOT_IN_ENUM` by the original consumer.

## Reliable requests and commands

`f1939` constructs C→S opcode 1 as:

```text
u8 opcode = 1
varuint epoch
XOR([varuint sequence, varuint command, command-specific fields]...)
```

The XOR starts at the first sequence byte after the epoch and uses the
256-byte static key at linear-memory address 4264064, repeating every 256
bytes. The same key is used by S→C reliable opcode 5. There is no generic
record length. Unknown command IDs must stop parsing the batch and retain its
remaining plaintext as opaque bytes; searching for a plausible next sequence
would invent boundaries.

`f1490` queues these confirmed initial requests:

| Command | Wire fields after command ID | Notes |
| --- | --- | --- |
| 26 | none | Empty guest initialization path |
| 51 | u8, C string, C string, C string | Observed strings are user agent, referrer and browser language |
| 87 | varuint byte length, bytes, packed-boolean byte, zigzag signed16 varuint, f64 little-endian | Fingerprint body remains opaque; time field is written after converting Unix seconds to an integer |

A real original-browser 498-byte logical request frame was fully consumed as
sequences 1/26, 2/51 and 3/87. Command 51 ended at frame offset 140; command 87
had a 343-byte fingerprint and ended exactly at offset 498. This validates the
field boundaries against bytes emitted by the original writer.

`requests.hpp` exposes `parse_client_requests`. It rejects malformed/truncated
known fields, preserves a complete known prefix, and returns an `opaque_tail`
for an unknown command. Sequence 0 is allowed by `f1939` for transient records;
it cannot advance a cumulative reliable ACK. The local server must suppress
duplicate side effects using its own per-session epoch/sequence state.

Command 1 is periodic renderer/client state emitted by `f1938`. Its complete
payload is one little-endian u32 followed by one u8 (five bytes). Stationary
original-browser rendering produced `03 80 00 00 02`; treating that payload as
an opaque tail stopped the cumulative ACK and left later command-65 input
unprocessed. The host now consumes this exact boundary and retains the bytes
without assigning semantics to either value.

Command 93 is the current chat submission path from `f1985`. Its field boundary
is `cstring message`, `varuint numericField`, `cstring target`; an ordinary
local message therefore ends `hello 00 00 00`. The host consumes this boundary
so the unencrypted command-65 records batched after it are not mistaken for an
opaque tail. Message/channel delivery semantics remain unknown.

S→C opcode 5 contains epoch followed by the same XORed sequence/command stream.
`f4027` rejects an older epoch; a higher epoch clears its pending world queue
and resets the world through `f1245/f1490`. For each reliable record it updates
the maximum observed sequence at STATE+1440, but it still calls the command
consumer `f2108` for an old or repeated sequence. Do not assume that the client
deduplicates reliable side effects.

The historical session used these confirmed S→C commands:

| Command | Fields | Consumer |
| --- | --- | --- |
| 8 | C string account token | `f2108 -> f712`, persists `cp6_player_id` |
| 59 | varuint blob length, full profile blob | `f2108 -> f1711`; current full-profile format version 11 |
| 52 | C string message, u8 red, u8 green, u8 blue | `f2108` stores RGB at offsets 120–122 and uses the original notice UI |

## Cumulative ACK versus physical receipts

The second varuint of the S→C world snapshot payload, immediately after its
tick, is the cumulative ACK of C→S reliable requests. `f1412` writes it to
STATE+1436 and removes queued requests with sequence less than or equal to it.
`f1939` sends only remaining records and retries unacknowledged ones after
200 milliseconds. A server can therefore acknowledge the maximum fully
decoded and handled request sequence in the next snapshot; it must not advance
past an unknown opaque command.

Physical receipts are different:

| Trigger received by client | C→S receipt emitted by `f1609` |
| --- | --- |
| S→C opcode 1 world frame | opcode 2, first varuint, second varuint |
| S→C opcode 5 reliable frame | opcode 4, first varuint, second varuint, if the second value is nonzero |

For opcode 5, this happens before `f4027` removes the reliable XOR. The receipt
therefore contains the epoch and the first varuint of the **ciphertext**, not
the decrypted reliable command sequence. With plaintext sequence 1/command 8,
the encrypted beginning is `c9 0b`, and the observed receipt is
`04 00 c9 0b` (opaque value 1481). `parse_client_ack` preserves this value as
`opaque_header_value`. It must never be used as the next reliable sequence or
as permission to discard all commands up to that number.

Observed C→S opcode-2 frames such as `02 00 01` are consistent with the world
frame receipt above. `parse_client_receipt` now reads exactly two varuints
after opcode 2 or 4, rejects trailing bytes, and checks the session epoch.
Neither receipt advances the cumulative request ACK or triggers an unsupported
application notice. Opcode 2 confirms its epoch/tick only when the epoch matches
and the tick does not exceed the latest queued world tick. The local confirmed
tick advances monotonically; missing, older and future receipts cannot advance
or roll it back. Native tests cover these boundaries separately from reliable
request ACKs. The official receipt-driven retention/retry policy remains unknown.

## Original UI connection gate

`f701` returns Connecting until the active root's STATE+1104 component count is
nonzero and the first entry of the pointer array at STATE+1112 is nonzero.
Component 25 (`f730`, sparse fields 87–95) populates this array. Field 89 is its
u8 flags, field 90 is an f32 value used for zoom, and field 91 resolves an entity
handle through `f613`. These are emitted by `view_delta` in `projection.hpp`.

After the profile is accepted, `f701` also consults the flags at offset 44 of
the first component-25 pointer (not offset 44 of its owner entity). Sparse
field 89 writes this byte through `f730`. The gate tests bit value 4 (`and 4`):
with that bit set and no player entity the title update selects status 0 and
draws the Ready start page; with it clear status 5 enters the world. An early
original-browser startup test verified both states. This is a consumer observation:
the host projects view flag 4 on the start page and changes it to 0 in the
same spawn tick as the player install; it never writes the gate byte into
browser memory.

The periodic client request 65 is 14 plaintext bytes (`u8`, two f32, `u8`,
f32). Consecutive observed records step to the next sequence exactly, and the
client retries it until the world ACK covers that sequence. The initial parser
acknowledged the boundary before assigning gameplay meaning. Request 25 has
a one-byte payload; observed value 1 is the Ready button and drives the
authoritative start-to-world transition.

## Source positions and limits

The decompiled WAT function starts used during recovery were: `f701` line
166840, `f730` line 173770, `f1412` line 419787, `f1490` line 522260, `f1609`
line 567328, `f1939` line 728280, `f2108` line 978381, `f3319` line 1434028,
`f3328` line 1434491, `f3335` line 1435651 and `f4027` line 1469241. These
positions describe the WAT generated from the pinned Wasm, not source code
shipped by the original game.

Still opaque or not integrated here: most client gameplay request variants,
fingerprint contents, compressed-block edge cases, receipt-driven server
baseline retention, and the official server's session-token issuance policy.
The recovered connection token path does not establish official account or
world-transfer behavior. For the current command writer, relative polar input,
button mapping and measured movement boundaries, see [player-life.md](../player-life.md).
