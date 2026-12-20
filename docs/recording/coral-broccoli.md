# Coral And Broccoli

Sources: `data/local/recording/Coral-Brocolli`, build
`212d14f1de18e2c7d78b5debf568416cfb14e2d0`, its supplied build specification,
`reference/wiki/en/petals/{Coral,Broccoli}.md`, and the original-client catalog
exports incorporated in `data/catalog/catalog.json`. No legacy implementation
is used as the behavior baseline.

## Observed

- Coral remains a native petal descriptor, type 90, after splitting.
  Sequence 5007 / tick 1152650 creates handles 18384191 and 15638759 at
  `(22889.32421875, 17381.732421875)`, both with `petal_flags=1` and radius
  `10.60660171508789` (`15 / sqrt(2)`). Sequence 5308 / tick 1152712 creates
  handles 22618055 and 11187144 with `petal_flags=2` and radius 7.5.
  Intact Coral has radius 15 and flags 0.
- Broccoli is native petal type 112, radius 15. Sequence 4900 /
  tick 1152631 creates three native projectile-type-13 entities:
  20907240, 23336402 and 22256998. All start at
  `(21967.75, 17938.330078125)` with radius 5 and source link 21243290,
  the destroyed Broccoli. Sequence 4894 / tick 1152632 shows their evenly
  spaced outward motion. Recording arrival order is not tick order.
- Original-client tooltips export Broccoli `missiles=3`, `missile_health`,
  and `missile_damage` at every rarity. For Common these are
  3.3333332538604736 health and 5 damage, not the parent petal's 10 and 15.

## Behavior Contracts

The current English wiki establishes Coral's two recursive splits (seven
segments total), 50% predecessor stats, no Duplicator effect, and no reload
until every piece is destroyed. Broccoli has three missiles separated by
120 degrees, ignores the mob that destroyed it, and does not collide with
players. Its pellets use the existing native projectile renderer, not a
new client drawing.

Split Coral pieces reuse the existing orbit spring and attraction path.
The precise subpetal target-offset formula is not recovered: their bounded
two/four-piece layout follows the existing cluster layout. Broccoli's
2000-unit launch, 600-unit cruise, native .992/ms retention, and one-second
flight are local fits to the recorded launch/decay and expiry intervals;
they are not claimed as decoded server constants.

`tests/native/coral_broccoli_test.cpp` covers native descriptors and sizes,
recursive stats and seven-segment contact damage, reload gating and cleanup,
pellet payload and spread, launch integration, killer exclusion, and player
collision exclusion in Hel.
