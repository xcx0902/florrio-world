import assert from 'node:assert/strict';
import { spawn, spawnSync } from 'node:child_process';
import fs from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import { createInterface } from 'node:readline';
import { pathToFileURL } from 'node:url';
import { after, before, test } from 'node:test';
import { buildCandidate } from '../../tools/client/recovery/build.mjs';
import { decodeCanvasCommands } from '../../tools/client/recovery/canvas-commands.mjs';
import { createOAuth2BrowserEffects } from '../../client/host/oauth2_browser_effects.mjs';
import { openHomeFloatingPetalsOriginal } from '../../tools/client/recovery/home-floating-petals-probe.mjs';

const root = path.resolve(import.meta.dirname, '../..');
const stage = { choices: 0, connecting: 1, loggingIn: 2, nickname: 3,
  loading: 5, passkey: 6, ready: 7 };
const configurations = {};
let temporary;
let fixtureBinary;

before(async () => {
  temporary = await fs.mkdtemp(path.join(os.tmpdir(), 'florr-browser-owner-'));
  fixtureBinary = path.join(temporary, 'wire-fixture');
  const compiled = spawnSync('c++', ['-std=c++20', '-Wall', '-Wextra', '-Werror',
    '-Iclient', 'tests/client/home-browser-wire-fixture.cpp',
    'client/net/settings_profile.cpp', 'client/net/packet_reader.cpp',
    'client/net/packet_writer.cpp', '-o', fixtureBinary],
  { cwd: root, encoding: 'utf8' });
  assert.equal(compiled.status, 0, compiled.stdout + compiled.stderr);
  for (const config of ['diagnostic', 'release']) {
    const supplied = process.env[`CLIENT_BROWSER_${config.toUpperCase()}_DIRECTORY`];
    const directory = supplied ?? path.join(temporary, config);
    if (!supplied) await buildCandidate({ config, runtime: 'browser', out: directory });
    const create = (await import(pathToFileURL(path.join(directory, 'client.mjs')).href)).default;
    configurations[config] = await create({
      wasmBinary: await fs.readFile(path.join(directory, 'client.wasm')),
    });
  }
});

after(async () => {
  if (temporary) await fs.rm(temporary, { recursive: true, force: true });
});

function wireFixture() {
  const child = spawn(fixtureBinary, [], { stdio: ['pipe', 'pipe', 'inherit'] });
  const lines = createInterface({ input: child.stdout });
  const pending = [];
  lines.on('line', line => pending.shift()?.resolve(JSON.parse(line)));
  child.on('error', error => {
    for (const request of pending.splice(0)) request.reject(error);
  });
  const exited = new Promise(resolve => child.once('exit', resolve));
  return {
    call(command) {
      return new Promise((resolve, reject) => {
        pending.push({ resolve, reject });
        child.stdin.write(`${command}\n`);
      }).then(result => {
        assert.equal(result.error, undefined, command);
        return result;
      });
    },
    async close() {
      child.stdin.end();
      await exited;
      lines.close();
    },
  };
}

function application(runtime, beforeStart = () => {}, flush = () => {}) {
  const outgoing = [];
  const app = runtime.createHomeApplication(flush);
  assert(app.setTextHost((text, size) => text.length * size * 0.5, () => undefined));
  assert(app.setNetworkHost(bytes => { outgoing.push(bytes.slice()); return true; }));
  assert(app.setNetworkSocketHost(() => true, () => true));
  app.configureBrowser('en-US', false, false, true);
  beforeStart(app);
  if (!app.snapshot().settingsPreferencesInitialized) {
    assert(app.setSettingsPreferencesHost(
      () => false, () => null, () => {}, () => {}, () => {}));
  }
  app.resize(1280, 720, runtime.UiDevice.desktop);
  assert(app.start(0, 0));
  return { app, outgoing };
}

function nicknameHost(app) {
  const state = {
    present: false, value: '', focused: false, placements: [], writes: [],
    creations: 0, removals: 0, anchor: 0, focus: 0,
  };
  assert(app.setNicknameInputHost(
    layout => {
      if (!state.present) {
        state.value = layout.initialValue;
        ++state.creations;
      }
      state.present = true;
      state.placements.push(layout);
      state.focused = layout.focused;
    },
    previous => state.present && state.value !== previous
      ? { value: state.value } : undefined,
    () => {
      state.present = state.focused = false;
      ++state.removals;
    },
    value => {
      state.value = value;
      state.writes.push(value);
    },
    () => state.present ? { anchor: state.anchor, focus: state.focus } : undefined,
    (anchor, focus) => { state.anchor = anchor; state.focus = focus; },
    () => { state.focused = true; app.nicknameInputFocus(); },
    () => { state.focused = false; }));
  return state;
}

function selectGuest(app) {
  const state = app.snapshot();
  const top = (state.logicalHeight - state.titleFontSize * 1.4 -
    (20 + state.loginHeight) - 60) / 2;
  const x = state.pixelWidth / 2;
  const y = (top + state.titleFontSize * 1.4 + 20 + 22.5) * state.scale;
  app.pointer(x, y, true, true, false, false);
  assert(app.frame(16));
  app.pointer(x, y, false, false, true, false);
  assert(app.frame(32));
  assert.equal(app.snapshot().guestSelected, true);
}

function selectPasskey(app) {
  const state = app.snapshot();
  const top = (state.logicalHeight - state.titleFontSize * 1.4 -
    (20 + state.loginHeight) - 60) / 2;
  const x = state.pixelWidth / 2;
  const y = (top + state.titleFontSize * 1.4 + 20 + 65 + 22.5) * state.scale;
  app.pointer(x, y, true, true, false, false);
  assert(app.frame(16));
  app.pointer(x, y, false, false, true, false);
  assert(app.frame(32));
  assert.equal(app.snapshot().passkeyMode, 1);
}

function passkeyHost(app) {
  const state = { get: [], create: [], effects: [] };
  assert(app.setPasskeyHost(
    request => state.create.push(request),
    request => state.get.push(request),
    () => state.effects.push(['prevent']),
    details => state.effects.push(['details', details]),
    credential => state.effects.push(['unknown', [...credential]]),
    () => state.effects.push(['clear'])));
  return state;
}

function oauth2Host(app, {
  provider = 'discord', code = 'fixture-code',
  storedState = 'fixture-state', queryState = storedState,
} = {}) {
  const events = [];
  const storage = new Map([['cp6_oauth2_state', storedState]]);
  assert(app.setSettingsPreferencesHost(
    () => true,
    key => {
      if (key !== 'changelog') events.push(['read', key]);
      return storage.get(key) ?? null;
    },
    (key, value) => {
      if (key !== 'changelog') events.push(['write', key]);
      storage.set(key, value);
    },
    key => {
      if (key !== 'changelog') events.push(['remove', key]);
      storage.delete(key);
    },
    () => {}));
  assert(app.setOAuth2Host(
    key => {
      events.push(['query', key]);
      return key === 'state' ? queryState : code;
    },
    url => {
      events.push(['contains', url]);
      return new URL(url).searchParams.get('oauth2') === provider;
    },
    () => events.push(['cleanup']),
    encodeURIComponent,
    () => assert.fail('Startup must not navigate to a provider')));
  return { events, storage };
}

function providerNavigationHost(app, {
  entropy = true, oauth = true, navigate = () => {},
} = {}) {
  const events = [];
  const storage = new Map([['unrelated-preference', 'retained']]);
  assert(app.setSettingsPreferencesHost(
    () => true, key => storage.get(key) ?? null,
    (key, value) => {
      if (key === 'cp6_oauth2_state') events.push(['write', key, value]);
      storage.set(key, value);
    },
    key => storage.delete(key), () => {}));
  if (entropy) assert(app.setOAuth2StateHost(() => {
    events.push(['entropy']);
    return 12345;
  }));
  if (oauth) assert(app.setOAuth2Host(
    () => null, () => false, () => assert.fail('No callback to clean up'),
    value => { events.push(['encode', value]); return encodeURIComponent(value); },
    url => {
      assert.equal(new URL(url).searchParams.get('state'),
        storage.get('cp6_oauth2_state'), 'Storage must precede navigation');
      events.push(['navigate', url]);
      navigate(url);
    }));
  return { events, storage };
}

function textCommands(bytes, rectangles = []) {
  const labels = new Map();
  let matrix = [1, 0, 0, 1, 0, 0], size = 16, align = 0, fill;
  const stack = [];
  for (const command of decodeCanvasCommands(bytes)) {
    const values = command.operands.map(operand => operand.value);
    if (values[0] !== 0) continue;
    if (command.opcode === 3) stack.push({ matrix, size, align, fill });
    if (command.opcode === 4) ({ matrix, size, align, fill } = stack.pop());
    if (command.opcode === 5) matrix = [1, 0, 0, 1, 0, 0];
    if (command.opcode === 6) matrix = values.slice(1);
    if (command.opcode === 21) fill = values.slice(1);
    if (command.opcode === 42) size = values[1];
    if (command.opcode === 43) align = values[1];
    const [a, b, c, d, x, y] = matrix;
    if (command.opcode === 16) {
      const [, left, top, width, height] = values;
      rectangles.push({ x: x + a * left + c * top,
        y: y + b * left + d * top,
        width: a * width, height: d * height, fill });
    }
    if (command.opcode !== 40) continue;
    const [, left, top, text] = values;
    const centerX = left + (align === 1 ? 0 : align === 2 ? -1 : 1) *
      text.length * size * 0.25;
    const centerY = top - size * 0.5;
    labels.set(text, { x: x + a * centerX + c * centerY,
      y: y + b * centerX + d * centerY, size });
  }
  return labels;
}

function assertionFixture() {
  return {
    clientData: Buffer.from('fixture-client-data'),
    authenticatorData: Uint8Array.of(0, 128, 255),
    signature: Uint8Array.of(255, 1),
    userHandle: Buffer.from('fixture-handle'),
    credentialId: Uint8Array.of(2, 3, 4),
  };
}

async function deliver(app, wire, command) {
  const { frame } = await wire.call(command);
  return app.socketMessage(Buffer.from(frame, 'hex'));
}

async function drain(outgoing, wire) {
  const decoded = [];
  for (const bytes of outgoing.splice(0)) {
    decoded.push(await wire.call(`receive ${Buffer.from(bytes).toString('hex')}`));
  }
  return decoded;
}

for (const config of ['diagnostic', 'release']) {
  test(`${config} socket open and account replacement share native storage`, async () => {
    const storage = new Map();
    const writes = [];
    const reads = [];
    const gateEvents = [];
    let present = true;
    let ready = false;
    const { app, outgoing } = application(configurations[config], value => {
      assert(value.setSettingsPreferencesHost(
        () => true,
        key => {
          reads.push(key);
          return storage.get(key) ?? null;
        },
        (key, data) => {
          writes.push([key, data]);
          storage.set(key, data);
        },
        key => storage.delete(key), () => {}));
      assert(value.setNetworkSocketHost(
        () => { gateEvents.push('present'); return present; },
        () => {
          gateEvents.push('ready');
          assert.equal(value.snapshot().socketPhase, 1);
          return ready;
        }));
    });
    const wire = wireFixture();
    const build = '52618caec8c835bda88ce34c17aa6214ef3f7f84';
    const hello = token => Buffer.from(`0${build}\0${token}\0${build}\0`);
    const tokenWrites = () => writes.filter(([key]) => key === 'cp6_player_id');
    try {
      app.beginNativeSession('unused-preflight-token', '');
      storage.set('cp6_player_id', 'at-physical-open');
      assert.equal(app.socketOpened(), false);
      assert.equal(app.snapshot().socketPhase, 2);
      assert.deepEqual(gateEvents, ['present', 'ready']);
      assert.deepEqual(outgoing, []);

      app.reconnectNativeSession();
      ready = true;
      assert(app.socketOpened());
      assert.deepEqual(Buffer.from(outgoing.shift()), hello('at-physical-open'));
      assert.equal(reads.filter(key => key === 'cp6_player_id').length, 1);
      assert.equal(await deliver(app, wire, 'command 7 1 5b7265706c6163656400'), 0);
      assert.deepEqual(tokenWrites(), [['cp6_player_id', 'replaced']]);
      assert.equal(await deliver(app, wire, 'command 7 1 5b69676e6f72656400'), 0);
      assert.deepEqual(tokenWrites(), [['cp6_player_id', 'replaced']]);
      assert.equal(await deliver(app, wire, 'command 7 2 5b756e7465726d696e61746564'), 0);
      assert.deepEqual(tokenWrites(),
        [['cp6_player_id', 'replaced'], ['cp6_player_id', 'unterminated']]);
      outgoing.length = 0;

      app.beginNativeSession('ignored-again', '');
      assert(app.socketOpened());
      assert.deepEqual(Buffer.from(outgoing.shift()), hello('unterminated'));
      gateEvents.length = 0;
      present = false;
      app.reconnectNativeSession();
      assert.equal(app.socketOpened(), false);
      assert.equal(app.snapshot().socketPhase, 2);
      assert.deepEqual(gateEvents, ['present']);

      present = ready = true;
      const readsBeforeResume = reads.length;
      app.beginNativeSession('', 'resume-token');
      assert(app.socketOpened());
      await wire.call('reset');
      const resume = await drain(outgoing, wire);
      assert.equal(resume.length, 1);
      assert.equal(resume[0].opcode, 49);
      assert.equal(reads.length, readsBeforeResume);
    } finally {
      app.dispose();
      app.delete();
      await wire.close();
    }
  });

  test(`${config} homepage owns the original floating-petal sequence in logical viewport coordinates`, async () => {
    const original = await openHomeFloatingPetalsOriginal();
    const runtime = configurations[config];
    const layouts = [
      { width: 1280, height: 720, device: 'desktop' },
      { width: 2560, height: 1440, device: 'desktop' },
      { width: 2532, height: 1170, device: 'phone' },
    ];
    const inventories = [
      null,
      [{ type: 1, rarity: 0, count: 5 }, { type: 5, rarity: 0, count: 1 }],
      [{ type: 5, rarity: 9, count: 0xffffffff }],
      [{ type: 17, rarity: 0, count: 0xffffffff }],
      ...[2, 7, 10, 12].map(type => [{ type, rarity: 9, count: 0xffffffff }]),
      [1, 2, 5, 7, 10, 12].map(type => ({ type, rarity: 3, count: 100000000 })),
    ];
    for (const seed of [1, 42]) {
      for (const layout of layouts) {
        for (const inventory of inventories) {
          const wire = wireFixture();
          let now = 0, entropyReads = 0, commands = [];
          const { app, outgoing } = application(runtime, value => {
            assert(value.setHomeRandomHost(() => { ++entropyReads; return seed; }));
            assert(value.setClockHost(() => now + 1000, false));
          }, bytes => {
            commands = decodeCanvasCommands(bytes).map(command => ({
              opcode: command.opcode,
              operands: command.operands.map(operand => operand.value),
            }));
          });
          try {
            assert.equal(app.snapshot().floatingPetalRandomInitialized, false);
            assert.equal(entropyReads, 0);
            app.resize(layout.width, layout.height, runtime.UiDevice[layout.device]);
            if (inventory) {
              app.beginNativeSession('', '');
              assert(app.socketOpened());
              await drain(outgoing, wire);
              const fields = inventory.flatMap(item => [item.type, item.rarity, item.count]);
              assert.equal(await deliver(app, wire,
                `inventory 7 1 ${inventory.length} ${fields.join(' ')}`), 0);
            }
            original.reset({ seed, profilePresent: Boolean(inventory),
              inventory: inventory ?? [] });
            for (const delta of [0, 16, 484, 0, 1, 999, 16, 3000, 16, 10000, 16, 100000]) {
              now += delta;
              assert(app.frame(now));
              const state = app.snapshot();
              const expected = original.frame({
                now: now + 1000, delta, width: state.logicalWidth,
                height: state.logicalHeight,
                transform: [state.scale, 0, 0, state.scale, 0, 0],
              });
              assert.equal(state.floatingPetalCount, expected.petals.length);
              assert.equal(state.floatingPetalRandomState,
                state.floatingPetalRandomInitialized ? expected.randomState : 1);
              assert.equal(state.floatingPetalsRendered, true);
              assert.equal(state.floatingPetalRendererReady, true);
              assert.equal(state.floatingPetalMissingType, null);
              if (!expected.commands.length) continue;
              const radius = expected.commands.find(command => command.opcode === 31)
                .operands[3];
              const firstArc = commands.findIndex(command =>
                command.opcode === 31 && command.operands[3] === radius);
              assert(firstArc >= 3, 'Original circle drawing is absent');
              const start = firstArc - 3;
              assert.deepEqual(commands.slice(start, start + expected.commands.length),
                expected.commands.map(command => ({
                  ...command, operands: [0, ...command.operands.slice(1)],
                })));
              assert(commands.slice(0, start).some(command =>
                command.opcode === 36), 'Grass must precede floating petals');
              assert(commands.slice(start + expected.commands.length).some(command =>
                command.opcode === 40 && command.operands[3] === 'florr.io'),
              'Title must follow floating petals');
            }
            assert.equal(entropyReads, 1);
            assert.equal(app.setHomeRandomHost(() => 2), false);
          } finally {
            app.dispose();
            assert.equal(app.snapshot().floatingPetalCount, 0);
            assert.equal(app.snapshot().floatingPetalsRendered, false);
            app.delete();
            await wire.close();
          }
        }
      }
    }
  });

  test(`${config} unsupported inventory preserves floating-petal state without replacing its probability pool`, async () => {
    const wire = wireFixture();
    const { app, outgoing } = application(configurations[config], value => {
      assert(value.setHomeRandomHost(() => 42));
    });
    try {
      assert(app.frame(16));
      const before = app.snapshot();
      app.beginNativeSession('', '');
      assert(app.socketOpened());
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'inventory 7 1 1 3 3 100'), 0);
      assert(app.frame(32));
      const unsupported = app.snapshot();
      assert.equal(unsupported.floatingPetalRendererReady, false);
      assert.equal(unsupported.floatingPetalsRendered, false);
      assert.equal(unsupported.floatingPetalMissingType, 3);
      assert.equal(unsupported.floatingPetalMissingRarity, 3);
      for (const key of ['floatingPetalCount', 'floatingPetalSpawnTimer',
        'floatingPetalRandomState']) {
        assert.equal(unsupported[key], before[key], key);
      }
      assert.equal(await deliver(app, wire, 'inventory 7 2 0'), 0);
      assert(app.frame(48));
      assert.equal(app.snapshot().floatingPetalsRendered, true);
      assert.equal(app.snapshot().floatingPetalMissingType, null);
    } finally {
      app.dispose();
      app.delete();
      await wire.close();
    }
  });

  test(`${config} title touch contacts activate only their independently retained targets`, () => {
    const runtime = configurations[config];
    let labels;
    const { app, outgoing } = application(runtime, () => {},
      bytes => { labels = textCommands(bytes); });
    let now = 0;
    const frame = () => assert(app.frame(now += 16));
    const touch = (phase, id, point) => {
      const state = app.snapshot();
      app.touch(runtime.TouchPhase[phase], id,
        point.x / state.pixelWidth, point.y / state.pixelHeight);
      frame();
    };
    try {
      frame();
      assert.equal(app.snapshot().touchDeviceRegistered, false);
      app.registerTouchDevice();
      assert.equal(app.snapshot().touchDeviceRegistered, true);
      assert.equal(app.snapshot().touchObserved, false);
      const guest = labels.get('Play as guest');
      const discord = labels.get('Sign in with Discord');
      assert(guest && discord);
      touch('begin', -2147483648, guest);
      assert.equal(app.snapshot().activeTouchContacts, 1);
      assert.equal(app.snapshot().guestSelected, false);
      assert.equal(app.snapshot().touchObserved, true);
      touch('end', -2147483648, discord);
      assert.equal(app.snapshot().loginAction, 0);
      assert.equal(app.snapshot().activeTouchContacts, 0);

      touch('begin', 1, guest);
      app.blur();
      assert.equal(app.snapshot().activeTouchContacts, 1);
      touch('end', 1, discord);
      assert.equal(app.snapshot().guestSelected, false);
      touch('begin', 2, guest);
      touch('begin', 3, guest);
      assert.equal(app.snapshot().activeTouchContacts, 2);
      touch('end', 2, discord);
      assert.equal(app.snapshot().guestSelected, false);
      assert.equal(app.snapshot().activeTouchContacts, 1);
      touch('move', 3, { x: 0, y: 0 });
      touch('move', 3, guest);
      touch('end', 3, guest);
      assert.equal(app.snapshot().guestSelected, true);
      assert.equal(app.snapshot().activeTouchContacts, 0);
      assert.deepEqual(outgoing, []);
    } finally {
      app.dispose();
      app.delete();
    }
  });

  test(`${config} touch releases reach toolbar, Changelog close, Settings tabs and checkbox`, async () => {
    const runtime = configurations[config], wire = wireFixture();
    let labels;
    const { app, outgoing } = application(runtime, () => {}, bytes => {
      labels = textCommands(bytes);
    });
    let now = 32;
    const frame = () => assert(app.frame(now += 16));
    const settle = () => { for (let count = 0; count < 80; ++count) frame(); };
    const touch = (phase, point) => {
      const state = app.snapshot();
      app.touch(runtime.TouchPhase[phase], 9,
        point.x / state.pixelWidth, point.y / state.pixelHeight);
      frame();
    };
    const tap = point => {
      assert(point, 'Missing rendered target');
      touch('begin', point);
      touch('end', point);
    };
    try {
      selectGuest(app);
      app.beginNativeSession('', '');
      assert(app.socketOpened());
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'profile 7 1 0 0 0'), 0);
      assert.equal(await deliver(app, wire, 'settings 7 2 1 1'), 0);
      await drain(outgoing, wire);
      settle();
      const scale = app.snapshot().scale;
      const changelog = { x: 137.5 * scale, y: 32.5 * scale };
      touch('begin', changelog);
      assert.equal(app.snapshot().page, 0);
      touch('end', changelog);
      assert.equal(app.snapshot().page, 3);
      settle();
      tap({ x: (10 + 461.07 + 12.5) * scale,
        y: (65 + 13.1 + 12.5) * scale });
      assert.equal(app.snapshot().page, 0);
      settle();
      tap({ x: 27.5 * scale, y: 32.5 * scale });
      settle();
      assert.equal(app.snapshot().settingsPageRendered, true);
      tap(labels.get('Graphics'));
      frame();
      assert.equal(app.snapshot().settingsTab, 1);
      tap(labels.get('Game'));
      settle();
      assert.equal(app.snapshot().settingsTab, 0);
      const label = labels.get('Equip drops');
      assert(label);
      const checkbox = {
        x: label.x - ('Equip drops'.length * label.size * 0.25 + 22.5) * scale,
        y: label.y,
      };
      touch('begin', checkbox);
      assert.equal(app.snapshot().settingsEquipDrops, true);
      touch('end', checkbox);
      assert.equal(app.snapshot().settingsEquipDrops, false);
      const commands = (await drain(outgoing, wire)).flatMap(row => row.requests ?? []);
      assert(commands.some(row => row.command === 43));
      assert(!commands.some(row => row.command === 1), 'No Ready action is accepted');
    } finally {
      app.dispose();
      app.delete();
      await wire.close();
    }
  });

  test(`${config} unrelated touch completion cannot submit the nickname`, async () => {
    const runtime = configurations[config], wire = wireFixture();
    let native;
    const { app, outgoing } = application(runtime, value => { native = nicknameHost(value); });
    let now = 32;
    const frame = () => assert(app.frame(now += 16));
    const touch = (phase, point) => {
      const state = app.snapshot();
      app.touch(runtime.TouchPhase[phase], 17,
        point.x / state.pixelWidth, point.y / state.pixelHeight);
      frame();
    };
    try {
      selectGuest(app);
      app.beginNativeSession('', '');
      assert(app.socketOpened());
      await drain(outgoing, wire);
      for (const command of ['notice 7 1', 'snapshot 7 1 1 4',
        'profile 7 2 2 0 0', 'settings 7 3 1 1']) {
        assert.equal(await deliver(app, wire, command), 0);
        await drain(outgoing, wire);
      }
      for (let index = 0; index < 80; ++index) frame();
      native.value = 'Touch_Name';
      frame();
      const layout = native.placements.at(-1), scale = layout.width / 345;
      const button = { x: layout.x + 385 * scale, y: layout.y + 15 * scale };
      touch('begin', { x: 0, y: 0 });
      touch('end', button);
      assert.equal(app.snapshot().nicknamePending, false);
      touch('begin', button);
      touch('end', { x: 0, y: 0 });
      assert.equal(app.snapshot().nicknamePending, false);
      touch('begin', button);
      touch('move', { x: 0, y: 0 });
      touch('move', button);
      touch('end', button);
      const requests = (await drain(outgoing, wire)).flatMap(row => row.requests ?? [])
        .filter(row => row.command === 2);
      assert.equal(requests.length, 1);
      assert.equal(requests[0].payload, Buffer.from('Touch_Name\0').toString('hex'));
    } finally {
      app.dispose();
      app.delete();
      await wire.close();
    }
  });

  for (const mode of ['missing', 'old', 'other-locale', 'unavailable']) {
    test(`${config} Changelog ${mode} storage owns attention and release acknowledgement`, () => {
      const initial = mode === 'missing' ? undefined
        : Buffer.from(`${mode === 'other-locale' ? 'ja_JP' : 'en_US'}\0old\0`)
          .toString('base64');
      const storage = new Map(initial ? [['changelog', initial]] : []);
      const events = [];
      const { app, outgoing } = application(configurations[config], value => {
        assert(value.setSettingsPreferencesHost(
          () => mode !== 'unavailable',
          key => { events.push(['read', key]); return storage.get(key) ?? null; },
          (key, data) => { events.push(['write', key, data]); storage.set(key, data); },
          key => { events.push(['remove', key]); storage.delete(key); },
          () => {}));
      });
      let now = 32;
      const frame = () => assert(app.frame(now += 16));
      const settle = () => { for (let index = 0; index < 100; ++index) frame(); };
      const writes = () => events.filter(row => row[0] === 'write' && row[1] === 'changelog');
      try {
        selectGuest(app);
        settle();
        assert.equal(app.snapshot().changelogReadStateInitialized, true);
        assert.equal(app.snapshot().changelogAttention, mode === 'old');
        assert.equal(app.snapshot().changelogAcknowledged,
          mode === 'missing' || mode === 'unavailable');
        assert.equal(writes().length, Number(mode === 'missing'));
        const scale = app.snapshot().scale;
        const x = 137.5 * scale, y = 32.5 * scale;
        app.pointer(x, y, true, true, false, false);
        frame();
        assert.notEqual(app.snapshot().page, 3);
        assert.equal(writes().length, Number(mode === 'missing'));
        app.pointer(x, y, false, false, true, false);
        frame();
        assert.equal(app.snapshot().page, 3);
        assert.equal(app.snapshot().changelogAttention, false);
        assert.equal(app.snapshot().changelogAcknowledged, true);
        assert.equal(writes().length, mode === 'unavailable' ? 0 : 1);
        if (mode !== 'unavailable') {
          const decoded = Buffer.from(storage.get('changelog'), 'base64').toString();
          assert.match(decoded, /^en_US\0\d{1,10}\0$/);
        }
        settle();
        const count = writes().length;
        app.key(27, configurations[config].KeyLocation.standard, 'Escape', true);
        frame();
        app.key(27, configurations[config].KeyLocation.standard, 'Escape', false);
        frame();
        assert.notEqual(app.snapshot().page, 3);
        settle();
        assert.equal(writes().length, count);
        assert.deepEqual(outgoing, []);
      } finally {
        app.dispose();
        app.delete();
      }
    });
  }

  for (const provider of ['discord', 'appleid']) {
    test(`${config} ${provider} title and Account share release-only navigation`, async () => {
      const wire = wireFixture();
      let host, labels;
      const { app, outgoing } = application(configurations[config],
        value => { host = providerNavigationHost(value); },
        bytes => { labels = textCommands(bytes); });
      let now = 0;
      const frame = () => { now += 16; assert(app.frame(now)); };
      const settle = () => { for (let count = 0; count < 60; ++count) frame(); };
      const press = point => {
        assert(point, 'Missing rendered provider target');
        app.pointer(point.x, point.y, true, true, false, false);
        frame();
      };
      const release = point => {
        app.pointer(point.x, point.y, false, false, true, false);
        frame();
      };
      const label = provider === 'discord' ? 'Sign in with Discord' : 'Sign in with Apple';
      const verifyNavigation = () => {
        const events = host.events.splice(0);
        assert.equal(events.filter(event => event[0] === 'navigate').length, 1);
        const write = events.findIndex(event => event[0] === 'write');
        const encode = events.findIndex(event => event[0] === 'encode');
        assert(write >= 0 && write < encode);
        const state = host.storage.get('cp6_oauth2_state');
        assert.match(state, /^[a-zA-Z0-9]{32}$/);
        assert.deepEqual(events.filter(event => event[0] === 'encode').map(event => event[1]), [
          provider === 'discord' ? '994839766535241769' : 'io.m28.florrio.appleid',
          provider === 'discord' ? 'https://florr.io/?oauth2=discord'
            : 'https://oauth2.florr.io/callback?oauth2=appleid',
          provider === 'discord' ? 'identify email' : 'email', state,
        ]);
        const url = new URL(events.at(-1)[1]);
        assert.equal(url.origin + url.pathname, provider === 'discord'
          ? 'https://discord.com/api/oauth2/authorize'
          : 'https://appleid.apple.com/auth/authorize');
        assert.equal(url.searchParams.get('response_mode'),
          provider === 'discord' ? null : 'form_post');
        assert.equal(app.snapshot().oauth2LoginPending, false);
        assert.equal(app.snapshot().readyChecked, false);
        assert.deepEqual(outgoing, []);
        return { state, events };
      };
      try {
        frame();
        press(labels.get(label));
        assert.deepEqual(host.events, []);
        release({ x: 0, y: 0 });
        assert.deepEqual(host.events, []);
        press(labels.get(label));
        release(labels.get(label));
        const title = verifyNavigation();
        assert.equal(title.events[0][0], 'entropy');
        assert.equal(app.snapshot().guestSelected, false);
        assert.equal(app.snapshot().titleStage, stage.choices);

        press(labels.get('Play as guest'));
        release(labels.get('Play as guest'));
        assert.equal(app.snapshot().guestSelected, true);
        app.beginNativeSession('', '');
        assert(app.socketOpened());
        await drain(outgoing, wire);
        assert.equal(await deliver(app, wire, 'profile 7 1 0 0 0 Provider_Name'), 0);
        await drain(outgoing, wire);
        settle();
        const scale = app.snapshot().scale;
        press({ x: 82.5 * scale, y: 32.5 * scale });
        release({ x: 82.5 * scale, y: 32.5 * scale });
        settle();
        assert.equal(app.snapshot().accountPageRendered, true);
        press(labels.get(label));
        assert.deepEqual(host.events, []);
        release(labels.get(label));
        const account = verifyNavigation();
        assert.notEqual(account.state, title.state);
        assert.equal(account.events.some(event => event[0] === 'entropy'), false,
          'Both surfaces must retain one native generator');
        assert.equal(host.storage.get('unrelated-preference'), 'retained');

        const linked = provider === 'discord' ? 2 : 4;
        assert.equal(await deliver(app, wire,
          `profile 7 2 ${linked} 0 0 Linked_Name`), 0);
        await drain(outgoing, wire);
        frame();
        const linkedTarget = labels.get('Linked');
        press(linkedTarget);
        release(linkedTarget);
        assert.deepEqual(host.events, [], 'Linked providers must not navigate');
      } finally {
        app.dispose();
        app.delete();
        await wire.close();
      }
    });
  }

  for (const missing of ['entropy', 'oauth', 'both']) {
    test(`${config} provider release without ${missing} host leaves identity unchanged`, () => {
      let host, labels;
      const { app, outgoing } = application(configurations[config],
        value => { host = providerNavigationHost(value, {
          entropy: missing === 'oauth', oauth: missing === 'entropy',
        }); }, bytes => { labels = textCommands(bytes); });
      try {
        assert(app.frame(16));
        let now = 16;
        for (const label of ['Sign in with Discord', 'Sign in with Apple']) {
          const point = labels.get(label);
          assert(point);
          app.pointer(point.x, point.y, true, true, false, false);
          assert(app.frame(now += 16));
          app.pointer(point.x, point.y, false, false, true, false);
          assert(app.frame(now += 16));
        }
        assert.deepEqual(host.events, []);
        assert.deepEqual(outgoing, []);
        assert.equal(app.snapshot().guestSelected, false);
        assert.equal(app.snapshot().oauth2LoginPending, false);
        assert.equal(app.snapshot().titleStage, stage.choices);
      } finally {
        app.dispose();
        app.delete();
      }
    });
  }

  test(`${config} caught provider navigation failure keeps title input and identity live`, () => {
    const failures = [];
    const effects = createOAuth2BrowserEffects({ environment: {
      set location(_) { throw new Error('fixture navigation failure'); },
      console: { error: error => failures.push(error.message) },
    } });
    let host, labels;
    const { app, outgoing } = application(configurations[config], value => {
      host = providerNavigationHost(value, { navigate: effects.navigate });
    }, bytes => { labels = textCommands(bytes); });
    try {
      assert(app.frame(16));
      let now = 16;
      for (const label of ['Sign in with Discord', 'Sign in with Apple']) {
        const point = labels.get(label);
        assert(point);
        app.pointer(point.x, point.y, true, true, false, false);
        assert(app.frame(now += 16));
        app.pointer(point.x, point.y, false, false, true, false);
        assert(app.frame(now += 16));
        assert(app.frame(now += 16));
        assert.equal(app.snapshot().titleStage, stage.choices);
        assert.equal(app.snapshot().guestSelected, false);
        assert.equal(app.snapshot().oauth2LoginPending, false);
        assert(labels.has('Play as guest'));
      }
      assert.deepEqual(failures, [
        'fixture navigation failure', 'fixture navigation failure',
      ]);
      assert.equal(host.events.filter(event => event[0] === 'navigate').length, 2);
      assert.deepEqual(outgoing, []);
    } finally {
      app.dispose();
      app.delete();
    }
  });

  for (const provider of ['discord', 'appleid']) {
    for (const code of ['fixture-code', '']) {
      test(`${config} ${provider} startup owns ${code ? 'nonempty' : 'empty'} callback through reconnects`, async () => {
        const wire = wireFixture();
        let host;
        const { app, outgoing } = application(configurations[config],
          value => { host = oauth2Host(value, { provider, code }); });
        try {
          const expectedQueries = provider === 'discord' ? 2 : 4;
          assert.equal(host.events.filter(event => event[0] === 'query').length,
            expectedQueries);
          assert.equal(host.events.at(-1)[0], 'cleanup');
          assert.equal(app.snapshot().oauth2LoginPending, true);
          assert.equal(app.snapshot().profileReady, false);
          assert.equal(app.snapshot().pendingRequests, 0);
          assert.equal(app.snapshot().titleStage, stage.connecting);
          assert.equal(app.setOAuth2Host(() => null, () => false, () => {},
            encodeURIComponent, () => {}), false);
          app.beginNativeSession('', '');
          assert.equal(app.snapshot().pendingRequests, 2);
          assert(app.socketOpened());
          assert.deepEqual((await drain(outgoing, wire)).map(row => row.opcode), [48]);
          assert.equal(await deliver(app, wire, 'notice 7 1'), 0);
          const expected = [
            { sequence: 1, command: 27, payload: '' },
            { sequence: 2, command: 24, payload: Buffer.from(
              `${provider}\0${code}\0\0${provider === 'discord'
                ? 'https://florr.io/?oauth2=discord'
                : 'https://oauth2.florr.io/callback?oauth2=appleid'}\0`)
              .toString('hex') },
          ];
          assert.deepEqual((await drain(outgoing, wire))
            .flatMap(row => row.requests ?? []), expected);
          assert.equal(app.snapshot().identityFollowup, true);
          assert(app.frame(16));
          assert.equal(app.snapshot().profileReady, false);
          assert.deepEqual((await drain(outgoing, wire))
            .flatMap(row => row.requests ?? []), []);
          app.socketClosed();
          app.reconnectNativeSession();
          await wire.call('reset');
          assert(app.socketOpened());
          await drain(outgoing, wire);
          assert.equal(await deliver(app, wire, 'empty 7 2 2'), 0);
          assert(app.frame(82));
          assert.deepEqual((await drain(outgoing, wire))
            .flatMap(row => row.requests ?? []), []);
          assert.equal(await deliver(app, wire, 'notice 8 1'), 0);
          assert.deepEqual((await drain(outgoing, wire))
            .flatMap(row => row.requests ?? []), expected);
          assert.equal(host.events.filter(event => event[0] === 'query').length,
            expectedQueries, 'Owner replacement must retain the copied bundle');
          assert.equal(host.events.filter(event => event[0] === 'cleanup').length, 1);
          assert.equal(await deliver(app, wire, 'command 8 2 52'), 0);
          assert.equal(app.snapshot().oauth2LoginPending, false);
        } finally {
          app.dispose();
          app.delete();
          await wire.close();
        }
      });
    }
  }

  test(`${config} rejected callback neither selects identity nor sends commands`, async () => {
    let host;
    const { app, outgoing } = application(configurations[config],
      value => { host = oauth2Host(value, { queryState: 'mismatched-state' }); });
    try {
      assert.equal(app.snapshot().oauth2LoginPending, false);
      assert.equal(app.snapshot().titleStage, stage.choices);
      assert.equal(host.events.some(event => event[0] === 'contains'), false);
      assert.equal(host.events.some(event => event[0] === 'cleanup'), false);
      assert.equal(host.events.filter(event => event[0] === 'query').length, 4);
      app.beginNativeSession('', '');
      assert.equal(app.snapshot().pendingRequests, 0);
      assert.deepEqual(outgoing, []);
    } finally {
      app.dispose();
      app.delete();
    }
  });

  test(`${config} Account uses current profile links even while the retained profile is not fresh`, async () => {
    const wire = wireFixture();
    let labels;
    const { app, outgoing } = application(configurations[config], () => {},
      bytes => { labels = textCommands(bytes); });
    let now = 32;
    const frame = () => { now += 16; assert(app.frame(now)); };
    const settle = () => { for (let count = 0; count < 60; ++count) frame(); };
    const click = point => {
      app.pointer(point.x, point.y, true, true, false, false);
      frame();
      app.pointer(point.x, point.y, false, false, true, false);
      frame();
    };
    try {
      selectGuest(app);
      app.beginNativeSession('', '');
      assert(app.socketOpened());
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'profile 7 1 10 0 0 Account_Name'), 0);
      await drain(outgoing, wire);
      settle();
      const scale = app.snapshot().scale;
      click({ x: 87.5 * scale, y: 32.5 * scale });
      settle();
      assert.equal(app.snapshot().page, 2);
      assert.equal(app.snapshot().accountPageRendered, true);
      assert(labels.has('Account_Name'));
      assert(labels.has('fixture-handle'));
      assert.equal(app.snapshot().accountDiscordLinked, true);
      assert.equal(app.snapshot().accountAppleLinked, false);
      assert.equal(app.snapshot().accountPasskeyLinked, true);
      assert.equal(await deliver(app, wire, 'notice 8 1'), 0);
      await drain(outgoing, wire);
      frame();
      assert.equal(app.snapshot().profileReady, false);
      assert.equal(app.snapshot().accountDiscordLinked, true);
      assert.equal(app.snapshot().accountPasskeyLinked, true);
      assert(labels.has('Account_Name'), 'Freshness must not hide retained account text');
      assert.equal(await deliver(app, wire, 'profile 8 2 4 0 0 Replacement_Name'), 0);
      await drain(outgoing, wire);
      frame();
      assert(labels.has('Replacement_Name'));
      assert(!labels.has('Account_Name'));
      assert.equal(app.snapshot().accountDiscordLinked, false);
      assert.equal(app.snapshot().accountAppleLinked, true);
      assert.equal(app.snapshot().accountPasskeyLinked, false);
      assert.equal(await deliver(app, wire, 'invalid 8 3 0b00'), 0);
      await drain(outgoing, wire);
      frame();
      assert.equal(app.snapshot().hasAccountData, false);
      assert.equal(app.snapshot().accountDiscordLinked, false);
      assert.equal(app.snapshot().accountAppleLinked, false);
      assert.equal(app.snapshot().accountPasskeyLinked, false);
      assert(!labels.has('Replacement_Name'));
      assert.equal(app.snapshot().readyChecked, false);
    } finally {
      app.dispose();
      app.delete();
      await wire.close();
    }
  });

  for (const source of ['Account', 'server']) {
    test(`${config} ${source} reset shares native storage and preserves cleanup order`, async () => {
      const wire = wireFixture();
      let host, labels;
      const { app, outgoing } = application(configurations[config], value => {
        host = oauth2Host(value);
        host.storage.set('oauth2_data_DO_NOT_SHARE', 'fixture-stored-data');
        host.storage.set('oauth2_token_DO_NOT_SHARE', 'fixture-legacy-value');
        host.storage.set('unrelated-preference', 'retained');
        assert(value.setPasskeyHost(() => {}, () => {}, () => {
          const state = value.snapshot();
          assert.equal(state.passkeyMode, 0);
          assert.equal(state.hasAccountData, true);
          assert.equal(state.oauth2LoginPending, true);
          assert.equal(host.storage.has('oauth2_data_DO_NOT_SHARE'), true);
          host.events.push(['prevent']);
        }, () => {}, () => {}, () => {
          assert.fail('The shared native owner must perform storage removal');
        }));
      }, bytes => { labels = textCommands(bytes); });
      let now = 32;
      const frame = () => { now += 16; assert(app.frame(now)); };
      const settle = () => { for (let count = 0; count < 60; ++count) frame(); };
      const click = point => {
        assert(point);
        app.pointer(point.x, point.y, true, true, false, false);
        frame();
        app.pointer(point.x, point.y, false, false, true, false);
        frame();
      };
      try {
        app.beginNativeSession('', '');
        assert(app.socketOpened());
        await drain(outgoing, wire);
        assert.equal(await deliver(app, wire, 'profile 7 1 0 0 0 Reset_Name'), 0);
        await drain(outgoing, wire);
        if (source === 'Account') {
          settle();
          const scale = app.snapshot().scale;
          click({ x: 87.5 * scale, y: 32.5 * scale });
          settle();
          assert.equal(app.snapshot().accountPageRendered, true);
          click(labels.get('Logout'));
        } else {
          assert.equal(await deliver(app, wire, 'command 7 2 52'), 0);
        }
        assert.deepEqual(host.events.slice(-2), [
          ['prevent'], ['remove', 'oauth2_data_DO_NOT_SHARE'],
        ]);
        assert.equal(host.storage.has('oauth2_data_DO_NOT_SHARE'), false);
        assert.equal(host.storage.get('cp6_oauth2_state'), 'fixture-state');
        assert.equal(host.storage.get('oauth2_token_DO_NOT_SHARE'),
          'fixture-legacy-value');
        assert.equal(host.storage.get('unrelated-preference'), 'retained');
        assert.equal(app.snapshot().hasAccountData, false);
        assert.equal(app.snapshot().oauth2LoginPending, false);
        assert.equal(app.snapshot().authorizationOwnerRefreshPending, true);
        assert.deepEqual((await drain(outgoing, wire))
          .flatMap(row => row.requests ?? []), []);
        const queries = host.events.filter(event => event[0] === 'query').length;
        frame();
        assert.equal(app.snapshot().authorizationOwnerRefreshPending, false);
        assert.equal(app.snapshot().profileReady, false);
        assert.equal(app.takeNativeRestart(), true);
        assert.equal(app.takeNativeRestart(), false);
        assert.equal(host.events.filter(event => event[0] === 'query').length,
          queries);
      } finally {
        app.dispose();
        app.delete();
        await wire.close();
      }
    });
  }

  for (const touch of [false, true]) {
    test(`${config} ${touch ? 'touch' : 'desktop'} Account keeps header, close and synthetic PIN inside its panel`, async () => {
      const wire = wireFixture();
      const runtime = configurations[config];
      let labels, rectangles;
      const { app, outgoing } = application(runtime, () => {}, bytes => {
        rectangles = [];
        labels = textCommands(bytes, rectangles);
      });
      let now = 32;
      const frame = () => { now += 16; assert(app.frame(now)); };
      const settle = () => { for (let count = 0; count < 60; ++count) frame(); };
      const click = point => {
        assert(point, 'Missing rendered target');
        app.pointer(point.x, point.y, true, true, false, false);
        frame();
        app.pointer(point.x, point.y, false, false, true, false);
        frame();
      };
      const open = () => {
        const scale = app.snapshot().scale;
        click({ x: 82.5 * scale, y: 32.5 * scale });
        app.pointer(1000, 650, false, false, false, false);
        settle();
        assert.equal(app.snapshot().accountPageRendered, true);
      };
      try {
        selectGuest(app);
        app.beginNativeSession('', '');
        assert(app.socketOpened());
        await drain(outgoing, wire);
        assert.equal(await deliver(app, wire, 'profile 7 1 0 0 0 Panel_Name'), 0);
        await drain(outgoing, wire);
        app.configureBrowser('en-US', touch, false, true);
        app.resize(1280, 720, touch ? runtime.UiDevice.phone : runtime.UiDevice.desktop);
        settle();
        open();
        const panel = rectangles.find(rectangle =>
          rectangle.fill?.[0] === 142 && rectangle.fill?.[1] === 107 &&
          rectangle.fill?.[2] === 181 &&
          rectangle.width > 100 && rectangle.height > 100);
        const title = labels.get('Account');
        assert(panel);
        assert.equal(title.size, 24);
        assert(Math.abs(title.x - panel.x - panel.width / 2) < 0.001);
        assert(title.y > panel.y);
        assert(title.y < panel.y + app.snapshot().accountReservedHeaderHeight *
          app.snapshot().scale);
        assert.equal(app.snapshot().accountSupportPinRevealed, false);
        assert(labels.has('Support PIN: (click to show)'));
        click(labels.get('Support PIN: (click to show)'));
        assert.equal(app.snapshot().accountSupportPinRevealed, true);
        frame();
        assert(labels.has('Support PIN: 1234'));
        const scale = app.snapshot().scale;
        click({ x: panel.x + panel.width - (14 + (touch ? 50 : 25) / 2) * scale,
          y: panel.y + app.snapshot().accountReservedHeaderHeight * scale / 2 });
        settle();
        assert.equal(app.snapshot().page, 0);
        assert.equal(app.snapshot().accountPageRendered, false);
        open();
        assert.equal(app.snapshot().accountSupportPinRevealed, true);
        assert(labels.has('Support PIN: 1234'));
        click(labels.get('Support PIN: 1234'));
        assert.equal(app.snapshot().accountSupportPinRevealed, false);
        frame();
        assert(labels.has('Support PIN: (click to show)'));
        assert.equal(app.snapshot().readyChecked, false);
      } finally {
        app.dispose();
        app.delete();
        await wire.close();
      }
    });
  }

  for (const firstTouch of [false, true]) {
    test(`${config} Account captures the first ${firstTouch ? 'touch' : 'desktop'} header across resize`, async () => {
      const wire = wireFixture();
      const runtime = configurations[config];
      const { app, outgoing } = application(runtime);
      let now = 32;
      const frame = () => { now += 16; assert(app.frame(now)); };
      const settle = () => { for (let count = 0; count < 60; ++count) frame(); };
      const resize = touch => {
        app.configureBrowser('en-US', touch, false, true);
        app.resize(1280, 720,
          touch ? runtime.UiDevice.phone : runtime.UiDevice.desktop);
      };
      const open = () => {
        const scale = app.snapshot().scale;
        app.pointer(87.5 * scale, 32.5 * scale, true, true, false, false);
        frame();
        app.pointer(87.5 * scale, 32.5 * scale, false, false, true, false);
        frame();
        settle();
        assert.equal(app.snapshot().accountPageRendered, true);
      };
      try {
        selectGuest(app);
        app.beginNativeSession('', '');
        assert(app.socketOpened());
        await drain(outgoing, wire);
        assert.equal(await deliver(app, wire, 'profile 7 1 0 0 0'), 0);
        await drain(outgoing, wire);
        resize(firstTouch);
        settle();
        open();
        const expected = firstTouch ? 70 : Math.fround(53.6);
        assert.equal(app.snapshot().accountReservedHeaderHeight, expected);
        resize(!firstTouch);
        settle();
        assert.equal(app.snapshot().accountReservedHeaderHeight, expected);
      } finally {
        app.dispose();
        app.delete();
        await wire.close();
      }
    });
  }

  test(`${config} shared clock preserves origin, frame cache and read-free snapshots`, async () => {
    const runtime = configurations[config];
    let app;
    let reads = 0;
    const samples = [1000, 1001, 1016, 1032];
    const measured = [];
    const flushed = [];
    const read = () => {
      assert(reads < samples.length);
      return samples[reads++];
    };
    app = runtime.createHomeApplication(() => {
      const state = app.snapshot();
      flushed.push({ reads, cached: state.clockSampleCached });
    });
    try {
      assert.equal(app.setClockHost(undefined, true), false);
      assert.equal(reads, 0);
      assert.equal(app.setClockHost(read, false), true);
      assert.equal(reads, 2);
      assert.equal(app.snapshot().clockOriginMs, 1000);
      assert.equal(app.snapshot().clockSourceInitialized, true);
      assert.equal(app.snapshot().clockSourcePreferred, false);
      assert.equal(app.setClockHost(read, true), false);
      assert.equal(reads, 2);
      assert(app.setTextHost((text, size) => {
        const state = app.snapshot();
        measured.push({ reads, cached: state.clockSampleCached });
        return text.length * size * 0.5;
      }, () => undefined));
      app.configureBrowser('en-US', false, false, false);
      app.resize(1280, 720, runtime.UiDevice.desktop);
      measured.length = 0;
      assert(app.start(10, 20));
      assert.equal(reads, 3);
      assert.equal(app.snapshot().sampleMs, 20);
      assert.equal(app.snapshot().renderSampleMs, 1016);
      assert.equal(app.snapshot().clockOriginMs, 1000);
      assert(Math.abs(app.snapshot().backgroundY - 1.2799912691116333) < 1e-6);
      assert(measured.some(item => item.cached && item.reads === 3));
      assert.deepEqual(flushed.at(-1), { reads: 3, cached: false });
      measured.length = 0;
      assert(app.frame(36));
      assert.equal(reads, 4);
      assert.equal(app.snapshot().sampleMs, 36);
      assert.equal(app.snapshot().renderSampleMs, 1032);
      assert(measured.length > 0 && measured.every(item => item.cached && item.reads === 4));
      assert.deepEqual(flushed.at(-1), { reads: 4, cached: false });
      assert.equal(app.snapshot().clockSampleCached, false);
      assert.equal(app.snapshot().clockOriginMs, 1000);
      assert.equal(reads, 4);
      assert.equal(app.setClockHost(read, true), false);
    } finally {
      app.dispose();
      assert.equal(app.setClockHost(read, true), false);
      app.delete();
    }
  });

  test(`${config} renderer consumers share one host sample per frame`, async () => {
    const wire = wireFixture();
    let reads = 0;
    const { app, outgoing } = application(configurations[config], value => {
      assert(value.setClockHost(() => ++reads * 16, true));
    });
    try {
      selectGuest(app);
      app.beginNativeSession('', '');
      assert(app.socketOpened());
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'profile 7 1 0 0 0'), 0);
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'snapshot 7 1 0 4'), 0);
      await drain(outgoing, wire);
      for (let frame = 0; frame < 80; ++frame) {
        const before = reads;
        assert(app.frame(48 + frame * 16));
        assert.equal(reads, before + 1);
        assert.equal(app.snapshot().clockSampleCached, false);
      }
      assert.equal(app.snapshot().readyRendered, true);
      assert.equal(app.snapshot().readyChecked, false);
      assert.equal(app.snapshot().clockSourcePreferred, true);
      const before = reads;
      app.snapshot();
      app.snapshot();
      assert.equal(reads, before);
    } finally {
      app.dispose();
      app.delete();
      await wire.close();
    }
  });

  for (const response of ['profile', 'unknown']) {
    test(`${config} Passkey ${response} consumes the owned assertion and resets on the next frame`, async () => {
      const wire = wireFixture();
      let host;
      const { app, outgoing } = application(configurations[config],
        value => {
          host = passkeyHost(value);
          assert(value.setSettingsPreferencesHost(
            () => true, () => null, () => {},
            key => host.effects.push(['remove', key]), () => {}));
        });
      try {
        app.beginNativeSession('', '');
        assert(app.socketOpened());
        await drain(outgoing, wire);
        assert.equal(await deliver(app, wire, 'command 7 1 6004007f80ff'), 0);
        await drain(outgoing, wire);
        assert.equal(host.get.length, 0, 'An idle preloaded challenge must not open WebAuthn');
        assert.equal(app.snapshot().passkeyChallengeBytes, 4);
        selectPasskey(app);
        assert.equal(host.get.length, 1);
        const request = host.get[0];
        assert.deepEqual([...request.challenge], [0, 127, 128, 255]);
        assert.equal(app.snapshot().passkeyInFlight, true);
        assert.equal(app.snapshot().passkeyPendingGet, 1);
        const result = assertionFixture();
        app.passkeyGetResult(request.requestId, result);
        result.signature.fill(0);
        assert.equal(app.snapshot().passkeyInFlight, false);
        assert.equal(app.snapshot().passkeyChallengeBytes, 0);
        assert.deepEqual([...request.challenge], [0, 127, 128, 255],
          'Browser request bytes must survive owner challenge consumption');
        const submissions = (await drain(outgoing, wire))
          .flatMap(row => row.requests ?? []);
        const payload = Buffer.concat([
          Buffer.from('fixture-client-data\0'), Buffer.from([3, 0, 128, 255]),
          Buffer.from([2, 255, 1]), Buffer.from('fixture-handle\0'),
          Buffer.from([3, 2, 3, 4]),
        ]);
        assert.deepEqual(submissions, [{
          sequence: 1, command: 57,
          payload: Buffer.concat([Buffer.from([payload.length]), payload]).toString('hex'),
        }]);
        app.passkeyGetResult(request.requestId, undefined);
        assert.equal(app.snapshot().passkeyMode, 1);
        assert.equal(app.snapshot().passkeyPendingGet, 0);
        assert.deepEqual((await drain(outgoing, wire)).flatMap(row => row.requests ?? []), []);

        if (response === 'profile') {
          assert.equal(await deliver(app, wire, 'profile 7 2 0 0 0 Fixture_Name'), 0);
          assert.equal(host.effects.length, 1);
          assert.equal(host.effects[0][0], 'details');
          assert.equal(host.effects[0][1].name, 'Fixture_Name');
          assert.equal(host.effects[0][1].displayName, 'Fixture_Name');
          assert.equal(Buffer.from(host.effects[0][1].userId).toString(), 'fixture-handle');
          assert.equal(await deliver(app, wire, 'profile 7 3 0 0 0 Fixture_Name'), 0);
        } else {
          assert.equal(await deliver(app, wire, 'command 7 2 0303090304'), 0);
          assert.equal(host.effects.length, 0, 'Mismatched credential must retain the assertion');
          assert.equal(await deliver(app, wire, 'command 7 3 0303020304'), 0);
          assert.deepEqual(host.effects, [['unknown', [2, 3, 4]]]);
        }
        assert.equal(await deliver(app, wire, 'command 7 4 0303020304'), 0);
        assert.equal(host.effects.length, 1, 'Advisory consumes the retained assertion once');
        await drain(outgoing, wire);
        const generation = app.snapshot().authorizationOwnerGeneration;
        assert.equal(app.takeNativeRestart(), false);
        assert.equal(await deliver(app, wire, 'command 7 5 52'), 0);
        assert.deepEqual(host.effects.slice(-2),
          [['prevent'], ['remove', 'oauth2_data_DO_NOT_SHARE']]);
        assert.equal(host.effects.some(([kind]) => kind === 'clear'), false);
        let state = app.snapshot();
        assert.equal(state.passkeyMode, 0);
        assert.equal(state.hasAccountData, false);
        assert.equal(state.guestSelected, false);
        assert.equal(state.titleStage, stage.choices);
        assert.equal(state.authorizationOwnerRefreshPending, true);
        assert.equal(state.authorizationOwnerGeneration, generation);
        assert.equal(app.takeNativeRestart(), false);
        assert(app.frame(48));
        state = app.snapshot();
        assert.equal(state.authorizationOwnerRefreshPending, false);
        assert.equal(state.authorizationOwnerGeneration, generation + 1);
        assert.equal(state.nativeEpoch, 0);
        assert.equal(app.takeNativeRestart(), true);
        assert.equal(app.takeNativeRestart(), false);
      } finally {
        app.dispose();
        app.delete();
        await wire.close();
      }
    });
  }

  test(`${config} stale Passkey completion cannot authenticate a replacement owner`, async () => {
    const wire = wireFixture();
    let host;
    const { app, outgoing } = application(configurations[config],
      value => { host = passkeyHost(value); });
    try {
      app.beginNativeSession('', '');
      assert(app.socketOpened());
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'command 7 1 6003010203'), 0);
      await drain(outgoing, wire);
      selectPasskey(app);
      assert.equal(host.get.length, 1);
      const generation = app.snapshot().authorizationOwnerGeneration;
      assert.equal(await deliver(app, wire, 'notice 8 1'), 0);
      assert.equal(app.snapshot().authorizationOwnerGeneration, generation + 1);
      assert.equal(app.snapshot().passkeyInFlight, true);
      app.passkeyGetResult(host.get[0].requestId, assertionFixture());
      assert.equal(app.snapshot().passkeyInFlight, false);
      assert.equal(app.snapshot().passkeyMode, 0);
      assert.equal(app.snapshot().titleStage, stage.choices);
      assert.deepEqual((await drain(outgoing, wire)).flatMap(row => row.requests ?? []), []);
      assert.deepEqual(host.effects, []);
    } finally {
      app.dispose();
      app.delete();
      await wire.close();
    }
  });

  test(`${config} nickname editor owns text through transitions, resize and latest-value submission`, async () => {
    const wire = wireFixture();
    let native;
    const runtime = configurations[config];
    const { app, outgoing } = application(runtime, value => { native = nicknameHost(value); });
    let now = 32;
    const frame = () => { now += 16; assert(app.frame(now)); };
    const settle = () => { for (let count = 0; count < 80; ++count) frame(); };
    try {
      selectGuest(app);
      app.beginNativeSession('', '');
      assert(app.socketOpened());
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'notice 7 1'), 0);
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'snapshot 7 1 1 4'), 0);
      assert.equal(await deliver(app, wire, 'profile 7 2 2 0 0'), 0);
      assert.equal(await deliver(app, wire, 'settings 7 3 1 1'), 0);
      await drain(outgoing, wire);
      frame();
      assert.equal(app.snapshot().titleStage, stage.nickname);
      settle();
      assert(native.present && native.focused);
      assert.equal(native.creations, 1);
      assert.equal(app.snapshot().nicknameInputPresent, true);
      native.value = 'AbC_123';
      frame();
      assert.equal(app.snapshot().nicknameInputBytes, 7);
      assert.equal(app.snapshot().nicknameValid, true);

      app.browserViewport(960, 540);
      app.resize(960, 540, runtime.UiDevice.desktop);
      frame();
      assert.equal(native.placements.at(-1).framebufferWidth, 960);
      assert.equal(app.snapshot().pixelWidth, 960);
      assert.equal(native.value, 'AbC_123');
      native.value = 'abcdefghijk\u{1f600}';
      frame();
      assert.equal(native.value, 'abcdefghijk');
      assert.equal(native.writes.at(-1), 'abcdefghijk');
      assert.equal(app.snapshot().nicknameInputBytes, 11);

      assert.equal(await deliver(app, wire, 'profile 7 4 0 0 0'), 0);
      await drain(outgoing, wire);
      assert.equal(app.snapshot().titleStage, stage.ready);
      settle();
      assert.equal(native.present, false);
      assert.equal(app.snapshot().nicknameInputPresent, false);
      assert.equal(native.removals, 1);
      assert.equal(await deliver(app, wire, 'profile 7 5 2 0 0'), 0);
      await drain(outgoing, wire);
      settle();
      assert(native.present && native.focused);
      assert.equal(native.creations, 2);
      assert.equal(native.value, 'abcdefghijk');

      native.value = 'Earlier_Name';
      frame();
      const layout = native.placements.at(-1);
      const scale = layout.width / 345;
      const x = layout.x + 385 * scale;
      const y = layout.y + 15 * scale;
      app.pointer(x, y, true, true, false, false);
      frame();
      native.value = 'Latest_Name';
      app.pointer(x, y, false, false, true, false);
      frame();
      const submissions = (await drain(outgoing, wire))
        .flatMap(row => row.requests ?? []).filter(row => row.command === 2);
      assert.equal(submissions.length, 1);
      assert.equal(submissions[0].payload, Buffer.from('Latest_Name\0').toString('hex'));
      assert.equal(app.snapshot().nicknamePending, true);
    } finally {
      app.dispose();
      assert.equal(native.present, false);
      app.delete();
      await wire.close();
    }
  });

  test(`${config} actual homepage owner follows first-view, resume and epoch lifetime`, async () => {
    const wire = wireFixture();
    const { app, outgoing } = application(configurations[config]);
    let now = 32;
    const frame = () => assert(app.frame(now += 50));
    try {
      selectGuest(app);
      assert.equal(app.snapshot().titleStage, stage.connecting);
      app.beginNativeSession('', '');
      assert.equal(app.snapshot().pendingRequests, 1);
      assert(app.socketOpened());
      assert.deepEqual((await drain(outgoing, wire)).map(row => row.opcode), [48]);
      assert.equal(await deliver(app, wire, 'notice 7 1'), 0);
      let sent = await drain(outgoing, wire);
      assert.deepEqual(sent.flatMap(row => row.requests ?? []),
        [{ sequence: 1, command: 27, payload: '' }]);

      assert.equal(await deliver(app, wire, 'snapshot 7 10 0 2'), 0);
      await drain(outgoing, wire);
      let state = app.snapshot();
      assert.equal(state.firstViewPresent, true);
      assert.equal(state.snapshotReceived, true);
      assert.equal(state.snapshotConsumed, true);
      assert.equal(state.snapshotComplete, true);
      assert.equal(state.snapshotsQueued, 0);
      assert.equal(state.firstViewPresent, true);
      assert.equal(state.firstViewFlags, 2);
      assert.equal(state.snapshotComplete, true);
      assert.equal(state.titleStage, stage.loggingIn);
      assert.equal(await deliver(app, wire, 'profile 7 2 0 0 1'), 0);
      await drain(outgoing, wire);
      state = app.snapshot();
      assert.equal(state.profileReady, true);
      assert.equal(state.settingsInitialized, false);
      assert.equal(state.settingsEquipDrops, true);
      assert.equal(state.settingsScreenShake, true);
      assert.equal(state.titleStage, stage.loading);

      assert.equal(await deliver(app, wire, 'settings 7 3 0 0'), 0);
      await drain(outgoing, wire);
      assert.equal(app.snapshot().settingsInitialized, true);
      assert.equal(app.snapshot().settingsEquipDrops, false);
      assert.equal(app.snapshot().settingsScreenShake, false);
      assert.equal(await deliver(app, wire, 'snapshot 7 11 1 6'), 0);
      await drain(outgoing, wire);
      assert.equal(app.snapshot().firstViewFlags, 2);
      assert.equal(app.snapshot().snapshotsQueued, 1);
      frame();
      assert.equal(app.snapshot().titleStage, stage.ready);
      assert.equal(app.snapshot().pendingRequests, 0);
      const confirmed = app.snapshot();

      app.socketClosed();
      state = app.snapshot();
      for (const key of ['profileReady', 'hasAccountData', 'settingsInitialized',
        'settingsEquipDrops', 'settingsScreenShake', 'homeWorldViews',
        'firstViewHandle', 'firstViewFlags', 'titleStage']) {
        assert.equal(state[key], confirmed[key], `physical close ${key}`);
      }
      app.reconnectNativeSession();
      await wire.call('reset');
      assert(app.socketOpened());
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'empty 7 12 1'), 0);
      sent = await drain(outgoing, wire);
      assert.deepEqual(sent.flatMap(row => row.requests ?? []), []);
      assert.equal(app.snapshot().titleStage, stage.ready);
      frame();
      await drain(outgoing, wire);
      const playback = app.snapshot().snapshotPlaybackMs;

      assert.equal(await deliver(app, wire, 'notice 8 1'), 0);
      sent = await drain(outgoing, wire);
      assert.deepEqual(sent.flatMap(row => row.requests ?? []),
        [{ sequence: 1, command: 27, payload: '' }]);
      state = app.snapshot();
      assert.equal(state.hasAccountData, true);
      assert.equal(state.profileReady, false);
      assert.equal(state.firstViewPresent, false);
      assert.equal(state.homeWorldEpoch, 8);
      assert.equal(state.settingsInitialized, true);
      assert.equal(state.settingsEquipDrops, false);
      assert.equal(state.titleStage, stage.connecting);
      assert.equal(state.snapshotPlaybackActive, true);
      assert.equal(state.snapshotPlaybackMs, playback);
      assert.equal(state.snapshotsQueued, 0);

      assert.equal(await deliver(app, wire, 'snapshot 8 1 0 4'), 0);
      await drain(outgoing, wire);
      frame();
      assert.equal(app.snapshot().titleStage, stage.loggingIn);
      assert.equal(await deliver(app, wire, 'profile 8 2 2 0 0'), 0);
      await drain(outgoing, wire);
      assert.equal(app.snapshot().displayedLevel, 1);
      assert.equal(app.snapshot().titleStage, stage.nickname);
      assert.equal(await deliver(app, wire, 'profile 8 3 0 0 0'), 0);
      await drain(outgoing, wire);
      assert.equal(app.snapshot().titleStage, stage.ready);
      assert.equal(await deliver(app, wire, 'update 8 4 1 0'), 0);
      await drain(outgoing, wire);
      assert.equal(app.snapshot().settingsEquipDrops, true);
      assert.equal(app.snapshot().settingsScreenShake, false);

      assert.equal(await deliver(app, wire, 'settings 8 5 0 1'), 0);
      sent = await drain(outgoing, wire);
      const conflicts = sent.flatMap(row => row.requests ?? []);
      assert.equal(conflicts.length, 1);
      assert.equal(conflicts[0].sequence, 2);
      assert.equal(conflicts[0].command, 90);
      assert.equal(app.snapshot().settingsEquipDrops, true);
      assert.equal(app.snapshot().settingsScreenShake, false);
      assert.equal(await deliver(app, wire, 'unknown 8 2 2 2'), 0);
      await drain(outgoing, wire);
      frame();
      state = app.snapshot();
      assert.equal(state.snapshotComplete, false);
      assert.equal(state.snapshotField, 199);
      assert.equal(state.firstViewFlags, 2);
      assert.equal(state.titleStage, stage.loading);
      assert.equal(await deliver(app, wire, 'snapshot 8 3 2 4'), 0);
      await drain(outgoing, wire);
      frame();
      assert.equal(app.snapshot().titleStage, stage.ready);

      app.beginNativeSession('', '');
      state = app.snapshot();
      assert.equal(state.nativeEpoch, 0);
      assert.equal(state.hasAccountData, true);
      assert.equal(state.profileReady, false);
      assert.equal(state.firstViewPresent, false);
      assert.equal(state.settingsInitialized, true);
      assert.equal(state.settingsEquipDrops, true);
      assert.equal(state.pendingRequests, 1);
      assert.equal(state.snapshotPlaybackActive, false);
      assert.equal(state.snapshotsConsumed, 0);
      assert.equal(state.snapshotsQueued, 0);
    } finally {
      app.dispose();
      app.delete();
      await wire.close();
    }
  });

  test(`${config} inbound playback runs before epoch replacement without a render frame`, async () => {
    const wire = wireFixture();
    let now = 1000;
    const { app, outgoing } = application(configurations[config], value => {
      assert(value.setClockHost(() => now, false));
    });
    try {
      app.beginNativeSession('', '');
      assert(app.socketOpened());
      await drain(outgoing, wire);
      assert.equal(await deliver(app, wire, 'snapshot 7 10 0 2'), 0);
      await drain(outgoing, wire);
      assert.equal(app.snapshot().snapshotPlaybackMs, 1000);

      now = 1010;
      assert.equal(await deliver(app, wire, 'snapshot 7 11 0 6'), 0);
      await drain(outgoing, wire);
      let state = app.snapshot();
      assert.equal(state.snapshotsQueued, 1);
      assert.equal(state.homeWorldTick, 10);
      assert.equal(state.nativeTick, 10);

      now = 1060;
      assert.equal(app.socketMessage(new Uint8Array()), 2);
      assert.equal(app.snapshot().snapshotsQueued, 1);
      assert.equal(app.snapshot().snapshotPlaybackMs, 1000);
      assert.equal(await deliver(app, wire, 'notice 8 1'), 0);
      await drain(outgoing, wire);
      state = app.snapshot();
      assert.equal(state.snapshotPlaybackMs, 1060);
      assert.equal(state.homeWorldEpoch, 8);
      assert.equal(state.homeWorldEntities, 0);
      assert.equal(state.snapshotsQueued, 0);
      assert.equal(state.snapshotsConsumed, 0);
      assert.equal(state.nativeTick, 0);
    } finally {
      app.dispose();
      app.delete();
      await wire.close();
    }
  });

  test(`${config} actual profile replacement preserves original failure and skip effects`, async () => {
    for (const ready of [false, true]) {
      for (const skip of [false, true]) {
        for (const invalid of ['-', '0b00', '0c', '0c68', '0c68656c6c6f']) {
          const wire = wireFixture();
          const { app, outgoing } = application(configurations[config]);
          try {
            app.beginNativeSession('', '');
            assert(app.socketOpened());
            await drain(outgoing, wire);
            assert.equal(await deliver(app, wire, 'profile 7 1 0 0 0'), 0);
            await drain(outgoing, wire);
            let epoch = 7, sequence = skip ? 1 : 2;
            if (!ready) {
              assert.equal(await deliver(app, wire, 'notice 8 1'), 0);
              await drain(outgoing, wire);
              epoch = 8;
            }
            assert.equal(app.snapshot().profileReady, ready);
            assert.equal(app.snapshot().hasAccountData, true);
            assert.equal(await deliver(app, wire, `invalid ${epoch} ${sequence} ${invalid}`), 0);
            await drain(outgoing, wire);
            assert.equal(app.snapshot().profileReady, ready);
            assert.equal(app.snapshot().hasAccountData, skip);
          } finally {
            app.dispose();
            app.delete();
            await wire.close();
          }
        }
      }
    }
  });
}
