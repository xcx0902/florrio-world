import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { spawnSync } from 'node:child_process';
import { ORIGINAL_SHA, JS_SHA, sha256 } from './fixture.mjs';
import { addFunctionExports } from './original-runner.mjs';

const root = fileURLToPath(new URL('../../../', import.meta.url));
const bits = value => {
  const bytes = Buffer.alloc(8);
  bytes.writeDoubleLE(value);
  return bytes.readBigUInt64LE();
};
const canonical = value => (value & 0x7fffffffffffffffn) > 0x7ff0000000000000n
  ? 0x7ff8000000000000n : value;

export async function probeAccountAndSettingsIcon() {
  const [wasm, js] = await Promise.all([
    fs.readFile(path.join(root, 'reference/52618cae/client.wasm')),
    fs.readFile(path.join(root, 'reference/52618cae/client.js')),
  ]);
  assert.equal(sha256(wasm), ORIGINAL_SHA);
  assert.equal(sha256(js), JS_SHA);
  const patched = addFunctionExports(wasm, {
    observe_settings_icon: 7679, observe_panel: 648,
    construct_panel: 666, account_color: 7652,
  });
  const module = await WebAssembly.compile(patched.bytes), imports = {};
  for (const entry of WebAssembly.Module.imports(module)) {
    assert.equal(entry.kind, 'function');
    imports[entry.module] ??= {};
    // Browser drawing is suppressed. Assertions inspect only the original
    // context's color state and provider's rotation, never rendered pixels.
    imports[entry.module][entry.name] = () => 0;
  }
  const original = (await WebAssembly.instantiate(module, imports)).exports;
  const view = new DataView(original.Nf.buffer);
  const context = original.Qf(1024), parameters = original.Qf(64);
  assert(context && parameters);
  const clearContext = () => {
    new Uint8Array(original.Nf.buffer, context, 1024).fill(0);
    view.setFloat32(context, 1, true);
    view.setFloat32(context + 12, 1, true);
  };
  clearContext();
  new Uint8Array(original.Nf.buffer, parameters, 64).fill(0);
  view.setFloat32(parameters + 8, 45, true);
  // Declare a pre-existing path cache: rotation executes unchanged; geometry
  // initialization and browser path imports are outside this observation.
  view.setUint8(5449280, 1);
  const observations = [];
  const input = [];
  for (const initial of [0, 1, -0.25, Math.PI * 2, 1e-30]) {
    for (const elapsed of [0, 16, 1000 / 60, 250, 1000, -16, 1e-18, Infinity, NaN]) {
      for (const interacting of [false, true]) {
        clearContext();
        view.setFloat64(6370800, initial, true);
        view.setFloat64(parameters, elapsed, true);
        view.setUint8(parameters + 28, Number(interacting));
        original.observe_settings_icon(context, parameters);
        const actual = canonical(view.getBigUint64(6370800, true));
        observations.push({ initial: bits(initial).toString(16),
          elapsed: bits(elapsed).toString(16), interacting,
          original: actual.toString(16) });
        input.push(`${bits(initial).toString(16)} ${bits(elapsed).toString(16)} ${Number(interacting)}`);
      }
    }
  }
  clearContext();
  const panel = original.Qf(1300), layout = original.Qf(96), color = original.Qf(3);
  assert(panel && layout && color);
  original.account_color(color);
  original.construct_panel(panel, color);
  new Uint8Array(original.Nf.buffer, layout, 96).fill(0);
  view.setFloat32(layout, 500, true);
  view.setFloat32(layout + 4, 400, true);
  view.setInt32(layout + 24, context, true);
  original.observe_panel(panel, layout);
  const palette = {
    fill: Array.from(new Uint8Array(original.Nf.buffer, context + 64, 3)),
    stroke: Array.from(new Uint8Array(original.Nf.buffer, context + 67, 3)),
  };
  assert.deepEqual(palette, { fill: [142, 107, 181], stroke: [115, 87, 147] });

  const temporary = await fs.mkdtemp(path.join(os.tmpdir(), 'florr-account-settings-icon-'));
  try {
    const executable = path.join(temporary, 'probe');
    const build = spawnSync(process.env.CXX || 'c++', [
      '-std=c++20', '-O2', '-ffp-contract=off', '-fno-fast-math', '-Wall', '-Wextra', '-Werror', '-Iclient',
      'tests/client/settings-icon-probe-driver.cpp',
      'client/ui/home_toolbar_icons.cpp', 'client/render/canvas_commands.cpp',
      '-o', executable,
    ], { cwd: root, encoding: 'utf8' });
    assert.equal(build.status, 0, build.stderr || build.error?.message);
    const run = spawnSync(executable, [], {
      input: input.join('\n') + '\n', encoding: 'utf8',
    });
    assert.equal(run.status, 0, run.stderr || run.error?.message);
    const candidate = run.stdout.trim().split('\n');
    assert.equal(candidate.length, observations.length);
    const mismatches = [];
    observations.forEach((observation, index) => {
      observation.candidate = canonical(BigInt(`0x${candidate[index]}`)).toString(16);
      if (observation.original !== observation.candidate) mismatches.push(observation);
    });
    return { originalSha256: ORIGINAL_SHA, jsSha256: JS_SHA,
      transformation: patched.transformation,
      hostBoundary: 'Drawing imports return zero; context colors and rotation only',
      palette, observations, mismatches };
  } finally {
    await fs.rm(temporary, { recursive: true, force: true });
  }
}
