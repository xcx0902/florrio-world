# Account palette and Settings interaction corrections

Authority is frozen build `52618caec8c835bda88ce34c17aa6214ef3f7f84`.
The original Wasm and JS identities are checked by the new executable probe
against `fixture.mjs`; the named WAT is navigation aid only.

## Account shell

The Account shell in both layout branches of original `f3969` is constructed
by `f666` from the three bytes at data address `443144`. These are
`142, 107, 181`. Relevant decompilation anchors are lines 590484–590522
(touch construction) and 590733–590769 (desktop construction), and the
`d_vRmHA5kVSrDkiiiiii` active data segment at line 13385.

`f648` paints that shell. It keeps the face channels unchanged and computes
each border channel with `round((sqrt(channel / 255) * 0.9)^2 * 255)`.
The resulting border is `115, 87, 147`; see decompilation 143311–143381.
`AccountPage` had supplied the Settings shell's gray face and border instead.
Its commands now carry the original purple face and border.

`account-settings-icon-probe.mjs` executes unchanged original `f7652`, `f666`
and `f648` against a declared zeroed drawing context. After execution it
asserts the original context's stored face and border channels. Browser draw
imports return zero, so this establishes color-state behavior, not pixels.
`account-page-core.test.cpp` separately checks the candidate's leading panel
color commands under touch and desktop layouts.

## Settings icon timing

The original `f7679` provider increments its double angle by `delta / 1000`
while its interaction flag is set; otherwise it eases to zero using the
existing recovered exponential rate. That provider implementation was already
correct. An original/C++ differential now covers 90 combinations of initial
angle, finite/zero/negative/infinite/NaN elapsed time and interaction state,
with no bit mismatches after NaN canonicalization. The native build uses the
project's strict floating-point policy (`-ffp-contract=off -fno-fast-math`).

The flag producer is original `f3969`, decompilation 580106–580118 for the top
toolbar and 580552–580567 for the side toolbar. It requires the target's current
input generation and accepts either pointer hover or the target's identity as
the focused control. `home_toolbar_icon_interacting` expresses this rule with
typed `PointerTarget`, `InputGeneration` and focus references. Its core test
covers hover, focus, another focus target and stale generations.

The homepage integration also has to retain toolbar input registrations while
an overlay is open. Without them the next input dispatch stops marking the
Settings button as hovered, causing the icon to return immediately while the
pointer remains over it. The page-registration correction and whole-browser
checks are recorded with the parent batch.

## Verification

Passed commands:

- `node --test tests/client/account-settings-icon-probe.test.mjs`
- Native focused `home-root-core`, `home-toolbar-icons-core`, and
  `account-page-core` compilations and executions with `-std=c++20 -O2
  -Wall -Wextra -Werror` and the source lists in `test-semantic.mjs`.

The new original probe appends function exports only and checks that all
non-export sections, including code and data, remain byte-identical. Original
memory addresses above and in the probe are evidence-fixture boundaries;
no production object layout or heap bridge is introduced. This record does
not establish complete Account content, authorization or homepage acceptance.
