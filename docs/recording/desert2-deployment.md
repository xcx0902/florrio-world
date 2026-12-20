# Desert-2 Wax And Uranium Deployment

## Sources And Scope

- Recording: `data/local/recording/Desert-2/events.ndjson`.
- Recording SHA-256:
  `9cd14f49b78e0ff2a7752403422a7f9fac0bb5b29b8fed93dcca0d3007e17eea`.
- Socket: `page:66122.55`.
- Supplied protocol:
  `data/local/build-spec/212d14f1de18e2c7d78b5debf568416cfb14e2d0.json`.
- Current English wiki:
  `reference/wiki/en/petals/{Wax,Uranium}.md`.
- Current Chinese corroboration:
  `reference/wiki/zh/petals/铀.md`.

The observations below come from ordinary recording-decoder tools, not REA
Evidence. Petal descriptors identify Wax as type 96 and Uranium as type 39.
Field `link136` identifies the recorded owner; clock handle 32776, field 81,
provides the monotonic millisecond timestamps used for motion comparisons.
Capture-relative milliseconds are kept separate from that clock.

## Wax

The current English wiki establishes immediate deployment at the flower,
no orbiting body, zero damage, blocking mobs/projectiles, movement by flowers
and mobs, rarity-dependent health/radius, and a 30-second reload. Legendary
Wax has radius 150 and 81,000 health. These are wiki contracts, not numerical
constants inferred from the recording.

Recorded examples:

| Handle | Sequence | Tick | Capture Time (ms) | Position |
| --- | --- | --- | --- | --- |
| 17968741 | 2857 | 1095124 | 43070 | (31723.9921875, 48660.2890625) |
| 20682769 | 18981 | - | 166994 | (33708.0390625, 48946.05859375) |

Wax 17968741 remains at precisely the same position with health byte 255 on
a later resend at 105492 ms. Its first visible position is 182.064 units
from its owner; this visibility sample does not establish the exact
materialization offset. Wax 20682769 moves continuously during approximately
169.6--185.5 seconds, reaching (34878.51171875, 48189.44921875). Ground Wax
therefore cannot be treated as a fixed, non-colliding aura.

The implementation keeps Wax in the equipped slot through `slot.placed`,
projects that handle and its live health to the existing native slot, and
starts its complete reload only on destruction. It is included in body and
damage spatial indices, receives ordinary collision impulses, blocks hostile
projectiles even though it has no outgoing damage, and is removed when its
slot is unequipped or suppressed. The owner/Wax collision is intentionally
not covered by the normal same-owner petal exemption.

The later zero-health sample may be cleanup on death or unequip. It does
not establish the number of hits Wax survives; no such calibration is made.

## Uranium Placement And Motion

The wiki establishes a 2.5-second reload plus 1.5-second activation, damage
to the owner and wild mobs (including underground Worms), distance-dependent
strength, and continued radiation after a dropped Uranium is unequipped.
Per the requested server behavior, every foreign flower and every owned
summon is excluded, including Hel/PvP. The wiki's separate other-flower
damage multiplier is not used.

First deployment of handle 19765914:

| Sequence | Tick | Capture Time (ms) | Monotonic Clock (ms) | Layer | Position |
| --- | --- | --- | --- | --- | --- |
| 7373 | 1096154 | 81208 | 37901607.702 | 15 | (31180.14453125, 48652.5703125) |
| 7667 | 1096209 | 83290 | 37903699.490 | 11 | (31143.666015625, 48745.96484375) |
| 7696 | - | - | 37903892.561 | 11 | (31158.53515625, 48750.5703125) |
| 7722 | - | - | 37904081.538 | 11 | (31161.66015625, 48751.5390625) |
| 7749 | - | - | 37904273.339 | 11 | (31162.34765625, 48751.75390625) |
| 7769 | - | - | 37904461.119 | 11 | (31162.494140625, 48751.80078125) |

The position settles near (31162.53125, 48751.80859375). Successive remaining
displacements fit the already-used `.992/ms` damping. Dropping therefore
retains the orbit velocity as inertial velocity rather than freezing the
body. This reuses the existing 125 ms displacement integral and does not
make ground Uranium a solid collision body. The orbit slot is freed
immediately and can reload independently of its deployed predecessor.

## Radius Fit And Remaining Unknowns

The chosen radius of 750 is a **local fit**, not a decoded server constant.
For the first-life owner 14795287, the isolated first-source interval
approximately 81.208--84.054 seconds has health bytes falling from 254 to
225 while owner/source distance varies roughly 52--195 units.

Fitting `healthByte = a + b * time + c * integral(distance)` with trapezoidal
endpoint integration gives:

| Capture Window (ms) | Samples | Conditional Radius `-b/c` | RMSE (health byte) |
| --- | --- | --- | --- |
| 81200--84200 | 16 | 777.0301 | 0.15395 |
| 81300--84200 | 15 | 740.4212 | 0.15328 |

Interpreting `-b/c` as the radius assumes the time coefficient represents
the radiation's constant damage term. Unknown passive healing, absolute
health/talents, quantized health, asynchronous position/health samples,
and possible poison persistence confound the exact result. Later source
tracks were not used to pick the radius because sparse deletion tracking
can leave stale nearest-source candidates.

The ground-layer-to-zero-health intervals of eight recorded sources range
from about 6.489 to 7.321 seconds. Layer/action reporting delay and unknown
causes of zero health do not establish a precise lifetime. The pre-existing
local 30-second ground lifetime is retained, explicitly uncalibrated; these
changes do not claim it was measured from Desert-2.

## Verification

`tests/native/desert_deploy_test.cpp` covers Wax placement, native slot
health/link/reload, owner and mob pushing, durability, ordinary and native
projectile blocking, unequip/suppression cleanup, Uranium drop inertia and
independent reload, post-unequip radiation, the local radius/falloff contract,
underground/wild Digger damage, and strict owner/wild-mob targeting in both
ordinary and Hel worlds. Existing Uranium recording regressions use the
same corrected range and targeting contract.
