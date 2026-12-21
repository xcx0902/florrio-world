import assert from 'node:assert/strict';
import { execFileSync } from 'node:child_process';
import path from 'node:path';
import { writeFile } from 'node:fs/promises';
import { observedPage } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { waitVisibleWorld } from './world-observation.mjs';

export function magicPetalCases({
  browser, output, temporary, devBinary, startHost, setHost, capture, guest, ready,
}) {
  return {
    async 'magic-petals'() {
      let host, observed;
      const database = path.join(temporary, 'magic-petals.sqlite');
      const stages = [];
      const start = async () => {
        host = await startHost({ nativeBinary: devBinary, database });
        setHost(host);
      };
      const enter = async storageState => {
        observed = await observedPage(browser, host.url, { storageState });
        await guest(observed);
        await ready(observed);
        await observed.page.mouse.move(640, 450);
        await waitVisibleWorld(observed.page);
        let settled = false;
        for (let attempt = 0; attempt < 200 && !settled; ++attempt) {
          settled = await observed.page.evaluate(() => {
            const seen = window.__worldProbe.labelLastSeen;
            return performance.now() - (seen['florr.io'] ?? 0) > 1000 &&
                   performance.now() - (seen['[1]'] ?? 0) < 250;
          });
          if (!settled) await observed.page.waitForTimeout(50);
        }
        assert.ok(settled, 'Original entry animation must finish before capture');
      };
      const post = async route => {
        const response = await fetch(host.url + 'world/test/' + route, { method: 'POST' });
        assert.equal(response.status, 200, route);
        return response.json();
      };
      const until = async (predicate, description, steps = 0) => {
        let scene;
        for (let attempt = 0; attempt < 80; ++attempt) {
          if (steps) await post(`clock?mode=step&steps=${steps}`);
          await observed.page.waitForTimeout(70);
          scene = await readCombatScene(observed.page);
          if (predicate(scene)) return scene;
        }
        throw new Error(`${description}: ${JSON.stringify({
          entities: scene.entities, recharge: scene.rechargeWidgets,
        })}`);
      };
      const petals = (scene, type) => scene.entities.filter(entity =>
        entity.petal?.type === type && !(entity.style?.flags & 1));
      const seed = (account, equipment) => execFileSync('python3', ['-c',
        'import json,sqlite3,sys\n' +
        'with sqlite3.connect(sys.argv[1]) as db:\n' +
        ' db.execute("DELETE FROM equipment WHERE account=?",(sys.argv[2],))\n' +
        ' equipment=json.loads(sys.argv[3])\n' +
        ' for slot,(kind,rarity) in enumerate(equipment):\n' +
        '  if not kind: continue\n' +
        '  db.execute("INSERT INTO inventory(account,type,rarity,count) VALUES(?,?,?,?) ON CONFLICT(account,type,rarity) DO UPDATE SET count=MAX(count,excluded.count)",(sys.argv[2],kind,rarity,equipment.count([kind,rarity])))\n' +
        '  db.execute("INSERT INTO equipment(account,slot,type,rarity) VALUES(?,?,?,?)",(sys.argv[2],slot,kind,rarity))\n',
        database, account, JSON.stringify(equipment)]);
      const restart = async (account, storage, equipment) => {
        const origin = new URL(host.url).origin;
        await observed.context.close();
        await host.close();
        seed(account, equipment);
        await start();
        storage.origins = storage.origins.map(entry => entry.origin === origin
          ? { ...entry, origin: new URL(host.url).origin } : entry);
        await enter(storage);
      };
      try {
        await start();
        await enter();
        const account = await observed.page.evaluate(() => localStorage.cp6_player_id);
        const storage = await observed.context.storageState();
        await restart(account, storage, [[85, 1], [14, 3], [9, 1], [95, 1], [100, 1]]);
        await post('clock?mode=manual');
        await post('fixture?name=empty');
        await post('clock?mode=step&steps=80');
        const before = await until(scene => petals(scene, 14).length === 3 &&
          petals(scene, 9).length === 1 && petals(scene, 95).length === 1 &&
          scene.entities.some(entity => entity.player && entity.mana > 1),
        'Native Pollen, Missiles and mana bar');
        const flower = before.entities.find(entity => entity.player);
        const pollen = petals(before, 14);
        const ordinary = petals(before, 9)[0], mecha = petals(before, 95)[0];
        assert.equal(mecha.petal.flags & 1, 0);
        assert.ok(pollen.every(entity => entity.petal.renderer && entity.petal.owner === flower.handle));
        const cyanPixels = await observed.page.evaluate(() => {
          const canvas = Module.canvas;
          const pixels = canvas.getContext('2d').getImageData(
            canvas.width / 2 - 100, canvas.height / 2, 200, 130).data;
          let count = 0;
          for (let index = 0; index < pixels.length; index += 4)
            if (Math.abs(pixels[index] - 66) < 8 && Math.abs(pixels[index + 1] - 227) < 8 &&
                Math.abs(pixels[index + 2] - 245) < 8) ++count;
          return count;
        });
        assert.ok(cyanPixels > 5, 'Original mana bar must draw cyan pixels near the flower');
        await capture(observed, 'magic-petals-orbit');
        await observed.page.mouse.down({ button: 'left' });
        const fired = await until(scene => {
          const launched = petals(scene, 95).find(entity => entity.handle === mecha.handle);
          const missile = petals(scene, 9).find(entity => entity.handle === ordinary.handle);
          return launched?.style.type === 14 && (launched.petal.flags & 1) &&
                 missile?.style.type === 14 &&
                 scene.rechargeWidgets.some(slot => slot.slot === 1 && slot.progress < 1);
        }, 'Native same-handle launch and tracking dot', 2);
        await observed.page.mouse.up({ button: 'left' });
        await post('clock?mode=step&steps=2');
        const laid = petals(fired, 14).filter(entity =>
          pollen.some(original => original.handle === entity.handle));
        assert.equal(laid.length, 3);
        for (const entity of laid)
          assert.ok(Math.abs(Math.hypot(entity.x - flower.x, entity.y - flower.y) - 130) < 1,
            'Original Pollen bodies land at the base attack radius');
        await capture(observed, 'magic-petals-fired');
        await post('clock?mode=step&steps=110');
        const replacement = await until(scene => petals(scene, 14).length >= 6,
          'Original ground Pollen coexists with its recharged orbit copies', 2);
        for (const entity of laid) {
          const current = petals(replacement, 14).find(item => item.handle === entity.handle);
          assert.ok(current && current.x === entity.x && current.y === entity.y,
            'Ground Pollen stays fixed in the original client');
        }
        await capture(observed, 'magic-petals-recharged');
        await post('clock?mode=step&steps=150');
        const expired = await until(scene => laid.every(entity =>
          !petals(scene, 14).some(item => item.handle === entity.handle)),
        'Ground Pollen expires after five seconds', 2);
        stages.push({ before, cyanPixels, fired, replacement, expired });

        await restart(account, storage, [[85, 1], [88, 1], [93, 6], [0, 0], [0, 0]]);
        await post('clock?mode=manual');
        await post('fixture?name=empty');
        await post('clock?mode=step&steps=120');
        const magic = await until(scene => petals(scene, 88).some(entity => entity.petal.rarity === 1) &&
          scene.entities.some(entity => entity.player && entity.equipment[2].type === 93),
        'Native Magic Missile and unchanged Mimic equipment identity', 2);
        // Ultra Mimic cannot spawn its paid copied missile from this small pool.
        assert.ok(!petals(magic, 88).some(entity => entity.petal.rarity === 6));
        const handle = petals(magic, 88)[0].handle;
        await observed.page.mouse.down({ button: 'left' });
        const magicFired = await until(scene =>
          petals(scene, 88).some(entity => entity.handle === handle && entity.style.type === 14),
        'Paid Magic Missile uses its original native renderer during flight', 2);
        await observed.page.mouse.up({ button: 'left' });
        await post('clock?mode=step&steps=2');
        await capture(observed, 'magic-petals-magic-missile');
        stages.push({ magic, magicFired });

        // The first Mimic wraps to Antennae in the last active slot. The other
        // loses the equal-rarity tie with Air and must stay dark throughout.
        await restart(account, storage, [
          [93, 6], [48, 7], [93, 7], [0, 0], [17, 2],
          [1, 1], [0, 0], [0, 0], [0, 0], [16, 6],
        ]);
        await post('fixture?name=empty');
        const widget = (scene, slot) => scene.rechargeWidgets.find(item => item.slot === slot);
        const checkAntennae = async () => {
          // Check progress as soon as the native icon changes. Waiting for the
          // value to settle would also pass with a visible recharge animation.
          const scene = await until(s => widget(s, 0)?.copiedType === 17,
            'Leftmost Mimic shows Antennae');
          assert.equal(widget(scene, 0).type, 93);
          assert.equal(widget(scene, 0).progress, 1, 'Passive copy is immediately ready');
          assert.equal(widget(scene, 2).progress, 0, 'Redundant Air stays disabled');
          stages.push({ mimicWidgets: scene.rechargeWidgets });
        };
        await checkAntennae();
        await observed.page.keyboard.press('5');
        await until(s => widget(s, 0)?.copiedType === 16 && widget(s, 0).progress > 0 &&
          widget(s, 0).progress < 1, 'Copied Beetle Egg has an active recharge');
        await observed.page.keyboard.press('5');
        await checkAntennae();
        await observed.page.keyboard.press('1');
        await until(s => widget(s, 0)?.type === 1, 'Basic replaces Mimic');
        await observed.page.keyboard.press('1');
        await checkAntennae();
        await restart(account, storage, [
          [1, 0], [97, 6], [97, 6], [5, 0], [65, 0],
          [0, 0], [1, 0], [1, 0],
        ]);
        await post('fixture?name=empty');
        const icons = await readNativeUi(observed.page);
        const rose = icons.find(label => label.text === 'Rose');
        const root = icons.find(label => label.text === 'Root');
        assert.ok(rose && root, 'Native active petal labels are visible');
        const checkReload = async (slot, seconds, activation) => {
          const displayedSeconds = Math.round(seconds * 10) / 10;
          await observed.page.mouse.move(640, 450);
          await observed.page.waitForTimeout(200);
          await observed.page.mouse.move(root.x + (slot - 5) * (root.x - rose.x), root.y - 20);
          let labels;
          for (let attempt = 0; attempt < 80; ++attempt) {
            await observed.page.waitForTimeout(70);
            labels = await readNativeUi(observed.page, 150);
            const reload = labels.find(label => {
              const match = label.text.match(/^([\d.]+)s(?: \+ ([\d.]+)s)?$/);
              return match && Math.abs(Number(match[1]) - displayedSeconds) < 0.001 &&
                (activation === undefined ? !match[2] :
                  Math.abs(Number(match[2]) - activation) < 0.01);
            });
            if (!reload) continue;
            stages.push({ reloadSlot: slot, seconds, activation, label: reload });
            return;
          }
          assert.fail(`Native slot ${slot} reload ${seconds}s was absent: ${JSON.stringify(labels)}`);
        };
        await checkReload(1, 2.5 * 0.825 ** 2);
        await checkReload(2, 2.5 * 0.825 ** 2);
        await checkReload(4, 3.5 * 0.825 ** 2, 1.5);
        await capture(observed, 'golden-leaf-reload-stacked');
        await observed.page.keyboard.press('2');
        await until(scene => widget(scene, 1)?.type === 1, 'First Golden Leaf moves to reserve');
        await checkReload(1, 2.5 * 0.825);
        await observed.page.keyboard.press('3');
        await until(scene => widget(scene, 2)?.type === 1, 'Second Golden Leaf moves to reserve');
        await checkReload(1, 2.5);
        await capture(observed, 'golden-leaf-reload-cleared');
        await writeFile(path.join(output, 'magic-petals-state.json'),
          JSON.stringify({ stages }, null, 2) + '\n');
      } catch (error) {
        if (observed && !observed.page.isClosed()) {
          await writeFile(path.join(output, 'magic-petals-failure.json'),
            JSON.stringify({ error: error.stack, stages,
              scene: await readCombatScene(observed.page) }, null, 2) + '\n');
          await capture(observed, 'magic-petals-failure');
        }
        throw error;
      } finally {
        await observed?.context.close();
      }
    },
  };
}
