# Settings composed alignment

The composed page previously positioned the header at the panel origin and
the selected page directly inside its three-pixel padding. This omitted two
original centering adapters despite correct isolated widget measurements.

Authority is original build `52618caec8c835bda88ce34c17aa6214ef3f7f84`,
`reference/52618cae/client.wasm` SHA-256
`049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`.

Original `f3800` (local WABT decompile lines 558695 onward) centers its two
stacked children horizontally. Its inner selected-content adapter also uses
center alignment for both axes; these constructed alignment values were
independently observed by executing the original constructor. `f1486`
(decompile line 243634 onward) measures the selected child and centers it in
the available width and height. The original body's fixed 470-pixel width
floor therefore places a 420-pixel standard page 25 pixels from the inner
left edge, followed by the three-pixel outer padding and ten-pixel page inset.

The header reservation remains construction-owned. The header children are
nevertheless measured against current input mode on each render. Switching a
desktop-constructed owner to touch layout changes its close control from
25 to 50 pixels without replacing the captured reservation. The complete
header remains centered in the outer width.

`SettingsPage::layout_for` now computes shared header and selected-page
origins. Content drawing, dropdown and checkbox hit regions, Canvas clipping,
wheel ownership, gesture input and scrollbars consume the same selected-page
origin. Header measurement follows live input mode while retaining the
captured outer reservation.

Verification:

```sh
node --test tests/client/settings-page-layout-original.test.mjs
```

The regression executes unchanged original wrapper/render functions through
the existing bounded constructor fixture and compares nine text transforms
in the composed candidate page: title, four tabs, Quality and the three
Graphics checkbox labels. Twelve scenarios cover desktop/touch construction,
desktop/touch current mode and logical extents 1829x1029, 1280x720 and 844x390.
All 108 transforms matched within 0.0002 logical pixels. The fixture retains
all 7,572 original function bodies unchanged. It uses the explicitly declared
half-font-size text-width host; this is a composition/placement differential,
not browser font or whole-page pixel equivalence.

`tests/client/settings-page-core.test.cpp` additionally verifies registered
checkbox coordinates and live close-control size through the complete page.
The focused native C++20 program passes with strict warnings. Browser
screenshots and the current artifact identity belong to the batch recovery
record.

## Physical scroll coordinates

The original scroll update receives the framebuffer-space bounds produced by
the transformed page rectangle. Its content dimensions remain logical. It
therefore stores `root scale × fit scale` in the scroll motion and stores
displayed/target offsets in framebuffer pixels. Raw mouse and touch positions
are consumed in that same coordinate domain. Original scrollbar painting uses
an identity Canvas transform; its `8 × ui_viewport_scale` line width must not be
scaled again by the page transform.

`SettingsPage` now supplies physical viewport bounds and live pointer
coordinates to its main scroller, uses the resulting absolute content
transform directly, and paints the main scrollbar in the identity transform.
The popup's separate existing coordinate path is unchanged.

The original-composition regression additionally covers root scales 0.7 and
1.4, each with wheel deltas 0, 0.25 and 1 in a 1000×300 logical viewport.
For these six scenarios it compares every visible sampled text's complete
affine transform, the scroller's physical displayed Y offset, and the
vertical thumb's transform, start/end points, width, cap and alpha. All pass
within 0.0002 framebuffer pixels; width/cap/alpha match exactly.

Those scenarios opt into the unchanged original dropdown-style constructor
region as well as the existing content constructor fixture. The original
Quality control is then fully constructed, so content width and scrollbar X
placement are meaningful. The older 108-position matrix retains its previous
bounded fixture and still passes. The fixture also accepts an explicit root
transform, surface extent and elapsed time without changing default inputs.

Related isolated original comparisons pass with the expanded fixture:

```sh
node --test tests/client/settings-content-probe.test.mjs tests/client/settings-scroll-probe.test.mjs tests/client/settings-scrollbars-probe.test.mjs tests/client/settings-scroll-input-probe.test.mjs
```

This establishes the sampled desktop composed scrolling path, not every
touch gesture, browser font metric, or whole-page pixel equivalence.
