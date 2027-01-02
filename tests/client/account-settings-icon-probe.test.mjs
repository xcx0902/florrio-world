import assert from 'node:assert/strict';
import test from 'node:test';
import { probeAccountAndSettingsIcon } from '../../tools/client/recovery/account-settings-icon-probe.mjs';

test('original Account panel palette and Settings provider rotation match recovered state', async () => {
  const report = await probeAccountAndSettingsIcon();
  assert.equal(report.transformation.codeAndDataUnchanged, true);
  assert.deepEqual(report.palette, {
    fill: [142, 107, 181], stroke: [115, 87, 147],
  });
  assert.equal(report.observations.length, 90);
  assert.deepEqual(report.mismatches, []);
});
