import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import fs from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { loadOriginal, makeWorld } from './world-probe.mjs';

const root = fileURLToPath(new URL('../../../', import.meta.url));
const handle = value => {
  const bytes = Buffer.alloc(4);
  bytes.writeUInt32LE(((value << 17) | (value >>> 15)) >>> 0);
  return bytes;
};
const leb = value => {
  const bytes = [];
  do { const byte = value & 127; value >>>= 7; bytes.push(byte | (value ? 128 : 0)); } while (value);
  return Buffer.from(bytes);
};
const record = (identity, fields = []) => {
  let previous = 0;
  return Buffer.concat([handle(identity), Buffer.from([203, 1]),
    ...fields.flatMap(([id, target]) => {
      const tag = leb((id - previous) ^ 1); previous = id;
      return [tag, handle(target)];
    }), Buffer.from([1])]);
};

const original = await loadOriginal();
const state = await makeWorld(original.module);
const steps = [
  { name: 'create', records: [record(32769), record(32770)] },
  { name: 'change', records: [record(32769), record(32770), record(32769)] },
  { name: 'pending-reference', records: [record(32769, [[100, 32771], [101, 32772]])] },
  { name: 'resolve-reference', records: [record(32771)] },
  { name: 'stale-delete', records: [], deleted: [65537] },
  { name: 'delete', records: [], deleted: [32770, 32771] },
  { name: 'clear-reference', records: [record(32769, [[100, 0], [101, 0]])] },
  { name: 'same-slot-generation', records: [record(65537)] },
];
const rows = [];
for (const step of steps) {
  const payload = state.enqueue(step.records, { deleted: step.deleted });
  rows.push({ name: step.name, packet: `0100${payload}`,
    expected: [1444, 1448, 1452, 1492, 1372].map(offset => state.get(state.world + offset)) });
}
const temporary = await fs.mkdtemp(path.join(os.tmpdir(), 'florr-debug-counts-'));
try {
  const binary = path.join(temporary, 'candidate');
  const build = spawnSync(process.env.CXX ?? 'c++', ['-std=c++20', '-O2', '-Iclient',
    'tests/client/debug-entity-counts-probe-driver.cpp', 'client/net/home_world.cpp',
    'client/net/world_view_decode.cpp', 'client/net/world_transform_decode.cpp',
    'client/net/packet_reader.cpp', '-o', binary], { cwd: root, encoding: 'utf8' });
  assert.equal(build.status, 0, build.stderr);
  const run = spawnSync(binary, [], { cwd: root, encoding: 'utf8',
    input: rows.map(row => row.packet).join('\n') + '\n' });
  assert.equal(run.status, 0, run.stderr);
  const actual = run.stdout.trim().split('\n').map(JSON.parse);
  rows.forEach((row, index) => { row.actual = actual[index]; assert.deepEqual(row.actual, row.expected, row.name); });
  const report = { schema: 'client.debug-entity-counts-differential/1',
    originalCodeAndDataUnchanged: original.unchangedSections.some(s => s.id === 10) &&
      original.unchangedSections.some(s => s.id === 11), rows, result: 'passed' };
  if (process.argv[2]) await fs.writeFile(process.argv[2], JSON.stringify(report, null, 2) + '\n');
  console.log(`${rows.length} original debug entity-count cases passed`);
} finally { await fs.rm(temporary, { recursive: true, force: true }); }
