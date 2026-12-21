import assert from 'node:assert/strict';
import path from 'node:path';
import { writeFile } from 'node:fs/promises';
import { observedPage } from './browser.mjs';
import { readNativeUi } from './native-ui.mjs';
import { readCombatScene } from './combat-observation.mjs';
import { waitVisibleWorld } from './world-observation.mjs';

export function targetDummyCases({
  browser, output, temporary, devBinary, startHost, setHost, capture, guest, ready,
}) {
  return {
    async 'target-dummy'() {
      const host = await startHost({
        nativeBinary: devBinary, database: path.join(temporary, 'target-dummy.sqlite'),
        worldThreads: 1,
      });
      setHost(host);
      const observed = await observedPage(browser, host.url);
      const post = async route => {
        const response = await fetch(host.url + 'world/test/' + route, { method: 'POST' });
        assert.equal(response.status, 200, route);
        return response.json();
      };
      const stats = async () => {
        const labels = await readNativeUi(observed.page);
        return ['Total', 'DPS', 'Last'].flatMap(name => {
          const matches = labels.filter(label => label.text.startsWith(name + ': '));
          matches.sort((a, b) => b.at - a.at);
          return matches.length ? [matches[0]] : [];
        });
      };
      const nativeStats = async () => {
        const scene = await readCombatScene(observed.page);
        return observed.page.evaluate(({ roots, handle }) => {
          const get = address => Module.HEAPU32[address >>> 2];
          const text = address => {
            const long = Module.HEAP8[address + 11] < 0;
            const length = long ? get(address + 4) : Module.HEAPU8[address + 11];
            const start = long ? get(address) : address;
            return new TextDecoder().decode(Module.HEAPU8.subarray(start, start + length));
          };
          const buckets = get(roots.componentRoot + 860);
          const capacity = get(roots.componentRoot + 868) + 1;
          for (let index = 0; index < Math.min(capacity, 32768); ++index) {
            if (get(buckets + index * 8) !== handle) continue;
            const pointer = get(buckets + index * 8 + 4);
            return { now: Module.HEAPF64[(roots.rendererOwner + 560) >>> 3],
              first: Module.HEAPF64[(pointer + 16) >>> 3],
              last: Module.HEAPF64[(pointer + 24) >>> 3],
              total: Module.HEAPF64[(pointer + 32) >>> 3],
              text: [60, 108, 156].map(offset => text(pointer + offset)) };
          }
          return null;
        }, { roots: scene.memoryRoots, handle: scene.entities.find(item => item.mob?.type === 57)?.handle });
      };
      const statsPixels = async () => {
        const name = (await readNativeUi(observed.page)).find(label => label.text === 'Target Dummy');
        assert.ok(name, 'Original dummy name must remain visible');
        return observed.page.evaluate(({ x, y }) => {
          const canvas = Module.canvas;
          const rect = canvas.getBoundingClientRect();
          const pixels = canvas.getContext('2d').getImageData(
            (x - rect.x - 55) * canvas.width / rect.width,
            (y - rect.y + 31) * canvas.height / rect.height,
            110 * canvas.width / rect.width, 46 * canvas.height / rect.height).data;
          let white = 0;
          for (let index = 0; index < pixels.length; index += 4)
            if (pixels[index] > 180 && pixels[index + 1] > 180 && pixels[index + 2] > 180) ++white;
          return white;
        }, name);
      };
      const waitStats = async (present, timeout = 10000) => {
        const deadline = Date.now() + timeout;
        do {
          const labels = await stats();
          const state = await nativeStats();
          // Cached canvas labels can outlive cleared native strings.
          if (present ? labels.length === 3 && state?.total > 0
              : state?.total === 0 && state.first === 0 && state.last === 0 &&
                state.text.every(text => text === '')) return state;
          await observed.page.waitForTimeout(50);
        } while (Date.now() < deadline);
        await capture(observed, 'target-dummy-timeout');
        assert.fail(`Native dummy statistics did not become ${present ? 'visible' : 'empty'}: ${
          JSON.stringify(await nativeStats())}`);
      };
      const flower = async () => (await readCombatScene(observed.page)).entities
        .find(entity => entity.player);
      const moveToX = async target => {
        const direction = target > (await flower()).x ? 1 : -1;
        await observed.page.mouse.move(direction > 0 ? 1100 : 180, 450);
        const deadline = Date.now() + 5000;
        while (direction * (target - (await flower()).x) > 0) {
          assert.ok(Date.now() < deadline, 'Original player did not leave/reenter dummy range');
          await observed.page.waitForTimeout(40);
        }
        await observed.page.mouse.move(640, 450);
      };
      try {
        await guest(observed);
        await ready(observed);
        await waitVisibleWorld(observed.page);
        await post('fixture?name=target-dummy');
        await observed.page.mouse.move(640, 450);
        await observed.page.mouse.down({ button: 'left' });
        await waitStats(true);
        await observed.page.mouse.up({ button: 'left' });
        await observed.page.waitForTimeout(700);
        const first = await waitStats(true);
        for (const name of ['Total', 'DPS', 'Last'])
          assert.ok(first.text.some(text => text.startsWith(name + ': ')));
        const hitPixels = await statsPixels();
        assert.ok(hitPixels > 20, 'Original statistics must draw text below the dummy');
        await capture(observed, 'target-dummy-hit');
        const originalX = (await flower()).x;
        await moveToX(originalX - 240);
        await observed.page.waitForTimeout(7000);
        assert.ok((await nativeStats()).total > 0, 'Dummy statistics reset before ten idle seconds');
        const reset = await waitStats(false, 5000);
        await observed.page.waitForTimeout(700);
        const resetPixels = await statsPixels();
        assert.equal(resetPixels, 0, 'Original statistics text must disappear after idle reset');
        await capture(observed, 'target-dummy-reset');
        await moveToX(originalX);
        await observed.page.mouse.down({ button: 'left' });
        const restarted = await waitStats(true);
        await observed.page.mouse.up({ button: 'left' });
        assert.ok(restarted.first > first.last, 'Fresh damage must start a new statistics interval');
        await capture(observed, 'target-dummy-restarted');
        await writeFile(path.join(output, 'target-dummy-native.json'),
          JSON.stringify({ first, reset, restarted, hitPixels, resetPixels }, null, 2) + '\n');
        assert.deepEqual(observed.external, []);
      } finally {
        await observed.context.close();
      }
    },
  };
}
