# Desert-2 Health And Shovel

This correction uses the user's Desert-2 behavior requirements and the local
current English wiki, with the supplied
`212d14f1de18e2c7d78b5debf568416cfb14e2d0` recording protocol. It does not
change the server's protocol binding or add client drawing.

## Health And Sponge

Health bytes use `floor(255 * health / maximum)`: full health is 255, any
positive wound is at most 254, and half health is 127. Living entities retain
a minimum byte of 1; only death sends 0. Slot health follows the same rounding.
Shield quantization is unchanged.

The [Sponge wiki](../../reference/wiki/en/petals/Sponge.md) distinguishes
incoming damage from the later repayment and destruction release of stored debt.
Per the user's clarification, only continuous repayment omits hit-flash commands
and camera impacts. Every new absorption still flashes even when Sponge defers
all health loss, regardless of damage source or type, not only contact damage.
Unequipping or destroying Sponge immediately repays the remaining debt and still
flashes. All repayments update authoritative health and the native health bar.
Ordinary unabsorbed hits retain their existing flash.

The [Sponge-Shake recording](sponge-shake.md) further establishes that a new
absorption sends native intensity0, retaining the minimum flash without
damage-based camera shake. Stored damage must not set the initial intensity;
immediate debt release and ordinary unabsorbed hits still normalize their damage.

The session regression stores a one-point hit with one native impact, observes
a 254/255 native health byte during quiet repayment, checks absorption of an
electrical projectile while repayment is in progress, and checks minimum
intensity for large physical and electrical absorptions. Unequipping Sponge
produces one damage-normalized repayment flash. Repayment remains quiet when a
shield absorbs it. The regression then checks an ordinary unabsorbed physical
impact with positive intensity.

## Shovel

Burrowing removes contact petals, not their equipped health and size bonuses.
In particular Soil and Air still affect the underground flower size, as stated
by the [Shovel wiki](../../reference/wiki/en/petals/Shovel~2.md); Soil, Cactus,
Relic and Sponge retain their maximum-health modifiers.

Leaf, defending Yucca and Starfish below 75% health retain their already-ready
continuous healing underground and throughout the post-burrow reload. This
does not bypass their initial recharge, stance/health condition, equipment
selection, or map suppression. The [Yucca wiki](../../reference/wiki/en/petals/Yucca.md)
explicitly retains healing after destruction.

This is not a blanket retention of every active-petal effect.
[Basil](../../reference/wiki/en/petals/Basil.md) explicitly loses its healing
bonus when destroyed by Shovel; active Powder, Amulet and similar body-dependent
effects still require their entities.

## Verification

- `tests/native/wire_test.cpp`: full, fractional, tiny-wound, tiny-positive and
  dead health bytes.
- `tests/native/world_session_test.cpp`: native Sponge bar/flash behavior in
  both live and frozen publication modes.
- `tests/native/petal_recording_test.cpp`: real Shovel entry, underground,
  emergence reload, equipped health/size retention, and unready heal exclusion.

No exact server constants are inferred by these changes. The prior Desert
reports' claims that Shovel stops all Yucca healing are superseded; their
separately measured underground duration and reload timing are unchanged.
