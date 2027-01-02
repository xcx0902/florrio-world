# Changelog layout corrections

The authority is `reference/52618cae/client.wasm`, SHA-256
`049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`.
Original JavaScript is used only by the existing local-host browser adapter.

`tools/client/recovery/changelog-layout-original-browser-probe.mjs` starts the
frozen original at 1280×720, DPR 1. Tiny documents enter through the original
`florrio_custom_changelog` storage key. Guest, Changelog and scroll interactions
use native pointer events. Canvas methods pass through unchanged; original
layout memory is read only. It neither writes original memory nor adds a
rendered overlay.

Run:

```sh
node tools/client/recovery/changelog-layout-original-browser-probe.mjs
```

The retained observations are
`reports/client/changelog-layout-original-20270102.json`.

| Original observation | Result |
| --- | --- |
| Content origin in the 500×400 panel | (10, 63.6) |
| Fixed content clipping extent | 480×326.4 |
| Available entry width | 464 |
| Body width after horizontal padding | 444 |
| Heading baseline in an entry | 21.5 |
| Body origin in an entry | (10, 38) |
| Body baseline inside each text cell | 14.8 |
| Body text cell height | 19.600000381469727 |
| Section height | `(28 + (body_height + 20)) + 20` |
| Separator position | 10 before the next section |
| Footer height plus trailing space | `19.6 + 10` |

Body cell heights are added sequentially in float inside each paragraph, then
paragraph heights are added sequentially inside each section. Empty paragraphs
contain no text cells. Section heights are also added sequentially. These
orders are visible in original measurement functions 2035, 2181–2184, and
corroborated by the runtime fixtures:

| Document | Original content height |
| --- | ---: |
| One heading and one body line | 117.19999694824219 |
| One heading and two body lines | 136.79998779296875 |
| One heading and an empty body | 97.5999984741211 |
| Two sections with one body line each | 204.8000030517578 |
| Empty document | 29.600000381469727 |
| Complete English resource, 108 sections | 14997.9970703125 |

The corresponding native core assertions cover the five short fixtures without
depending on an original artifact. The full English height is an observation,
not a production constant.

The complete English document has an unbreakable line that makes the raw
scroller content width 488.2212829589844. The inner owner width is
472.2212829589844; each section retains its own measured width. Native scrolling
to the end observes the footer centered at logical x=236.1106414794922 inside
that owner. Typed layout now derives these widths from headings, wrapped body
lines and the footer. The fixed scroller viewport width remains 480.

This establishes these Changelog layout paths and fixtures. It does not claim
whole-client recovery or exhaustive visual equivalence across all locales,
devices and font fallback conditions. Scroll physics and toolbar ownership have
separate evidence and checks.
