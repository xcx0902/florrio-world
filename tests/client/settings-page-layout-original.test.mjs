import assert from 'node:assert/strict';
import test from 'node:test';
import fs from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { spawnSync } from 'node:child_process';
import { openSettingsContentOriginal } from '../../tools/client/recovery/settings-content-probe.mjs';
import { decodeCanvasCommands } from '../../tools/client/recovery/canvas-commands.mjs';
import { normalizeHomeReadyCommands } from '../../tools/client/recovery/home-ready-composite-probe.mjs';

const sources = [
  'ui/text_document', 'render/text_measurement', 'ui/checkbox', 'input/registry',
  'input/rectangle', 'render/canvas_commands', 'ui/settings_page', 'ui/settings',
  'ui/settings_browser_preferences', 'ui/settings_preferences', 'core/local_storage',
  'ui/settings_local_record', 'net/packet_reader', 'net/packet_writer',
  'ui/settings_chrome', 'render/close_icon', 'ui/button', 'render/vector_icon_path',
  'ui/settings_standard_content_renderer', 'ui/settings_content', 'ui/settings_panel',
  'ui/settings_dropdown', 'ui/settings_scroll', 'ui/settings_scrollbars',
  'ui/settings_scroll_layout', 'ui/settings_scroll_input', 'ui/settings_outer',
  'ui/settings_credits', 'ui/settings_credits_links', 'ui/settings_credits_text_content',
  'ui/settings_translation_credits', 'ui/wrapped_text', 'core/byte_memory',
  'ui/viewport', 'ui/navigation', 'input/keyboard',
].map(name => `client/${name}.cpp`);

function run(command, args, input) {
  const result = spawnSync(command, args, { input, encoding: 'utf8', maxBuffer: 32 * 1024 * 1024 });
  assert.equal(result.status, 0, result.stderr || result.error?.message);
  return result.stdout;
}

function scrollbarStrokes(commands) {
  let state = { transform: [1, 0, 0, 1, 0, 0], width: 1, cap: 0, alpha: 1 };
  const stack = [], strokes = [];
  for (const { opcode, operands } of commands) {
    const [surface, ...values] = operands;
    if (surface !== 77) continue;
    if (opcode === 3) stack.push(structuredClone(state));
    else if (opcode === 4) state = stack.pop();
    else if (opcode === 5) state.transform = [1, 0, 0, 1, 0, 0];
    else if (opcode === 6) state.transform = values;
    else if (opcode === 14) { delete state.start; delete state.end; }
    else if (opcode === 26) state.start = values;
    else if (opcode === 27) state.end = values;
    else if (opcode === 25) state.alpha = values[0];
    else if (opcode === 33) state.width = values[0];
    else if (opcode === 44) state.cap = values[0];
    else if (opcode === 9 && state.start && state.end && state.alpha < 0.21)
      strokes.push(structuredClone(state));
  }
  return strokes;
}

test('composed Settings centers body and live header like the original wrapper', async () => {
  const temporary = await fs.mkdtemp(path.join(os.tmpdir(), 'settings-page-layout-'));
  try {
    const executable = path.join(temporary, 'candidate');
    run(process.env.CXX ?? 'c++', ['-std=c++20', '-O1', '-Wall', '-Wextra', '-Werror',
      '-DCLIENT_CLEAN_BROWSER_RUNTIME=1', '-fno-fast-math', '-ffp-contract=off',
      '-Iclient', 'tests/client/settings-page-layout-probe-driver.cpp', ...sources,
      '-o', executable]);
    const cases = [];
    for (const initial of [false, true]) for (const current of [false, true])
      for (const extent of [[1829, 1029], [1280, 720], [844, 390]])
        cases.push({ initial, current, extent });
    const lines = run(executable, [], cases.map(({ initial, current, extent }) =>
      [Number(initial), Number(current), ...extent].join(' ')).join('\n') + '\n')
      .trim().split('\n');
    assert.equal(lines.length, cases.length);
    const originals = new Map();
    for (const initialTouch of [false, true])
      originals.set(initialTouch, await openSettingsContentOriginal({ initialTouch,
        hostImport: ({ module, name, args }) =>
          module === 'a' && name === 'a' && args[0] === 4626367 ? 1 : undefined }));
    for (const [index, item] of cases.entries()) {
      const [width, height] = item.extent;
      const expected = originals.get(item.initial).measure({ touch: item.current,
        selected: 1, limits: [width, height - (item.current ? 0 : 65),
          width, height - (item.current ? 0 : 65)], render: true }).drawCommands;
      const commands = decodeCanvasCommands(Buffer.from(lines[index].split(' ')[0], 'hex')).map(command => ({
        opcode: command.opcode, operands: command.operands.map(operand => operand.value),
      }));
      const candidate = normalizeHomeReadyCommands(commands);
      for (const text of ['Settings', 'Game', 'Graphics', 'Controls', 'Credits',
        'Quality', 'Show damage numbers', 'Screen shake', 'Live icons']) {
        const original = expected.find(command => command.kind === 'fill_text' && command.text === text);
        const actual = candidate.find(command => command.kind === 'fill_text' && command.text === text);
        assert(original && actual, `${JSON.stringify(item)}: missing ${text}`);
        const offset = item.current ? [0, 0] : [10, 65];
        for (let axis = 0; axis < 2; ++axis)
          assert(Math.abs(actual.transform[axis + 4] - offset[axis] -
            original.transform[axis + 4]) < 0.0002,
          `${JSON.stringify(item)} ${text} axis ${axis}: ` +
            `${actual.transform} vs ${original.transform}`);
      }
    }
    for (const scale of [0.7, 1.4]) for (const wheel of [0, 0.25, 1]) {
      const [width, height] = [1000, 300];
      const output = run(executable, [],
        `0 0 ${width} ${height} ${scale} ${wheel}\n`).trim().split(' ');
      const commands = decodeCanvasCommands(Buffer.from(output[0], 'hex')).map(command => ({
        opcode: command.opcode, operands: command.operands.map(operand => operand.value),
      }));
      const candidate = normalizeHomeReadyCommands(commands);
      const original = await openSettingsContentOriginal({
        completeDropdowns: true,
        hostImport: ({ module, name, args }) =>
          module === 'a' && name === 'a' && args[0] === 4626367 ? 1 : undefined,
      });
      const { e, get, put, view, alloc } = original.state;
      const bytes = new Uint8Array(e.Nf.buffer);
      const contextSurface = alloc(32);
      put(6245128, contextSurface);
      view().setFloat32(contextSurface + 16, 1, true);
      const config = original.contentRoots[1] + 24 + 3300;
      const scroller = config + 36;
      const options = { selected: 1, limits: [width, height - 65, width, height - 65],
        transform: [scale, 0, 0, scale, 10 * scale, 65 * scale], render: true,
        pixels: [Math.trunc(width * scale), Math.trunc(height * scale)] };
      let referenceFrame;
      for (let frame = 0; frame < 2; ++frame)
        referenceFrame = original.measure({ ...options, elapsed: 1000000 });
      if (wheel !== 0) {
        put(5438104, 37);
        put(scroller + 448, 37);
        bytes[scroller + 436] = 0;
        bytes[scroller + 438] = 0;
        put(scroller + 456, 0);
        put(5438092, scroller);
        view().setFloat64(5773992, wheel, true);
        referenceFrame = original.measure(options);
      }
      const expected = referenceFrame.drawCommands;
      let compared = 0;
      for (const text of ['Settings', 'Game', 'Graphics', 'Controls', 'Credits',
        'Quality', 'Show damage numbers', 'Screen shake', 'Live icons']) {
        const actual = candidate.find(command => command.kind === 'fill_text' && command.text === text);
        const reference = expected.find(command => command.kind === 'fill_text' && command.text === text);
        if (!actual && !['Settings', 'Game', 'Graphics', 'Controls', 'Credits'].includes(text))
          continue; // Candidate culls text outside the physical scroll clip.
        assert(actual && reference, `scale=${scale} wheel=${wheel}: missing ${text}`);
        ++compared;
        for (const [axis, value] of actual.transform.entries())
          assert(Math.abs(value - reference.transform[axis]) < 0.0002,
            `scale=${scale} wheel=${wheel} ${text} axis ${axis}: ` +
            `${actual.transform} vs ${reference.transform}`);
      }
      assert(compared > 5, 'The bounded scroll comparison must include content text.');
      const displayed = view().getFloat32(scroller + 708, true);
      assert(Math.abs(Number(output[1]) - displayed) < 0.0002,
        `physical scroll offset scale=${scale} wheel=${wheel}: ${output[1]} vs ${displayed}`);
      if (wheel !== 0) assert(displayed > 0);
      assert.equal(get(config), 1);
      const bars = scrollbarStrokes(commands);
      const referenceBars = scrollbarStrokes(referenceFrame.commands);
      assert.equal(bars.length, 1);
      assert.equal(referenceBars.length, 1);
      for (const property of ['transform', 'start', 'end']) {
        for (const [index, value] of bars[0][property].entries())
          assert(Math.abs(value - referenceBars[0][property][index]) < 0.0002,
            `scrollbar ${property} scale=${scale} wheel=${wheel}: ` +
              `${JSON.stringify(bars[0])} vs ${JSON.stringify(referenceBars[0])}`);
      }
      assert.equal(bars[0].width, referenceBars[0].width);
      assert.equal(bars[0].cap, referenceBars[0].cap);
      assert.equal(bars[0].alpha, referenceBars[0].alpha);
    }
  } finally { await fs.rm(temporary, { recursive: true, force: true }); }
});
