# Original player settings

The settings field mapping below is from the frozen original client
`reference/52618cae/client.wasm` (SHA-256
`049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42`).
The native settings screen was opened through the existing client renderer and
the checkbox rows were clicked at runtime; no client drawing was added.

`Hide other petals` toggles settings memory address `6245052` (the settings
base `6244116` plus offset `936`). The resulting reliable request body was:

```text
sequence=8, command=43, payload=04 0a 01 01 01
```

The first payload field is delta `0a xor 1 = 11`, followed by a one-byte value
of `1`. Therefore Hide other petals is **tag 11**. Clicking the adjacent
`Equip drops` row toggled address `6245024` (offset `908`) and emitted
`04 02 01 01 01`, which identifies tag 3 as Equip drops.

The settings writer uses cumulative XOR-1 tag deltas. Unknown fields are kept
as raw bytes so language, graphics, controls, and future options survive a
login. Typed booleans override their stored raw field, including a deliberate
`false`.

Schema 23 adds account-scoped `player_setting_fields` BLOB storage. Sparse
updates retain prior fields and participate in the existing settings transaction
and request replay ledger. Existing loadouts and social preferences are preserved.

Petal visibility is filtered during each viewer's native world projection.
Toggling it removes or reinstalls other players' ordinary petal and projectile
entities without changing combat or hiding their flowers, summons, or
always-visible utility/world petals (`bulb`, `mark`, `yggdrasil`, `moon`,
`wax`, `monstera`, `honey`, `web`, `electric_web`, and `ankh`).
