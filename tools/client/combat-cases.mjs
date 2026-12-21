import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import path from 'node:path';
import { writeFile } from 'node:fs/promises';
import { readCombatScene, installNativeCanvasProbe, readNativeCanvasProbe } from './combat-observation.mjs';
import { readWorld, waitWorld, waitVisibleWorld } from './world-observation.mjs';
import { observedPage } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';
import { decodeObservedFrames, runReconnectCase } from './reconnect-test.mjs';
import { runtimeLayout } from './runtime-layout.mjs';
import { transport } from './protocol.mjs';

export function combatCases({ browser, output, temporary, devBinary, startHost, setHost, capture, guest, ready }) {
  let host;
  const start = async (name, options = {}) => {
    host = await startHost({ nativeBinary: devBinary, database: path.join(temporary, `${name}.sqlite`), ...options });
    setHost(host);
    return host;
  };
  const state = async () => {
    const response = await fetch(host.url + 'world/test/state');
    assert.equal(response.status, 200);
    return response.json();
  };
  const post = async (route) => {
    const response = await fetch(host.url + `world/test/${route}`, { method: 'POST' });
    assert.equal(response.status, 200, route);
    return response.json();
  };
  const sessions = (s) => [...new Map(s.connections.filter(c => c.kind === 'game' && c.session.identified && c.session.currentController).map(c => [c.session.group, c.session])).values()];
  const session = async (group) => sessions(await state()).find(s => s.group === group);
  const until = async (read, predicate, description, timeout = 12000) => {
    const deadline = Date.now() + timeout;
    let value;
    do {
      value = await read();
      if (predicate(value)) return value;
      await new Promise(r => setTimeout(r, 60));
    } while (Date.now() < deadline);
    throw new Error(`${description}: ${JSON.stringify(value?.world ? {tick:value.world.tick,events:value.world.events.slice(-8),sessions:sessions(value)} : value)}`);
  };
  const enter = async (storageState, browserInstance = browser) => {
    const before = sessions(await state()).map(s => s.group);
    const observed = await observedPage(browserInstance, host.url, { storageState });
    const autoConnected = await guest(observed);
    if (autoConnected) {
      // A stored guest token auto-connects before any pointer interaction. The
      // frozen client still needs one trusted canvas gesture to arm its input
      // listeners on that path; click an empty point on the start page.
      await observed.page.mouse.click(100, 100);
      await observed.page.waitForTimeout(150);
    }
    await ready(observed);
    await observed.page.mouse.move(640, 450);
    const native = await until(state, s => sessions(s).some(x => !before.includes(x.group) && x.life && x.playing), 'new authoritative life');
    observed.group = sessions(native).find(s => !before.includes(s.group) && s.life && s.playing).group;
    await waitVisibleWorld(observed.page);
    // The original Tutorial overlay auto-demonstrates a short move before it
    // hands input to the player. Wait for the authoritative body to settle so
    // a case's first deliberate mouse move is not competing with that demo.
    let previous;
    for (let attempt = 0; attempt < 24; ++attempt) {
      const current = await session(observed.group);
      if (current && previous &&
          Math.abs(current.bodyX - previous.bodyX) < 0.5 &&
          Math.abs(current.bodyY - previous.bodyY) < 0.5) break;
      previous = current;
      await observed.page.waitForTimeout(150);
    }
    return observed;
  };
  const save = async (name, value) => writeFile(path.join(output, `${name}-state.json`), JSON.stringify(value, null, 2) + '\n');
  const move = async (o, x, y, ms = 650) => {
    const start = await session(o.group);
    const centered = Math.hypot(x - 640, y - 450) < 1;
    await o.page.mouse.move(x, y, { steps: 4 });
    if (!centered) {
      // Wait until the original client has actually encoded this pointer move
      // into an input command; a fixed sleep alone races the first display frame.
      const deadline = Date.now() + 1200;
      let registered = false;
      while (Date.now() < deadline) {
        await o.page.waitForTimeout(50);
        const current = await session(o.group);
        if (current &&
            (current.aimDistance > 1 ||
             (start && Math.hypot(current.bodyX - start.bodyX, current.bodyY - start.bodyY) > 1))) {
          registered = true;
          break;
        }
      }
      if (!registered) {
        // A stored-token document occasionally drops the first CDP pointer
        // delta. Re-issue the same real mouse move; the server still receives
        // every command through the ordinary input path.
        await o.page.mouse.move(1, 1);
        await o.page.waitForTimeout(30);
        await o.page.mouse.move(x, y, { steps: 4 });
      }
    }
    await o.page.waitForTimeout(ms);
    return session(o.group);
  };
  const stop = async o => move(o, 640, 450, 350);
  const liveScene = async o => {
    const scene = await readCombatScene(o.page);
    assert.ok(scene.now - scene.lastDraw < 500, 'Frozen renderer stopped drawing');
    return scene;
  };
  // Retirement uses simulation time. A paused world must keep stepping while
  // waiting for its delayed delete, even after the native fade has completed.
  const advanceScene = async observed => {
    await post('clock?mode=step&steps=2');
    return liveScene(observed);
  };
  return {
    async 'recorded-dandelion'() {
      await start('recorded-dandelion');
      const observed = await enter();
      const stages = [];
      let pointer;
      const seeds = (scene, source) => scene.entities.filter(entity =>
        entity.nativeProjectile?.type === 1 && !(entity.style.flags & 1) &&
        (!source || entity.nativeProjectile.source === source));
      const advance = async (read, predicate, description, limit = 400) => {
        let value;
        for (let step = 0; step < limit; step += 2) {
          if (pointer) await observed.page.mouse.move(pointer + (step % 4 ? 1 : 0), 450);
          await post('clock?mode=step&steps=2');
          await observed.page.waitForTimeout(60);
          value = await read();
          if (predicate(value)) return value;
        }
        throw new Error(`${description}: ${JSON.stringify(value)}`);
      };
      try {
        await post('clock?mode=manual');
        await post(`fixture?name=empty&group=${observed.group}`);
        await post('clock?mode=step&steps=12');
        await installNativeCanvasProbe(observed.page);
        for (const death of [false, true]) {
          const name = `recorded-dandelion${death ? '-death' : ''}`;
          assert.equal((await post(`fixture?name=${name}&group=${observed.group}`)).queued, true);
          await post('clock?mode=step&steps=2');
          await until(() => liveScene(observed), scene => {
            const plant = scene.entities.find(entity => entity.mob?.type === 36 && !(entity.style.flags & 1));
            return plant && seeds(scene, plant.handle).length === 10 &&
              seeds(scene, plant.handle).every(seed => seed.transformFollow === plant.handle &&
                seed.worldTransform.valid);
          }, 'Ten attached native Dandelion seeds');
          await observed.page.waitForTimeout(180);
          const attached = await liveScene(observed);
          const plant = attached.entities.find(entity => entity.mob?.type === 36 && !(entity.style.flags & 1));
          const original = seeds(attached, plant.handle);
          const handles = original.map(seed => seed.handle);
          const slots = [];
          for (const seed of original) {
            assert.equal(seed.petal, null, 'Attached seed uses native projectile component');
            assert.equal(seed.style.type, 14);
            // Recorded Rare seeds retain these dimensions after Factory enlarged the plant.
            assert.ok(Math.abs(seed.radius - 16.2) < 0.001);
            assert.ok(Math.abs(Math.hypot(seed.x, seed.y) - 81) < 0.01);
            const slot = (Math.atan2(seed.y, seed.x) + Math.PI * 2) % (Math.PI * 2) / (Math.PI / 5);
            assert.ok(Math.abs(slot - Math.round(slot)) < 0.001);
            slots.push(Math.round(slot) % 10);
            const rotation = plant.worldTransform.angle;
            const x = plant.worldTransform.x + seed.x * Math.cos(rotation) - seed.y * Math.sin(rotation);
            const y = plant.worldTransform.y + seed.x * Math.sin(rotation) + seed.y * Math.cos(rotation);
            assert.ok(Math.hypot(seed.worldTransform.x - x, seed.worldTransform.y - y) < 0.1,
              'Original parent transform places each seed around its plant');
          }
          assert.equal(new Set(slots).size, 10, 'Ten distinct 36 degree attachment slots');
          const attachedCanvas = await readNativeCanvasProbe(observed.page);
          const flower = attached.entities.find(entity => entity.player);
          const flowerDraw = attachedCanvas.discs.findLast(disc =>
            disc.style === '#ffe763' && Math.abs(disc.screenX - 640) < 0.1 &&
            Math.abs(disc.screenY - 450) < 0.1 && disc.radius === 23.5 && disc.alpha > 0.99);
          assert.ok(flowerDraw, 'Original flower draw establishes the current camera scale');
          const cameraScale = Math.hypot(...flowerDraw.matrix.slice(0, 2));
          const canvasSeedMeasurements = original.map(seed => {
            const expectedX = 640 + (seed.worldTransform.x - flower.worldTransform.x) * cameraScale;
            const expectedY = 450 + (seed.worldTransform.y - flower.worldTransform.y) * cameraScale;
            const draw = attachedCanvas.images.findLast(image => image.alpha > 0.99 &&
              image.source.type === 'HTMLCanvasElement' && image.destination.join(',') === '-24,-12,36,24' &&
              Math.hypot(image.matrix[4] - expectedX, image.matrix[5] - expectedY) < 0.15);
            assert.ok(draw, `Original native sprite draws at seed ${seed.handle}'s parent-transformed center`);
            const scale = Math.hypot(...draw.matrix.slice(0, 2));
            assert.ok(Math.abs(scale / cameraScale - seed.radius / 9) < 0.0001,
              'Original Dandelion bitmap scales with the seed radius');
            const angle = Math.atan2(draw.matrix[1], draw.matrix[0]) - seed.worldTransform.angle;
            assert.ok(Math.abs(Math.atan2(Math.sin(angle), Math.cos(angle))) < 0.0001,
              'Native sprite rotation follows the composed seed angle');
            assert.ok(draw.originPixel?.slice(0, 3).every(channel => channel > 240) && draw.originPixel[3] === 255,
              'The original native seed produces opaque white pixels at its logical center');
            return { handle: seed.handle, expectedX, expectedY, cameraScale, scale, draw };
          });
          await capture(observed, `recorded-dandelion${death ? '-death' : ''}-attached`);
          const before = await session(observed.group);
          // Stop outside neutral contact range before entering the attack orbit.
          await observed.page.keyboard.down('Shift');
          pointer = 940;
          await observed.page.mouse.move(940, 450);
          const approached = await advance(() => session(observed.group), current => current.defend &&
            current.bodyX >= before.bodyX + 55, 'Real input approaches the Dandelion with a retracted petal', 100);
          pointer = undefined;
          await observed.page.mouse.move(640, 450);
          await advance(() => session(observed.group), current => current.aimDistance < 1,
            'Original centered movement input');
          await observed.page.keyboard.up('Shift');
          await observed.page.mouse.down({ button: 'left' });
          const attacking = await advance(() => session(observed.group),
            current => current.attack && !current.defend, 'Original attack input reaches authority', 80);
          const released = await advance(() => liveScene(observed), scene => death
            ? !scene.entities.some(entity => entity.handle === plant.handle && !(entity.style.flags & 1)) &&
              seeds(scene).some(entity => handles.includes(entity.handle) && !entity.transformFollow)
            : seeds(scene).some(entity => handles.includes(entity.handle) && !entity.transformFollow),
          death ? 'Death burst detaches existing seeds' : 'Real petal hit triggers a finite native shot');
          const survivors = seeds(released).filter(entity => handles.includes(entity.handle));
          assert.ok(survivors.length > 0, 'Released seeds retain their original entity handles');
          if (death) assert.ok(survivors.every(seed => seed.transformFollow === 0),
            'Death burst clears every surviving native attachment');
          else assert.ok(survivors.some(seed => seed.transformFollow === plant.handle),
            'A normal shot leaves other seeds attached');
          assert.ok(seeds(released).every(seed => handles.includes(seed.handle)),
            'Firing never spawns replacement seed entities');
          const launched = survivors.filter(seed => !seed.transformFollow);
          if (!death) assert.equal(launched.length, 1, 'One native seed detaches for a normal shot');
          for (const seed of launched) {
            assert.ok(Math.abs(seed.x) > 1000 && Math.abs(seed.y) > 1000,
              'Detached native transform uses global coordinates');
          }
          const later = await advance(() => liveScene(observed), scene => launched.some(seed => {
            const next = scene.entities.find(entity => entity.handle === seed.handle);
            return next && Math.hypot(next.x - seed.x, next.y - seed.y) > 4;
          }), 'Detached seeds move under the real projectile simulation', 20);
          await observed.page.mouse.up({ button: 'left' });
          await advance(() => session(observed.group), current => !current.attack,
            'Original attack release');
          assert.deepEqual(observed.errors, []);
          await capture(observed, `recorded-dandelion${death ? '-death' : ''}-released`);
          stages.push({ death, ready, attached, handles, attachedCanvas, canvasSeedMeasurements, before, approached, attacking, released, later,
            canvas: await readNativeCanvasProbe(observed.page), native: await state() });
        }
        await save('recorded-dandelion', { stages });
      } catch (error) {
        await save('recorded-dandelion-failure', { error: error.stack, stages,
          scene: await readCombatScene(observed.page), canvas: await readNativeCanvasProbe(observed.page),
          native: await state() });
        await capture(observed, 'recorded-dandelion-failure');
        throw error;
      } finally { await observed.context.close(); }
    },
    async 'recorded-poison'() {
      await start('recorded-poison');
      const observed = await enter();
      let pointer;
      const flowerDiscs = probe => probe.discs.filter(disc =>
        Math.abs(disc.screenX - 640) < 2 && Math.abs(disc.screenY - 450) < 2 &&
        disc.radius > 20 && disc.radius < 26 && disc.alpha > 0.95 && disc.style !== '#000000');
      const advance = async (read, predicate, description, limit = 200) => {
        let value;
        for (let step = 0; step < limit; step += 2) {
          if (pointer) await observed.page.mouse.move(pointer + (step % 4 ? 1 : 0), 450);
          await post('clock?mode=step&steps=2');
          await observed.page.waitForTimeout(60);
          value = await read();
          if (predicate(value)) return value;
        }
        throw new Error(`${description}: ${JSON.stringify(value)}`);
      };
      try {
        await post('clock?mode=manual');
        await post(`fixture?name=empty&group=${observed.group}`);
        // Contact during the native spawn-protection window does not apply poison.
        await post('clock?mode=step&steps=110');
        await installNativeCanvasProbe(observed.page);
        await post(`fixture?name=recorded-poison-contact&group=${observed.group}`);
        await post('clock?mode=step&steps=2');
        const before = await until(() => liveScene(observed), scene =>
          scene.entities.some(entity => entity.mob?.type === 21) &&
          scene.entities.some(entity => entity.player && entity.effectFlags === 0),
        'Original flower before real Spider poison contact');
        const baseline = await until(() => readNativeCanvasProbe(observed.page), probe =>
          flowerDiscs(probe).length > 0, 'Original untinted flower Canvas fill');
        const baselineFill = flowerDiscs(baseline).at(-1);
        await capture(observed, 'recorded-poison-before');
        pointer = 940;
        await observed.page.mouse.move(940, 450);
        const poisoned = await advance(() => liveScene(observed), scene =>
          scene.entities.some(entity => entity.player && (entity.effectFlags & 1)),
        'Actual Spider contact sets native poison status');
        pointer = 300;
        await observed.page.mouse.move(300, 450);
        await advance(() => session(observed.group), current => current.bodyX <
          before.entities.find(entity => entity.player).x - 10, 'Retreat from the poisoning Spider');
        pointer = undefined;
        await observed.page.mouse.move(640, 450);
        await advance(() => session(observed.group), current => current.aimDistance < 1,
          'Centered input after poison contact');
        const tinted = await until(() => liveScene(observed), scene =>
          scene.entities.some(entity => entity.player && entity.faceRender.poison > 0.1),
        'Original native poison tint interpolation');
        const poisonCanvas = await until(() => readNativeCanvasProbe(observed.page), probe =>
          flowerDiscs(probe).some(disc => disc.now > tinted.now &&
            disc.pixel[2] > disc.pixel[0] && disc.pixel[0] > disc.pixel[1]),
        'Original poisoned flower draws purple after the contact flash fades');
        await capture(observed, 'recorded-poison-tinted');
        const cleared = await until(() => advanceScene(observed), scene =>
          scene.entities.some(entity => entity.player && entity.effectFlags === 0 &&
            entity.faceRender.poison < 0.01), 'Poison expiry clears native status and tint');
        const clearCanvas = await until(() => readNativeCanvasProbe(observed.page), probe =>
          flowerDiscs(probe).some(disc => disc.now > cleared.now && disc.style === baselineFill.style),
        'Original flower returns to its untinted Canvas fill');
        assert.deepEqual(observed.errors, []);
        await capture(observed, 'recorded-poison-cleared');
        await save('recorded-poison', { before, baseline, baselineFill, poisoned,
          tinted, poisonCanvas, cleared, clearCanvas, native: await state() });
      } catch (error) {
        await save('recorded-poison-failure', { error: error.stack,
          scene: await readCombatScene(observed.page), canvas: await readNativeCanvasProbe(observed.page),
          native: await state() });
        await capture(observed, 'recorded-poison-failure');
        throw error;
      } finally { await observed.context.close(); }
    },
    async 'recorded-shovel'() {
      const database = path.join(temporary, 'recorded-shovel.sqlite');
      await start('recorded-shovel', { database });
      const initial = await enter();
      const token = await initial.page.evaluate(() => localStorage.cp6_player_id);
      const storage = await initial.context.storageState();
      const previousOrigin = new URL(host.url).origin;
      await initial.context.close();
      await host.close();
      // Seed only isolated server equipment. The original client then joins
      // through its normal hello/Ready and activates Shovel with a real click.
      execFileSync('python3', ['-c',
        'import sqlite3,sys\n' +
        'with sqlite3.connect(sys.argv[1]) as db:\n' +
        ' db.execute("INSERT INTO inventory(account,type,rarity,count) VALUES(?,73,0,1) ON CONFLICT(account,type,rarity) DO UPDATE SET count=MAX(count,1)",(sys.argv[2],))\n' +
        ' db.execute("UPDATE equipment SET type=73,rarity=0 WHERE account=? AND slot=0",(sys.argv[2],))\n',
        database, token]);
      await start('recorded-shovel-restored', { database });
      storage.origins = storage.origins.map(entry => entry.origin === previousOrigin
        ? { ...entry, origin: new URL(host.url).origin } : entry);
      const observed = await enter(storage);
      try {
        await post('clock?mode=manual');
        await post(`fixture?name=empty&group=${observed.group}`);
        await post('clock?mode=step&steps=12');
        const before = await until(() => advanceScene(observed), scene =>
          !scene.entities.some(entity => entity.mob) && scene.entities.some(entity =>
            entity.player && entity.equipment[0].type === 73 && entity.effectFlags === 0),
        'Real Shovel loadout before underground activation');
        await installNativeCanvasProbe(observed.page);
        await observed.page.mouse.down({ button: 'right' });
        await until(async () => {
          await post('clock?mode=step&steps=2');
          return session(observed.group);
        }, current => current.defend, 'Original right-click defense input');
        // Activation and expiry use simulation time, including the current
        // Shovel's two-second activation delay. Keep the paused world advancing.
        const underground = await until(() => advanceScene(observed), scene =>
          scene.entities.some(entity => entity.player && (entity.effectFlags & 8)),
        'Shovel native underground flag');
        assert.ok(underground.recharge.filter(slot => slot.slot < 5).length === 5 &&
          underground.recharge.filter(slot => slot.slot < 5)
            .every(slot => slot.flags === 0 && slot.progress === 0),
        'Every equipped petal uses the native dark slot without a cross underground');
        const darkWidgets = underground.rechargeWidgets.filter(widget => widget.slot >= 0 && widget.slot < 5);
        assert.equal(darkWidgets.length, 5, 'Original renderer installed five petal slot widgets');
        await until(() => liveScene(observed), scene =>
          scene.rechargeWidgets.filter(widget => widget.slot >= 0 && widget.slot < 5)
            .every(widget => widget.progress < 0.01),
        'Original slot widgets finish fading to dark underground');
        const dotProbe = await until(() => readNativeCanvasProbe(observed.page), probe =>
          probe.dots.some(dot => Math.abs(dot.x - 640) < 2 && Math.abs(dot.y - 450) < 2 &&
            Math.abs(dot.radius - 25) < 0.01), 'Original layer5 underground black dot');
        await capture(observed, 'recorded-shovel-underground');
        await observed.page.mouse.up({ button: 'right' });
        await until(async () => {
          await post('clock?mode=step&steps=2');
          return session(observed.group);
        }, current => !current.defend, 'Original right-click release');
        const emerged = await until(() => advanceScene(observed), scene =>
          scene.entities.some(entity => entity.player && entity.effectFlags === 0),
        'Shovel expiry clears native underground flag');
        assert.ok(emerged.recharge.every(slot => !(slot.flags & 2)) &&
          emerged.recharge.some(slot => slot.progress < 65535),
        'Emerging clears disabled slots and starts their recharge');
        await waitVisibleWorld(observed.page);
        const emergedAt = await observed.page.evaluate(() => performance.now());
        await observed.page.waitForTimeout(100);
        const afterProbe = await readNativeCanvasProbe(observed.page);
        assert.ok(!afterProbe.dots.some(dot => dot.now > emergedAt &&
          Math.abs(dot.x - 640) < 2 && Math.abs(dot.y - 450) < 2 && Math.abs(dot.radius - 25) < 0.01),
        'Native underground dot stops after expiry');
        assert.deepEqual(observed.errors, []);
        await capture(observed, 'recorded-shovel-emerged');
        await save('recorded-shovel', { before, underground, emerged, dotProbe, afterProbe,
          native: await state() });
      } catch (error) {
        await save('recorded-shovel-failure', { error: error.stack,
          scene: await readCombatScene(observed.page), canvas: await readNativeCanvasProbe(observed.page),
          native: await state() });
        await capture(observed, 'recorded-shovel-failure');
        throw error;
      } finally { await observed.context.close(); }
    },
    async 'mob-health'() {
      await start('mob-health');
      const observed = await enter();
      try {
        await post('clock?mode=manual');
        await post(`fixture?name=empty&group=${observed.group}`);
        await post('clock?mode=step&steps=12');
        await until(() => advanceScene(observed), scene => !scene.entities.some(entity => entity.mob),
          'Initial ecology retired before mob health observation');
        await post(`fixture?name=orbit&group=${observed.group}`);
        await post('clock?mode=step&steps=2');
        const initial = await until(() => liveScene(observed), scene =>
          scene.entities.some(entity => entity.mob?.type === 1 && entity.healthFlags === 2),
        'Original Rock health component');
        const rock = initial.entities.find(entity => entity.mob?.type === 1);
        assert.equal(rock.secondaryHealth, 0, 'Mob presentation flags must not create a shield');
        const labels = await until(() => readNativeUi(observed.page, 250), labels =>
          ['Rock', 'Common'].every(text => labels.some(label => label.text === text &&
            label.at > initial.now && label.x > 0 && label.x < 1280 && label.y > 0 && label.y < 900)),
        'Original mob name and rarity drawn on the main canvas');
        const readBar = async () => {
          const labels = await readNativeUi(observed.page, 250);
          const name = labels.find(label => label.text === 'Rock');
          const rarity = labels.find(label => label.text === 'Common');
          if (!name || !rarity) return null;
          return observed.page.evaluate(({ name, rarity }) => {
            const canvas = Module.canvas, rect = canvas.getBoundingClientRect();
            const scaleX = canvas.width / rect.width, scaleY = canvas.height / rect.height;
            // The native bar lies between its name and rarity. Sample its green
            // pixels on the main canvas, including when it uses a cached image.
            const x = Math.max(0, Math.floor((Math.min(name.x, rarity.x) - rect.x - 40) * scaleX));
            const y = Math.max(0, Math.floor((name.y - rect.y + 6) * scaleY));
            const width = Math.min(canvas.width - x,
              Math.ceil((Math.abs(rarity.x - name.x) + 80) * scaleX));
            const height = Math.min(canvas.height - y,
              Math.ceil((rarity.y - name.y - 10) * scaleY));
            if (width <= 0 || height <= 0) return null;
            const pixels = canvas.getContext('2d').getImageData(x, y, width, height).data;
            let filledPixels = 0;
            for (let row = 0; row < height; ++row) {
              let run = 0;
              for (let column = 0; column < width; ++column) {
                const index = (row * width + column) * 4;
                const [r, g, b, a] = pixels.subarray(index, index + 4);
                run = r > 80 && g > 150 && b < 120 && g > r * 1.1 && a > 240 ? run + 1 : 0;
                filledPixels = Math.max(filledPixels, run);
              }
            }
            return { filledPixels, crop: { x, y, width, height } };
          }, { name, rarity });
        };
        const fullBar = await until(readBar, bar => bar?.filledPixels > 40,
          'Original mob health bar produces green pixels');
        await capture(observed, 'mob-health');
        await observed.page.mouse.down({ button: 'left' });
        const damaged = await until(async () => {
          await post('clock?mode=step&steps=2');
          await observed.page.waitForTimeout(40);
          return liveScene(observed);
        }, scene => scene.entities.some(entity => entity.handle === rock.handle &&
          entity.health > 0 && entity.health <= rock.health - 64),
        'Real petal contact reduces native mob health by at least a quarter');
        await observed.page.mouse.up({ button: 'left' });
        const damagedBar = await until(readBar, bar =>
          bar?.filledPixels > 0 && bar.filledPixels < fullBar.filledPixels * 0.85,
        'Original visible health bar shrinks after real damage');
        assert.deepEqual(observed.errors, []);
        await capture(observed, 'mob-health-damaged');
        await save('mob-health', { initial, labels, fullBar, damaged, damagedBar, native: await state() });
      } catch (error) {
        await save('mob-health-failure', { error: error.stack,
          scene: await readCombatScene(observed.page), labels: await readNativeUi(observed.page),
          native: await state() });
        await capture(observed, 'mob-health-failure');
        throw error;
      } finally { await observed.context.close(); }
    },
    async 'recorded-native'() {
      await start('recorded-native');
      const observed = await enter();
      try {
        await post('clock?mode=manual');
        await post(`fixture?name=empty&group=${observed.group}`);
        await post('clock?mode=step&steps=12');
        await until(() => advanceScene(observed), scene => !scene.entities.some(entity => entity.mob),
          'Initial ecology retired before native visual observation');
        await installNativeCanvasProbe(observed.page);
        assert.equal((await post(`fixture?name=recorded-native&group=${observed.group}`)).queued, true);
        // The host publishes every two simulation steps; guarantee that the
        // fixture has reached the ordinary socket publisher before observing.
        await post('clock?mode=step&steps=2');
        const early = await until(() => liveScene(observed), scene =>
          [1, 2, 5].every(type => scene.entities.some(entity =>
            entity.nativeProjectile?.type === type && entity.nativeProjectile.renderer &&
            !entity.transformFollow)) &&
          [0, 3].every(flags => scene.entities.some(entity =>
            entity.nativeWeb?.flags === flags && entity.style?.type === 2)) &&
          scene.entities.some(entity => entity.player && entity.secondaryHealth > 0),
        'Recorded native renderers, Spider Web and Shell shield');
        const descriptors = [
          { type: 1, source: 36, radius: 16.2, layer: 14, vtable: runtimeLayout.projectile.vtables.dandelion },
          { type: 2, source: 11, radius: 16.5, layer: 14, vtable: runtimeLayout.projectile.vtables.hornet },
          { type: 5, source: 27, radius: 10.5, layer: 11, vtable: runtimeLayout.projectile.vtables.bumble },
        ];
        for (const expected of descriptors) {
          const entity = early.entities.find(entity => entity.nativeProjectile?.type === expected.type &&
            !entity.transformFollow);
          assert.equal(entity.petal, null, 'Native effects must install their original component');
          assert.equal(entity.nativeProjectile.flags, 0);
          assert.equal(entity.nativeProjectile.vtable, expected.vtable);
          assert.equal(entity.style.type, expected.layer);
          assert.ok(Math.abs(entity.radius - expected.radius) < 0.0001);
          assert.ok(Math.hypot(entity.worldTransform.x - entity.x,
            entity.worldTransform.y - entity.y) < 0.1,
          'Free native projectile keeps absolute coordinates independently of its source');
          assert.equal(early.entities.find(source => source.handle === entity.nativeProjectile.source)?.mob?.type,
            expected.source, 'Native effect keeps its original mob source');
        }
        const web = early.entities.find(entity => entity.nativeWeb?.flags === 0 && entity.style?.type === 2);
        assert.equal(web.petal, null);
        assert.equal(web.nativeWeb.flags, 0);
        assert.equal(web.style.flags, 8);
        assert.equal(early.entities.find(source => source.handle === web.nativeWeb.source)?.mob?.type, 21);
        assert.ok(!web.transformFollow && Math.hypot(web.worldTransform.x - web.x,
          web.worldTransform.y - web.y) < 0.1,
        'Free Spider Web does not inherit its source transform');
        assert.ok(early.nativeWebPathReady && web.nativeWeb.opacity > 0,
          'Original Web renderer initialized its cached path and opacity');
        assert.ok(early.lightningEffects.length >= 3, 'Original Lightning effect vector received the chain');
        const player = early.entities.find(entity => entity.player);
        const electric = early.entities.find(entity => entity.nativeWeb?.flags === 3 && entity.style?.type === 2);
        assert.equal(electric.petal, null);
        assert.equal(electric.style.flags, 8);
        assert.equal(electric.nativeWeb.source, player.handle);
        assert.ok(Math.abs(electric.radius - 70) < 0.0001);
        assert.ok(electric.nativeWeb.opacity > 0);
        assert.ok(!electric.transformFollow && Math.hypot(electric.worldTransform.x - electric.x,
          electric.worldTransform.y - electric.y) < 0.1,
        'Free Electric Web does not inherit the flower transform');
        const source = type => early.entities.find(entity => entity.mob?.type === type);
        const dandelion = source(36), hornet = source(11), bumble = source(27);
        const expectedArcs = [
          [player.x - 210, player.y - 80, dandelion.x, dandelion.y],
          [dandelion.x, dandelion.y, hornet.x, hornet.y],
          [hornet.x, hornet.y, bumble.x, bumble.y],
        ];
        const matches = (stroke, arc) => {
          const [first, last] = stroke.endpoints;
          return [first.x, first.y, last.x, last.y].every((value, index) => Math.abs(value - arc[index]) < 0.1);
        };
        const drawn = await until(() => readNativeCanvasProbe(observed.page), probe =>
          expectedArcs.every(arc => probe.strokes.some(stroke => matches(stroke, arc))),
        'Original Canvas Lightning paths');
        for (const arc of expectedArcs) {
          const strokes = drawn.strokes.filter(stroke => matches(stroke, arc));
          assert.ok(strokes.some(stroke => stroke.alpha > 0.65 && stroke.whitePixels > 10),
            'Lightning path must produce white pixels at its world coordinates');
          assert.ok(strokes.every(stroke => Math.abs(stroke.width - 2.5) < 0.01),
            'Lightning uses the original 2.5 world-unit stroke');
        }
        await capture(observed, 'recorded-native');
        await observed.page.waitForTimeout(700);
        const late = await liveScene(observed), faded = await readNativeCanvasProbe(observed.page);
        for (const arc of expectedArcs) {
          const strokes = faded.strokes.filter(stroke => matches(stroke, arc));
          assert.ok(strokes.some(stroke => stroke.alpha > 0.02 && stroke.alpha < 0.35),
            'Original Lightning opacity falls during its 500 ms lifetime');
          assert.ok(faded.now - strokes.at(-1).now > 150, 'Expired Lightning stops drawing');
          const first = strokes[0];
          for (const stroke of strokes.slice(1)) {
            const expectedAlpha = first.alpha - (stroke.now - first.now) / 500;
            assert.ok(Math.abs(stroke.alpha - expectedAlpha) < 0.08,
              'Original Lightning fades linearly across 500 ms');
          }
        }
        assert.equal(late.lightningEffects.length, 0, 'Original renderer removes expired effects');
        assert.ok(late.entities.find(entity => entity.player)?.secondaryHealth > 0);
        assert.ok(late.entities.filter(entity => entity.mob).every(entity =>
          entity.healthFlags === 2 && entity.secondaryHealth === 0),
        'Unshielded mobs retain presentation flags while Shell shields the player');
        const labels = await until(() => readNativeUi(observed.page), labels =>
          ['Dandelion', 'Hornet', 'Rare'].every(text => labels.some(label => label.text === text)),
        'Original Rare mob health labels');
        assert.deepEqual(observed.errors, []);
        await save('recorded-native', { early, late, expectedArcs, labels, canvas: faded,
          native: await state() });
        await capture(observed, 'recorded-native-faded');
      } catch (error) {
        await save('recorded-native-failure', { error: error.stack,
          scene: await readCombatScene(observed.page),
          canvas: await readNativeCanvasProbe(observed.page), native: await state() });
        await capture(observed, 'recorded-native-failure');
        throw error;
      } finally {
        await observed.context.close();
      }
    },
    async 'flower-mobs'() {
      await start('flower-mobs');
      const observed = await enter();
      const stacks = [];
      observed.page.on('pageerror', error => stacks.push(error.stack));
      try {
        const stages = [];
        let previousHandles = [];
        for (let generation = 0; generation < 2; ++generation) {
          assert.equal((await post(`fixture?name=flower-mobs&group=${observed.group}`)).queued, true);
          const visibleMob = (scene, type) => scene.entities.find(entity =>
            entity.mob?.type === type && entity.mob.renderer && entity.health > 0 &&
            !(entity.style.flags & 1) && !previousHandles.includes(entity.handle));
          const scene = await until(async () => {
            assert.deepEqual(observed.errors, [], stacks.join('\n'));
            return readCombatScene(observed.page);
          }, scene => [63, 66, 70, 83].every(type => visibleMob(scene, type)),
          'Original flower-like mob renderers');
          for (const type of [63, 66, 70, 83]) {
            const entity = visibleMob(scene, type);
            assert.ok(entity.player, `Mob ${type} requires native flower state`);
            assert.equal(entity.healthFlags, 2, `Mob ${type} retains mob health rendering`);
          }
          previousHandles = scene.entities.filter(entity => entity.mob).map(entity => entity.handle);
          await observed.page.waitForTimeout(1200);
          const rendered = await liveScene(observed);
          assert.ok(rendered.lastDraw > scene.lastDraw, 'Original mob scene kept drawing');
          assert.deepEqual(observed.errors, [], stacks.join('\n'));
          stages.push(rendered);
        }
        await capture(observed, 'flower-mobs');
        await save('flower-mobs', { stages, stacks });
      } finally {
        await observed.context.close();
      }
    },
    async 'gallery'() {
      const database = path.join(temporary, 'mob-gallery.sqlite');
      await start('mob-gallery', { database });
      const original = await enter();
      let restored;
      const rockDefeats = account => Number(execFileSync('python3', ['-c',
        'import sqlite3, sys\n' +
        'from pathlib import Path\n' +
        'with sqlite3.connect(Path(sys.argv[1]).as_uri() + "?mode=ro", uri=True) as db:\n' +
        ' row = db.execute("SELECT count FROM mob_defeats WHERE account=? AND type=1 AND rarity=0", (sys.argv[2],)).fetchone()\n' +
        ' print(row[0] if row else 0)', database, account], { encoding: 'utf8' }));
      const recent = (o, label) => o.page.evaluate(text =>
        performance.now() - window.__worldProbe.labelLastSeen[text] < 300, label);
      const showRock = async o => {
        const rockDetails = "A rock. It doesn't do much.";
        for (let attempt = 0; attempt < 5; ++attempt) {
          await o.page.mouse.move(165, 27);
          await until(() => recent(o, 'Mob Gallery'), Boolean, 'original Gallery toolbar');
          await o.page.waitForTimeout(200);
          await o.page.mouse.click(165, 27, { delay: 120 });
          await o.page.waitForTimeout(250);
          await o.page.mouse.move(46, 136, { steps: 4 });
          await o.page.waitForTimeout(550);
          if (await recent(o, rockDetails)) {
            assert.equal(await recent(o, '45.5%'), true, 'Common Rock tooltip shows its loot odds');
            return;
          }
        }
        assert.fail('The original Gallery did not open and show the Rock tooltip');
      };
      try {
        const account = await original.page.evaluate(() => localStorage.getItem('cp6_player_id'));
        assert.ok(account, 'The original client has a saved guest identity');
        const initial = await state();
        const mobs = initial.world.entities.filter(entity => entity.kind === 'mob');
        assert.ok(mobs.length > 3, 'Production Garden populated its spawn areas');
        assert.ok(new Set(mobs.map(entity => entity.type)).size > 3, 'Garden spawned multiple species');
        assert.equal((await post(`fixture?name=target&group=${original.group}`)).queued, true);
        const activeMobs = value => value.world.entities.filter(entity => entity.kind === 'mob');
        const isolated = await until(state, value => {
          const active = activeMobs(value);
          return active.length === 1 && active[0].type === 1 && active[0].rarity === 0;
        }, 'Isolated Common Rock for gallery verification');
        const [target] = activeMobs(isolated);
        const fighter = await stop(original);
        const previousCount = rockDefeats(account);
        await original.page.mouse.down({ button: 'left' });
        await until(state, value => value.world.events.some(event =>
          event.sequence > isolated.world.eventCursor && event.type === 'death' &&
          event.slot === target.slot && event.generation === target.generation &&
          event.attackerLife === fighter.life),
        'original controls defeat fixture Rock');
        await original.page.mouse.up({ button: 'left' });
        await until(() => session(original.group), current =>
          current.sentProfileVersion > fighter.profileVersion &&
          current.confirmedTick >= current.profileDeliveryTick,
        'Original client received the defeat profile');
        const count = rockDefeats(account);
        assert.equal(count, previousCount + 1, 'A Rock defeat adds exactly one to the gallery');
        await showRock(original);
        await capture(original, 'gallery');

        const storage = await original.context.storageState();
        const oldOrigin = new URL(host.url).origin;
        await original.context.close();
        await host.close();
        await start('mob-gallery-restart', { database });
        const restoredCount = rockDefeats(account);
        assert.equal(restoredCount, count, 'Gallery defeats survive a host restart');
        storage.origins = storage.origins.map(entry => entry.origin === oldOrigin
          ? { ...entry, origin: new URL(host.url).origin } : entry);
        restored = await enter(storage);
        assert.equal(await restored.page.evaluate(() => localStorage.getItem('cp6_player_id')), account);
        await post(`fixture?name=empty&group=${restored.group}`);
        await until(state, value => activeMobs(value).length === 0, 'Isolated restarted gallery');
        await showRock(restored);
        await capture(restored, 'gallery-restart');
        await save('gallery', { previousCount, count, restoredCount });
      } catch (error) {
        await capture(restored ?? original, 'gallery-failure');
        throw error;
      } finally {
        await original.context.close();
        await restored?.context.close();
      }
    },
    async 'abandon'() {
      await start('abandon');
      const o = await enter();
      try {
        await post('fixture?name=empty');
        const entered = await session(o.group);
        // Run past f1938's 1231-frame telemetry interval (~21 seconds).
        for (const [x, y] of [[1120, 450], [160, 450], [640, 140], [640, 780],
          [1120, 450], [160, 450]]) {
          await move(o, x, y, 4500);
        }
        await stop(o);
        const moving = await until(() => session(o.group),
          s => s?.scaleTelemetryRequests > 0, 'original periodic renderer telemetry', 30000);
        const scene = await liveScene(o);
        assert.equal(moving.unsupportedTypes, 0, 'Ordinary movement emitted unsupported feedback');
        assert.ok(moving.requestAck > entered.requestAck + 60, 'Periodic telemetry stalled input ACKs');
        assert.ok(!Object.keys(scene.labels).some(label => label.includes('this action is not available yet')));
        const upright = scene.entities.find(e => e.player);
        assert.equal(upright?.angle, 0);
        assert.equal(upright.secondaryHealth, 0);
        const abandon = async () => {
          const before = await session(o.group);
          const hoveredAt = await o.page.evaluate(() => performance.now());
          await o.page.mouse.move(210, 27);
          await until(() => o.page.evaluate(since =>
            window.__worldProbe.labelLastSeen['Abandon game'] >= since, hoveredAt),
          Boolean, 'active Abandon toolbar after title transition');
          await o.page.mouse.click(210, 27);
          const world = await waitWorld(o.page,
            w => w.viewFlags === 4 && !w.followedEntity && !w.transform,
            'Abandon returned to the original Ready page');
          await until(() => o.page.evaluate(() => {
            const seen = window.__worldProbe.labelLastSeen.Ready;
            return seen && performance.now() - seen < 500;
          }), Boolean, 'Ready label after Abandon');
          const left = await session(o.group);
          assert.equal(left.playing, false);
          assert.equal(left.life, 0);
          assert.ok(!(await liveScene(o)).entities.some(e => e.player));
          // The Ready hit target appears during the original title fade. As
          // with initial login, inspect state before retrying an early click.
          for (let attempt = 0; attempt < 5; ++attempt) {
            await o.page.mouse.click(709, 464);
            try {
              await waitWorld(o.page,
                w => w.viewFlags === 0 && w.followedHandle === before.entityHandle + 32768 && w.transform,
                'Ready after Abandon installed a new player', 1200);
              break;
            } catch (error) {
              const current = await session(o.group);
              const view = await readWorld(o.page);
              if (attempt === 4 || current.playing || view.viewFlags !== 4) throw error;
            }
          }
          const next = await until(() => session(o.group),
            s => s?.playing && s.life && s.life !== before.life, 'new life after Abandon');
          const player = (await liveScene(o)).entities.find(e => e.player);
          assert.equal(player?.health, 255);
          assert.equal(player.secondaryHealth, 0);
          assert.equal(player.angle, 0);
          await waitVisibleWorld(o.page);
          await stop(o);
          return { before, world, left, next };
        };
        const first = await abandon();
        const second = await abandon();
        await save('abandon', { entered, moving, first, second, scene, native: await state() });
        await capture(o, 'abandon');
      } catch (error) {
        await save('abandon-failure', { native: await state(), scene: await liveScene(o), world: await readWorld(o.page) });
        await capture(o, 'abandon-failure');
        throw error;
      } finally { await o.context.close(); }
    },
    async 'movement'() {
      await start('movement');
      const o = await enter();
      try {
        await post(`fixture?name=empty&group=${o.group}`);
        const livePetals = (scene) => scene.entities.filter((entity) =>
          entity.petal && entity.health > 0 && !(entity.style.flags & 1));
        const initialScene = await until(() => liveScene(o), scene =>
          livePetals(scene).length === 5, 'Five live starter petals');
        const initialPlayer = initialScene.entities.find(e => e.player);
        assert.equal(initialPlayer?.health, 255, 'Player must enter with full health');
        assert.equal(initialPlayer.secondaryHealth, 0, 'Player must enter without a shield');
        assert.equal(initialPlayer.angle, 0, 'Player flower must start upright');
        assert.equal(livePetals(initialScene).filter(e => e.petal.type === 1 && e.petal.rarity === 0).length,
          5, 'First entry must equip five Common Basic petals');
        const first = await stop(o);
        const still = await stop(o);
        assert.ok(Math.hypot(still.bodyX - first.bodyX, still.bodyY - first.bodyY) < 2);
        // Poll for the first authoritative movement after each real pointer
        // move instead of sampling at a fixed delay; the frozen client can take
        // several display frames to encode and publish the first input command.
        const directions = [];
        const shuttle = async (x, y) => {
          const before = await session(o.group);
          await o.page.mouse.move(x, y, { steps: 4 });
          const deadline = Date.now() + 3000;
          let current = before;
          while (Date.now() < deadline) {
            await o.page.waitForTimeout(80);
            current = await session(o.group);
            if (current &&
                Math.hypot(current.bodyX - before.bodyX, current.bodyY - before.bodyY) > 5) break;
          }
          await o.page.mouse.move(640, 450);
          // Movement continues until the native client sends its centered
          // input. Sample each direction after that stop has reached authority;
          // sampling before it lets the previous leg's tail cancel the next leg.
          const stopped = await until(() => session(o.group), value =>
            value.inputRequests > current.inputRequests && value.aimDistance < 1,
          'Centered native input stopped the directional movement');
          directions.push({ pointer: { x, y }, before, moving: current, stopped });
          const player = (await liveScene(o)).entities.find(e => e.player);
          assert.equal(player?.angle, 0, 'Movement rotated the player flower');
          assert.equal(player.secondaryHealth, 0, 'Movement granted a shield');
          return stopped;
        };
        const right = await shuttle(1120, 450), left = await shuttle(160, 450);
        const up = await shuttle(640, 140), down = await shuttle(640, 780);
        const nativeAfter=await state();
        await save('movement-after-directions',{still,right,left,up,down,directions,native:nativeAfter});
        assert.ok(right.bodyX > still.bodyX + 5 && left.bodyX < right.bodyX - 5,
          `two-direction movement failed: ${JSON.stringify({still:{x:still.bodyX,y:still.bodyY,aim:still.aimAngle,dist:still.aimDistance},right:{x:right.bodyX,y:right.bodyY,aim:right.aimAngle,dist:right.aimDistance},left:{x:left.bodyX,y:left.bodyY,aim:left.aimAngle,dist:left.aimDistance}})}`);
        assert.ok(up.bodyY < left.bodyY - 5 && down.bodyY > up.bodyY + 5);
        await stop(o);
        await o.page.mouse.down({ button: 'left' });
        const attack = await until(() => session(o.group), s => s?.attack, 'left attack');
        await o.page.mouse.up({ button: 'left' });
        await o.page.mouse.down({ button: 'right' });
        const defend = await until(() => session(o.group), s => s?.defend, 'right defend');
        await o.page.mouse.up({ button: 'right' });
        await stop(o);
        const scene = await liveScene(o);
        assert.ok(scene.entities.some(e => e.petal?.type === 1));
        assert.ok(scene.entities.filter(e => e.petal).every(e => e.petal.type === 1));
        assert.ok(!scene.entities.some(e => e.mob && e.health > 0),
          'The movement scene remains isolated from live mobs');
        await save('movement', { first, still, right, left, up, down, directions, attack, defend, scene, native: await state() });
        await capture(o, 'movement');
      } finally { await o.context.close(); }
    },
    async 'multiplayer'() {
      await start('multiplayer');
      const a = await enter(), b = await enter();
      try {
        assert.notEqual(await a.page.evaluate(() => localStorage.getItem('cp6_player_id')), await b.page.evaluate(() => localStorage.getItem('cp6_player_id')));
        await post('fixture?name=empty');
        // The two guests spawn 64 units apart on the same east-west line.
        // Move B clear of A's westward path before measuring independence.
        await move(b, 640, 780, 800); await stop(b);
        await stop(a); await stop(b);
        const initial = { a: await session(a.group), b: await session(b.group) };
        const movedA = await move(a, 160, 450);
        const stationaryB = await session(b.group);
        assert.ok(movedA.bodyX < initial.a.bodyX - 5);
        assert.ok(Math.hypot(stationaryB.bodyX - initial.b.bodyX, stationaryB.bodyY - initial.b.bodyY) < 2,
          `B moved while A moved: ${JSON.stringify({initial: initial.b, stationaryB, movedA})}`);
        await stop(a);
        const movedB = await move(b, 640, 140);
        assert.ok(movedB.bodyY < stationaryB.bodyY - 5);
        await stop(b);
        await a.page.mouse.down({ button: 'left' });
        await until(() => session(a.group), s => s.attack, 'A attack');
        assert.equal((await session(b.group)).attack, false);
        await a.page.mouse.up({ button: 'left' });
        const sceneA = await liveScene(a), sceneB = await liveScene(b);
        assert.equal(sceneA.entities.filter(e => e.player).length, 2);
        assert.equal(sceneB.entities.filter(e => e.player).length, 2);
        for (const scene of [sceneA, sceneB]) {
          const players = scene.entities.filter(e => e.player);
          const own = players.find(e => e.handle === 32769);
          assert.ok(players.every(e => e.style?.type === 16), 'Native flower layer');
          assert.equal(scene.entities.filter(e => e.style?.type === 15 && e.petal?.owner === own.handle && !(e.style.flags & 1)).length, 5,
            'Only the local orbiting petals are promoted above the other flower');
        }
        for (const [o, label] of [[a,'A'],[b,'B']]) await capture(o, `multiplayer-${label}`);
        await save('multiplayer', { initial, movedA, stationaryB, movedB, sceneA, sceneB, native: await state() });
      } catch (error) {
        await save('multiplayer-failure', { error: error.stack, sceneA: await readCombatScene(a.page),
          sceneB: await readCombatScene(b.page), native: await state() });
        await capture(a, 'multiplayer-failure-A');
        await capture(b, 'multiplayer-failure-B');
        throw error;
      } finally { await a.context.close(); await b.context.close(); }
    },
    async 'collision'() {
      await start('collision');
      const o = await enter();
      try {
        const beforeWall = (await state()).world.eventCursor;
        await post('fixture?name=wall');
        const contact = await until(state, s => s.world.events.some(e =>
          e.sequence > beforeWall && e.type === 'knockback'), 'body contact knockback');
        const trajectory = [];
        for (const [x,y] of [[640,80],[80,80],[1200,80],[640,800]]) {
          trajectory.push(await move(o,x,y,700));
          const native = await state();
          for (const entity of native.world.entities.filter(e => e.kind === 'player')) {
            assert.ok(Number.isFinite(entity.x) && Number.isFinite(entity.y));
            assert.equal(entity.blocked, false, 'Player entered solid Garden geometry');
          }
        }
        const beforeOrbit = (await state()).world.eventCursor;
        await post('fixture?name=orbit');
        await stop(o);
        await o.page.mouse.down({ button:'left' });
        const petalContact = await until(state, s => s.world.events.some(e =>
          e.sequence > beforeOrbit && e.type === 'health-change' && e.cause === 'petal-contact'),
        'petal narrow-phase contact');
        await o.page.mouse.up({ button:'left' });
        await capture(o,'collision');
        await save('collision',{contact, trajectory, petalContact, scene:await liveScene(o)});
      } finally { await o.context.close(); }
    },
    async 'combat-death'() {
      await start('combat-death');
      const o = await enter();
      let navigations = 0;
      o.page.on('framenavigated', f => { if(f === o.page.mainFrame()) ++navigations; });
      try {
        await post('fixture?name=target');
        await stop(o);
        const before = await session(o.group);
        await o.page.mouse.down({button:'left'});
        const killed = await until(state, s => s.world.events.some(e => e.type === 'death' && e.life !== before.life), 'normal combat kill');
        await o.page.mouse.up({button:'left'});
        await capture(o,'combat-death-kill');
        await until(() => liveScene(o), scene => scene.entities.some(entity =>
          entity.player && entity.health > 0 && !(entity.effectFlags & 32)),
        'Spawn protection expired before the lethal contact');
        await post('fixture?name=death');
        const dead = await until(() => session(o.group), s => s?.playerPhase === 2, 'normal body contact death');
        await move(o,1120,450,350);
        const afterDead = await session(o.group);
        assert.equal(dead.bodyX,afterDead.bodyX);
        await post('fixture?name=empty');
        const deathScreen = (source) => until(() => liveScene(o), s =>
          s.entities.some(e => e.player && e.health === 0) && !s.entities.some(e => e.mob) &&
          s.now - s.labels['You were destroyed by:'] < 500 && s.now - s.labels.Continue < 500 &&
          Object.entries(s.labels).some(([label, seen]) => source.test(label) && s.now - seen < 500),
        `death screen names ${source}`);
        const rockDeath = await deathScreen(/\bRock\b/);
        await capture(o,'combat-death-dead');
        await o.page.mouse.move(640,450);
        await o.page.waitForTimeout(3100);
        const returnedHome = async (button) => {
          await waitWorld(o.page, w => w.viewFlags === 4 && !w.followedEntity && !w.transform,
            `${button} returned to the original Ready page`);
          await until(() => liveScene(o), s => s.now - s.labels.Ready < 500,
            `Ready label after ${button}`);
          const left = await session(o.group);
          assert.equal(left.playing, false);
          assert.equal(left.life, 0);
          return left;
        };
        // The frozen Continue hit target is at (640,525) in the 1280x900 canvas.
        await o.page.mouse.click(640,525,{delay:80});
        const left = await returnedHome('Continue');
        await capture(o,'combat-death-home');
        await ready(o, before.entityHandle + 32768);
        const reentered = await session(o.group);
        assert.ok(reentered.life && reentered.life !== before.life, 'Ready did not create a fresh life');
        await waitVisibleWorld(o.page);
        await post('kill');
        const unknownDeath = await deathScreen(/^A mysterious entity$/i);
        // The first kill adds the Gallery button and moves Abandon one slot right.
        await o.page.mouse.move(394,27);
        await until(() => liveScene(o), s => s.now - s.labels['Abandon game'] < 500,
          'Abandon toolbar while dead after unlocking the Gallery');
        await o.page.mouse.click(394,27,{delay:80});
        const abandoned = await returnedHome('Abandon');
        assert.equal(navigations,0,'Leaving a run reloaded the document');
        const decoded = await decodeObservedFrames(o.page);
        await save('combat-death',{before,killed,dead,afterDead,rockDeath,left,reentered,unknownDeath,abandoned,navigations,decoded,native:await state()});
      } finally { await o.context.close(); }
    },
    async 'drop-flight'() {
      await start('drop-flight');
      const observed = await enter();
      const stages = [];
      try {
        await post('clock?mode=manual');
        await post(`fixture?name=empty&group=${observed.group}`);
        await post('clock?mode=step&steps=20');
        await observed.page.waitForTimeout(200);
        await installNativeCanvasProbe(observed.page);
        await post('fixture?name=drop');
        await post('clock?mode=step&steps=2');
        const isFixtureDrop = (entity) => entity.drop?.renderer && entity.drop.type === 1 &&
          entity.drop.rarity === 1 && !entity.drop.collected && !(entity.style.flags & 1);
        const ground = await until(() => liveScene(observed), scene =>
          scene.entities.some(isFixtureDrop),
        'Native ground drop before pickup');
        const drop = ground.entities.find(isFixtureDrop);
        assert.equal(drop.style.type, 10, 'Ground drops render below mobs');
        await observed.page.waitForTimeout(220);
        const groundCanvas = await readNativeCanvasProbe(observed.page);
        const flower = ground.entities.find(entity => entity.player);
        const flowerDraw = groundCanvas.discs.findLast(disc => disc.style === '#ffe763' &&
          Math.hypot(disc.screenX - 640, disc.screenY - 450) < 2);
        assert.ok(flowerDraw, 'Original flower supplies the world-to-screen scale');
        const scale = Math.hypot(flowerDraw.matrix[0], flowerDraw.matrix[1]);
        const screenX = 640 + (drop.x - flower.x) * scale;
        const screenY = 450 + (drop.y - flower.y) * scale;
        const card = groundCanvas.images.findLast(image =>
          Math.hypot(image.centerX - screenX, image.centerY - screenY) < 25);
        assert.ok(card, 'The original Canvas draws the drop on the ground');
        await capture(observed, 'drop-flight-ground');
        let collected;
        for (let tick = 0; tick < 45; ++tick) {
          await observed.page.mouse.move(1000 + tick % 2, 450);
          await observed.page.waitForTimeout(35);
          await post('clock?mode=step&steps=2');
          await observed.page.waitForTimeout(35);
          const scene = await liveScene(observed);
          stages.push(scene);
          if (scene.entities.find(entity => entity.handle === drop.handle)?.drop?.collected) {
            collected = scene;
            break;
          }
        }
        assert.ok(collected, 'Approaching the drop starts native collection');
        const flight = collected.entities.find(entity => entity.handle === drop.handle);
        const collector = collected.entities.find(entity => entity.player);
        assert.equal(flight.drop.count, 1, 'Native collection retains the drop stack count');
        assert.ok(Math.hypot(flight.x - collector.x, flight.y - collector.y) < 1,
          'The native transform receives the collecting flower position');
        assert.equal(flight.style.flags & 1, 0, 'Collection uses its flight instead of death fade');
        await observed.page.mouse.move(640, 450);
        await observed.page.waitForTimeout(280);
        const flightCanvas = await readNativeCanvasProbe(observed.page);
        // The original cache recreates its Canvas at each animated scale.
        // Match the drop renderer's destination rectangle across those sources.
        const images = flightCanvas.images.filter(image =>
          image.destination.length === card.destination.length &&
          image.destination.every((value, index) => Math.abs(value - card.destination[index]) < 0.01) &&
          image.now >= collected.now - 60);
        assert.ok(images.length >= 2, 'The native drop remains drawn during collection');
        const distances = images.map(image => Math.hypot(image.centerX - 640, image.centerY - 450));
        assert.ok(Math.min(...distances) < 15 && Math.max(...distances) > 25,
          'The original drop animation flies toward the flower');
        await capture(observed, 'drop-flight-collected');
        await post('clock?mode=step&steps=10');
        const gone = await until(() => advanceScene(observed), scene =>
          !scene.entities.some(entity => entity.handle === drop.handle), 'Completed drop retirement');
        assert.equal(gone.inventory[11], 1, 'Collection commits the inventory exactly once');
        await save('drop-flight', { ground, groundCanvas, card, collected,
          flightCanvas, distances, gone, native: await state() });
      } catch (error) {
        await save('drop-flight-failure', { error: error.stack, stages,
          scene: await readCombatScene(observed.page), canvas: await readNativeCanvasProbe(observed.page),
          native: await state() });
        await capture(observed, 'drop-flight-failure');
        throw error;
      } finally { await observed.context.close(); }
    },
    async 'pickup'() {
      const database=path.join(temporary,'pickup.sqlite');
      await start('pickup',{database});
      const a=await enter(), b=await enter(), c=await enter();
      let restored;
      try {
        const beforeDrop = (await state()).world.eventCursor;
        await post('fixture?name=drop');
        const dropFixture = await until(state, value => value.world.events.some(event =>
          event.sequence > beforeDrop && event.type === 'fixture' && event.cause === 'drop'),
        'Public pickup fixture applied');
        const fixtureSequence = dropFixture.world.events.find(event =>
          event.sequence > beforeDrop && event.type === 'fixture' && event.cause === 'drop').sequence;
        // SQLite retains the journal only until the winning profile is confirmed.
        const commits = (value) => value.world.events.filter(event =>
          event.sequence > fixtureSequence && event.type === 'pickup');
        await stop(a); await stop(b); await stop(c);
        await until(()=>readCombatScene(a.page),s=>s.entities.some(e=>e.drop?.renderer),'visible original drop');
        await capture(a,'pickup-drop');
        // Three isolated original clients all approach the same public drop.
        // Some background headless documents drop their first pointer events;
        // give each client several real attempts and stop once one durable
        // transaction commits. The simultaneous-contention ordering itself is
        // asserted by the native two-player race test.
        for (const o of [a,b,c]) {
          await o.page.bringToFront();
          for (let attempt=0; attempt<5 && !commits(await state()).length; ++attempt) {
            await move(o,1120,450,700);
            await stop(o);
          }
          if (commits(await state()).length) break;
        }
        const committed = await until(state, value => commits(value).length === 1,
          'Single durable public pickup');
        const count=s=>s.inventory[11];
        const [sceneA,sceneB,sceneC]=await until(
          ()=>Promise.all([a,b,c].map(o=>readCombatScene(o.page))),
          scenes=>scenes.reduce((sum,s)=>sum+count(s),0)===1&&
            scenes.every(s=>!s.entities.some(e=>e.drop)),
          'committed inventory and completed pickup animation');
        assert.equal(count(sceneA)+count(sceneB)+count(sceneC),1);
        assert.equal(sceneA.entities.filter(e=>e.drop).length,0);
        await move(a,160,450,350);await move(a,1120,450,350);await stop(a);
        assert.equal(commits(await state()).length, 1);
        const winner=count(sceneA)?a:count(sceneB)?b:c;
        const storage=await winner.context.storageState();
        const beforeDisconnect=(await session(winner.group)).confirmedTick;
        await post('disconnect');
        await until(()=>session(winner.group),s=>s?.confirmedTick>beforeDisconnect+2,'pickup connection recovery',20000);
        await until(()=>readCombatScene(winner.page),s=>s.inventory[11]===1&&s.now-s.lastDraw<500,'reconnected inventory');
        for(const [o,label] of [[a,'A'],[b,'B'],[c,'C']])await capture(o,`pickup-${label}`);
        await save('pickup',{committed,sceneA,sceneB,sceneC,native:await state()});
        const oldOrigin=new URL(host.url).origin;
        await a.context.close();await b.context.close();await c.context.close();
        await host.close();
        await start('pickup-restart',{database});
        storage.origins=storage.origins.map(origin=>({...origin,origin:origin.origin===oldOrigin?new URL(host.url).origin:origin.origin}));
        restored=await enter(storage);
        await until(()=>readCombatScene(restored.page),s=>s.inventory[11]===1,'restart durable inventory');
        await capture(restored,'pickup-restart');
      } finally { for(const o of [a,b,c,restored])if(o)await o.context.close(); }
    },
    async 'world-reconnect'() {
      await start('world-reconnect');
      const reconnect=await runReconnectCase({browser,host,output:path.join(output,'world-reconnect-physical')});
      const physical=reconnect.after;
      const live=sessions(physical).filter(s=>s.playing&&s.life);
      assert.ok(live.length>=1,'reconnected original session is not live');
      assert.equal(physical.world.entities.filter(e=>e.kind==='player'&&e.life===live[0].life).length,1,
        'reconnected identity owns more than one authoritative body');
      assert.equal(new Set(live.map(s=>s.group)).size,1,
        'reconnected identity spans more than one logical controller group');
      // A fresh document with the same account replaces the old run.
      // Only a physical reconnect on the original document retains its life.
      await host.close();
      await start('world-reconnect-identity');
      const a=await enter();
      let b;
      try {
        await post('fixture?name=empty');
        await stop(a);
        const before=await session(a.group);
        const storage=await a.context.storageState();
        b=await enter(storage);
        const fresh=await session(b.group);
        assert.notEqual(fresh.group,before.group,'duplicate identity reused the old logical group');
        assert.notEqual(fresh.life,before.life,'a new document must start a new life');
        const native=await state();
        assert.deepEqual(native.world.entities.filter(e=>e.kind==='player').map(e=>e.life),
          [fresh.life], 'the new document must own the only authoritative body');
        assert.ok(!sessions(native).some(s=>s.group===before.group),
          'old document retained controller state');
        assert.ok(sessions(native).some(s=>s.group===fresh.group&&s.currentController),
          'replacement document did not own controller state');
        await capture(b,'world-reconnect-replaced');
        await save('world-reconnect',{reconnect,physical,before,fresh,native,scene:await liveScene(b)});
      } finally {
        await a.context.close();
        if(b)await b.context.close();
      }
    },
    async 'backpressure'() {
      await start('backpressure', { transport: {} });
      const o = await enter();
      let navigations=0;
      o.page.on('framenavigated', f=>{if(f===o.page.mainFrame())++navigations;});
      try {
        await o.page.evaluate(layout => {
          window.__worldNetworkTickSampling = true;
          window.__worldNetworkTickSamples = [];
          const sample = () => {
            if (!window.__worldNetworkTickSampling) return;
            const u32 = offset => Module.HEAPU32[offset >>> 2];
            const root = layout.globals.world;
            window.__worldNetworkTickSamples.push({ at: performance.now(),
              maxTick: u32(root + layout.world.maxTick),
              latestTick: u32(root + layout.world.latestTick) });
            requestAnimationFrame(sample);
          };
          sample();
        }, runtimeLayout);
        await post('fixture?name=empty');
        const before=await stop(o);
        host.transport.set({latencyMs:60,jitterMs:35,bytesPerSecond:24000,fragmentBytes:512,maxQueuedBytes:262144});
        const delayed=await move(o,1120,450,1300);
        assert.ok(delayed.bodyX>before.bodyX+5,'Delayed input stopped authoritative movement');
        await stop(o);
        host.transport.reset('forced-loss');
        const recovered=await until(()=>session(o.group),s=>s?.confirmedTick>delayed.confirmedTick&&s.tick>delayed.tick+3,'TCP loss recovery',20000);
        assert.equal(recovered.life,before.life);
        host.transport.set({latencyMs:200,bytesPerSecond:1000,fragmentBytes:128,maxQueuedBytes:1024});
        await o.page.waitForTimeout(1300);
        host.transport.set({latencyMs:0,jitterMs:0,bytesPerSecond:0,fragmentBytes:65536,maxQueuedBytes:262144});
        const slow=host.transport.snapshot();
        assert.ok(slow.serverToClient.peakQueuedBytes<=262144);
        await until(()=>session(o.group),s=>s?.confirmedTick>recovered.confirmedTick,'slow transport recovery',20000);
        const beforeFlood=(await state()).transport.queueOverflows;
        await post('saturate');
        const bounded=await until(state,s=>s.transport.queueOverflows>beforeFlood,'native output queue bound');
        assert.ok(bounded.transport.maximumQueuedFrames<=128);
        assert.ok(bounded.transport.maximumQueuedBytes<=4*1024*1024);
        await until(()=>session(o.group),s=>s?.confirmedTick>recovered.confirmedTick,'recovery after saturation',20000);
        await waitVisibleWorld(o.page);
        const decoded=await decodeObservedFrames(o.page);
        const ticks=decoded.filter(f=>f.direction==='server-to-client'&&f.opcode===transport.world_snapshot).map(f=>{
          const b=Buffer.from(f.logicalHex,'hex');let cursor=1;
          const read=()=>{let value=0,shift=0;while(true){const x=b[cursor++];value+=(x&127)*2**shift;if(!(x&128))return value;shift+=7;}};
          read();return read();
        });
        // The original reader receipts old replay ticks and tick-zero pooled
        // handshakes while skipping their projections. Check its accepted world
        // clock directly, rather than requiring raw arrivals across sockets to
        // be monotonic (f1434, pooled-resume-order-audit.md).
        const nativeAfter = await session(o.group);
        const finalWorld = await waitWorld(o.page, world =>
          world.maxTick >= recovered.tick && world.followedHandle === nativeAfter.entityHandle &&
          Math.hypot(world.x - nativeAfter.bodyX, world.y - nativeAfter.bodyY) < 1,
        'Recovered original projection converged to its authoritative body');
        const clientTicks = await o.page.evaluate(() => {
          window.__worldNetworkTickSampling = false;
          return window.__worldNetworkTickSamples;
        });
        assert.ok(clientTicks.length > 2, 'Original world clock was sampled throughout transport recovery');
        for (let i = 1; i < clientTicks.length; ++i)
          assert.ok(clientTicks[i].maxTick >= clientTicks[i - 1].maxTick,
            'Network recovery rolled back the original accepted projection tick');
        assert.ok(clientTicks.at(-1).maxTick > clientTicks[0].maxTick,
          'Original accepted projection clock did not advance during recovery');
        assert.equal(nativeAfter.life, before.life, 'Transport recovery changed the live body');
        assert.equal(navigations,0);
        await capture(o,'backpressure');
        await save('backpressure',{before,delayed,recovered,slow,transport:host.transport.snapshot(),bounded,ticks,clientTicks,finalWorld,navigations,native:await state()});
      } finally {await o.context.close();}
    },
    async 'clock'() {
      await start('clock');
      const o=await enter();
      try {
        const scenarios=[];
        for(const manual of [false,true]) {
          await post(`clock?mode=${manual?'manual':'realtime'}`);
          await post('fixture?name=target');
          if(manual)await post('clock?mode=step&steps=2');
          await stop(o);
          const begin=(await state()).world.eventCursor;
          await o.page.mouse.down({button:'left'});
          if(manual) {
            await o.page.waitForTimeout(250);
            await post('clock?mode=step&steps=60');
          }
          const result=await until(state,s=>s.world.events.some(e=>e.sequence>begin&&e.type==='death'),'clock scenario combat');
          await o.page.mouse.up({button:'left'});
          const death=result.world.events.find(e=>e.sequence>begin&&e.type==='death');
          assert.ok(death.attackerLife&&death.attackerSlot);
          scenarios.push({manual,death,entities:result.world.entities,scene:await liveScene(o)});
          await capture(o,`clock-${manual?'manual':'realtime'}`);
        }
        for(const scenario of scenarios)assert.ok(/petal|projectile/.test(scenario.death.cause),'clock scenario bypassed normal combat');
        await save('clock',{scenarios,native:await state()});
      } finally {await o.context.close();}
      await host.close();
      await start('clock-production',{nativeBinary:path.join(path.dirname(devBinary),'world_host')});
      const p=await observedPage(browser,host.url);
      try {
        await guest(p);await ready(p);await p.page.mouse.move(640,450);
        await waitVisibleWorld(p.page);
        const before=await readWorld(p.page);
        await p.page.mouse.move(1120,450);await p.page.waitForTimeout(700);
        const after=await readWorld(p.page);
        assert.ok(after.x>before.x+5&&after.latestTick>before.latestTick);
        for(const route of ['state','fixture','clock?mode=manual','kill','respawn','disconnect']) {
          const response=await fetch(host.url+`world/test/${route}`,{method:route==='state'?'GET':'POST'});
          assert.equal(response.status,404,`production exposed ${route}`);
        }
        await capture(p,'clock-production');
        await save('clock-production',{before,after,nativeLog:host.nativeLog});
      } finally {await p.context.close();}
    },
  };
}
