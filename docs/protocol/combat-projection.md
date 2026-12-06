# Frozen-client combat projection

Current build: `8446a53529c8f53465a40f7f69c48cf565c97db0`, WASM SHA-256 `939a7deaf140663c709800868710cceb4e168a6f8e602c131cbc440097a3fead` (observed 2026-12-06). The original WASM and native rendering remain unchanged. The server emits ordinary world and reliable records; observers only read memory and canvas.

The version definitions are `protocol/builds/*.json`; `server/wire/protocol.hpp` is generated from the selected build, and JS/Python readers use the same definitions. The complete current field dictionary is [projection-fields.json](projection-fields.json). Original comparison evidence is in `reference/2026-12-06/evidence/client-update/`, with semantic consumer corrections taking priority over provisional branch matching.

## Current record boundary

A sparse record is `u32(handle), u8(87), varuint(1), fields..., varuint(1)`. Tags are `(field - previous_field) ^ 1` and must be sorted by the **current** ID. Full radius/transform installs components 3 and 5 with header 23, or 31 for arrival. Its payload is `u8 flags, f32 radius, u32 parent, f32 y, u16 angle, f32 x`. Header XOR, full/arrival bits and component IDs are named constants.

| Constant / field | Current ID | Payload and role |
| --- | ---: | --- |
| flower_flags / gaze | 21 / 20 | appearance varuint / gaze u8; independent action flags and eye direction |
| slot_flags / slot_recharge / slot_health / slot_index | 13 / 9 / 11 / 10 | u8 / varuint / u8 / u8; preserve health, recharge and disabled semantics |
| petal_descriptor / petal_flags | 19 / 18 | packed type/rarity / u8 |
| health / shield / health_flags | 4 / 5 / 3 | health/shield are normalized u8 fractions; flags mask `0x02` enables native mob health and rarity labels |
| render_layer / render_flags | 1 / 2 | u8 / u8; these meanings were independently checked against consumers |
| position_x / position_y / angle | 17 / 15 / 16 | f32 / f32 / u16 |
| attached_source / petal_owner | 81 / 82 | u32 handles; source attachment and petal ownership are distinct |
| mob_descriptor / mob_flags / mob_state | 68 / 67 / 78 | descriptor / u8 / u8 |
| effect_flags / web_flags | 98 / 33 | u16 / u8; mob_state78 is a different component |
| name / name_metadata | 48 / 49 | C strings |
| loot_descriptor / loot_flags / loot_count | 65 / 66 / 64 | variant descriptor / u8 / varuint; count is not a collector handle |

Use `entity_style_delta`, `basic_appearance_delta`, `player_face_delta`, `mob_appearance_delta`, `petal_appearance_delta` and the health/slot helpers. Flower-shaped mobs require the original flower component as well as their mob descriptor. Passive wearables are drawn by the native flower appearance flags and do not create extra orbit sprites. Dead flowers use layer6, drops10, mobs12, petals15 and living flowers16.

Health presentation is independently checked against the original WAT: f1554 lines28800–28940 stores fields3/4/5 at health-component offsets12/13/14. f1276 lines31–45 divides bytes13/14 by255 as health/shield, while f2409 lines807–813 tests byte12 with mask `0x02` before drawing the mob bar and its name/rarity. Thus field3 is `health_flags` and field5 is `shield`; exchanging them hides unshielded mobs' bars and labels. The runtime observer follows the same verified offsets. `W2-mob-health` checks native labels and a shrinking bar after real petal damage; `W2-recorded-native` checks Rare labels alongside a real Shell shield.

## Inventory and visible events

Profile version12 carries 1190 inventory varuints. Index remains `type * 10 + rarity`; type0 is reserved, and type118/rarity9 uses slot1189. The durable pickup transaction commits before the profile update and drop removal. Profile reliable command is48; pickup notice is64.

Hit flash uses `server_command::hit_flash`69 with `u32 handle, u8 intensity`; combat text uses `combat_number`66 with `u32 handle, u8 kind, f32 amount`. Kind0 is damage, kind1 is purple poison (`#ce76db`), kind2 is cyan, and kind3 is pink healing (`#ff94c9`). The current original WASM's f2357 color dispatch reads the stored kind at offset140 and selects these colors with `br_table`; the retained `new.wat.gz` matches a fresh WABT 1.0.42 decode of the frozen artifact. The earlier kind1 healing label was incorrect. Lightning arcs use87. Commands precede the corresponding snapshot when needed so a killing hit still has an existing target. Use actual mitigated damage or clamped healing; shield grants and overhealing do not create healing text.

Drop arrival uses header31. Pickup uses the collected flag and updates its transform toward the collector before delayed removal. Renderer fade uses `render_flags`2; layer1 is independent. The existing 300ms arrival collection delay and400ms retained presentation are local choices, not official server constants.

## Evidence and validation

Native wire tests check exact current bytes, non-symmetric x/y transform ordering, sparse field ordering, render/owner/mob-state semantics, health fractions and inventory boundaries. Browser validation uses the original WASM and normal socket, with read-only component/canvas checks. The current migration status is recorded in [client-update-2026-12-06.json](../../reports/client-update-2026-12-06.json).

The detailed prior-build disassembly, offsets, hexadecimal examples and original recording interpretations are preserved in [the archived baseline document](../../reference/2026-12-04/evidence/client-update/baseline-docs/docs/protocol/combat-projection.md). Its f1412/f2108 indices and version11 bytes belong exclusively to the 2026-11-30 build. The immediately preceding 2026-12-04 version is separately frozen under `reference/2026-12-06/evidence/client-update/baseline-docs/`. Existing recording evidence keeps that identity and is decoded with the old schema.
