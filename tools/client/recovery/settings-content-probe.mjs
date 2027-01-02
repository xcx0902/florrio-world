import assert from 'node:assert/strict';
import fs from 'node:fs/promises';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

import { BUILD, ORIGINAL_SHA, JS_SHA, sha256 } from './fixture.mjs';
import { addFunctionExports, sections } from './original-runner.mjs';
import { Reader } from './wasm-inventory.mjs';
import { makeWorld } from './world-probe.mjs';
import { decodeCanvasCommands } from './canvas-commands.mjs';
import { normalizeHomeReadyCommands } from './home-ready-composite-probe.mjs';

const root = fileURLToPath(new URL('../../../', import.meta.url));
const contentRoots = [5745224, 5752032, 5757504, 5767984];
const contentGuards = [5752024, 5757496, 5767976, 5773944];

function leb(value) {
  const output = [];
  do {
    const next = value % 128;
    value = Math.floor(value / 128);
    output.push(next | (value ? 128 : 0));
  } while (value);
  return Buffer.from(output);
}

function appendSettingsConstructor(wasm, observationExports, completeDropdowns) {
  const inventory = sections(wasm);
  const functions = inventory.find(item => item.id === 3);
  const code = inventory.find(item => item.id === 10);
  assert(functions && code);
  const functionReader = new Reader(wasm, functions.payload, functions.end);
  const count = functionReader.unsigned(), functionEntries = functionReader.offset;
  const codeReader = new Reader(wasm, code.payload, code.end);
  assert.equal(codeReader.unsigned(), count);
  const bodiesBegin = codeReader.offset, bodyHashes = [];
  let locals;
  for (let index = 0; index < count; ++index) {
    const length = codeReader.unsigned(), start = codeReader.offset;
    codeReader.take(length);
    bodyHashes.push(sha256(wasm.subarray(start, start + length)));
    if (index + 362 === 3969) {
      assert.equal(start, 3781379);
      assert.equal(start + length, 4363339);
      const reader = new Reader(wasm, start, start + length);
      assert.deepEqual(reader.vector(item => [item.unsigned(), item.byte()]),
        [[246, 0x7f], [36, 0x7d], [9, 0x7c], [3, 0x7e]]);
      locals = wasm.subarray(start, reader.offset);
    }
  }
  codeReader.done();
  assert(locals);
  const regions = [
    { role: 'stack-allocation', begin: 0x3bb7c6, end: 0x3bb7d1 },
    { role: 'dropdown-initialization-and-storage', begin: 0x3bb863, end: 0x3bc142 },
    { role: 'four-content-constructors', begin: 0x3bcda8, end: 0x3c8f6c },
    { role: 'descriptors-and-wrapper', begin: 0x3c8f8f, end: 0x3c9328 },
  ];
  if (completeDropdowns)
    regions.splice(2, 0, {
      role: 'dropdown-style-quality-and-language', begin: 0x3bc1de, end: 0x3bcbc0,
    });
  const instructions = regions.map(region => wasm.subarray(region.begin, region.end));
  assert.equal(instructions[0].toString('hex'), '23004180e2026b22142400');
  // The appended analysis entry restores only its own stack allocation.
  const epilogue = Buffer.concat([
    Buffer.from([0x20, 20, 0x41]), leb(45312), Buffer.from([0x6a, 0x24, 0, 0x0b]),
  ]);
  const body = Buffer.concat([locals, ...instructions, epilogue]);
  const replacements = new Map([
    [3, Buffer.concat([leb(count + 1),
      wasm.subarray(functionEntries, functions.end), leb(36)])],
    [10, Buffer.concat([leb(count + 1), wasm.subarray(bodiesBegin, code.end),
      leb(body.length), body])],
  ]);
  const appended = Buffer.concat([wasm.subarray(0, 8), ...inventory.map(item => {
    const payload = replacements.get(item.id);
    return payload ? Buffer.concat([Buffer.from([item.id]), leb(payload.length), payload])
      : wasm.subarray(item.start, item.end);
  })]);
  const patched = addFunctionExports(appended, {
    observe_settingsConstruct: 362 + count,
    observe_headerCopy: 842,
    observe_headerDraw: 3790,
    observe_headerMeasure: 3791,
    observe_wrapperDraw: 3800,
    observe_wrapperMeasure: 3801,
    observe_gameDraw: 3692,
    observe_gameMeasure: 3693,
    observe_graphicsDraw: 3698,
    observe_graphicsMeasure: 3699,
    observe_controlsDraw: 3704,
    observe_controlsMeasure: 3705,
    observe_creditsDraw: 3710,
    observe_creditsMeasure: 3711,
    observe_creditsContentMeasure: 2033,
    observe_plainCheckboxWithGap: 950,
    observe_scrollUpdate: 641,
    observe_scrollbars: 639,
    observe_rectangle: 418,
    observe_textWidth: 389,
    observe_constructWorld: 1514,
    observe_consumeWorld: 1568,
    ...observationExports,
  });
  const after = sections(patched.bytes);
  const preservedSections = inventory.filter(item => ![3, 7, 10].includes(item.id))
    .map(item => {
      const next = after.find(candidate => candidate.id === item.id);
      const digest = sha256(wasm.subarray(item.start, item.end));
      assert.equal(sha256(patched.bytes.subarray(next.start, next.end)), digest);
      return { section: item.id, sha256: digest };
    });
  const nextCode = after.find(item => item.id === 10);
  const reader = new Reader(patched.bytes, nextCode.payload, nextCode.end);
  assert.equal(reader.unsigned(), count + 1);
  for (const expected of bodyHashes)
    assert.equal(sha256(reader.take(reader.unsigned())), expected);
  return { bytes: patched.bytes, transformation: {
    kind: 'append-original-settings-constructor-regions-and-test-exports',
    originalFunctionBodiesUnchanged: true, originalBodyCount: count,
    originalBodyIdentitiesSha256: sha256(Buffer.from(bodyHashes.join('\n'))),
    constructor: {
      function: 3969, parameterType: 36, stackAllocation: 45312,
      regions: regions.map((region, index) => ({
        ...region, instructionsSha256: sha256(instructions[index]),
      })),
      epilogueHex: epilogue.toString('hex'), bodySha256: sha256(body),
    },
    instrumentedSha256: sha256(patched.bytes), preservedSections,
    exports: patched.transformation.exports,
  } };
}

export async function openSettingsContentOriginal({
  initialTouch = false, textWidthFactor = 0.5, observationExports = {},
  hostImport: observationHostImport, completeDropdowns = false,
} = {}) {
  const [wasm, js] = await Promise.all([
    fs.readFile(path.join(root, 'reference/52618cae/client.wasm')),
    fs.readFile(path.join(root, 'reference/52618cae/client.js')),
  ]);
  assert.equal(sha256(wasm), ORIGINAL_SHA);
  assert.equal(sha256(js), JS_SHA);
  const patched = appendSettingsConstructor(wasm, observationExports, completeDropdowns);
  const measurements = [];
  const state = await makeWorld(await WebAssembly.compile(patched.bytes), {
    hostImport(request) {
      const { module, name, args, exports } = request;
      if (module === 'a' && name === 'c' && args[0] === 4614462) {
        const view = new DataView(exports.Nf.buffer), descriptor = args[2];
        const fontSize = view.getFloat64(descriptor, true);
        const pointer = view.getUint32(descriptor + 8, true);
        const length = view.getUint32(descriptor + 12, true);
        const text = Buffer.from(new Uint8Array(exports.Nf.buffer, pointer, length))
          .toString('utf8');
        const width = [...text].length * fontSize * textWidthFactor;
        measurements.push({ text, fontSize, width });
        return width;
      }
      return observationHostImport?.(request);
    },
  });
  const { e, alloc, get, put, view } = state;
  const bytes = new Uint8Array(e.Nf.buffer);
  const number = (at, value) => view().setFloat32(at, value, true);
  const floats = (at, count) => Array.from({ length: count }, (_, index) =>
    view().getFloat32(at + index * 4, true));
  const initializeContext = (at, surface) => {
    bytes.fill(0, at, at + 240);
    for (const offset of [0, 12, 104, 116]) number(at + offset, 1);
    bytes[at + 48] = 1;
    view().setFloat64(at + 168, 1, true);
    put(at + 228, surface);
  };
  for (const at of [4649505, 4649482, 6244104, 5775561]) bytes[at] = 1;
  if (completeDropdowns) {
    bytes[6245124] = 1;
    bytes[6245088] = 2;
  }
  bytes[5775560] = Number(initialTouch);
  initializeContext(6243872, 9);
  e.observe_settingsConstruct(0, 0, 0, 0, 0);
  for (const guard of [...contentGuards, 5773968])
    assert.equal(bytes[guard], 1, `Original Settings constructor guard ${guard}`);
  const output = 5773952, owner = get(output + 12), logical = get(output + 8);
  assert.equal(logical, owner + 12);
  const header = get(owner + 100), wrapper = get(owner + 112);
  const context = alloc(240), constraints = alloc(64), measured = alloc(24);
  const plainRow = alloc(896), plainGapCache = alloc(112), plainOutput = alloc(24);
  const textMetrics = at => ({
    measuredWidth: e.observe_textWidth(at),
    fontSize: view().getFloat32(at + 44, true),
    outlineRatio: view().getFloat32(at + 40, true),
  });
  const contentDependencies = () => {
    const game = contentRoots[0] + 24, graphics = contentRoots[1] + 24;
    const controls = contentRoots[2] + 24 + 8;
    return {
      checkboxText: [
        [6, game + 472 + 668], [8, game + 1360 + 668],
        [11, game + 2248 + 668], [3, game + 3136 + 668],
        [7, graphics + 224 + 668], [13, graphics + 1112 + 668],
        [19, graphics + 2000 + 668],
        [23, controls + 8 + 668], [22, controls + 1024 + 668],
        [21, controls + 2040 + 668], [20, controls + 2928 + 668],
        [12, controls + 4016 + 668], [16, controls + 5024 + 668],
        [17, controls + 5912 + 668], [18, controls + 7468],
      ].map(([field, at]) => ({ field, ...textMetrics(at) })),
      autoSaveHelp: textMetrics(controls + 7468 + 48),
    };
  };
  const measurePlainCheckbox = ({
    limits = [0, 0, 400, 600], measuredWidth = 128, fontSize = 16,
    outlineRatio = 0.12,
  } = {}) => {
    bytes.fill(0, plainRow, plainRow + 896);
    bytes.fill(0, plainGapCache, plainGapCache + 112);
    number(plainRow + 668, measuredWidth);
    bytes[plainRow + 672] = 1;
    number(plainRow + 708, outlineRatio);
    number(plainRow + 712, fontSize);
    limits.forEach((value, index) => number(constraints + index * 4, value));
    e.observe_plainCheckboxWithGap(
      plainOutput, plainGapCache, plainRow, constraints,
    );
    return {
      limits, measuredWidth, fontSize, outlineRatio,
      size: floats(plainRow + 728, 6),
      withGap: floats(plainOutput, 6),
      labelConstraints: floats(plainRow + 832, 4),
      label: floats(plainRow + 848, 2),
    };
  };
  const measure = ({
    touch = false, observedTouch = false, storedDesktop = true, touchDevices = 0,
    selected = 0, limits = [640, 608, 640, 608], clip = [-10000, -10000, 20000, 20000],
    target = 'wrapper', render = false, elapsed = 16,
    transform = [1, 0, 0, 1, 0, 0], pixels = [0, 0],
  } = {}) => {
    assert(Number.isInteger(selected) && selected >= 0 && selected < 4);
    bytes[5775561] = 1;
    bytes[5775560] = Number(touch);
    bytes[5775536] = Number(observedTouch);
    bytes[5775537] = Number(storedDesktop);
    put(6568132, touchDevices);
    put(logical + 32, selected);
    put(logical + 36, selected);
    e.observe_headerCopy(logical + 40, get(owner + 36) + selected * 32);
    initializeContext(context, 77);
    transform.forEach((value, index) => number(context + index * 4, value));
    pixels.forEach((value, index) => put(context + 220 + index * 4, value));
    limits.forEach((value, index) => number(constraints + index * 4, value));
    view().setFloat64(constraints + 16, elapsed, true);
    put(constraints + 24, context);
    [...clip, 0, 0].forEach((value, index) =>
      number(constraints + 28 + index * 4, value));
    const beforeMeasurements = measurements.length, beforeImports = state.calls.length;
    const node = target === 'wrapper' ? wrapper
      : target === 'header' ? header : contentRoots[selected];
    const table = get(node);
    e.yg.get(get(table + 16))(node);
    e.yg.get(get(table + 8))(measured, node, constraints);
    put(4648944, 0);
    if (render) e.yg.get(get(table + 12))(node, constraints);
    const raw = Buffer.from(bytes.slice(get(4648952),
      get(4648952) + get(4648944)));
    const commands = decodeCanvasCommands(raw).map(command => ({
      opcode: command.opcode, operands: command.operands.map(operand => operand.value),
    }));
    return {
      touch, observedTouch, storedDesktop, touchDevices, selected, limits, clip,
      target, render, elapsed, transform, pixels,
      measured: floats(measured, 6),
      commands, commandsHex: raw.toString('hex'), commandsSha256: sha256(raw),
      drawCommands: normalizeHomeReadyCommands(commands),
      measurements: measurements.slice(beforeMeasurements),
      imports: state.calls.slice(beforeImports),
      headerLayout: floats(header + 768, 46),
      wrapperLayout: floats(wrapper + 664, 64),
      outerMetrics: {
        reservedHeader: floats(wrapper + 668, 2),
        contentFloor: floats(wrapper + 688, 2),
        selectedContent: floats(wrapper + 708, 6),
        adaptedContent: floats(wrapper + 732, 6),
        size: floats(wrapper + 792, 6),
        remainingConstraints: floats(wrapper + 856, 4),
        paddedContent: floats(wrapper + 872, 6),
      },
      contentMetrics: selected < 3 ? (() => {
        const root = contentRoots[selected], inner = root + 24;
        const raw = selected === 0 ? inner + 4032
          : selected === 1 ? inner + 2896 : inner + 8 + 7856;
        const count = selected === 0 ? 13 : selected === 1 ? 8 : 9;
        const cells = Array.from({ length: count }, (_, index) => ({
          constraints: floats(raw + 24 + index * 40, 4),
          size: floats(raw + 40 + index * 40, 6),
        }));
        return { rawSize: floats(raw, 6), cells };
      })() : null,
    };
  };
  return { measure, measurePlainCheckbox, contentDependencies,
    state, owner, logical, header, wrapper, contentRoots,
    transformation: patched.transformation, measurements, imports: state.calls };
}

export async function probeSettingsContent() {
  const original = await openSettingsContentOriginal(), observations = [];
  for (const touch of [false, true]) {
    for (const limits of [[0, 0, 640, 608], [640, 608, 640, 608],
      [0, 0, 844, 390], [0, 0, 100, 20]]) {
      for (const selected of [0, 1, 2, 3]) {
        for (const target of ['content', 'wrapper'])
          observations.push(original.measure({ touch, limits, selected, target }));
      }
    }
  }
  return {
    schema: 'client.settings-content-original/1',
    build: BUILD, originalSha256: ORIGINAL_SHA, jsSha256: JS_SHA,
    transformation: original.transformation,
    driverSha256: sha256(await fs.readFile(fileURLToPath(import.meta.url))),
    fixture: {
      construction: 'retained original Settings constructor regions',
      textMetric: 'half-font-size-per-codepoint', frameDelta: 16,
    },
    observations, imports: original.imports, measurements: original.measurements,
    result: 'bounded-original-observed',
    limitations: [
      'The original constructor regions run outside the natural Settings frame.',
      'Local dropdown storage and input-mode values are controlled fixture inputs.',
      'Text width is a declared host metric, not browser font acceptance.',
      'The measurement matrix alone does not establish candidate rendering or input.',
      'No Ready action, gameplay entry or live server operation is invoked.',
    ],
  };
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  assert.equal(process.argv.length, 4, 'Expected --out <new-file>');
  assert.equal(process.argv[2], '--out');
  const report = await probeSettingsContent(), output = path.resolve(process.argv[3]);
  await fs.mkdir(path.dirname(output), { recursive: true });
  await fs.writeFile(output, `${JSON.stringify(report, null, 2)}\n`, { flag: 'wx' });
  console.log(`Observed ${report.observations.length} original Settings content measurements.`);
}
