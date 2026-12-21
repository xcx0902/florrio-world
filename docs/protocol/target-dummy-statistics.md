# Target Dummy Statistics

The server installs the original client's statistics component on render type 57
and sends its numeric damage commands only to the damage owner. Hit flashes
remain visible to other players. No client rendering or server statistics timer
is added.

## Current Client

Build `52618caec8c835bda88ce34c17aa6214ef3f7f84`, original
`reference/52618cae/client.wasm`, SHA256
`049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`.
Static observations below use the retained
`reference/52618cae/evidence/protocol/new.wat.gz`; line numbers are relative to
each function, including its declaration.

- No-payload component 19 (`entity_component::marker`) enables the
  `entity+59 & 4` branch in f2418, lines 1136-1142.
- Command 5 (`combat_number`) carries only target handle, kind and float damage.
  It has no attacker identity. The marker branch adds the float to total at
  statistics+32, sets the first-hit time at +16, and refreshes the last-hit time
  at +24 (f2418, lines 1247-1273).
- The same branch formats `Last`, `Total` and `DPS`. DPS is
  `total / max(1, (currentMilliseconds - firstHitMilliseconds) / 1000)`;
  the displayed DPS is updated on hits (f2418, lines 1293-1537).
- The original rendering path clears all three strings and timestamps once
  at least 10000 ms have elapsed since the last hit
  (f2242, lines 1142-1165 and the subsequent string clears).
- English text is shipped in
  `reference/52618cae/embedded/i18n/en_US/ui.txt`, keys `UI/Dummy/Last`,
  `UI/Dummy/Total`, `UI/Dummy/DPS`.

The independent per-player result requires owner-filtered numeric commands:
otherwise every recipient's original client would accumulate everybody's hits.
The normal world clock and original client own expiry and formatting.

## Recording Corroboration

- `Petal-Attraction`: Dummy 34271's full entity at sequence 5450, tick 151538,
  byte range 43-89 has type 57, rarity 4, radius 75 and component mask `0x0800546a`.
  Three other captured dummies retain the same mask. These are historical
  component IDs, not the current component 19 encoding.
- `Petal-Attraction-2`: Dummy 34165 at sequence 2118, tick 164793, range 243-289
  has mask `0x08440097`, type 57, rarity 4 and radius 75.
- A selected damage command at sequence 6696, tick 165737, range 3048-3061 is
  historical command 66, values `[34165, 0, 5575.39990234375]`, bytes
  `e98e0a427585000000333bae45`.
- In the known command prefixes, this dummy has hit flashes at 300 distinct
  earlier ticks across 35.713 seconds without numeric damage. The local player
  is 2567.199 units away at the first flash and 224.667 units away at that first
  numeric hit. This supports shared flashes and personal numeric damage.
  Some command tails stop at unknown schemas, so absence from these prefixes
  alone is not a complete proof of delivery policy.

## Verification

`world_wire` checks the current component 19 bytes. `world_world_session` checks
two accounts hitting the same dummy, initial and later hits, unchanged projection
replays, and unchanged shared numbers for ordinary mobs.

`node tools/client/browser-test.mjs --case target-dummy` exercises the real
original client: the three native labels appear below the dummy, persist during
the idle interval, clear after ten seconds, and reappear on a fresh attack.
