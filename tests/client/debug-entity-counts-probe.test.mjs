import assert from 'node:assert/strict';
import { spawnSync } from 'node:child_process';
import test from 'node:test';

test('debug entity counters match original creation, update, removal and unresolved references', () => {
  const result = spawnSync(process.execPath,
    ['tools/client/recovery/debug-entity-counts-probe.mjs'],
    { encoding: 'utf8', maxBuffer: 16 * 1024 * 1024 });
  assert.equal(result.status, 0, result.stderr || result.error?.message);
  assert.match(result.stdout, /8 original debug entity-count cases passed/);
});
