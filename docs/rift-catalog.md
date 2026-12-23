# Rift Content Catalog

`data/catalog/rift.json` is a separate content package. It uses the same typed
registry and behavior package as World, but contains the original client's Rift
petal and mob constructor output. Its `mode` field selects Rift drop arithmetic
in `WorldCatalog`; a catalog without that field remains a World catalog.

## Reproduction

With Node.js, Python 3, and WABT 1.0.42 available:

```sh
node tools/catalog/extract-rift.mjs
python3 tools/catalog/generate.py --rift
python3 tools/catalog/generate.py --rift --check
python3 tools/catalog/generate.py --check
```

The extractor reads the client selected by `data/client.json`. It pins the
current build and validates the original WASM and JavaScript hashes against the
frozen export provenance. It never modifies `reference/` or the client served
to players. The normal generator does not consume Rift exports; `--rift` does
not rewrite the shared C++ registry or World catalog.

## Observed Client Data

The frozen build is `52618caec8c835bda88ce34c17aa6214ef3f7f84`, with WASM SHA-256
`049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`.
Existing original-client inspection is retained in
`reference/52618cae/evidence/client-update/rea-wasm-summary.json`, Evidence ID
`ev_aed4149e93546e02b726159be70036f5d5b7382aa3af8838f47226d8a71048d2`.

The public export utilities initialize their mode descriptors to World. In a
temporary decoded module, the extractor changes exactly three mode constants
from 0 to 1:

| Original Function | Descriptor Field | Utility Stack Offset |
| --- | --- | --- |
| 7000, `_Util_GetPetals` (`dg`) | Petal mode, +24 | +104 |
| 7002, `_Util_GetMobs` (`cg`) | Mob mode, +2 | +90 |
| 7007, `_Util_CalculateDropChance` (`fg`) | Drop mode, +16 | +40 |

Original function 1262 is additionally exported without a body change to
observe petal-specific drop results. Constructors, tooltip generation,
serialization, and probability calculations are unchanged. This is a
mode-selected extraction, not an unmodified utility return value.

Before recording Rift data, the unmodified module must replay both frozen
World JSONL exports byte for byte. Two independent Rift instances must produce
identical exports, tables, and drop witnesses, and each instance must produce
identical repeated exports. `data/catalog/rift-exports/provenance.json` records
the tool version, original and temporary-module hashes, changes, output hashes,
tables, witnesses, and limitations.

The extracted set contains 118 petals and 73 exported mobs. Examples at Mythic:

| Item | Rift Value |
| --- | --- |
| Basic health / damage | 36 / 36 |
| Rose healing | 27 |
| Root flower armor | 9 |
| Bee health / damage / armor | 1632.9599609375 / 180 / 3 |

Rift drop probabilities use the original Rift thresholds and mob weights.
Every mob rarity can produce Common through Mythic rewards; ordinary drops
never produce Ultra or higher. A petal whose normal droppable mask has no
Common-through-Mythic tier is reduced to Mythic, including Moon. The native
catalog test checks eight petal-specific original-client witnesses over all
100 mob/reward rarity combinations, alongside the World probability contracts.
Rift therefore resolves empty special-petal delta rows below Ultra as well,
including Corruption, Mimic, and Pharaoh Crown. Their `exported` flags remain
false, and omitted tooltip values inherit the preceding original tooltip.

## Boundaries

Client tooltip and base-drop exports do not establish the official server's
spawn schedule or AI. The simulation still shares its existing behavior
package and calibrated collision radii with World; no Rift recording was used
to calibrate separate radii. The Rift match controller and reward transfer
mechanism are separate from this data extraction.
