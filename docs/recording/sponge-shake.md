# Sponge-Shake Hit Intensity

Recording: `data/local/recording/Sponge-Shake`, resource build
`212d14f1de18e2c7d78b5debf568416cfb14e2d0`.
The guest hello at sequence 143 (`page:66122.201`) verifies protocol identifier
`1-ec89dfae16998afb655d87e91c0d9216271437a9`.

| Artifact | SHA-256 |
| --- | --- |
| `events.ndjson` | `f054026aafe3fde875af5277eebe95a2cd2437e6f844f1d2d74fe934139281e5` |
| Matching original WASM | `7034dba01ff56a6c978f116d9892cea17efb1c9a2e70a787bc962dda4543332c` |

## Native Boundary

The recording build's original f2061 command 94 reads
`packed_bool, typed_u32 handle, u8 intensity`. Its zero-based instruction range
42547-43436 contains the bit read, aligned handle read, amount read and effect
consumers. The extra boolean is not part of the server's frozen command 97.
It is preserved when reading the recording, not added to server output.

The flash consumer computes
`clamp(pow(intensity / 255, 0.2), 0.1, 1)`. Consequently intensity 0 still
produces the native minimum flash. The followed-flower camera consumer instead
accumulates `intensity / 255`, so intensity 0 adds no damage-based shake.
These same two operations are present in the frozen build's f2418 command 97.
Static consumers explain the byte's effect; they do not establish what the
official server sends.

WABT 1.0.42 validates the recording WASM. REA offline evidence
`ev_2283e45cb3c7892e2586e9439399d1ecd0c626daff06d8bd05ae4887e8c1567e`
retains its decoded WAT, SHA-256
`bc5b567d81e5a34f36c2383040553a91a1c10d66c2a921715d96030bc3be9fa8`.
No original client bytes were changed or executed for this static inspection.

## Recording Observations

The followed flower is handle 18751511. Video segment
`canvas/694a7564-4e91-4ea4-be17-37c907d9e9e1.webm` starts at recording-relative
39506.7ms. Around segment 7.15-7.75s, contact with Target Dummy causes a small
flower flash and a nearly full health bar while Sponge's stored damage rises.

The bounded command walk decodes 89 flash records for this flower at 89 distinct
world ticks. The 87 records in the two Sponge-equipped contact intervals all
carry intensity 0. The other two, immediately following the observed Sponge
unequips, carry 8 and 29.

| Sequence / connection suffix | Tick | Relative ms | Offset | Intensity | Context |
| --- | ---: | ---: | ---: | ---: | --- |
| 3543 / `.211` | 1356663 | 46806 | 436 | 0 | Sponge counter 2316; flower health 254 |
| 3576 / `.212` | 1356664 | 47097 | 449 | 0 | Sponge counter 4751 |
| 3584 / `.209` | 1356671 | 47138 | 273 | 0 | Sponge counter 11696 |
| 4490 / `.209` | 1356836 | 53938 | 234 | 8 | First unequip, requests start at seq 4449 |
| 6174 / `.208` | 1357145 | 66675 | 561 | 29 | Second unequip, requests start at seq 6154 |

All connections have prefix `page:66122`. The flower's complete tagged command
bytes in these rows are respectively `015e003c022e4000` (first three),
`015e003c022e4008`, and `015e003c022e401d`. No credentials or full frames are
needed for these witnesses.

Coverage is partial, not an assertion of absent events: of 1332 world frames,
1277 command lists reach their terminator but retain three undecoded footer
bytes; 55 stop at an unsupported command. Only declared payload boundaries
before those stops are used. Unknown tails are never scanned for commands.

To reproduce a witness with the existing bounded reader, enrich only a temporary
copy of the supplied offline spec:

```sh
jq '.serverCommands.hit_flash = 94 | .serverPayloads.hit_flash = ["packed_bool", "I", "B"]' \
  data/local/build-spec/212d14f1de18e2c7d78b5debf568416cfb14e2d0.json \
  > /tmp/sponge-shake-spec.json
python3 tools/recording/analyze.py frames data/local/recording/Sponge-Shake \
  --spec /tmp/sponge-shake-spec.json --sequence 3543
```

## Server Correction

A new absorption retains its complete damage in the `sponge-hit` world event,
but projects an explicit intensity 0 hit-flash command. It is not omitted and
does not normalize the stored debt against maximum health. This applies to all
damage actually absorbed by Sponge, including electrical projectiles.

Continuous repayments remain quiet. Immediate repayment on unequip/destruction
and ordinary unabsorbed hits retain damage-normalized intensity. The wire and
live/frozen session regressions check minimum flash bytes, large physical and
electrical absorptions, quiet shielded repayment, positive release intensity,
and positive ordinary-hit intensity. The server remains bound to build
`52618caec8c835bda88ce34c17aa6214ef3f7f84`; native rendering is unchanged.
