# Rift Protocol And World Rules

## Evidence Scope

The selected original build is `52618caec8c835bda88ce34c17aa6214ef3f7f84`.
Its `client.wasm` SHA-256 is
`049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`.
The locations below are ordinary static WABT observations, not new REA
Evidence records and not observations of the official server.

Generate a local decoded view with WABT 1.0.42:

```sh
wasm2wat reference/52618cae/client.wasm -o /tmp/rift-52618cae.wat
```

Function numbers and memory addresses below are specific to that identity.
Catalog extraction and its separately retained provenance are documented in
`docs/rift-catalog.md`.

## Original Client Components

The sparse world-reader function 1568 dispatches fields from `field - 2`.
The branch for field 71 installs component 20, sets the owning root's byte
`+3`, and stores one payload byte at `root->1388 +492`. Only bit 0 is used.
The full reader likewise reads one byte. No countdown or elapsed-time value
follows it. `wire::rift_mode_delta` emits this original field.

The original death-screen function 2240 exposes Revive only when the native
world singleton exists, that byte's bit 0 is set, and the view component's
flags at `+164` do not contain bit 3. The latter is sparse field 52, so the
server sets bit 3 after the self-revive opportunity is unavailable.
Clicking Revive in function 2240 sets death-UI state at address 5471220 to
3. The original input producer 2416 maps that state to input button bit 3
(`8`) on opcode 73, while the death UI is active. The server accepts that
bit only for an eligible dead Rift participant and deduplicates the
one-use revival. The existing popup displays "You'll be revived soon."
Function 2233 instead sends ordinary Continue (opcode 89), followed by
the leave-run path; it is not the Rift Revive producer.
No custom popup or client overlay is necessary.

The resource-name table starts at original memory address 4611024. The
resource reader 2370 reads an unsigned map kind. Rift kinds are:

| Kind | Resource |
| --- | --- |
| 22 | `br/main` |
| 23 | `br/ant_hell` |
| 24 | `br/factory` |
| 25 | `br/hel` |
| 26 | `br/ocean` |
| 27 | `br/sewers` |
| 28 | `br/pyramid` |
| 29 | `br/victory` |

Rift score uses the existing native scoreboard component 18: player score
field 16, IDs 63, scores 65, count 66, alive 68, names 69. Its ten slots
contain nine leaders and the local flower. Field 64 is remaining seconds
(component 18 `+92`), and field 67 is total match seconds (`+180`); both are
unsigned varuints. In f2242, function-relative lines 6311–6317 hide the bar
when either value is zero, lines 6391–6397 divide remaining by total, and
lines 6603–6609 pass remaining seconds to duration formatter f567. The previous
interpretation of these fields as score progress was incorrect.

The server sends the shared one-hour countdown on every baseline, and a small
timer delta only when the rounded-up remaining second changes. Late arrivals
use the existing match clock; subarea transfers recreate the same timer.
Settlement clears remaining seconds for both Victory and Hel, hiding the bar.
Chat announcements additionally reuse `Chat/MatchEnding`, `Chat/MatchEnded`,
and `Chat/MatchWinner` from the original `embedded/i18n/en_US/chat.txt`.

The original `embedded/maps/br/victory.tmj` is an instanced 4096-square map.
Its `from_br_main` arrival is `(2048,1024)`, with `basic:super` at
`(1536,3072)` and `champion_crown:unique` at `(2560,3072)`.

## Reproducible Reader Check

```sh
cmake --build build/world/native --target world_rift_world_test -j4
build/world/native/world_rift_world_test
node tools/client/rift-protocol-probe.mjs
```

The probe adds only two function exports to a temporary in-memory module,
checks that all other WASM sections remain byte-identical, and feeds
service-writer fixtures into the original world reader. It checks field 71
installation, enabled/disabled updates, native timer decoding and updates,
component deletion, and the original map-name table. The default report is
`reports/local/rift/protocol.json`.
It does not run HUD drawing or alter the client served to players.

## World Simulation

The independent Rift catalog selects fixed level-one flower stats, no
talents, free-for-all player interactions, public mob loot, and match score
from the ordinary mob contribution ranking. A mob rolls one shared loot
set, not a private set per contributor. Cross-map transfers preserve slots
and score. Corpse score is retained for the match controller's death
settlement; an actual respawn creates a new zero-score flower.

The authoritative rule sources are `reference/wiki/en/areas/Rift.md`,
`reference/wiki/en/Flower.md`, and `reference/wiki/zh/areas/裂隙.md`, excluding
outdated/unrelated material. The one-hour duration, early self-revive,
slot progression, death losses, and victory choices are match-controller
rules, independent of the original World progression.

The wiki states that mobs strengthen over time, but neither these client
exports nor the available Rift recordings establish the official server's
time-to-spawn-difficulty formula. The explicit local choice is to add
`clamp(match_elapsed_seconds / 60, 0, 60)` to each spawn area's difficulty.
Rarity distributions are rebalanced only when the elapsed minute changes;
already spawned mobs are not rewritten. All subareas receive the same match
elapsed time, including newly created instances.

The ordinary petal/mob mechanisms still come from the existing shared
behavior package. Rift tooltip radii are loaded where exported. Per-kind
collision radii absent from those exports remain the existing
recording-calibrated values; separate official Rift collision calibration
and server spawn scheduling are not claimed.
