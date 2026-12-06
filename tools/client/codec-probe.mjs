import assert from 'node:assert/strict';
import path from 'node:path';
import { mkdir, readFile, writeFile } from 'node:fs/promises';
import { createHash } from 'node:crypto';
import { codec } from './protocol.mjs';
import { codecLayout } from './runtime-layout.mjs';
import { root, verifyReference } from './verify.mjs';
import { startWorldHost } from './serve.mjs';
import { launchBrowser, observedPage } from './browser.mjs';

// Invoke only the frozen codec functions, using owned scratch buffers. These
// calls never touch a live socket's state or supply state to the game/UI.
const manifest = await verifyReference();
const initial = [codec.client_tx_initial, codec.client_rx_initial];
const operations = [
  { name: 'encode_client', slot: codecLayout.clientCodecSlot, flag: 0, liveBridge: true },
  { name: 'decode_client', slot: codecLayout.clientCodecSlot, flag: 1, liveBridge: false },
  { name: 'decode_server', slot: codecLayout.serverCodecSlot, flag: 1, liveBridge: true },
  { name: 'encode_server', slot: codecLayout.serverCodecSlot, flag: 0, liveBridge: false },
];
const makeBytes = (opcode, length) =>
  Array.from({ length }, (_, i) => (i ? (i * 73 + length * 19) & 255 : opcode));
const cases = [];
for (const operation of operations) {
  for (let opcode = 0; opcode < 100; opcode++) {
    cases.push({
      operation: operation.name,
      chain: `opcode-${opcode}`,
      input: makeBytes(opcode, 17),
      valid: true,
    });
  }
  for (const length of [0, 1, 2, 4, 5, 257, 4097]) {
    cases.push({
      operation: operation.name,
      chain: `length-${length}`,
      input: makeBytes(5, length),
      valid: length > 0,
    });
  }
  for (const [index, opcode] of [48, 5, 3, 1, 64, 4, 66, 99, 0, 67, 2, 65, 5].entries()) {
    cases.push({
      operation: operation.name,
      chain: 'ordered-frames',
      input: makeBytes(opcode, index % 3 ? 19 : 1),
      valid: true,
    });
  }
  for (const opcode of [100, 101, 127, 128, 255]) {
    cases.push({
      operation: operation.name,
      chain: `outside-table-${opcode}`,
      input: makeBytes(opcode, 5),
      valid: false,
    });
  }
}
const output = path.join(root, 'docs/protocol/fixtures');
const report = {
  schemaVersion: 1,
  status: 'failed',
  buildHash: manifest.buildHash,
  timestamp: new Date().toISOString(),
  manifestSha256: createHash('sha256')
    .update(await readFile(path.join(root, 'reference/client-manifest.json')))
    .digest('hex'),
  wasmSha256: manifest.files.find((f) => f.path.endsWith('/client.wasm')).sha256,
  producer: 'tools/client/codec-probe.mjs',
  operations,
  initialState: initial,
  source: {
    struct: { payload: 0, length: 4, states: 8, inverse: 12 },
    states: { clientTx: 0, clientRx: 4 },
    functions: [4869, 6428, 4076, 4334, 5898, 6157],
    evidence: 'ev_950471efe516a24ba4b679d292c754e297be0e492f585cda14f7f6fa045c96d6',
  },
  limitations: [
    'Original functions are called through their existing exported table; no live socket or UI state is changed.',
    'Empty frames and opcode >= 100 are observations only: the local service deliberately rejects them before advancing codec state.',
    'The inverse branches are original implementation branches invoked as controlled probes, not observations of official server traffic.',
  ],
};
let host, browser;
try {
  host = await startWorldHost({ staticOnly: true });
  browser = await launchBrowser();
  report.browserVersion = browser.version();
  const observed = await observedPage(browser, host.url);
  report.samples = await observed.page.evaluate(
    ({ operations, cases, initial, codecLayout }) => {
      const stateByChain = new Map();
      const hex = (bytes) => Array.from(bytes, (n) => n.toString(16).padStart(2, '0')).join('');
      const table = Module.asm[codecLayout.tableExport];
      if (!(table instanceof WebAssembly.Table))
        throw new Error(`Missing original exported function table ${codecLayout.tableExport}`);
      return cases.map((test) => {
        const op = operations.find((x) => x.name === test.operation);
        const key = `${test.operation}/${test.chain}`;
        const before = stateByChain.get(key) ?? initial;
        const payload = Module._malloc(Math.max(1, test.input.length));
        const states = Module._malloc(8);
        const argument = Module._malloc(16);
        try {
          Module.HEAPU8.set(test.input, payload);
          Module.HEAPU32.set(before, states >>> 2);
          Module.HEAPU32.set([payload, test.input.length, states, op.flag], argument >>> 2);
          table.get(op.slot)(argument);
          const after = Array.from(Module.HEAPU32.slice(states >>> 2, (states >>> 2) + 2));
          stateByChain.set(key, after);
          return {
            operation: test.operation,
            chain: test.chain,
            acceptedByLocalPolicy: test.valid,
            inputHex: hex(test.input),
            outputHex: hex(Module.HEAPU8.slice(payload, payload + test.input.length)),
            before,
            after,
          };
        } finally {
          Module._free(argument);
          Module._free(states);
          Module._free(payload);
        }
      });
    },
    { operations, cases, initial, codecLayout },
  );
  assert.equal(report.samples.length, cases.length);
  assert.deepEqual(observed.external, []);
  assert.deepEqual(observed.errors, []);
  report.status = 'passed';
} catch (error) {
  report.failure = { message: error.message, stack: error.stack };
  process.exitCode = 1;
} finally {
  await browser?.close();
  await host?.close();
  const localReport = path.join(root, 'reports/local/codec-probe');
  await mkdir(localReport, { recursive: true });
  await writeFile(path.join(localReport, 'report.json'), JSON.stringify(report, null, 2) + '\n');
  if (report.status === 'passed') {
    await mkdir(output, { recursive: true });
    await writeFile(
      path.join(output, 'codec-original.json'),
      JSON.stringify(report, null, 2) + '\n',
    );
    const rows = report.samples.map((s) =>
      [
        s.operation,
        s.chain,
        Number(s.acceptedByLocalPolicy),
        s.inputHex || '-',
        s.outputHex || '-',
        ...s.before,
        ...s.after,
      ].join('\t'),
    );
    await writeFile(
      path.join(output, 'codec-original.tsv'),
      '# Original Wasm codec samples; regenerate with tools/client/codec-probe.mjs\n' +
        rows.join('\n') +
        '\n',
    );
  }
  console.log(`${report.status}: ${report.samples?.length ?? 0} original codec samples`);
}
