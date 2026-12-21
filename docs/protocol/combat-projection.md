# Frozen-client combat projection

Current build: `52618caec8c835bda88ce34c17aa6214ef3f7f84`, WASM SHA-256 `049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42` (fetched 2026-12-07; the site homepage returned a Cloudflare challenge, so online status is unproven). The original WASM and native rendering remain unchanged. The server emits ordinary world and reliable records; observers only read memory and canvas.

The version definitions are `protocol/builds/*.json`; `server/wire/protocol.hpp` is generated from the selected build, and JS/Python readers use the same definitions. The complete current field dictionary is [projection-fields.json](projection-fields.json). Original comparison evidence is in `reference/52618cae/evidence/content-update/`; the protocol, entity and runtime audits are in the corresponding `evidence/` subdirectories. Semantic consumer review takes priority over provisional branch matching.

## Current record boundary

A sparse record is `typed_u32(handle), u8(203), varuint(1), fields..., varuint(1)`. Tags are `(field - previous_field) ^ 1` and must be sorted by the current ID. Minimal full radius/transform installs components4 and7 with header202, or74 for arrival. Its payload is `u8 flags, f32 radius, f32 x, f32 y, typed_u32 parent, u16 angle`. Typed u32 is ROTL17 on the wire; raw masks remain ordinary little endian. Full mask72 is the only audited compound layout.

| Constant / field | Current ID | Payload and role |
| --- | ---: | --- |
| flower_flags / gaze | 8 / 6 | appearance varuint / gaze u8; independent action flags and eye direction |
| mana | 11 | player component2 +32, normalized u8; native blue bar above health |
| slot_flags / slot_recharge / slot_health / slot_index | 25 / 22 / 23 / 24 | u8 / varuint / u8 / u8; flags bit0 locks equipment, bit1 draws the disabled cross |
| petal_descriptor / petal_flags | 18 / 17 | packed type/rarity / u8 |
| health / shield / health_flags | 1 / 2 / 3 | health/shield are normalized u8 fractions; flags mask `0x02` enables native mob health and rarity labels |
| render_layer / render_flags | 27 / 28 | u8 / u8; these meanings were independently checked against consumers |
| position_x / position_y / angle | 29 / 30 / 32 | f32 / f32 / u16 |
| attached_source / petal_owner | 100 / 101 | u32 handles; source attachment and petal ownership are distinct |
| mob_descriptor / mob_flags / mob_state | 61 / 62 / 38 | descriptor / u8 / u8 |
| effect_flags / web_flags | 53 / 60 | u16 / u8; mob_state38 belongs to component10, Web to component16 |
| name / name_metadata | 58 / 59 | C strings; the HUD main name consumes component+12, metadata+24 |
| loot_descriptor / loot_flags / loot_count | 34 / 33 / 35 | variant descriptor / u8 / varuint; count is not a collector handle |

Use `entity_style_delta`, `basic_appearance_delta`, `player_face_delta`, `mob_appearance_delta`, `petal_appearance_delta` and the health/slot helpers. Flower-shaped mobs require the original flower component as well as their mob descriptor. Passive wearables are drawn by the native flower appearance flags and do not create extra orbit sprites. Dead flowers use layer6, drops10, mobs12, petals15 and living flowers16.

Triggered Bandage uses the native slot lock even for a passive petal with full health and recharge. Current f3969 checks recharge component+20 bit0 in its removal and reconciliation paths (full WAT lines1677039 and1681577); bit1 remains independent. Disable preserves the lock, Undead effect20 and face decoration32768. Status labels and the recording boundary are documented in [Pyramid](../recording/pyramid-revival.md).

Shovel burrowing suppresses ordinary petals only. Native `isPassive` decorations retain their recharge, derived stats and face flags, including Corruption and Bandage. Map suppression and the special-attack Disable flag still apply independently.

Health presentation uses independently reviewed original consumer meanings: fields1/2/3 are normalized health, normalized shield and health flags. The current [entity audit](../../reference/52618cae/evidence/entity/projection-fields.json) records the new instruction ranges and types. The runtime observer follows the separately reviewed current component offsets. Native bytes and original-reader samples are distinct from actual UI acceptance; the current browser report determines whether labels, shields and shrinking bars pass.

Mana field11 is independently traced through f1247 to health appearance+28 and f1554's native blue fill. Field9 drives a separate full-screen effect. Capacity zero sends0; positive capacity sends1–255 so an empty mana pool remains visible. The current audit and its static/runtime boundary are recorded in [magic-mimic.md](../magic-mimic.md#原客户端法力条).

## Inventory and visible events

Profile version12 carries 1190 inventory varuints. Index remains `type * 10 + rarity`; type0 is reserved, and type118/rarity9 uses slot1189. The durable pickup transaction commits before the profile update and drop removal. Profile reliable command is72; pickup notice is70.

Hit flash uses `server_command::hit_flash`97 with `u32 handle, u8 intensity`; combat text uses `combat_number`5 with `u32 handle, u8 kind, f32 amount`. Kind0 is damage, kind1 is purple poison (`#ce76db`), kind2 is cyan, and kind3 is pink healing (`#ff94c9`). The current original WASM's f2418 consumes the same `u32 + u8 + f32` boundary. Its exact branch and corresponding old branch are preserved in the complete command inventory; original skip-effects probes cover all six observed kinds in a continuous event stream. The earlier kind1 healing label was incorrect. Lightning arcs use62. Commands precede the corresponding snapshot when needed so a killing hit still has an existing target. Use actual mitigated damage or clamped healing; shield grants and overhealing do not create healing text.

New Sponge absorption explicitly sends intensity0, as observed in [Sponge-Shake](../recording/sponge-shake.md). The native consumer still flashes at its minimum strength, without damage-based camera shake. Continuous debt repayment emits no flash; immediate debt release and unabsorbed hits retain their normalized intensity. The recording's command94 has an additional packed boolean, which is not part of the frozen server binding.

Drop arrival uses header74. Pickup uses the collected flag and updates its transform toward the collector before delayed removal. Renderer fade uses `render_flags`28; render_layer27 is independent. The existing 300ms arrival collection delay and400ms retained presentation are local choices, not official server constants.

## Evidence and validation

Native wire tests check exact current bytes, non-symmetric x/y transform ordering, sparse field ordering, render/owner/mob-state semantics, health fractions and inventory boundaries. Browser validation uses the original WASM and normal socket, with read-only component/canvas checks. The current migration status is recorded in [client-update-52618cae.json](../../reports/client-update-52618cae.json).

The immediately preceding document is frozen in [this migration baseline](../../reference/52618cae/evidence/client-update/baseline-docs/docs/protocol/combat-projection.md). The detailed earlier disassembly, offsets, hexadecimal examples and original recording interpretations are preserved in [the archived baseline document](../../reference/367f7f58/evidence/client-update/baseline-docs/docs/protocol/combat-projection.md). Its f1412/f2108 indices and version11 bytes belong exclusively to the 2026-11-30 build. Earlier `8446a535` documentation is separately frozen under `reference/4b854d78/evidence/migration/baseline-docs/`. Existing recording evidence keeps that identity and is decoded with the old schema.

The complete current native command inventory is [52618cae.json](../../protocol/inventory/52618cae.json); only15 commands are registered by the application. Additional boundaries are retained as evidence without adding emission helpers. These commands have no generic length, so an unsupported command stops local decoding. Continuous skip-effects probes cover15 application commands and288 repeated native event records, with additional typed-integer and boundary witnesses; they do not execute rendering side effects.
