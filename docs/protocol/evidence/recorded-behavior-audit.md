# Ant-Hell and Garden recording evidence

Audited on 2026-12-03 against the frozen client build `b7216fcfdce20df7d438dec9bec4a7284e66f6f3`. The source client is `reference/2026-11-30/client.wasm`, SHA-256 `5bd99d3ef8e20d6ca7fb61dcee4368373d8615cbf5526e541240ebe67e034633`.

This document records the observed inventory, verified wire/rendering details and the bounded original-client acceptance below. The inventory does not imply that every state of every listed entity has been replayed.

## Reproduction

Run from the repository root:

```sh
python3 tools/recording/audit/scene.py data/local/recording/Ant-Hell data/local/recording/Garden --output docs/protocol/evidence/garden-recording-audit.json
python3 tools/recording/audit/native_visual.py data/local/recording/Ant-Hell data/local/recording/Garden --output docs/protocol/evidence/native-visual-recording-audit.json
```

The reports retain event-file hashes, snapshot sequence/tick provenance, supported full-record masks, exact radii, byte pairs, owner links and bounded samples. They do not retain authentication or arbitrary packet bodies. Transport state is decoded independently for each physical connection. A native visual's first sight is the earliest observed world tick for its `(epoch, handle)`; it is not necessarily its creation time.

## Inventory coverage

| Recording | Decoded world snapshots | Mob types | Mob full observations | Petal types | Petal full observations |
| --- | ---: | ---: | ---: | ---: | ---: |
| Ant-Hell | 11,718 | 17 | 4,317 | 50 | 14,086 |
| Garden | 6,233 | 14 | 3,432 | 19 | 4,657 |

The supported full-record union is **17 mob types and 51 petal types**. Garden adds Honey to Ant-Hell's petal inventory. The tables below enumerate wire descriptors, including petals belonging to other flowers. Equipped passive effects, loot icons, unsupported layouts and sparse-only descriptors can be absent from this inventory. Full-record observation counts include repeated records and must not be treated as spawn counts.

Rarity indices are 0 Common, 1 Unusual, 2 Rare, 3 Epic, 4 Legendary, 5 Mythic, 6 Ultra, 7 Super, 8 Eternal and 9 Unique. A recorded wire radius measures projected geometry; it does not, by itself, measure the sprite's outer drawn bounds.

### Mobs

| ID | Catalog SID | Ant-Hell rarities | Garden rarities |
| --- | --- | --- | --- |
| 1 | `rock` | 0, 1, 2, 3 | 0, 1, 2, 3, 4 |
| 3 | `ladybug` | 0, 1, 2 | 0, 1, 2, 3, 4, 5 |
| 4 | `bee` | 0, 1, 2 | 0, 1, 2, 3, 4 |
| 5 | `ant_baby` | 0, 1, 2, 3, 4, 5 | 0, 1, 2, 3, 4 |
| 6 | `ant_worker` | 0, 1, 2, 3, 4, 5 | 0, 1, 2, 3, 4 |
| 7 | `ant_soldier` | 0, 1, 2, 3, 4, 5, 6 | 0, 1, 2, 3, 4 |
| 8 | `ant_queen` | 0 | 2 |
| 9 | `ant_hole` | 0 | 2, 4 |
| 10 | `beetle` | 6 | — |
| 11 | `hornet` | 0, 1, 2, 3 | 1, 2, 3, 4 |
| 12 | `centipede` | 0, 1 | 0, 1, 2, 3 |
| 13 | `centipede_body` | 0, 1 | 0, 1, 2, 3 |
| 21 | `spider` | 1, 2 | 1, 2, 3, 4, 6 |
| 27 | `bumble_bee` | 0, 1, 2, 3 | 0, 1, 2, 3, 4 |
| 36 | `dandelion` | 0, 1, 2 | 1, 2, 3, 4 |
| 40 | `ant_egg` | 0, 1, 2, 3, 4 | — |
| 68 | `worm` | 0, 4, 5, 6 | — |

### Petals

| ID | Catalog SID | Ant-Hell rarities | Garden rarities |
| --- | --- | --- | --- |
| 1 | `basic` | 0, 4 | — |
| 2 | `light` | 1, 2, 3, 5, 6, 7 | 1, 2, 5 |
| 3 | `rock` | 1 | — |
| 5 | `rose` | 0, 2, 6 | 0, 1, 2 |
| 6 | `stinger` | 2 | 1, 2 |
| 7 | `iris` | 6 | — |
| 8 | `wing` | 6 | 6 |
| 9 | `missile` | 1, 2 | — |
| 11 | `cactus` | 5, 6 | — |
| 12 | `faster` | 4 | — |
| 13 | `bubble` | 5, 6 | 5 |
| 16 | `beetle_egg` | 6 | — |
| 19 | `yin_yang` | 5, 6 | 5 |
| 21 | `honey` | — | 2 |
| 22 | `leaf` | 2, 3, 4, 5, 6 | 1, 2, 6 |
| 24 | `rice` | 3, 5 | 1, 2 |
| 25 | `corn` | 6 | 1 |
| 26 | `sand` | 5 | 5 |
| 27 | `pincer` | 5, 6, 7 | — |
| 28 | `yucca` | 6 | — |
| 29 | `magnet` | 6 | 5 |
| 33 | `lightning` | 5, 6 | 6 |
| 36 | `shell` | 7 | — |
| 38 | `dahlia` | 6 | — |
| 39 | `uranium` | 2, 5 | — |
| 41 | `soil` | 4, 5, 6 | — |
| 42 | `fang` | 6 | — |
| 44 | `peas` | 1, 2 | 1, 2 |
| 46 | `clover` | 6 | 2 |
| 47 | `powder` | 6 | — |
| 49 | `basil` | 5 | — |
| 50 | `orange` | 1, 2, 4, 6 | 6 |
| 51 | `ant_egg` | 6 | — |
| 52 | `poo` | 6, 7 | — |
| 54 | `lotus` | 6 | — |
| 56 | `cotton` | 6 | — |
| 58 | `bone` | 4, 6, 7 | 6 |
| 65 | `root` | 6 | — |
| 68 | `talisman` | 7 | — |
| 71 | `compass` | 6 | — |
| 73 | `shovel` | 5, 6 | — |
| 74 | `coin` | 6 | 6 |
| 79 | `glass` | 1, 2, 3, 5, 6 | 1, 2 |
| 81 | `orb` | 6 | — |
| 85 | `magic_leaf` | 5 | — |
| 91 | `magic_bubble` | 4 | — |
| 97 | `golden_leaf` | 6 | — |
| 98 | `cog` | 6 | — |
| 106 | `triangle` | 7 | — |
| 107 | `electric_web` | 6 | — |
| 113 | `lentil` | 4, 5, 6 | — |

## Native projectiles and Webs

The bounded native scanner accepts full headers 73, 89, 105 and 121. Header bit 16 remains unnamed. Full records require a known mask, bounded geometry and a supported next-record boundary; unsupported fields are never skipped as though they were zero bytes.

| Layout | Exact record length | Ordered payload after the 9-byte handle/header/mask prefix |
| --- | ---: | --- |
| `0x0040026a` native projectile | 43 bytes | radius byte, f32 radius, u32 parent, f32 y, f32 x, u16 angle, three health bytes, two style bytes, two component-10 bytes, u32 link84, u32 owner85 |
| `0x0840006a` native Web | 42 bytes | radius byte, f32 radius, u32 parent, f32 y, f32 x, u16 angle, three health bytes, two style bytes, u32 link84, u32 owner85, component-28 byte |

The projectile component is installed by `f1236`; its two bytes reach component offsets +12 and +13. `f1430` uses +13 to select the original renderer. The component flags byte is 0 for every confirmed hostile projectile observation below. Sparse fields 35/36 update those bytes. Sparse 84 supplies the rotating transform-follow relationship and sparse 85 supplies the source link. Their resolved entity pointers are at entity+136 and entity+148 respectively. Owner85 is joined against independently validated mob records in the same epoch. The region parent in field22 is independent of these links. Recorded positions are local coordinates while attached through field84; they must not all be interpreted as absolute world coordinates.

Garden supplies 80 attached seed handles from eight independently identified Dandelions and 37 checked same-handle detach deltas. Each complete plant has ten native type-1 seeds, with radius `0.36R` and local offsets `1.8R × (cos(slot × 36°), sin(slot × 36°))`. Both links initially identify the plant. Ant-Hell independently supplies 78 attached handles from eight identified owners, including partially observed plants. These counts and exact checked record boundaries are retained in `native-visual-recording-audit.json`.

Frozen `f450` recursively follows entity+136 and applies the parent's rotation and position. Its rendered world-coordinate cache is transform+360/+368/+376, with validity at +352. A detach updates fields23/24/25 to global coordinates and writes field84=0 on the existing seed handle; source85 remains independent. Some later recorded source85 values are 32802, whose meaning is unclassified. Runtime firing and death release therefore detach existing surviving seeds, and destroyed seeds do not regrow.

Native Web's component-28 byte is sparse field **102**: frozen `f1412` lines 53411–53456 calls `f1476`, consumes a single unsigned byte and writes component+12. The full component-28 branch of `f2095` independently calls the same installer. Its world handle hash table is at component-world+1196/+1200/+1208; entity+60 bit 8 marks its presence. It is not an entity+160 component pointer. The live component vector is component-world+1220 (count) and +1228 (pointer array), which permits read-only browser observation. The component-world pointer is the first u32 of an entity (5277408 in the acceptance run), distinct from the global observation root 5277400. `f1430` draws the original cached Web path and updates component opacity +20; this component does not contain the native-projectile vtable pointer. Sparse field 86 instead calls `f1477` for component 24, an independent mob state byte; it does not install Web. Spider Web samples carry link84=0, owner85=their Spider handle, component-28 byte 0 and the independent style pair `[8,2]`.

| Owner and native type | Common reference radius | Observed rarity radii | Observed style flags/layer |
| --- | ---: | --- | --- |
| Dandelion 36, projectile type 1 | 10.8 | 10.80000019; 12.96000099; 16.19999886; 20.52000046; 32.39999771 | `[0,14]` |
| Hornet 11, projectile type 2 | 11 | 11; 13.20000076; 16.5; 20.89999962; 33 | `[0,14]`, also `[1,14]` |
| Bumble Bee 27, projectile type 5 | 7 | 7; 8.40000057; 10.5; 13.30000019; 21 | `[0,11]`, also `[1,11]` |
| Spider 21, Web component-28 byte 0 | 11.9 | Legendary 35.70000076; Ultra 95.19999695 | `[8,2]` |

These native radii follow the observed rarity scales. Spider Web radius is 0.7 times the corresponding observed Spider radius: Legendary 35.7 from 51 and Ultra 95.2 from 136. This is geometry evidence, not a measurement of the web's outer strand bounding box. The native type-5 Pollen uses the renderer selected by vtable address 4335172 in the frozen wasm; it is distinct from the Web component. Type 2 routes through vtable 4286252.

Selected Garden source observations:

| Entity | Sequence | World tick | Handle | Owner handle | Radius |
| --- | ---: | ---: | ---: | ---: | ---: |
| Common Bumble Pollen | 2771 | 51940994 | 528558245 | 535045889 | 7 |
| Unusual Bumble Pollen | 2912 | 51941021 | 515254744 | 516228532 | 8.40000057 |
| Rare Bumble Pollen | 5588 | 51941534 | 92955270 | 515872997 | 10.5 |
| Epic Bumble Pollen | 8096 | 51942035 | 505594775 | 523026105 | 13.30000019 |
| Legendary Bumble Pollen | 21179 | 51944608 | 518457791 | 520594634 | 21 |
| Ultra Spider Web | 28833 | 51946100 | 520393986 | 91382432 | 95.19999695 |

The full source rows are retained in the JSON samples or first-sight list. First sight in that list can precede a selected sample's tick, because it takes the minimum observed world tick rather than the first arrival in the event stream.

There are also Web-layout records with component-28 byte 3, radius 70 and an owner absent from the confirmed mob inventory. Their recorded owner's identity remains unclassified. The byte's rendering meaning is established independently: `f1430` tests `flags & 1` for the yellow palette and `flags & 2` for a cyan cosine pulse; `f2147` indexes the frozen color table `#ffffff`, `#ffec85`, `#29f2e5`. Spider flags 0 draws white; ordinary player Web flags 1 draws yellow; Electric Web flags 3 draws yellow with cyan pulsing. This agrees with the archived English Web description and does not assign an unproven identity to that recorded owner. The independent style flag 8 and component-28 palette flags are separate fields.

### Cadence and lifetime limits

Legendary Bumble owner 520594634 has 48 distinct native Pollen handles. First-sight world tick deltas most often equal 9 (29 intervals) or 8 (8 intervals). A fitted approximately 0.32-second emission interval agrees with this portion of the recording; it is a fit, not an official exact constant.

Ultra Spider owner 91382432 has 23 distinct Web handles. First-sight deltas are 17 ticks (15 intervals), 18 ticks (6) and 19 ticks (1). Legendary Spider owner 524944395 has 10 Webs with 17 ticks (7) or 18 ticks (2) between first sights. These support a roughly 0.6-second fitted emission interval. Relative arrival timestamps are affected by socket ordering and buffered data; single frame intervals and a fixed tick-rate conversion must not be used to claim exact rates.

Garden Pollen first sight to a matching same-connection delete spans a broad interval. The 48 handles of owner 520594634 span approximately 0.389–5.671 seconds, with a median of 3.823 seconds. Collisions, interest exits, delayed first sightings and transport timing all affect this number. It does not directly measure expiry. `reference/wiki/en/petals/Pollen.md` explicitly gives five seconds for dropped petal Pollen. `reference/wiki/en/mobs/Bumble_Bee.md` describes similar ambient Pollen and rarity-scaled size, without stating an exact mob Pollen lifetime.

## Lightning uses the original transient renderer

Frozen wasm `f2108` reads command 73 (`0x49`) as four little-endian floats: `source.x`, `source.y`, `target.x`, `target.y`. There is no petal or target handle in this command. When embedded in the observed world suffix, it is preceded by tag `0x01`; that tag is not assigned reliable-sequence semantics here.

`f2108` creates the original polyline effect, with random intermediate bends approximately every 70 world units and perturbation up to 30, using stroke width 2.5. `f397` expands that stroke into a closed outline with rounded end caps. `f1938` calls `f380` and the frozen JavaScript Canvas opcode 10 draws it with `fill(Path2D)`, rather than `CanvasRenderingContext2D.stroke`. The original renderer draws white and fades opacity linearly across 500 milliseconds. These facts come from the original client, not a new canvas effect.

Garden sequence 18621 at relative time 174382 ms, tick 51944118, ends with three complete tag-1/command-73 segments:

```text
(11569.6543,57405.3477) -> (11499.0596,57489.7070)
(11499.0596,57489.7070) -> (11330.8389,57514.0938)
(11330.8389,57514.0938) -> (10985.5986,57296.8320)
```

A canvas frame at 174450 ms visibly shows the white chain joining three Bees with cyan 8748 damage numbers. Its source is Garden canvas segment `canvas/f494916f-26c8-4739-afbf-2479cdaf5cbe.webm`, which starts at 164124.300 ms. Reproduce the inspected frame with:

```sh
ffmpeg -hide_banner -loglevel error -ss 10.326 -i data/local/recording/Garden/canvas/f494916f-26c8-4739-afbf-2479cdaf5cbe.webm -frames:v 1 /tmp/Garden-lightning-174450.png
```

The native audit detects only complete command-73 suffixes immediately before a recognized terminal trailer: Ant-Hell has 29 such frames and 122 segments; Garden has 9 frames and 28 segments. This is a lower-bound sample, not a complete event replay. Breaking or removing the source petal does not invalidate the coordinates carried by an already emitted command.

## Shovel underground appearance

Frozen `f1412` reads sparse field 96 as a little-endian u16 into component 26+12. `f905` installs this component at entity+108 with presence bit entity+60 & 2. Its active vector is component-world+1148, with count +1140; component+0 points back to its entity. This is independent from Spider Web, generic mob field 86 and the flower descriptor.

For effect bit 8, the original layer selection uses layer 5 and `f1430` skips the ordinary flower draw. `f2586` draws a black circle with the entity's native radius, multiplying the existing alpha by 0.2. The Ant-Hell recording contains owner handle 263018805 with field 96=8 at tick 51834887 and field 96=0 at tick 51834937. This supports the independently documented two-second underground state. It does not identify the Worm's appearance flag.

## Worm state boundary

Ant-Hell contains six confirmed Worm handles and 40 supported full observations. Every full Worm descriptor flag is 0 and every full style pair is `[0,12]`. No field-32 update to layer 5 was found in this audit. The Worm renderer's descriptor flag path (`f6313`, `f6301`, `f6134`) treats a nonzero value as the allied rendering path; the recorded values do not establish a buried-state bit.

The audit preserves 50 sparse-field-86 observations, including partially understood suffixes. Example handle 1056572995 changes field 86 from 1 at sequence 16577, 146054 ms, tick 45059458 to 0 at sequence 17201, 150211 ms, tick 45059582, and back to 1 at sequence 17392, 151448 ms. This coincides with observed movement state changes, but neither those bytes nor the inspected canvas frames establish the wire encoding of digging, burial or emergence. No such rendering flag is asserted by this evidence.

Confirmed Worm handles are 482794205, 1023447970, 1025419961, 1026670822, 1037637554 and 1056572995. The JSON retains the supported full rows' flags/layers and the sparse observations. Unknown suffixes remain marked partial instead of guessed away.

## Sparse catalog inheritance

`reference/2026-11-30/client.js` maps `_Util_GetPetals` to wasm export `_f`. The frozen module's export table maps `_f` to function **f5670**. This function builds a complete rarity-row object, then calls **f2453** with the prior full object at stack+112 and the current full object at stack+80 before appending the exported row.

`f2453` clones the current object, iterates its top-level keys, looks up the same key in the prior object through **f2451**, and compares the values through JSON equality function **f1284**. Equal values are removed from the current exported object. The untouched complete clone replaces the prior object for the next rarity. Thus `tooltip` is compared as one entire value; the exporter does not perform a per-attribute tooltip delta.

| Raw export case | Supported reconstruction |
| --- | --- |
| A positive scalar is explicit in an earlier row and later omitted because equal | Retain its last explicit value, including `reloadTime`, `activationTime`, `numCopies` and `spawnManaCost` |
| `tooltip` is omitted because equal | Retain the preceding complete tooltip array and its attributes |
| `tooltip` is explicitly present | Replace the previous complete tooltip array; absent Health/Damage/Heal entries do not survive from an older array |
| An attribute never appears in any effective tooltip | Keep it absent; do not create physical Health/Damage defaults from unrelated attributes |

Concrete source rows in `exports/petals.jsonl`:

- Orange 50 and Dahlia 38 explicitly export Common `numCopies:3`; their higher rows omit it. The copy count remains three.
- Dahlia's Common `activationTime:1500` and `reloadTime:1500` are omitted in higher rows while their tooltips change. Both durations retain 1.5 seconds.
- Bubble 13 exports Common `tooltip:[["Petal/Attribute/Health",1]]`. Every higher rarity omits the entire tooltip, so its effective Health remains 1. Activation becomes 100 ms at Ultra and is omitted at Super+; the current non-obsolete Bubble wiki also gives 0.1 seconds for Super+.
- Root 65 and Basil 49 export tooltip arrays with their own passive attributes in each tier, and none has a Health entry. Those arrays do not establish a physical petal body with a default Health of 1. Lotus likewise exports resistance without Health.

The exporter also applies thresholds before deduplication: `activationTime` and `spawnManaCost` are inserted only when greater than zero, and `numCopies` only when at least two. A hypothetical transition back to those excluded defaults cannot be distinguished from a deduplicated omission using sparse JSON alone. Do not use this proof to invent reset values or broadly forward-fill individual attributes across an explicitly replaced tooltip. The runtime loader can reconstruct known unchanged values while preserving the untouched sparse source rows as evidence.

Useful frozen disassembly anchors are `f5670` calls through vtable offsets +56 (`reloadTime`), +60 (`activationTime`), +20 (`numCopies`) and +72 (`spawnManaCost`), followed by its call to `f2453` before the 10-rarity loop advances. Function indices refer to the exact wasm hash at the start of this document.

## Petal motion samples

[`petal-motion-samples.json`](petal-motion-samples.json), reproduced by `tools/recording/audit/petal_motion.py`, independently decodes four Wing descriptor witnesses and thirteen same-snapshot coordinate samples from the original recordings. Wing's sampled orbit radius varies between roughly 109–563 units; Orange's three copies have a sampled centroid radius of roughly 170–196 and a local part radius of 50–55. The estimated local Orange spin is about 0.25 radians per second. These are bounded samples and a local fit; they do not establish exact official formulas, motion across unobserved time spans or expiry constants.

## Canvas inspection boundary

Canvas contact frames were inspected at Ant-Hell relative times 40, 100, 119, 162, 204, 290, 335 and 375 seconds, and Garden times 55, 85, 115, 145, 175, 205, 235 and 260 seconds. These show the original size hierarchy, orbiting and multi-copy petals, Dandelion seed arrangement, Hornet missiles, Spider webs, Lightning, allied summons, and the late Garden Ultra Spider. The more precise Garden 174.450-second Lightning frame was also inspected against the command coordinates above.

These samples are visual checks of selected states. They do not prove every AI transition, aggression distance, velocity, petal condition or Worm dig cycle. Those parameters must be tied to additional trajectories, original client extraction or current non-obsolete wiki behavior, following the repository's evidence priority.

## Original-client acceptance on 2026-12-03

All six cases below passed against fresh `world_host_dev` processes and isolated Chrome 158.0.8127.89 contexts. Each case used ordinary frozen-client hello/Ready and controls; development routes arranged only server fixtures and clock steps. Dandelion uses real Basic-petal attack and movement for its normal shot and death burst. Poison uses real movement into a Common Spider, then retreat and natural status expiry. The Shovel case seeded equipment in its temporary server SQLite database, restarted the host, then restored the original guest and activated the actual equipped ability with a real right-button press. Contexts and hosts closed at completion.

```sh
node tools/client/browser-test.mjs --case W2-recorded-native --output reports/local/recorded-native
node tools/client/browser-test.mjs --case W2-recorded-dandelion --output reports/local/recorded-dandelion
node tools/client/browser-test.mjs --case W2-recorded-poison --output reports/local/recorded-poison
node tools/client/browser-test.mjs --case W2-recorded-shovel --output reports/local/recorded-shovel
node tools/client/browser-test.mjs --case W2-02 --output reports/local/recorded-regression-w2-02
node tools/client/browser-test.mjs --case W2-03 --output reports/local/recorded-regression-w2-03
```

| Case | Actual observations | Reports and inspected screenshots |
| --- | --- | --- |
| `W2-recorded-native` | Types 1/2/5 install their native renderer/vtable, Rare radii 16.2/16.5/10.5, source links and layers 14/14/11. Web pool has two components, Spider flags 0 radius 17.85 and Electric flags 3 radius 70, both opacity 1; original cached path and white/yellow/cyan palette calls observed. Shell's shield byte is 80. Three original Lightning paths generate white pixels at expected world coordinates; measured expanded widths 2.4993148–2.5010540; 93 fills observe linear 500 ms fade and the effect vector goes from 3 to 0. | `reports/local/recorded-native/report.json`, `W2-recorded-native-state.json`, `W2-recorded-native.png`, `W2-recorded-native-faded.png` |
| `W2-recorded-shovel` | Equipped Common Shovel and real right-click produce native effect flags 0→8→0. The original layer-5 black circle has radius 25, alpha 0.200000003 and screen center (640,450). The flower returns after expiry and no new underground circle is drawn. | `reports/local/recorded-shovel/report.json`, `W2-recorded-shovel-state.json`, `W2-recorded-shovel-underground.png`, `W2-recorded-shovel-emerged.png` |
| `W2-recorded-dandelion` | Two fresh fixture generations each expose ten native type-1 seeds at 36° slots, radius 16.2 around a Rare radius-45 plant, local distance 81, source85 and attachment84 equal to the plant. The original renderer's world cache agrees with the parent rotation/translation. All twenty attached seed draws use the original 49×33 cached Canvas image and destination rectangle `[-24,-12,36,24]`; matrix translations match the logical seed centers, rotations match their composed world angles, and scale divided by camera scale is 1.8. Each center samples opaque white. Real left-click Basic contact triggers one existing seed to detach; killing the second plant releases its surviving existing seeds, clears native follow links, changes to global coordinates and continues projectile motion. | `reports/local/recorded-dandelion/report.json`, `W2-recorded-dandelion-state.json`, `W2-recorded-dandelion-attached.png`, `W2-recorded-dandelion-released.png`, `W2-recorded-dandelion-death-attached.png`, `W2-recorded-dandelion-death-released.png` |
| `W2-recorded-poison` | Actual Spider contact produces effect flags 0→1→0, poison interpolation 0→approximately 1→0, and actual purple flower pixels after the red contact flash fades. On expiry the original Canvas returns to yellow `#ffe763`, sampled pixel `[255,231,99,255]`. | `reports/local/recorded-poison/report.json`, `W2-recorded-poison-state.json`, `W2-recorded-poison-before.png`, `W2-recorded-poison-tinted.png`, `W2-recorded-poison-cleared.png` |
| `W2-02` | Two independent guests move/attack independently, see both native flowers, and promote only their own five orbiting petals above the other flower. A discovered baseline-order regression was fixed: a newly visible player receives its full entity before talent/equipment deltas. | `reports/local/recorded-regression-w2-02/report.json`, `W2-02-state.json`, `W2-02-A.png`, `W2-02-B.png` |
| `W2-03` | Authoritative body collision/knockback, solid-map exclusion, and petal narrow-phase contact occur through real pointer movement and left-button attack. | `reports/local/recorded-regression-w2-03/report.json`, `W2-03-state.json`, `W2-03.png` |

The final Dandelion run at `2026-12-03T10:09:54.918Z` measured a maximum screen-position error of 0.002344 pixels, maximum rotation error of 0.000000103 radians, and maximum error of 0.000000176 in scale divided by camera scale across all twenty attached seed draws. Every sampled center was `[255,255,255,255]`. The bitmap rectangle includes its stem, so its rectangle center is six local units behind the logical seed center; the assertion correctly uses matrix translation. Six original seeds survived Basic contact in each fixture: one detached from the living plant, and all six detached on the other plant's death. Their continued world movement was checked after release, and no replacement seed handles appeared.

Canvas observers wrap existing calls, preserve their exact arguments, and sample pixels after the original draw. They issue no drawing commands, inject no network handlers and write no Wasm memory. Filled Lightning endpoints are recovered from opposite rounded-cap boundaries; `ctx.lineWidth` is not used as proof because the client has already expanded the stroke to an outline. Client slot zero is excluded from the entity observer because the local host reserves that fallback slot. These browser checks cover the named native render paths, seed geometry and regressions. Official launch cadence, velocity and other server constants remain bounded by the available evidence and local choices; the checks do not replay every recording state.

