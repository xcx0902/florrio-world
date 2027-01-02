# Rebuilding the Akuah Client

This reconstructs a working build pipeline, not the missing author's exact
script or byte-identical compiler output. The original `dist/` is left intact.

## Build

Requirements: Python 3.10+ and Emscripten's LLVM `clang++` and `wasm-ld`.
The tested local compiler is Clang 24.0.0git from Emscripten 6.0.10_1.
No package download is needed.

From the repository root:

```sh
python3 -B agent/src-akuah/tools/build.py
python3 -B agent/src-akuah/tools/test_build.py
wasm-validate agent/src-akuah/build/rebuilt/client.wasm
```

Outputs:

- `build/rebuilt/client.js`
- `build/rebuilt/client.wasm`
- `build/rebuilt/build-report.json`

All paths above are relative to `agent/src-akuah/`. Intermediate assembly,
objects, response file and unmodified linked Wasm remain in `build/objects/`.
Unchanged translation units are reused using source/header/compiler/flag hashes.

The script detects Homebrew Emscripten or an emsdk installation. Otherwise:

```sh
WASM_LLVM_BIN=/path/to/emsdk/upstream/bin python3 -B agent/src-akuah/tools/build.py
```

The existing Windows `build.cmd` also calls this script. It has not been tested
on Windows. `--llvm-bin`, `--jobs`, `--reference`, `--work-dir` and `--output`
are available; use `--help`. The default output never overwrites `dist/`.

## Reconstructed Pipeline

1. Compile the 194 C++ translation units other than `src/runtime/stack.cpp`.
   `include/functions.hpp` already supplies all 7,572 `f<original-id>` exports.
2. In generated assembly, bind `client_sp` to LLVM's `__stack_pointer`.
   This shares the original explicit stack and any compiler spill frames.
   The omitted `stack.cpp` would otherwise define a second, uninitialized stack.
3. Assemble and link with the original fixed 256 MiB memory limit. Imports
   retain their explicit `a.*` attributes. `retainbrowser.cpp` keeps all
   362 browser imports present.
4. Map the original 7,934 functions (including imports) to compiled indices.
   Validate every parameter/result signature. Restore the 18,301 populated
   function table slots at their original numeric positions.
5. Restore the original table/memory limits, stack initializer, 49 named exports
   and all 5,669 static data segments. Leave the linked Type, Import, Function
   and Code sections untouched. Strip compiler-only custom sections.
6. Copy `web/client.js` unchanged.

The assembler step is necessary because these are ABI-preserving, fixed-memory
recovered sources, not ordinary high-level Emscripten application sources.
`-fno-delete-null-pointer-checks`, aliasing/overflow options and disabled FP
contraction preserve important low-level behavior. Jump-table and vectorization
options prevent introducing compiler-owned data into the frozen address map.
Unexpected compiler data, imports, table slots or globals fail the build.

## Frozen Inputs and Limitations

The build verifies exact SHA-256 identities:

| Input | SHA-256 |
| --- | --- |
| `reference/52618cae/client.wasm` | `049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42` |
| `web/client.js` | `bb8c221a1c41953eb40351d2a4ee8b8eaffdba5e81a8b8c5528d0b80a40852ef` |

No code bodies are taken from `dist` or the frozen Wasm. The frozen Wasm is
still required for static data and ABI metadata; this is not a standalone,
high-level semantic recovery satisfying `agent/AGENTS.md`. The static data
includes original strings and function-pointer/vtable layout.

Different compiler versions or optimization settings can produce different
bytes. A valid ABI and successful smoke test do not prove all gameplay paths
equivalent. The report records actual compiler identity, flags, hashes and
the complete function mapping.

## Browser Verification

Use the existing server/browser harness and a temporary account database:

```sh
node agent/src-akuah/tools/browser-check.mjs \
  --client-dir agent/src-akuah/dist \
  --output-dir agent/src-akuah/build/check-dist --enter-game
node agent/src-akuah/tools/browser-check.mjs \
  --client-dir agent/src-akuah/build/rebuilt \
  --output-dir agent/src-akuah/build/check-rebuilt \
  --baseline-report agent/src-akuah/build/check-dist/report.json --enter-game
```

This requires the repository's built `world_host_dev` and local Chrome.
It adapts network endpoints through the existing local host, blocks external
browser requests, saves screenshots and reports, and does not add client UI.
The independently timed screenshots are evidence, not pixel-equality claims.

## Verified Result

The tested O2 build contains 7,620 compiled functions and is 11,891,280 bytes.
Its SHA-256 is
`cb5b6ec8f0e604d3934d6dab7c9af529afbcc8f07cb65e1dd75d2a2789a0ee90`.
A second full compilation and a cached build both produced the same Wasm bytes.
This is not byte-identical to the supplied `dist/client.wasm`.

- All 10 parser, ABI, table, provenance and deterministic-assembly tests pass.
- WABT 1.0.42 `wasm-validate` and V8 module validation pass.
- Both supplied `dist` and rebuilt clients pass the browser check through
  Guest, Ready and a visible local game scene after the title fades out.
- Their startup contract matches: 49 exports, 256 MiB heap, 1280 x 900 canvas.
- Rebuilt server evidence: `playing=true`, `requestAck=49`,
  `unsupportedTypes=0`. Browser JS errors and external requests are empty.

Detailed reports and startup/title/game screenshots are in
`build/check-dist/` and `build/check-rebuilt/`. The check uses temporary account
storage and closes its owned browser and server. These results establish the
tested startup/game-entry path, not equivalence of every gameplay/UI path.
