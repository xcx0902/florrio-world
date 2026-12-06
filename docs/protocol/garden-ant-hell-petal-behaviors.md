# Garden / Ant-Hell petal behavior coverage

Reviewed on 2026-12-03 against frozen client build
`b7216fcfdce20df7d438dec9bec4a7284e66f6f3` and the locally archived current
English wiki. Source precedence is the client export, English wiki, then Chinese
wiki. No obsolete-game pages are used. The renderer remains the frozen client;
the server supplies its existing native entity, radius, heading, shield, effect
and ownership fields.

The strict full-record inventory contains **51 petal kinds**: 50 in Ant-Hell and
19 in Garden, with Garden adding Honey. This is a supported-layout inventory,
not proof that all equipped passives, loot icons, sparse-only descriptors or
states of those 51 kinds were observed. The exact recorded rarities, sample
sequence/ticks, owner links and raw-radius byte witnesses are in
[the recording inventory](evidence/garden-recording-audit.json) and
[the independent evidence audit](evidence/recorded-behavior-audit.md).

## Evidence and shared changes

- Every radius in the table below is observed in an accepted full record. It is
  the native wire geometry, not a measurement of the outer sprite boundary.
  Fired petal entities retain that petal radius rather than using a generic
  projectile radius. Native ground Web and Pollen are separate effect layouts;
  their radius is not inferred from the orbiting petal body.
- Health, damage, healing, poison total/DPS/duration, activation, reload, copy
  count, mana cost, shield and rarity caps use the frozen exported values. Omitted
  invariant fields are inherited only according to the export's omission
  semantics; explicit zero remains an override. No-health support petals no
  longer acquire a combat body merely because an internal health default is 1.
- Poison reapplication keeps the strongest value from the same source instead
  of adding duplicate hits; different mob types or different players retain
  independent poison sources. Cotton and Lotus are evaluated left-to-right in
  the active loadout, so a Lotus after Cotton cannot retroactively protect
  damage that Cotton already absorbed.
- Light and Ant Egg occupy separate orbit positions. Sand, Dahlia and grouped
  Stingers retain grouped copies. Yin Yang determines orbit direction by parity
  and forms columns according to its count, including independent copies.
- Native facing, radius and shield changes can be projected without requiring
  position changes. Compass uses its native heading; Wing and Orange use native
  sprites rather than a new visual layer. Chain lightning, Web, Pollen and
  summoned mobs use the frozen client's existing effect/ownership layouts.
- [Petal motion samples](evidence/petal-motion-samples.json) retain selected
  same-snapshot owner/petal coordinate pairs. They are reproduced directly from
  the recording by `tools/recording/audit/petal_motion.py`; they do not reuse the
  earlier stale-owner-centre tracks.

## All observed petal kinds

The table describes the mechanism covered by the implementation/review, not a
claim that every numeric parameter is recovered from the recording. `LOCAL`
points to the remaining calibration list below. A plain contact petal uses the
shared orbit, collision, damage, break and recharge pipeline with its exported
rarity values. The independent audit contains each row's recorded rarities.

| ID | SID / wiki | Wire radius | Behavior covered |
| ---: | --- | ---: | --- |
| 1 | [basic](../../reference/wiki/en/petals/Basic.md) | 10 | Baseline contact, attack/neutral/defend orbit, break and recharge. |
| 2 | [light](../../reference/wiki/en/petals/Light.md) | 7 | Rarity copy counts, Duplicator, independent orbit phases, 0.8 s base reload. |
| 3 | [rock](../../reference/wiki/en/petals/Rock.md) | 14 | Durable contact body; shorter attack extension (`LOCAL` ratio). |
| 5 | [rose](../../reference/wiki/en/petals/Rose.md) | 10 | Full 1.5 s activation, neutral reach during attack, seeks injured flower, one heal and consumption, separate 3.5 s reload. |
| 6 | [stinger](../../reference/wiki/en/petals/Stinger.md) | 7 | Exported 1 HP, high contact damage, rarity/group copy count and long reload. |
| 7 | [iris](../../reference/wiki/en/petals/Iris.md) | 6 | Exported compound poison becomes total/DPS/duration, continuous ticks, strongest same-source reapplication; independent player/mob-type sources can stack. |
| 8 | [wing](../../reference/wiki/en/petals/Wing.md) | 15 | Repeated long attack excursions and returns; normal defense; native sprite spin. Motion target is a `LOCAL` fit. |
| 9 | [missile](../../reference/wiki/en/petals/Missile.md) | 10 | 0.5 s activation, attack/defend launch, native projectile radius, swept collision, expiration and independent recharge. Aim/speed/lifetime remain `LOCAL`. |
| 11 | [cactus](../../reference/wiki/en/petals/Cactus.md) | 15 | Additive exported flower max-health bonus, contact body and reload. |
| 12 | [faster](../../reference/wiki/en/petals/Faster.md) | 7 | Additive exported angular-speed bonus plus small bounded irregular motion (`LOCAL` amplitude/interval). |
| 13 | [bubble](../../reference/wiki/en/petals/Bubble.md) | 12 | Rarity activation/reload; defend consumes Bubble and propels opposite its preceding position. [Sewers](../recording/sewers-physics.md) measures Mythic at about 1400 units/s per Bubble, integrated in the pop tick with .992/ms damping; Moon receives the same impulse. Other rarities remain extrapolated. |
| 16 | [beetle_egg](../../reference/wiki/en/petals/Beetle_Egg.md) | 16 | Fragile egg hatches a friendly Beetle when broken on a mob; exported summon HP/damage, ownership, talents and native summoned style. |
| 19 | [yin_yang](../../reference/wiki/en/petals/Yin_Yang.md) | 12 | Odd/even orbit reversal and multi-layer orbit columns, including independent copies. |
| 21 | [honey](../../reference/wiki/en/petals/Honey.md), [mob coverage](garden-ant-hell-mob-behaviors.md) | 10 | 0.5 s readiness, either action drops the original native body; static ground lure, rarity cap, immune species, mob contact consumes HP and cumulative attraction immunity per mob life. Radius and 6 s immunity threshold are `LOCAL`. |
| 22 | [leaf](../../reference/wiki/en/petals/Leaf.md) | 10 | Owner-only exported healing per second integrated by elapsed time, including nonlinear high-rarity healing. |
| 24 | [rice](../../reference/wiki/en/petals/Rice.md) | 5 | Weak contact body with exported 0.05 s base recharge. |
| 25 | [corn](../../reference/wiki/en/petals/Corn.md) | 17 | High exported durability with the long 7 s base recharge. |
| 26 | [sand](../../reference/wiki/en/petals/Sand.md) | 5 | Four grouped native bodies with per-copy exported HP/damage; counts inherited across tiers. |
| 27 | [pincer](../../reference/wiki/en/petals/Pincer.md) | 10 | Exported 0.75 s poison and rarity-relative slow; same-kind slow does not multiply. Rarity gaps outside wiki anchor values use local interpolation. |
| 28 | [yucca](../../reference/wiki/en/petals/Yucca.md) | 10 | Owner healing only during defense, including while the petal is destroyed/recharging. |
| 29 | [magnet](../../reference/wiki/en/petals/Magnet.md) | 16 | Neutral reach during attack; highest living flat pickup-range bonus, no multiplication or same-kind stacking. |
| 33 | [lightning](../../reference/wiki/en/petals/Lightning.md) | 20 | Contact discharge includes the initial target, exported damage/bounces, allegiance-safe chaining, no arbitrary bounce damage falloff, native lightning effect. Chain radius remains `LOCAL`. |
| 36 | [shell](../../reference/wiki/en/petals/Shell.md) | 12 | 1.5 s readiness, seeks an eligible flower, consumes for exported shield, separate recharge, proportional decay and native shield field. Recipient priority/range/decay rate remain `LOCAL`. |
| 38 | [dahlia](../../reference/wiki/en/petals/Dahlia.md) | 7 | Three grouped healers, full 1.5 s readiness, neutral attack reach, exported per-part healing, consumption and reload. |
| 39 | [uranium](../../reference/wiki/en/petals/Uranium.md), [mechanics](../../reference/wiki/zh/strategy/策略_-_花瓣机制分析.md) | 12 | Full exported readiness, actual-position poison/s; attack/defend deploys a killable native body and frees the reload slot; dropped bodies survive unequip. Per-owner nearest source only, independent owners stack, owner/mobs 100%, other flowers 25%, poison talent and aggro exceptions. Falloff/radius/ground lifetime are `LOCAL`. |
| 41 | [soil](../../reference/wiki/en/petals/Soil.md) | 10 | Additive exported flower HP and +10 radius; growth waits until the larger body fits. Slower movement uses an explicitly named `LOCAL` multiplier. |
| 42 | [fang](../../reference/wiki/en/petals/Fang.md) | 10 | Remains orbiting; heals owner from actual enemy damage using exported `damage_healed`, excludes projectile damage, no spontaneous Rose-style heal. |
| 44 | [peas](../../reference/wiki/en/petals/Peas.md) | 7 | 0.5 s readiness; one emitter launches four independent native projectile bodies, Duplicator count, separate recharge. Projectile travel remains `LOCAL`. |
| 46 | [clover](../../reference/wiki/en/petals/Clover.md) | 10 | Highest equipped exported luck bonus instead of adding every Clover. |
| 47 | [powder](../../reference/wiki/en/petals/Mysterious_Powder.md) | 10 | Highest living speed boost; real break on flower damage or above-cap nearby mob, immediate boost removal and 4 s recharge; cap follows exported rarity index. Detection distance remains `LOCAL`. |
| 49 | [basil](../../reference/wiki/en/petals/Basil.md) | 13 | No artificial combat body; exported healing bonus adds with Medic/other Basil; only the owning flower receives the bonus, ally Rose/Dahlia healing excludes it. |
| 50 | [orange](../../reference/wiki/en/petals/Orange.md) | 12 | Three separate native parts in a broad rotating triangle; defense disables body interactions while retaining sprites. Triangle parameters are `LOCAL` fits. |
| 51 | [ant_egg](../../reference/wiki/en/petals/Ant_Egg.md) | 14 | Four independently spaced fragile eggs, one native owned ant per mob-contact break; exported summon stats and Duplicator. |
| 52 | [poo](../../reference/wiki/en/petals/Poo.md) | 13 | Highest living exported reduction to owner detection range; nonstacking and no inverted taunt aura. |
| 54 | [lotus](../../reference/wiki/en/petals/Lotus.md) | 12 | No physical HP/damage; additive flat poison-per-second negation, ordered left-to-right with Cotton rather than percent resistance or absorption. |
| 56 | [cotton](../../reference/wiki/en/petals/Cotton.md) | 14 | Absorbs full incoming flower damage into real Cotton HP, handles overflow, consumes left-most equipped Cotton first. |
| 58 | [bone](../../reference/wiki/en/petals/Bone.md) | 14 | Exported petal armor and repeated half-reduction behavior; not an unrelated flower-armor buff. |
| 65 | [root](../../reference/wiki/en/petals/Root.md) | 10 | No physical body; one exported armor layer every 2 s in all stances, maximum 10; only the highest rarity equipped Root applies, without stacking duplicates; physical hit uses armor then consumes one active layer. |
| 68 | [talisman](../../reference/wiki/en/petals/Talisman_of_Evasion.md) | 10 | Multiplicative evasion probability, remains equipped through reload; evasion does not negate poison/lightning. |
| 71 | [compass](../../reference/wiki/en/petals/Compass.md) | 14 | Mythic- broken; Ultra+ refreshes native heading toward nearest Super+; Ultra Magnet interference; Eternal+ Square; random heading when no target. Magnet radius remains `LOCAL`. |
| 73 | [shovel](../../reference/wiki/en/petals/Shovel~2.md) | 10 | Distinct timed underground state, native field 96 bit `8` draws the flower as a dark dot at its original radius; disables other non-wearable petal interactions/abilities, affects targeting and movement, expires into normal interaction. Underground speed factor remains `LOCAL`. |
| 74 | [coin](../../reference/wiki/en/petals/Coin.md) | 13 | Plain exported contact body, HP/damage, orbit and recharge. |
| 79 | [glass](../../reference/wiki/en/petals/Glass.md) | 13 | Indestructible damaging body; one exported 1 s contact interval per target, retains native random-shard rendering. |
| 81 | [orb](../../reference/wiki/en/petals/Mana_Orb.md) | 9 | Waits full 1.5 s readiness, seeks owner, consumes once for exported mana, preserves mana capacity and recharge behavior. |
| 85 | [magic_leaf](../../reference/wiki/en/petals/Leaf_-_Magic.md) | 10 | Exported mana-per-second and base mana capacity rather than normal Leaf's healing. |
| 91 | [magic_bubble](../../reference/wiki/en/petals/Bubble_-_Magic.md) | 12 | Exported mana cost and readiness/reload; defend propels along movement/aim direction and moves Moon. Shares the Sewers Bubble velocity model; its 1400 units/s magnitude remains a `LOCAL` extrapolation. |
| 97 | [golden_leaf](../../reference/wiki/en/petals/Golden_Leaf.md) | 10 | Exported reload reduction multiplies with copies and Reload talent; excludes fixed interval mechanics such as Root/Glass. |
| 98 | [cog](../../reference/wiki/en/petals/Cogwheel.md) | 13 | Shared orbit advances in one-radian steps rather than continuous rotation; cadence derives from local normal rotation accumulation. |
| 106 | [triangle](../../reference/wiki/en/mechanics/Triangle.md) | 10 | Exported base/bonus-per-Triangle fields and rarity identity drive damage instead of absent generic `damage`. |
| 107 | [electric_web](../../reference/wiki/en/petals/Electric_Web.md) | 10 | Fires and becomes native ground Web with flags `3`: yellow base plus the original cyan pulse overlay, as traced below; exported area radius/duration/lightning DPS, per-owner strongest-only damage, rarity slow and species immunity. Travel/unsupported rarity interpolation remain `LOCAL`. |
| 113 | [lentil](../../reference/wiki/en/petals/Lentil.md) | 10 | Exported additive attraction distance, includes itself and eligible ordinary mob-only petals. [Petal-Attraction](petal-attraction.md) supports orbit-target range checks, a spring toward the mob centre, preserved inertia and radial endpoint correction. Three Mythic Lentils give a cutoff near 171. [Sewers](../recording/sewers-attraction.md) independently brackets no-Lentil defend/neutral bases around 27/34.5 and release around 200; exact release and multi-target rules remain incomplete. |

## Native ground Web rendering

Static inspection of the [frozen Wasm](../../reference/2026-11-30/client.wasm)
establishes the Web layout independently of the recorded byte `3`. Function
`f1476` allocates a 52-byte component, initializes its flags at `+12`, and sets
entity byte `+60` bit `8`. Sparse field **102** calls `f1476` and stores its
unsigned byte unchanged at `+12` (`f1412`, per-function WAT lines 53410–53456).
Field 86 / `f1477` belongs to the separate mob-state component and cannot install
this Web renderer.

The Web branch in `f1430` (lines 1274–1394 and 2158–2219) looks up this component
and calls `f2147(context, flags & 1)` for the base net. If `flags & 2` is set,
it advances the phase at `+24`, multiplies opacity by
`0.5 - 0.25 * cos(0.01 * phase)`, and draws `f2147(context, 2)` over that net.
`f2147` lines 959–989 load the palette from address `441348 + 4 * index` before
the native color/draw calls. Wasm data segment 490, starting at address 441324,
contains the three little-endian palette values at offsets 24/28/32:
`0x00ffffff`, `0x00ffec85`, `0x0029f2e5` (white, yellow and cyan). The
[English Web page](../../reference/wiki/en/petals/Web.md), appearance paragraph
at line 30, says player Webs on the ground have a yellow tint; the corresponding
[Electric Web paragraph](../../reference/wiki/en/petals/Electric_Web.md) says
their ground tint alternates between yellow and blue. Together with the native
palette trace, these establish the following visual parameters:

| Ground effect | Native flags | Native rendering evidence |
| --- | ---: | --- |
| Spider trail | `0` | White base net. Garden's accepted records include byte `0`, source Spider `[21,4,0]` at sequence 30502 / tick 51946425, and `[21,6,0]` at sequence 30797 / tick 51946482; see [raw audit](evidence/native-visual-recording-audit.json). |
| Ordinary player Web | `1` | Yellow base net, matching the current English Web appearance description. The numeric byte is established by the palette branch and wiki together, not claimed as a recorded ordinary-player sample. |
| Electric Web | `3` | Yellow base net plus the original cyan pulse overlay, matching the Electric Web appearance description. Recorded Web-layout byte `3` is supplementary geometry/byte evidence, not the basis for classifying its unknown owner. |

Bit 0 is established only as a palette selector, not an ownership flag. The
traced `+12` consumers control drawing; component removal (`f2146`,
lines 7155–7357) does not branch on these bits. Combat ownership, slowing and
lightning damage are server state, independent of this rendering byte. WAT line
numbers here are relative to each extracted function, starting at its `func`.

## Native Shovel underground rendering

Sparse field **96** is the native effect component's unsigned little-endian
16-bit flags value. In `f1412`, field 96 dispatches to `f905` at line 52409;
the payload is read with `i32.load16_u` at 52474, the high byte is masked with
`3` at 52489–52493, and the result is stored at component `+12` at
52494–52497. `f905` installs component 26 at entity `+108` and sets entity
byte `+60` bit `2`. These are effect flags independent of the flower's
ordinary attack/defend appearance.

The native consumers establish the meaning of mask **`8`**:

- `f1430` lines 596–608 skips the ordinary entity render block when
  `entity +108 -> component +12` has bit `8` set.
- `f533` lines 3–16 and `f1938` lines 15922–15941 override the effective
  render layer to `5`; that layer calls `f2586` through `f1967`.
- `f2586` lines 244–280 multiplies opacity by **0.2** and sets RGB to
  **0, 0, 0**. Lines 284–317 obtain the original geometry's radius, including
  its interpolation; lines 363–374 draw and fill a circle with that radius.
  Thus Air/Soil radius changes also change the native dot, as described by
  [the current English Shovel page](../../reference/wiki/en/petals/Shovel~2.md)
  at line 45. No replacement flower sprite or client modification is needed.

The [strict Ant-Hell inventory](evidence/garden-recording-audit.json) links
Mythic Shovel handle **257809219** to flower **263018805** at sequence 1359,
tick 51834791, radius 10, full component mask `0x0040007a`. Read-only sparse
decoding of that confirmed flower handle gives these complete records:

| Sequence | World tick | Capture relative ms | Field 96 | Record offsets |
| ---: | ---: | ---: | ---: | --- |
| 1883 | 51834887 | 30409 | `8` | 318–342; immediately followed by the zero entity terminator |
| 2109 | 51834937 | 32415 | `0` | 172–191; immediately followed by the zero entity terminator |

The transition spans 50 simulation ticks and approximately two seconds of
capture time, consistent with the wiki's fixed two-second underground duration.
Sequences 1890/1936 repeat `8` at ticks 51834889/51834888, and 2112/2117 repeat
`0` at 51834938/51834939. Arrival order is not tick order. This trace proves
the flower's native underground state and appearance; it does not establish
how every orbiting petal should be hidden. The nine previously observed petal
handles belonging to this flower were deleted at tick 51834867, twenty ticks
before the first complete `8` witness, so that earlier deletion is not treated
as proof of a Shovel visibility rule. Field 96 bit `1` is independently
identified as the ordinary poison appearance below; the remaining bits are
not assigned to lightning, slow or another mechanism without evidence.
WAT line numbers in this section are relative to each extracted function.

## Native ordinary poison rendering

Field 96 bit **`1`** is consumed independently of the other effect bits.
`f874` lines 150–190 map it to bit `2` in the flower render arguments at
`+13`. In `f633`, lines 120–171 use that argument to drive the smoothed
poison appearance value at renderer `+44`; lines 704–720 blend toward native
purple `0xce76db`, with alternate palette `0x93db76` for the existing special
appearance branch. The same state participates in the sad-face branches at
4838 and 6150. Appearance flag `512` or skin `4` suppresses the ordinary
poison blend/state in the branch at lines 53–64 and 120–171. Those native
appearance decisions remain in the frozen client.

This matches the current English [Poison](../../reference/wiki/en/mechanics/Poison.md)
page at line 21 and [Iris](../../reference/wiki/en/petals/Iris.md) at line 32:
affected flowers turn purple and frown, with the Poison page identifying
the Corrupted/Gambler exceptions. The ordinary flower path calls `f874`
and `f633` from `f1430` at lines 5248 and 5756. Flower-based mob rendering
also reaches that pair through `f6140` lines 44/279; `f6108` lines 175–212
independently forwards the same effect bit to `f633`. Ordinary mob bodies
retain their own native renderers; bit `1` does not imply that every species
should be repainted with a new purple sprite. The native health display
builder `f1247` also forwards the entity's complete effect flags to its
arguments at `+25`.

The Ant-Hell recording supplies these supplementary combination witnesses,
decoded without skipping unknown sparse fields. Mob species and flower
ownership were established by the supported full-record inventory before
searching for their exact handles:

| Confirmed entity | Sequence / tick | Field 96 | Complete sparse record offsets |
| --- | --- | ---: | --- |
| Common Worker Ant `537625815`, full descriptor at sequence 1359 | 1549 / 51834825 | `5 = 1 \| 4` | 46–67, followed by a valid sparse-record header |
| Flower `526000384`, owner link from petal `531368325` at sequence 1506 | 1549 / 51834825 | `37 = 1 \| 4 \| 32` | 417–436, followed by a valid sparse-record header |
| The same flower | 1849 / 51834881 | `5 = 1 \| 4` | 139–150, followed by a valid sparse-record header |
| Ultra Worm `482794205`, full descriptor at sequence 30075 | 30588 / 45062287 | `13 = 1 \| 4 \| 8` | 1161–1183, immediately followed by the zero entity terminator |

No standalone `1` or `9` was found in this bounded scan of accepted known
handles and complete sparse layouts in Garden/Ant-Hell. The combination
records establish that bit `1` coexists with other states; the native branch
and current wiki establish its poison appearance. They do not prove the
cause or timing of every recorded combination, nor the gameplay meaning of
bits `4` or `32`. Bit `2` has a pale-color consumer and bit `16` has a green
consumer, but their gameplay classifications remain unconfirmed here.

The server now projects `(status.poisoned(now) ? 1 : 0) | (burrow ? 8 : 0)`
through the original u16 effect field. It clears each bit when that separate
state ends; native layer selection handles underground precedence. This
mapping applies to the existing ordinary poison status and is not extended
to the separately simulated Uranium `radiation` damage. No additional
unclassified bits are emitted for poisoning, lightning or slowing.

## Motion evidence versus local formulas

Garden's same-snapshot Wing samples include radius **562.9** at tick 51943505,
**142.3** at 51943523, **560.3** at 51943540 and **109.4** at 51943558. The
corresponding event sequences are 15493, 15576, 15657 and 15754. This supports
repeated outward excursions and returns; it does not establish the exact
sinusoid, official time step or spring implementation. The local target adds
`400 × (0.5 − 0.5 cos(5t))` to ordinary attack reach. The native sprite already
supplies its visual spin; these geometry samples do not require a new facing
spin field.

In the same interval the three Orange parts usually lie roughly **50–55** units
from their common centroid, which is roughly **170–196** units from the moving
owner. Some contact/movement frames vary outside those typical values. This
supports a broad three-part formation. The current local target uses a 50-unit
triangle, adds 50 units to the shared orbit, and rotates the triangle relative
to that orbit at 0.25 rad/s. The exact relationship to talents, stance, contact
forces and the original orbit solver remains unproven.

## Remaining local parameters and gaps

These are explicit limits of the current reconstruction. A row's tested local
value prevents regression of this implementation; it does not make the value
an official recovered constant.

| Mechanic | Current local choice or unresolved detail |
| --- | --- |
| Normal orbit and attraction | [Petal-Attraction](petal-attraction.md) fits the spring cap to 5, inertia and radial contact projection. [Sewers](../recording/sewers-physics.md) confirms base rotation 2.5 rad/s, neutral/defend radii 65/40 and the preceding flower endpoint as orbit centre. No-Lentil acquisitions bracket defend/neutral around 27/34.5; an independent target hold uses a 200 release fit. Attack acquisition, Lentil's release bonus and nearest-current-body ranking remain local, with documented exceptions. The three-Lentil 171 boundary is retained. Recovery above 400 and subdivision above 45 ms are local numerical choices. |
| Rock | Attack extension beyond neutral is multiplied by 0.75; the wiki proves only that it is shorter. |
| Faster | Bounded 4-unit random target offset, refreshed every 0.25 s and smoothed by the existing orbit spring. Amplitude/cadence are not measured. |
| Wing | 400-unit additional excursion and 5 rad/s oscillation target; empirical approximation described above. |
| Orange | Triangle radius 50, centre reach offset 50 and relative rotation 0.25 rad/s; empirical approximation described above. |
| Rose/Dahlia/Orb/Shell | Target search range, recipient priority and approach path/speed remain local even where readiness, heal/mana/shield amounts and reload are exported. |
| Shell | Exponential shield decay coefficient 0.1/s and ally priority/range are local; wiki only establishes proportional decay and nearby allies. |
| Honey | Ground lure radius 220 and cumulative 6 s exposure threshold are local; reaching the threshold makes that mob life immune. The wiki establishes accumulated immunity without its numeric rate/reset, as detailed in [mob coverage](garden-ant-hell-mob-behaviors.md). |
| Uranium | Radius 220, linear falloff toward the edge and named 30 s ground lifetime are local. Exported poison/s/readiness and wiki attack-or-defend deployment, owner 100%/other-flower 25%, nearest-only per owner, cross-owner stacking and persistence through unequip are implemented. Exact official ground lifetime remains unknown. Simultaneous ready Uranium deploys before Shovel burrows, independently of slot order. |
| Bubble / Magic Bubble | [Sewers](../recording/sewers-physics.md) replaces 460-unit teleportation with a same-tick velocity impulse of 1400 units/s per Mythic Bubble, opposite its preceding position, with .992/ms damping. Multiple Bubbles add as vectors and also move Moon. Other rarities and Magic Bubble's shared magnitude remain extrapolations. |
| Pincer / Electric Web | Wiki supplies only several rarity-relative slow anchor points; interpolation/extrapolation beyond them remains local. |
| Powder | Mob proximity radius 600 plus mob radius is local; the cap and speed increase use exact exported attributes. |
| Compass | Ultra Magnet interference radius 400 is local. |
| Shovel | Underground movement multiplier 0.5 is local; the separate state and interaction exclusions are wiki-based. |
| Soil | Wiki establishes reduced movement speed without a numeric penalty; the named local movement multiplier is not a percentage recovered from the source export. |
| Projectile / ground effects | Missile/Peas speed, aim cone, lifetime; Web throw speed/time; Lightning search distance and paralysis timing are not completely recovered. Native visual bytes prove rendering compatibility, not the server values that created the effect. |

## Verification

`tests/native/petal_recording_test.cpp` adds behavioral regressions for owner-only
Leaf rate, defending destroyed Yucca, Fang without a hit, Magnet/Wing/Rock/Faster
orbits, Orange copy/layout/defense, Orb readiness, fired petal radius, Rose/Dahlia
readiness, Basil ally exclusion, Root charging, Cog steps, Powder cap/break,
Compass heading, Shell shield lifecycle, Shovel underground interaction,
Uranium tick rate, ground deployment/reload/unequip/destruction/expiry, nearest
owner groups, independent owners, self/foreign-flower ratio and poison talent,
and Honey ground/target/contact lifecycle. Shared combat,
catalog, talent, behavior and protocol tests cover the remaining pipelines.
`tests/native/recording_combat_test.cpp` also checks real hit payloads, poison
source grouping and partial expiration, Cotton/Lotus ordering, Root selection,
native Web lifecycles and Dandelion healing-reduction stacking. Dandelion's
20% stacking tooltip and 30 s export are confirmed; independent per-hit expiry
is a local model, as detailed in [mob coverage](garden-ant-hell-mob-behaviors.md).
The final build, full test suite and six original-client browser cases are
listed in the [validation report](garden-ant-hell-validation.md). Those cases
do not establish complete official parity for every recorded petal state.

Recreate the selected motion witnesses with:

```sh
python3 tools/recording/audit/petal_motion.py --output docs/protocol/evidence/petal-motion-samples.json
```
