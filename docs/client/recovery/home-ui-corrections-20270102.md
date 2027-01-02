# Homepage UI corrections · 2027-01-02

Authority is original build `52618caec8c835bda88ce34c17aa6214ef3f7f84`.
Original Wasm SHA-256:
`049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`.
Original JS SHA-256:
`bb8c221a1c41953eb40351d2a4ee8b8eaffdba5e81a8b8c5528d0b80a40852ef`.
The changes affect the independent recovered client; production selection
remains unchanged.

## Toolbar and panel lifetime

Settings and Account previously cleared the registrations already emitted by
the toolbar. The next dispatch therefore lost the controls needed to switch
or repeat-click a page. Both pages now retain those registrations.
`HomeScene::activate_item` also had an extra Settings-only restriction that
prevented activating other page descriptors; it has been removed.

The original toolbar interaction producer requires the current input
generation and accepts hover or focus identity. This keeps the Settings gear
rotating after the pointer leaves a still-focused button. Once interaction
ends, the existing recovered provider eases its angle back to zero.
The exact original provider differential and Account palette evidence are in
[Account and Settings icon corrections](account-settings-icon-corrections.md).

## Wheel, scroller and paint coordinates

The browser wheel adapter now follows the original JS normalization
(`reference/52618cae/client.js`, lines 2761–2770): only the vertical delta is
forwarded, divided by 175, optionally multiplied by three using the legacy
wheel detection branch, then divided by 18 or 1000 for line/page units.
The unit test covers pixel, line, page and legacy-wheel combinations.

The shared scroller consumes framebuffer viewport coordinates and logical
content dimensions. Changelog and Settings had supplied logical viewport
positions and then scaled the result again. They now use physical
viewport/pointer coordinates and paint the bar with the identity transform.
The distinct render-resolution scale controls the original scrollbar width;
the UI root scale controls content placement. A mouse is a live drag pointer
only while its primary button is held.

Canvas save/restore resets the line-cap state, so each frame requests round
caps instead of carrying a stale cross-frame cache flag. Scrollbar opacity
follows the owning panel's opacity. Changelog's closed position is the
original left coordinate −550; the open position remains 10.

The original browser report is
`reports/client/ui-corrections-original-20270102/report.json`.
At 1280×720, DPR 1, it observes root scale approximately 0.7,
Changelog content transform translation (14, 90.02), and the first vertical
bar at x=347.2, top=92.82, width=5.6. A native Chrome wheel delta of 175
takes the legacy-wheel branch and settles at 52.5 physical pixels, which is
75 times the root scale.

## Page measurements and preferences

Changelog measurement now uses the original 464-wide entry wrapper and
444-wide body, ten-pixel body inset, heading outline reservation and
per-line/per-paragraph floating-point accumulation. The original's small
custom-changelog fixtures establish section and footer heights without a
hardcoded full-document height.

The Settings composed centering and scale/wheel evidence is recorded in
[Settings alignment](settings-composed-alignment-evidence.md).
Locale selection, restart-only language application, Quality framebuffer
changes, semicolon debug and entity-count comparisons are recorded in
[Preferences and debug](../../../agent/client-analysis/ui-preferences-debug-20270102.md).
The FPS easing constant is the original exact
`-0x1.93630aa0b9d5ap-9`; allocator memory is sampled only when the timing row
is formatted.

This batch restores the seven reported homepage behaviors at the tested
boundary. It does not establish whole-client recovery or complete original
pixel equivalence. Debug timing follows the original static control flow;
the timing row has not received an original execution differential.

## Final reproduction and checks

Start the final recovered release with the existing native test server:

```sh
node tools/client/recovery/home-server.mjs --candidate build/client/ui-corrections-release-20270102-v4 --port 8788
```

Choose Guest, then open, switch and repeat-close Settings, Account and
Changelog from the toolbar. Scroll Changelog to its footer and close it.
In Settings, change Quality and select a language; reload to apply the
language. Press semicolon to show or hide debug.

The final diagnostic/release owner suite passes 74/74, and the complete
`node tools/client/recovery/test-semantic.mjs core` run exits successfully.
The final release browser checks pass Changelog on five viewports (including
Low Quality touch), Account on five viewport/input-mode scenarios, Settings
on four scenarios, and locale/Quality/debug interactions. The checked
Changelog height is `14997.9970703125`. Artifact hashes, final reports and
their screenshots are indexed in [RECOVERY.md](../../../RECOVERY.md).
