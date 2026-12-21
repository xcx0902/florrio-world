import assert from 'node:assert/strict';
import path from 'node:path';
import { readFile, writeFile } from 'node:fs/promises';
import { observedPage } from './browser.mjs';
import { readWorld, waitWorld } from './world-observation.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { readPortalScene, samplePortalMotion, waitMapScene } from './map-observation.mjs';
import { readNativeUi } from './native-ui.mjs';

const MAPS = [
  ['training_grounds', 0],
  ['garden', 1],
  ['desert', 2],
  ['ocean', 3],
  ['jungle', 4],
  ['ant_hell', 7],
  ['sewers', 17],
  ['factory', 19],
];
// Special maps have their own lifecycle tests, but their native resource
// kinds and enabled entrances belong to the same routing coverage.
const MAP_TYPES = new Map([...MAPS, ['hel', 16], ['pyramid', 20], ['crystal_room', 21]]);

async function enabledWarps() {
  const index = JSON.parse(
    await readFile(new URL('../../data/maps/index.json', import.meta.url), 'utf8'),
  );
  return index.staticWarps.filter((edge) => edge.enabled);
}

export function travelCases({
  browser,
  output,
  temporary,
  devBinary,
  startHost,
  setHost,
  capture,
  guest,
  ready,
}) {
  let host;
  const start = async (name) => {
    host = await startHost({
      nativeBinary: devBinary,
      database: path.join(temporary, `${name}.sqlite`),
    });
    setHost(host);
  };
  const state = async () => {
    const response = await fetch(host.url + 'world/test/state');
    assert.equal(response.status, 200);
    return response.json();
  };
  const sessions = (value) => [
    ...new Map(
      value.connections
        .filter(
          (connection) =>
            connection.kind === 'game' &&
            connection.session.identified &&
            connection.session.currentController,
        )
        .map((connection) => [connection.session.group, connection.session]),
    ).values(),
  ];
  const session = async (group) => sessions(await state()).find((value) => value.group === group);
  const worldFor = (value, map) =>
    (value.worlds ?? [value.world]).find((world) => world.mapId === map);
  const until = async (read, predicate, description, timeout = 15000) => {
    const deadline = Date.now() + timeout;
    let value;
    do {
      value = await read();
      if (predicate(value)) return value;
      await new Promise((resolve) => setTimeout(resolve, 80));
    } while (Date.now() < deadline);
    const diagnostic = JSON.stringify(value);
    throw new Error(`${description}: ${diagnostic?.slice(0, 2000)}${diagnostic?.length > 2000 ? '… (full state is saved in the failure artifact)' : ''}`);
  };
  const post = async (route) => {
    const response = await fetch(host.url + `world/test/${route}`, { method: 'POST' });
    assert.equal(response.status, 200, `${route}: ${await response.clone().text()}`);
    return response.json();
  };
  const enter = async () => {
    const beforeGroups = sessions(await state()).map((current) => current.group);
    const observed = await observedPage(browser, host.url);
    observed.stackErrors = [];
    observed.page.on('pageerror', (error) => observed.stackErrors.push(error.stack));
    await guest(observed);
    await ready(observed);
    const native = await until(
      state,
      (value) =>
        sessions(value).some(
          (current) => current.life && current.playing && !beforeGroups.includes(current.group),
        ),
      'Ready created a life',
    );
    observed.group = sessions(native).find(
      (current) => current.life && current.playing && !beforeGroups.includes(current.group),
    ).group;
    await waitMapScene(observed.page, 1);
    await observed.page.mouse.move(640, 450);
    await observed.page.waitForTimeout(1200);
    return observed;
  };
  const fixture = (observed, name, extra = '') =>
    post(`fixture?name=${name}&group=${observed.group}${extra}`);
  const toolbarButton = async (observed, tooltip) => {
    // Optional native toolbar controls move Abandon between columns. Hover the
    // actual controls and require the native tooltip before choosing a target.
    const seen = [];
    for (let x = 27; x < 400; x += 46) {
      const since = await observed.page.evaluate(() => performance.now());
      await observed.page.mouse.move(x, 27);
      await observed.page.waitForTimeout(120);
      const labels = (await readNativeUi(observed.page)).filter(label => label.at > since);
      seen.push({ x, labels: labels.filter(label => label.y < 100).map(label => label.text) });
      const label = labels.find(label => label.text === tooltip);
      if (label) return { x, y: 27, tooltip: label, seen };
    }
    throw new Error(`Original toolbar tooltip ${tooltip} was absent: ${JSON.stringify(seen)}`);
  };
  const transfer = async (observed, map, mapType, key, prepareDestination) => {
    // Controlled-clock cases must apply any queued reconnect/controller change
    // before requesting an authority transfer.
    if (prepareDestination) await prepareDestination();
    const before = await session(observed.group);
    const result = await post(
      `transfer?group=${observed.group}&map=${encodeURIComponent(map)}&operation=${encodeURIComponent(key)}`,
    );
    assert.ok(
      ['active', 'completed'].includes(result.status),
      `Transfer to ${map} was rejected: ${JSON.stringify(result)}`,
    );
    if (prepareDestination) {
      await prepareDestination();
      await observed.page.waitForTimeout(2050);
      await prepareDestination();
    }
    await until(
      () => session(observed.group),
      (current) => current?.mapId === map && current.life && current.playing,
      `authoritative arrival in ${map}`,
    );
    const rendered = await waitMapScene(observed.page, mapType);
    await until(
      state,
      (value) =>
        value.transfers.some(
          (operation) => operation.operation === key && operation.status === 'completed',
        ),
      `confirmed destination baseline in ${map}`,
    );
    assert.equal(rendered.world.regionCount, 1, 'Transfer duplicated the region');
    assert.equal(rendered.world.viewCount, 1, 'Transfer duplicated the view');
    assert.ok(rendered.world.maxTick >= before.tick, 'Transfer rolled projection time backward');
    await observed.page.mouse.move(640, 450);
    await observed.page.waitForTimeout(300);
    const authoritative = await state();
    assert.equal(
      authoritative.worlds
        .flatMap((world) => world.entities)
        .filter((entity) => entity.kind === 'player').length,
      1,
      'One account has bodies in more than one world',
    );
    return { before, result, rendered };
  };
  const save = (name, value) =>
    writeFile(path.join(output, `${name}-state.json`), JSON.stringify(value, null, 2) + '\n');
  const homePage = async (observed, map, mapType, description) => {
    const current = await until(
      () => session(observed.group),
      (value) => value?.physicalConnections > 0 && value.mapId === map &&
        !value.playing && !value.life,
      description,
      20000,
    );
    assert.equal(current.checkpoint, null, 'A fresh document retained a stale checkpoint');
    const world = await waitWorld(
      observed.page,
      (value) => value.mapType === mapType && value.mapAsset && value.mapInitialized &&
        value.viewFlags === 4 && !value.followedEntity && !value.transform &&
        value.now - value.lastDraw < 500,
      `${description} native background`,
      20000,
    );
    await until(() => readCombatScene(observed.page),
      scene => scene.now - (scene.labels.Ready ?? -Infinity) < 500,
      `${description} original Ready label`);
    return { current, world };
  };
  const readyAtSpawn = async (observed, home, previousLife, map, mapType) => {
    const compiled = JSON.parse(await readFile(
      new URL(`../../data/maps/world/${map}.compiled.json`, import.meta.url), 'utf8'));
    await ready(observed, home.current.entityHandle);
    const current = await until(
      () => session(observed.group),
      value => value?.mapId === map && value.playing && value.life && value.life !== previousLife,
      `Ready created a fresh ${map} life`,
    );
    assert.equal(current.checkpoint, null, 'Ready in a fresh document restored an old checkpoint');
    assert.ok(Math.hypot(current.bodyX - compiled.spawn[0], current.bodyY - compiled.spawn[1]) < 257,
      `Ready in a fresh document did not use the ${map} spawn`);
    const rendered = await waitMapScene(observed.page, mapType);
    await until(() => readCombatScene(observed.page),
      scene => scene.now - (scene.labels['florr.io'] ?? -Infinity) > 300 &&
        scene.now - (scene.labels['Loading...'] ?? -Infinity) > 300,
      'Original title finished fading after document refresh');
    return { current, rendered };
  };

  const result = Object.fromEntries(
    MAPS.map(([map, mapType]) => [
      `map-${map}`,
      async () => {
        const name = `map-${map}`;
        await start(name);
        const observed = await enter();
        let navigations = 0;
        observed.page.on('framenavigated', (frame) => {
          if (frame === observed.page.mainFrame()) ++navigations;
        });
        const stages = [];
        const transferForLifecycle = async (destination, type, key) => {
          // These scenarios arrange their own combat. Keep native rendering
          // and transfer checks independent of what spawns near each entrance.
          await post('clock?mode=manual');
          const moved = await transfer(observed, destination, type, key, async () => {
            await fixture(observed, 'empty');
            await post('clock?mode=step&steps=2');
          });
          await post('clock?mode=realtime');
          return moved;
        };
        try {
          if (map !== 'garden') stages.push(await transferForLifecycle(map, mapType, `${name}-in`));
          const current = await session(observed.group);
          assert.equal(current.mapId, map);
          assert.equal(current.playerPhase, 1);
          const arrival = await waitMapScene(observed.page, mapType);
          await capture(observed, `${name}-spawn`);
          stages.push({ stage: 'spawn', current, arrival });

          // These fixtures only arrange authoritative entities. All combat actions,
          // pickup movement and death buttons below come through the frozen UI.
          await fixture(observed, 'target');
          const beforeCombat = worldFor(await state(), map)?.eventCursor ?? 0;
          // The fixture can relocate the flower out of an arrival portal while
          // the native camera is still settling. Approach with real input so a
          // few pixels of settling cannot leave the target beyond the orbit.
          await observed.page.mouse.move(700, 450);
          await observed.page.mouse.down({ button: 'left' });
          const killed = await until(
            state,
            (value) =>
              worldFor(value, map)?.events.some(
                (event) =>
                  event.sequence > beforeCombat &&
                  event.type === 'death' &&
                  event.life !== current.life,
              ),
            `${map} normal combat kill`,
          );
          await observed.page.mouse.up({ button: 'left' });
          await capture(observed, `${name}-combat`);
          stages.push({ stage: 'combat', native: killed });

          await observed.page.mouse.move(640, 450);
          const unusualBasic = 11;
          const inventoryBefore = (await readCombatScene(observed.page)).inventory[unusualBasic];
          const beforeDrop = worldFor(await state(), map).eventCursor;
          await fixture(observed, 'drop');
          const dropFixture = await until(
            async () => worldFor(await state(), map)?.events.find((event) =>
              event.sequence > beforeDrop && event.type === 'fixture' && event.cause === 'drop'),
            Boolean,
            `${map} installed the drop fixture`,
          );
          // The pickup journal is pruned once the client acknowledges the
          // inventory profile. The authority event is emitted after commit.
          const pickedUp = (value) => worldFor(value, map)?.events.some((event) =>
            event.sequence > dropFixture.sequence && event.type === 'pickup' &&
            event.life === current.life);
          await until(
            () => readCombatScene(observed.page),
            (scene) => scene.entities.some((entity) => entity.drop?.renderer),
            `${map} original drop renderer`,
          );
          await capture(observed, `${name}-drop`);
          for (
            let attempt = 0;
            attempt < 8 && !pickedUp(await state());
            ++attempt
          ) {
            await observed.page.mouse.move(1120, 450, { steps: 4 });
            await observed.page.waitForTimeout(650);
            await observed.page.mouse.move(640, 450);
            await observed.page.waitForTimeout(180);
          }
          const picked = await until(
            state,
            pickedUp,
            `${map} durable pickup`,
          );
          const inventoryAfter = await until(
            () => readCombatScene(observed.page),
            (scene) => scene.inventory[unusualBasic] > inventoryBefore,
            `${map} original inventory update`,
          );
          await capture(observed, `${name}-pickup`);
          stages.push({
            stage: 'pickup',
            native: picked,
            inventory: inventoryAfter.nonzeroInventory,
          });

          await until(
            () => readCombatScene(observed.page),
            (scene) => scene.entities.some((entity) =>
              entity.player && entity.health > 0 && !(entity.effectFlags & 32)),
            `${map} spawn protection expired`,
          );
          await fixture(observed, 'death');
          await until(
            () => session(observed.group),
            (value) => value?.playerPhase === 2,
            `${map} normal contact death`,
          );
          await fixture(observed, 'empty');
          const dead = await until(
            () => readCombatScene(observed.page),
            (scene) =>
              scene.now - scene.labels.Continue < 500 &&
              scene.entities.some((entity) => entity.player && entity.health === 0),
            `${map} original death/Continue UI`,
          );
          await capture(observed, `${name}-death`);
          await observed.page.mouse.move(640, 450);
          await observed.page.waitForTimeout(3100);
          await observed.page.mouse.click(640, 525, { delay: 80 });
          await waitWorld(
            observed.page,
            (world) => world.viewFlags === 4 && !world.followedEntity,
            `${map} Continue returned to Ready`,
          );
          const left = await session(observed.group);
          assert.equal(left.life, 0);
          await ready(observed, current.entityHandle + 32768);
          const reborn = await until(
            () => session(observed.group),
            (value) => value?.life && value.life !== current.life && value.playing,
            `${map} fresh life after Continue/Ready`,
          );
          const respawn = await waitMapScene(observed.page, mapType);
          assert.equal(reborn.mapId, map, 'Ordinary Continue lost map ownership');
          await capture(observed, `${name}-respawn`);
          stages.push({ stage: 'respawn', dead, left, reborn, respawn });

          const outMap = map === 'garden' ? 'desert' : 'garden';
          const outType = map === 'garden' ? 2 : 1;
          stages.push(await transferForLifecycle(outMap, outType, `${name}-out`));
          stages.push(await transferForLifecycle(map, mapType, `${name}-back`));
          const final = await waitMapScene(observed.page, mapType);
          assert.equal(
            final.combat.entities.filter((entity) => entity.player).length,
            1,
            'More than one controlled flower remained',
          );
          assert.equal(navigations, 0, 'Map transfer navigated the document');
          assert.equal(observed.external.length, 0, 'Local route contacted external services');
          await capture(observed, `${name}-returned`);
          await save(name, { map, mapType, stages, final, navigations, native: await state() });
        } catch (error) {
          await save(`${name}-failure-diagnostics`, {
            message: error.message,
            stages,
            stackErrors: observed.stackErrors,
            native: await state(),
          });
          await capture(observed, `${name}-failure`);
          throw error;
        } finally {
          await observed.page.mouse.up({ button: 'left' }).catch(() => {});
          await observed.context.close();
        }
      },
    ]),
  );

  result['rescue'] = async () => {
    await start('rescue');
    const rescuer = await enter(),
      victim = await enter();
    try {
      await fixture(rescuer, 'empty');
      for (const observed of [rescuer, victim]) {
        await observed.page.bringToFront();
        await observed.page.mouse.move(640, 450);
        await observed.page.waitForTimeout(200);
      }
      const before = await session(victim.group);
      const beforeRescue = (await state()).world.eventCursor;
      await fixture(rescuer, 'rescue', `&target=${victim.group}`);
      const dead = await until(
        () => session(victim.group),
        (current) => current?.playerPhase === 2,
        'Yggdrasil target entered death state',
      );
      await until(
        () => readCombatScene(victim.page),
        (scene) => scene.entities.some((entity) => entity.player && entity.health === 0),
        'Original target rendered dead flower',
      );
      await capture(victim, 'rescue-dead');
      const revived = await until(
        () => session(victim.group),
        (current) => current?.playerPhase === 1 && current.life && current.life !== before.life,
        'Legendary Yggdrasil revived its nearby teammate',
        25000,
      );
      const scene = await waitMapScene(victim.page, 1);
      const rescuerScene = await waitMapScene(rescuer.page, 1);
      const native = await state();
      assert.ok(
        !native.world.events.some((event) => event.sequence > beforeRescue && event.type === 'pickup'),
        'Rescue issued a pickup reward',
      );
      assert.ok(
        native.world.events.some(
          (event) =>
            event.type === 'rescue' && event.cause === 'yggdrasil' && event.life === revived.life,
        ),
        'The revived body has no authoritative Yggdrasil cause',
      );
      assert.equal(
        native.world.entities.filter((entity) => entity.kind === 'player').length,
        2,
        'Rescue retained an extra corpse body',
      );
      assert.ok(
        rescuerScene.combat.entities.some((entity) => entity.petal),
        'Original rescuer consumed the petal projection',
      );
      assert.equal(scene.world.viewFlags, 0);
      await capture(victim, 'rescue-revived');
      await capture(rescuer, 'rescue-rescuer');
      await save('rescue', { before, dead, revived, scene, rescuerScene, native });
    } finally {
      await Promise.all([rescuer.context.close(), victim.context.close()]);
    }
  };

  result['checkpoint'] = async () => {
    await start('checkpoint');
    const observed = await enter();
    const garden = JSON.parse(
      await readFile(
        new URL('../../data/maps/world/garden.compiled.json', import.meta.url),
        'utf8',
      ),
    );
    const checkpoints = garden.checkpoints.filter((point) => point.level === 1).slice(0, 2);
    assert.equal(checkpoints.length, 2, 'Same-tier checkpoint denominator');
    const stages = [];
    try {
      for (const checkpoint of checkpoints) {
        await fixture(observed, 'checkpoint', `&object=${checkpoint.objectId}`);
        const touched = await until(
          () => session(observed.group),
          (current) => current?.checkpoint?.id === checkpoint.id,
          `checkpoint ${checkpoint.id} became authoritative`,
        );
        await waitMapScene(observed.page, 1);
        await capture(observed, `checkpoint-${checkpoint.objectId}-touch`);
        // Repeat death/Continue/Ready twice at the same point. No unproven
        // two-attempt limit is assumed by this local rule acceptance.
        for (let repetition = 0; repetition < 2; ++repetition) {
          const before = await session(observed.group);
          await post(`kill?group=${observed.group}`);
          await until(
            () => readCombatScene(observed.page),
            (scene) => scene.now - scene.labels.Continue < 500,
            'checkpoint original Continue',
          );
          await observed.page.waitForTimeout(3100);
          await observed.page.mouse.click(640, 525, { delay: 80 });
          await waitWorld(
            observed.page,
            (world) => world.viewFlags === 4 && !world.followedEntity,
            'checkpoint Continue Ready page',
          );
          await ready(observed, before.entityHandle + 32768);
          const reborn = await until(
            () => session(observed.group),
            (current) => current?.life && current.life !== before.life,
            'checkpoint new life',
          );
          const bounds = checkpoint.bounds;
          assert.ok(
            reborn.bodyX >= bounds.minX &&
              reborn.bodyX <= bounds.maxX &&
              reborn.bodyY >= bounds.minY &&
              reborn.bodyY <= bounds.maxY,
            `Checkpoint ${checkpoint.id} was not used for respawn`,
          );
          assert.equal(reborn.checkpoint.id, checkpoint.id);
          const rendered = await waitMapScene(observed.page, 1);
          await capture(observed, `checkpoint-${checkpoint.objectId}-respawn-${repetition}`);
          stages.push({ checkpoint, touched, repetition, before, reborn, rendered });
        }
      }
      const before = await session(observed.group);
      await post('disconnect');
      const reconnected = await until(
        () => session(observed.group),
        (current) =>
          current?.physicalConnections > 0 && current.checkpoint?.id === checkpoints.at(-1).id,
        'checkpoint survives physical reconnect',
        20000,
      );
      assert.equal(reconnected.life, before.life);
      await waitMapScene(observed.page, 1);
      await capture(observed, 'checkpoint-reconnected');
      await save('checkpoint', { stages, before, reconnected, native: await state() });
    } catch (error) {
      await save('checkpoint-failure', {
        message: error.message,
        stages,
        stackErrors: observed.stackErrors,
        native: await state(),
      });
      await capture(observed, 'checkpoint-failure');
      throw error;
    } finally {
      await observed.context.close();
    }
  };

  result['static-edges'] = async () => {
    await start('static-edges');
    const observed = await enter();
    // Routing coverage uses controlled simulation steps so waiting for the
    // frozen renderer cannot turn into an unrelated high-rarity combat test.
    // The map lifecycle cases separately cover live ecology, combat and death.
    await post('clock?mode=manual');
    const advance = () => post('clock?mode=step&steps=2');
    const prepareDestination = async () => {
      await fixture(observed, 'empty');
      await advance();
    };
    const enabled = await enabledWarps();
    const edges = enabled.filter((edge) => edge.status === 'resolved');
    assert.ok(edges.length > 0, 'The current map index has no static edges');
    const stages = [];
    try {
      await prepareDestination();
      for (const edge of edges) {
        const current = await session(observed.group);
        if (current.mapId !== edge.sourceMap) {
          await transfer(
            observed,
            edge.sourceMap,
            MAP_TYPES.get(edge.sourceMap),
            `edge-prepare-${edge.sourceMap}-${edge.sourceId}`,
            prepareDestination,
          );
        }
        await observed.page.mouse.move(640, 450);
        await observed.page.waitForTimeout(1200);
        const before = await session(observed.group);
        await fixture(observed, 'warp', `&object=${edge.sourceId}`);
        await advance();
        // The original cursor is relative to the interpolated camera. Settle
        // the fixture's long teleport while simulation is paused, then let the
        // native centered input reach the socket before advancing the charge.
        await observed.page.waitForTimeout(1200);
        await observed.page.mouse.move(641, 450);
        await observed.page.mouse.move(640, 450);
        await observed.page.waitForTimeout(100);
        const arrived = await until(
          async () => {
            // A connection reattach can be queued at the same paused boundary
            // as the fixture. Give the authority and publisher their next tick.
            await advance();
            return session(observed.group);
          },
          (value) => value?.mapId === edge.targetMap,
          `static edge ${edge.sourceMap}/${edge.sourceName} -> ${edge.targetMap}/${edge.targetName}`,
        );
        // A manually paused publisher needs another step after the native
        // departure animation's real-time interval, before the target baseline.
        await observed.page.waitForTimeout(2050);
        await prepareDestination();
        const rendered = await waitMapScene(observed.page, MAP_TYPES.get(edge.targetMap));
        await until(
          state,
          (value) => value.transfers.every((operation) => operation.status !== 'active'),
          'static edge destination baseline was acknowledged',
        );
        assert.equal(rendered.combat.entities.filter((entity) => entity.player).length, 1);
        assert.equal(
          (await readPortalScene(observed.page)).portals.length,
          enabled.filter((candidate) => candidate.sourceMap === edge.targetMap).length,
          'Destination retained source portals or omitted an enabled gate',
        );
        await capture(observed, `edge-${edge.sourceMap}-${edge.sourceId}-${edge.targetMap}`);
        stages.push({ edge, before, arrived, rendered });
      }
      await save('static-edges', {
        fixture: 'empty worlds with manually advanced simulation; original rendering and receipts',
        denominator: edges.length,
        passed: stages.length,
        stages,
        native: await state(),
      });
    } catch (error) {
      await save('static-edges-failure', {
        message: error.message,
        denominator: edges.length,
        passed: stages.length,
        stages,
        stackErrors: observed.stackErrors,
        native: await state(),
      });
      await capture(observed, 'static-edges-failure');
      throw error;
    } finally {
      await observed.context.close();
    }
  };

  result['portals'] = async () => {
    await start('portals');
    const gardenGates = (await enabledWarps()).filter((edge) => edge.sourceMap === 'garden').length;
    const observed = await enter();
    const stages = [];
    try {
      const garden = await readPortalScene(observed.page);
      assert.equal(garden.portals.length, gardenGates, 'Enabled Garden gates were not projected');
      stages.push({ stage: 'garden', scene: garden });
      await post(
        `transfer?group=${observed.group}&map=training_grounds&warp=to_garden&operation=portal-training`,
      );
      await waitMapScene(observed.page, 0);
      await observed.page.waitForTimeout(1200); // Allow the original camera interpolation to settle.
      const before = await until(
        () => readPortalScene(observed.page),
        (scene) => scene.portals.length === 1 && scene.whitePixels > 5000,
        'Original Training Grounds portal renderer',
      );
      assert.deepEqual(before.portals[0].rgb, [255, 255, 255]);
      assert.equal(before.portals[0].layer, 7);
      assert.equal(before.portals[0].x, 10240);
      assert.equal(before.portals[0].y, 19968);
      assert.ok(before.whitePixels > 5000, 'Native glowing portal was absent from the canvas');
      await capture(observed, 'portals-gate');
      await observed.page.waitForTimeout(180);
      const rotatingGate = await readPortalScene(observed.page);
      assert.notEqual(rotatingGate.portals[0].phase, before.portals[0].phase);
      stages.push({ stage: 'gate', before, after: rotatingGate });

      // Leave the arrival gate, then enter it through the original mouse input.
      // A direct development transfer bypasses the actual portal trigger.
      let movement = 0;
      await until(
        async () => {
          await observed.page.mouse.move(240 + (movement++ % 2) * 10, 450);
          return readWorld(observed.page);
        },
        (world) => world.x < 10060,
        'Original movement left the arrival portal',
      );
      await observed.page.mouse.move(640, 450);
      await observed.page.waitForTimeout(300);
      // Advance simulation explicitly while inspecting this one-second phase.
      // Screenshots must not consume the physical entrance timer on a busy host.
      await post('clock?mode=manual');
      let entrancePointer = 0;
      const spinning = await until(
        async () => {
          const scene = await readPortalScene(observed.page);
          const gate = scene.portals[0];
          const dx = gate.x - scene.player.x, dy = gate.y - scene.player.y;
          const length = Math.max(1, Math.hypot(dx, dy));
          // Aim at the actual gate. A straight horizontal return can miss a
          // 100-unit entrance after a Bee's vertical contact impulse.
          await observed.page.mouse.move(640 + 350 * dx / length + (entrancePointer++ % 2),
            450 + 350 * dy / length);
          await observed.page.evaluate(() => new Promise(resolve =>
            requestAnimationFrame(() => requestAnimationFrame(resolve))));
          await post('clock?mode=step&steps=1');
          return scene;
        },
        (scene) => Boolean(scene.player?.flags & 96) && scene.player.spin > 0,
        'Original flower departure rotation',
      );
      await observed.page.mouse.move(640, 450);
      assert.equal((await readWorld(observed.page)).mapType, 0);
      // Sample for the entire controlled entrance. Screenshot latency must not
      // end this observation before all planned simulation steps have run.
      const motionSamples = samplePortalMotion(observed.page, spinning, 3000);
      const visibleSpin = [];
      const sourceMotion = [];
      for (let index = 0; index < 4; ++index) {
        await post('clock?mode=step&steps=6');
        await observed.page.waitForTimeout(170);
        const frame = await readPortalScene(observed.page);
        visibleSpin.push(frame);
        sourceMotion.push(await session(observed.group));
        assert.equal(frame.player?.handle, spinning.player.handle);
        assert.ok(frame.flowerPixels > 100, 'Spinning world flower disappeared before the visible rotation finished');
        assert.equal(frame.player.renderFlags, 0, 'Fade started during the visible rotation');
        if (index === 0 || index === 3) await capture(observed, `portals-spin-${index}`);
      }
      const rotated = visibleSpin.at(-1);
      const angles = [spinning, ...visibleSpin].map((frame) => frame.player.rotation);
      const totalRotation = angles.slice(1).reduce((total, angle, index) =>
        total + Math.abs(Math.atan2(Math.sin(angle - angles[index]), Math.cos(angle - angles[index]))), 0);
      assert.ok(totalRotation > 3,
        'Visible flower did not rotate across multiple canvas frames');
      const frames = await motionSamples;
      const sweep = (points, center) => {
        const angles = points.map((point, index) =>
          Math.atan2(point.y - center[index].y, point.x - center[index].x));
        return angles.slice(1).reduce((total, angle, index) => total +
          Math.atan2(Math.sin(angle - angles[index]), Math.cos(angle - angles[index])), 0);
      };
      const flowerOrbit = sweep(frames.map((frame) => frame.player),
        frames.map(() => spinning.portals[0]));
      const radii = frames.map(frame => Math.hypot(
        frame.player.x - spinning.portals[0].x, frame.player.y - spinning.portals[0].y));
      const minimumRadius = Math.min(...radii);
      const closest = radii.indexOf(minimumRadius);
      const radiusAfterCrossing = Math.max(...radii.slice(closest));
      stages.push({ stage: 'departure', before: spinning, visibleSpin, totalRotation, flowerOrbit,
        radii, sourceMotion, motionSamples: frames });
      // The recordings first fall inward, overshoot, then orbit. Requiring a
      // constant -10.6rad/s from entrance incorrectly accepted the old fake circle.
      assert.ok(flowerOrbit < -4,
        `Spinning flower froze instead of orbiting its source portal: ${flowerOrbit}`);
      assert.ok(minimumRadius < radii[0] * .6 && radiusAfterCrossing > minimumRadius + 8,
        `Entrance lost its inward acceleration and overshoot: ${JSON.stringify(radii)}`);
      assert.ok(sourceMotion.every(value => value.mapId === 'training_grounds' && value.playing),
        'Source authority left the world before its visible entrance charge');
      const sourceTravel = Math.max(...sourceMotion.flatMap(a => sourceMotion.map(b =>
        Math.hypot(a.bodyX - b.bodyX, a.bodyY - b.bodyY))));
      stages.at(-1).sourceTravel = sourceTravel;
      assert.ok(sourceTravel > 30,
        'Only the presentation moved; the authoritative source flower froze');
      assert.ok(spinning.petals.length > 0, 'Expected live source petals before transfer');
      const petalOrbits = spinning.petals.map(({ handle }) => {
        const points = frames.map((frame) => frame.petals.find((petal) => petal.handle === handle));
        assert.ok(points.every(Boolean), 'Source petal vanished during visible spin');
        const angle = sweep(points, frames.map((frame) => frame.player));
        assert.ok(angle > 0.6, `Petal ${handle} stopped orbiting its flower: ${angle}`);
        return { handle, angle };
      });
      stages.at(-1).petalOrbits = petalOrbits;
      await capture(observed, 'portals-departure');
      await post('clock?mode=realtime');
      const fading = await until(
        () => readPortalScene(observed.page),
        (scene) => Boolean(scene.player?.flags & 64),
        'Original departure fade after the visible rotation',
      );
      assert.equal(fading.player.health, 0);
      assert.equal(fading.player.renderFlags, 1);
      await waitWorld(observed.page, (world) => !world.followedEntity, 'Departure cleared source follow');
      const closing = await until(
        () => readPortalScene(observed.page),
        (scene) => scene.transition === 1 && scene.iris < 0.65 &&
          scene.curtainSamples.every(([r, g, b]) => r < 3 && g < 3 && b < 3),
        'Native circular curtain closed after the visible flower rotation',
      );
      const fadeUi = await readCombatScene(observed.page);
      assert.ok(fadeUi.now - (fadeUi.labels.Continue ?? -Infinity) > 2000,
        'Portal disappearance incorrectly opened the death/Continue menu');
      await capture(observed, 'portals-fade');
      const arrival = await waitMapScene(observed.page, 1);
      assert.equal((await readPortalScene(observed.page)).portals.length, gardenGates);
      assert.equal(arrival.combat.entities.filter((entity) => entity.player).length, 1);
      const opened = await until(
        () => readPortalScene(observed.page),
        (scene) => !scene.transition && scene.iris > 0.98 && scene.flowerPixels > 100,
        'Destination curtain opened onto a visible flower',
      );
      await capture(observed, 'portals-arrival');
      const standing = await session(observed.group);
      let moving = standing;
      for (const [x, y] of [[1120, 450], [160, 450], [640, 200], [640, 700]]) {
        await observed.page.mouse.move(x, y, { steps: 8 });
        await observed.page.waitForTimeout(180);
        moving = await session(observed.group);
        if (Math.hypot(moving.bodyX - standing.bodyX, moving.bodyY - standing.bodyY) > 5) break;
      }
      await observed.page.mouse.move(640, 450);
      assert.ok(Math.hypot(moving.bodyX - standing.bodyX, moving.bodyY - standing.bodyY) > 5,
        'Original movement remained locked after the destination baseline');
      stages.push({ stage: 'arrival-input', standing, moving, fading, closing, opened });
      const beforeDisconnect = await session(observed.group);
      await post('disconnect');
      let reconnectPointer = 0;
      const reattached = await until(
        async () => {
          await observed.page.mouse.move(700 + (reconnectPointer++ % 2), 450);
          return session(observed.group);
        },
        (value) => value?.physicalConnections > 0 &&
          value.inputRequests > beforeDisconnect.inputRequests &&
          Math.hypot(value.bodyX - beforeDisconnect.bodyX, value.bodyY - beforeDisconnect.bodyY) > 1,
        'Original input controls the reconnected portal life',
        20000,
      );
      assert.equal(reattached.life, beforeDisconnect.life);
      await observed.page.mouse.move(640, 450);
      await waitMapScene(observed.page, 1);
      assert.equal((await readPortalScene(observed.page)).portals.length, gardenGates);
      // Reuse the named arrival gate already exercised above. The generic map
      // spawn is in live ecology and can kill this transition-test life while
      // the disconnect/curtain observations are still in progress.
      const fadeTransfer = await post(`transfer?group=${observed.group}&map=training_grounds&warp=to_garden&operation=portal-fade-reconnect`);
      assert.equal(fadeTransfer.status, 'active', `Reconnect transfer was rejected: ${JSON.stringify(fadeTransfer)}`);
      const interrupted = await until(
        () => readPortalScene(observed.page),
        (scene) => scene.transition === 1 && scene.iris < 0.9,
        'Native curtain was closing before disconnect',
      );
      await post('disconnect');
      await until(
        () => session(observed.group),
        (value) => value?.physicalConnections > 0,
        'Resumed during native portal transition',
        20000,
      );
      await waitMapScene(observed.page, 0);
      const resumed = await until(
        () => readPortalScene(observed.page),
        (scene) => !scene.transition && scene.iris > 0.98 && scene.flowerPixels > 100,
        'Reconnect cleared the native curtain onto a visible destination flower',
      );
      assert.equal(resumed.portals.length, 1);
      stages.push({ stage: 'reconnect-during-fade', beforeDisconnect, reattached,
        fadeTransfer, interrupted, resumed });
      await capture(observed, 'portals-reconnected');

      await fixture(observed, 'empty');
      const submapBefore = await session(observed.group);
      assert.equal(submapBefore.mapId, 'training_grounds',
        'Brief reconnect must retain the destination submap');
      const submapAbandon = await toolbarButton(observed, 'Abandon game');
      await observed.page.mouse.click(submapAbandon.x, submapAbandon.y, { delay: 60 });
      await waitWorld(observed.page,
        world => world.mapType === 0 && world.viewFlags === 4 && !world.followedEntity,
        'Submap Abandon retained its home background');
      const submapHome = await session(observed.group);
      assert.equal(submapHome.playing, false);
      await ready(observed, submapHome.entityHandle);
      const submapReentered = await until(
        () => session(observed.group),
        value => value?.mapId === 'training_grounds' && value.playing && value.life &&
          value.life !== submapBefore.life,
        'Ready created a new submap life at its actual entrance',
      );
      assert.ok(Math.hypot(submapReentered.bodyX - before.portals[0].x,
        submapReentered.bodyY - before.portals[0].y) < 257,
      'Submap Abandon respawned away from its ingress');
      await waitMapScene(observed.page, 0);
      await capture(observed, 'portals-submap-reentry');
      stages.push({ stage: 'submap-abandon-reentry', submapBefore, submapHome, submapReentered });

      const previousGroup = observed.group;
      const identity = await observed.page.evaluate(() => localStorage.getItem('cp6_player_id'));
      await observed.page.reload({ waitUntil: 'load' });
      await guest(observed);
      const replacement = await until(state,
        value => sessions(value).some(current => current.group !== previousGroup &&
          current.physicalConnections > 0 && current.currentController),
        'Refresh identified a replacement document');
      observed.group = sessions(replacement).find(current =>
        current.group !== previousGroup && current.physicalConnections > 0 &&
        current.currentController).group;
      assert.equal(await observed.page.evaluate(() => localStorage.getItem('cp6_player_id')),
        identity, 'Submap refresh changed the account');
      const refreshedHome = await homePage(
        observed, 'garden', 1, 'Submap refresh returned to the last main-map background');
      await capture(observed, 'portals-submap-refreshed-home');
      const refreshed = await readyAtSpawn(
        observed, refreshedHome, submapReentered.life, 'garden', 1);
      stages.push({ stage: 'submap-document-refresh', previousGroup, refreshedHome, refreshed });
      await capture(observed, 'portals-submap-refreshed');

      await post(`transfer?group=${observed.group}&map=training_grounds&warp=to_garden&operation=portal-leave-source`);
      await waitMapScene(observed.page, 0);
      const abandon = await toolbarButton(observed, 'Abandon game');
      stages.push({ stage: 'abandon-control', abandon });
      await observed.page.mouse.move(640, 450);
      await post(`transfer?group=${observed.group}&map=garden&operation=portal-exit`);
      await until(
        () => readPortalScene(observed.page),
        (scene) => Boolean(scene.player?.flags & 32),
        'Departure started before returning to Ready',
      );
      await observed.page.mouse.move(abandon.x, abandon.y);
      await observed.page.evaluate(() => new Promise(resolve =>
        requestAnimationFrame(() => requestAnimationFrame(resolve))));
      await observed.page.mouse.click(abandon.x, abandon.y, { delay: 60 });
      await waitWorld(
        observed.page,
        (world) => world.viewFlags === 4 && !world.followedEntity && world.mapType === 1,
        'Leave during departure restored the destination Ready page',
      );
      const left = await session(observed.group);
      assert.equal(left.playing, false, 'Abandon kept the authoritative life playing');
      assert.equal(left.life, 0, 'Abandon retained the authoritative life');
      await ready(observed, left.entityHandle);
      await waitMapScene(observed.page, 1);
      assert.equal((await readPortalScene(observed.page)).portals.length, gardenGates);
      stages.push({ stage: 'leave-during-departure', left });
      await save('portals', { stages, arrival, native: await state() });
    } catch (error) {
      await save('portals-failure', { message: error.message, stages, native: await state() });
      await capture(observed, 'portals-failure');
      throw error;
    } finally {
      await observed.context.close();
    }
  };

  result['transfer-reconnect'] = async () => {
    await start('transfer-reconnect');
    const observed = await enter();
    try {
      const first = await transfer(observed, 'desert', 2, 'reconnect-desert');
      const beforeReplay = await session(observed.group);
      const operationReplay = await post(
        `transfer?group=${observed.group}&map=desert&operation=reconnect-desert`,
      );
      const before = await session(observed.group);
      assert.equal(
        before.life,
        beforeReplay.life,
        'Duplicate operation created a second destination life',
      );
      assert.equal(
        before.worldInstance,
        beforeReplay.worldInstance,
        'Duplicate operation changed world ownership',
      );
      await post('disconnect');
      await until(
        () => session(observed.group),
        (current) => current?.physicalConnections > 0 && current.mapId === 'desert',
        'destination authority after reconnect',
        20000,
      );
      const rendered = await waitMapScene(observed.page, 2, { timeout: 20000 });
      const after = await session(observed.group);
      assert.equal(after.life, before.life, 'Reconnect created a second life');
      assert.equal(after.mapId, 'desert');
      assert.equal(rendered.combat.entities.filter((entity) => entity.player).length, 1);
      const rejected = await fetch(
        host.url + `world/test/transfer?group=${observed.group}&map=missing&operation=missing-map`,
        { method: 'POST' },
      );
      assert.equal(rejected.status, 200);
      const rejectedOperation = await rejected.json();
      assert.equal(rejectedOperation.status, 'rejected', 'Missing destination was accepted');
      const rollback = await waitMapScene(observed.page, 2);
      assert.equal((await session(observed.group)).life, after.life);
      const interrupted = [];
      for (const [map, type] of [
        ['ocean', 3],
        ['garden', 1],
      ]) {
        const key = `before-delivery-${map}`;
        const committed = await post(
          `transfer?group=${observed.group}&map=${map}&operation=${key}&delivery=disconnect`,
        );
        assert.equal(
          committed.status,
          'active',
          'Transfer closed before its first projection was delivered',
        );
        await until(
          () => session(observed.group),
          (current) => current?.physicalConnections > 0 && current.mapId === map,
          `resume after interrupted ${map} delivery`,
          20000,
        );
        const recovered = await waitMapScene(observed.page, type, { timeout: 20000 });
        const receipts = await until(
          state,
          value => value.transfers.some(
            operation => operation.operation === key && operation.status === 'completed'),
          `destination receipt completed ${map}`,
        );
        const receipt = receipts.transfers.find(operation => operation.operation === key);
        const recoveredLife = (await session(observed.group)).life;
        assert.equal(recoveredLife, receipt.destinationLife,
          'Reconnect replaced the committed transfer life');
        const repeated = await post(
          `transfer?group=${observed.group}&map=${map}&operation=${key}`);
        assert.equal(repeated.status, 'completed');
        assert.equal(repeated.replayed, true);
        assert.equal(
          (await session(observed.group)).life,
          recoveredLife,
          'Retry replaced the recovered destination life',
        );
        const native = await state();
        assert.equal(
          native.worlds
            .flatMap((world) => world.entities)
            .filter((entity) => entity.kind === 'player').length,
          1,
        );
        interrupted.push({ committed, receipt, repeated, recovered });
      }
      await capture(observed, 'transfer-reconnect');
      await save('transfer-reconnect', {
        first,
        operationReplay,
        rejectedOperation,
        before,
        after,
        rendered,
        rollback,
        interrupted,
        native: await state(),
      });
    } finally {
      await observed.context.close();
    }
  };
  return result;
}
