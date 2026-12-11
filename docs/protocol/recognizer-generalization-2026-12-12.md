# Recognizer Generalization, 2026-12-12

## Method

The original recognizer was run on all 16 requested Wasm artifacts before
changing its strategies. The original results are retained in
`data/local/protocol-recognizer/baseline/`, including instruction-match scores,
artifact SHA-256 values, missing requirements, and unresolved roles.
The seven existing reference artifacts were also run before and after changes:
`historical-baseline/` and `historical-final/` under the same directory.
The final new-build outputs are in `data/local/protocol-recognizer/final/`.

The compressed fingerprint catalog (`roles.json.gz`) was not retrained or
modified. New semantic role declarations have empty fingerprint examples;
their matches require independent consumer evidence. No new build hashes,
opcodes, field IDs, or native member offsets were added as recognition
exceptions. These results describe static extraction from the original Wasm,
rather than observed execution or independently verified coverage of every
game field.

## New Builds

Originally, only `0d1b0bd3` and `449eee06` passed `recording_spec` validation,
and every build had unresolved roles. All 16 now pass validation, recover all
required facts, and identify 29 client commands, 15 server commands, 49 named
entity fields, and 13 profile facts.

| Build | Original Client / Server Commands | Original Fields | Original Components | Final Components | Final Full Readers | Remaining Unresolved |
| --- | --- | --- | --- | --- | --- | --- |
| cf6185d2 | 24 / 14 | 36 | 18 | 21 | 14 | None |
| 08a2f5f2 | 25 / 13 | 36 | 18 | 21 | 16 | None |
| 43a13a7e | 25 / 14 | 35 | 16 | 21 | 14 | None |
| 3a74e4b8 | 25 / 14 | 39 | 17 | 20 | 14 | `entityComponents.marker` |
| ca49f908 | 25 / 13 | 42 | 18 | 21 | 14 | None |
| 8c6575b2 | 25 / 13 | 42 | 18 | 21 | 14 | None |
| 89d4c8c7 | 25 / 14 | 39 | 20 | 21 | 14 | None |
| ee52b0f8 | 25 / 14 | 41 | 19 | 21 | 15 | None |
| 4f03304a | 25 / 14 | 42 | 18 | 21 | 15 | None |
| 075b9522 | 25 / 14 | 0 | 0 | 21 | 14 | None |
| 55c77853 | 25 / 13 | 41 | 18 | 21 | 14 | None |
| 7f23cbec | 27 / 14 | 0 | 0 | 21 | 14 | None |
| 775210d1 | 28 / 14 | 41 | 19 | 21 | 15 | None |
| f06c2b17 | 28 / 15 | 43 | 20 | 21 | 15 | None |
| 0d1b0bd3 | 28 / 15 | 40 | 19 | 21 | 14 | None |
| 449eee06 | 28 / 13 | 38 | 16 | 21 | 14 | None |

`3a74e4b8` has no independently confirmed marker consumer matching the old
wrapper. A similar native allocation is insufficient to assign this role.
The component remains unresolved instead of choosing a remaining ID.

## Strategy Changes

- Recognize handshake copies by complete build-string coverage and unique packet
  producers. Recover codec seeds and token ownership from relative storage
  relationships; accept optimized single rounds in either codec direction.
- Follow raw sign tests through the header XOR to select the correct full-reader
  arm. Respect nested `if`/`else` scopes and bound switch continuations before
  unrelated code, including when later targets lie outside the current scope.
- Partition geometry using component storage and guards, then recover packet
  member order from stores. Duplicate component ranges and missing coordinates
  reject the candidate.
- Keep allocation witnesses for initial matching. Use stricter contextual
  matching only after component ownership has been established, excluding
  competing owners.
- Join descriptor wrappers to the independently recognized equipment and
  death-source readers. Recover view flags from the byte masked by `2` whose
  result controls the recognized ready packet.
- Corroborate profile readers using their version, inventory, progress, tags,
  gallery, talents, and visited-map structure. Check that canonical default
  command opcodes actually reach the matched default branch.
- Derive loadout width from descriptor serialization, renderer member order from
  its flag inputs and integer store, and environment payload order from the
  known nickname string writer and byte provenance. Unknown writes, overwritten
  byte sources, conflicting paths, and unsupported packed values are rejected.

The environment payload is `B, B, string, string, string` for the first eleven
builds; `7f23cbec` uses `B, string, B, string, string`; the final four use
`B, string, string, string`. These orders are extracted from their producers.

## New Semantic Roles

- `mana`: follow the player component pointer to the byte normalized by the
  health/name appearance builder for the extra resource bar. Recover the wire
  field through its native destination, allowing both native and temporary
  storage offsets to change.
- `orbit_speed`: follow a finite float reader through smoothing and phase
  integration using elapsed milliseconds divided by 1000, then corroborate
  the resulting phase in the five-dot orbit dial. Recognize both loop-based
  and unrolled rendering.
- `activate_bonus`: identify the empty packet sender controlled by the
  82,800-second bonus cooldown, including senders moved into helper functions.
- `bonus_activated_at` and `bonus_streak`: follow typed profile readers and
  copied stack regions to the destinations consumed by the cooldown and
  streak-modulo-seven logic. Profile tag IDs are recovered from these readers.

These strategies require unique source/destination relationships and reject
ambiguous consumers, conflicting writes, clobbered pointers, or unrelated
phase reloads. The new entity roles have no fingerprint fallback. The
historical semantic references are
[`combat-projection.md`](combat-projection.md),
[`orbit-speed-52618cae.json`](orbit-speed-52618cae.json), and
[`bonus-52618cae.json`](bonus-52618cae.json); the recognizer derives each
artifact's values independently.

All five roles are recognized in all 23 evaluated artifacts. The following
values are extracted results, not recognizer constants:

| New Build | `mana` Field | `orbit_speed` Field | `activate_bonus` Opcode | Bonus Timestamp / Streak Tags |
| --- | --- | --- | --- | --- |
| cf6185d2 | 15 | 21 | 87 | 11 / 12 |
| 08a2f5f2 | 26 | 22 | 42 | 11 / 12 |
| 43a13a7e | 11 | 6 | 36 | 11 / 12 |
| 3a74e4b8 | 17 | 22 | 14 | 11 / 12 |
| ca49f908 | 16 | 11 | 30 | 11 / 12 |
| 8c6575b2 | 16 | 11 | 30 | 11 / 12 |
| 89d4c8c7 | 15 | 13 | 92 | 11 / 12 |
| ee52b0f8 | 23 | 19 | 71 | 11 / 12 |
| 4f03304a | 23 | 26 | 15 | 11 / 12 |
| 075b9522 | 11 | 9 | 92 | 11 / 12 |
| 55c77853 | 18 | 15 | 11 | 11 / 12 |
| 7f23cbec | 20 | 21 | 99 | 11 / 12 |
| 775210d1 | 22 | 21 | 44 | 11 / 12 |
| f06c2b17 | 21 | 23 | 95 | 11 / 12 |
| 0d1b0bd3 | 28 | 30 | 16 | 11 / 12 |
| 449eee06 | 30 | 26 | 76 | 11 / 12 |

## Regression Results

All seven historical artifacts still pass `recording_spec`. Existing non-null
named wire facts and previously extracted full readers retain their values;
additional facts and readers were recovered. The complete 23-artifact audit,
including the new roles and preserved historical facts, is retained in
`data/local/protocol-recognizer/regression-audit.json`.

| Build | Original Fields / Components | Final Fields / Components | Remaining Unresolved |
| --- | --- | --- | --- |
| 367f7f58 | 47 / 20 | 49 / 21 | None |
| 4b854d78 | 47 / 21 | 49 / 21 | None |
| 52618cae | 47 / 21 | 49 / 21 | None |
| 8446a535 | 47 / 20 | 49 / 21 | None |
| 8dc46ade | 47 / 21 | 49 / 21 | None |
| b7216fcf | 42 / 19 | 49 / 21 | Existing passkey roles |
| c9b02d71 | 47 / 21 | 49 / 21 | None |

The 66 added strategy, descriptor, view-flag, and resource tests pass:

```sh
python3 -m unittest \
  tests.recording.recognizer_strategies_test \
  tests.recording.recognizer_descriptor_test \
  tests.recording.recognizer_view_flags_test \
  tests.recording.recognizer_resources_test -v
```

The complete recording test suite passes, including the external-spec,
historical compound-record, and held-out original-Wasm tests:

```sh
python3 -m unittest discover -s tests/recording -p '*_test.py'
# Ran 181 tests; OK
```

The held-out test now matches the archived `52618cae` specification, including
`activate_bonus` (opcode `11`, empty payload), `mana` (field `11`, byte),
`orbit_speed` (field `13`, float), and both bonus profile tags. Its 476 accepted
codec reference vectors and resulting codec states pass.

The two existing anonymous-field type assertions in that test were moved
before its social-field merge: the merge names field `79` and removes its
anonymous entry, so checking that entry afterwards contradicted the merge.
The assertions, archived specification, and full equality comparisons were
preserved.

Validation success does not imply every artifact passes `--strict`:
`3a74e4b8` retains the unresolved marker role, and historical `b7216fcf`
retains three client and two server passkey roles. All 23 artifacts have no
missing required facts, recognize all 49 named entity fields and 13 profile
facts, and pass `recording_spec` validation.

An individual cached artifact can be rechecked with the normal strict CLI:

```sh
python3 -m tools.protocol.recognize \
  data/local/protocol-recognizer/7f23cbec/client.wasm --strict
```
