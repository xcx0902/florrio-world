import assert from 'node:assert/strict';
import { readWorld, readWorldScene } from './world-observation.mjs';
import { readCombatScene } from './w2-observation.mjs';
import { runtimeLayout } from './runtime-layout.mjs';

// Original f1416 registers portal components; f1986 renders the world.
// This reads their original state and canvas without calling any client handler.
export async function readPortalScene(page) {
  return page.evaluate((layout) => {
    const root = layout.globals.world;
    const u32 = (p) => Module.HEAPU32[p >>> 2];
    const chunk = u32(root + layout.world.entityChunks);
    const entity = chunk + layout.entity.bytes;
    const ecs = u32(entity);
    const portalCount = u32(ecs + layout.ecs.portalCount);
    if (!Number.isInteger(portalCount) || portalCount > layout.entity.indexMask + 1) {
      throw new Error(`Invalid original-runtime portal count ${portalCount} at ${ecs + layout.ecs.portalCount} (${layout.buildHash})`);
    }
    const portals = Array.from({ length: portalCount }, (_, index) => {
      const component = u32(u32(ecs + layout.ecs.portals) + index * 4);
      const entity = u32(component);
      const transform = u32(entity + layout.entity.transform);
      const style = u32(entity + layout.entity.style);
      return {
        handle: u32(entity + layout.entity.handle),
        rgb: Array.from(Module.HEAPU8.subarray(component + layout.portal.rgb,
          component + layout.portal.rgb + layout.portal.colorBytes)),
        x: Module.HEAPF32[(transform + layout.transform.x) >>> 2],
        y: Module.HEAPF32[(transform + layout.transform.y) >>> 2],
        layer: Module.HEAPU8[style + layout.style.layer],
        phase: Module.HEAPF64[(component + layout.portal.phase) >>> 3],
      };
    });
    const player = u32(entity + layout.entity.player);
    const transform = u32(entity + layout.entity.transform);
    const playerHandle = u32(entity + layout.entity.handle);
    const petals = [];
    for (let group = 0; group < layout.entity.chunkCount; ++group) {
      const chunk = u32(root + layout.world.entityChunks + group * 4);
      if (!chunk) continue;
      for (let index = 0; index < layout.entity.chunkSize; ++index) {
        const candidate = chunk + index * layout.entity.bytes;
        const handle = u32(candidate + layout.entity.handle);
        if (handle <= layout.entity.indexMask || (handle & layout.entity.indexMask) !== group * layout.entity.chunkSize + index ||
            !u32(candidate + layout.entity.petal) || !(Module.HEAPU8[candidate + layout.entity.linkedFlags] & layout.entity.linkedMask)) continue;
        const owner = u32(candidate + layout.entity.petalOwner);
        const position = u32(candidate + layout.entity.transform);
        if (!owner || u32(owner + layout.entity.handle) !== playerHandle || !position) continue;
        petals.push({ handle,
          x: Module.HEAPF32[(position + layout.transform.x) >>> 2],
          y: Module.HEAPF32[(position + layout.transform.y) >>> 2],
        });
      }
    }
    const canvas = document.getElementById('canvas');
    const pixels = canvas.getContext('2d').getImageData(500, 320, 280, 260).data;
    let whitePixels = 0;
    let flowerPixels = 0;
    for (let index = 0; index < pixels.length; index += 4) {
      if (pixels[index] > 225 && pixels[index + 1] > 225 && pixels[index + 2] > 225) ++whitePixels;
      if (pixels[index] > 180 && pixels[index + 1] > 130 && pixels[index + 2] < 150 &&
          pixels[index] > pixels[index + 1] * 1.03) ++flowerPixels;
    }
    const curtainSamples = [[320, 240], [960, 240], [320, 660], [960, 660]].map(([x, y]) =>
      Array.from(canvas.getContext('2d').getImageData(x, y, 1, 1).data));
    return {
      portals,
      petals,
      whitePixels,
      // This crop excludes the HUD portrait. A changing hidden draw state alone
      // does not prove the flower is visible on the map.
      flowerPixels,
      curtainSamples,
      transition: Module.HEAPU8[layout.globals.transition],
      iris: Module.HEAPF32[layout.globals.iris >>> 2],
      player: player
        ? {
            handle: u32(entity + layout.entity.handle),
            x: Module.HEAPF32[(transform + layout.transform.x) >>> 2],
            y: Module.HEAPF32[(transform + layout.transform.y) >>> 2],
            flags: u32(player + layout.player.flags),
            rotation: Module.HEAPF32[(player + layout.player.rotation) >>> 2],
            spin: Module.HEAPF32[(player + layout.player.spin) >>> 2],
            health: Module.HEAPU8[u32(entity + layout.entity.health) + layout.health.amount],
            renderFlags: Module.HEAPU8[u32(entity + layout.entity.style) + layout.style.flags],
          }
        : null,
    };
  }, runtimeLayout);
}

// Sample independently of screenshot latency: at ~10.6 rad/s, a gap above
// 300 ms aliases a complete orbit into the opposite direction.
export async function samplePortalMotion(page, scene, durationMs = 800) {
  return page.evaluate(async ({ layout, handles, durationMs }) => {
    const u32 = (p) => Module.HEAPU32[p >>> 2];
    const root = layout.globals.world;
    const position = (handle) => {
      const slot = handle & layout.entity.indexMask;
      const chunk = u32(root + layout.world.entityChunks + (slot >>> layout.entity.chunkShift) * 4);
      const entity = chunk + (slot & (layout.entity.chunkSize - 1)) * layout.entity.bytes;
      if (!chunk || u32(entity + layout.entity.handle) !== handle) return null;
      const transform = u32(entity + layout.entity.transform);
      return { handle,
        x: Module.HEAPF32[(transform + layout.transform.x) >>> 2],
        y: Module.HEAPF32[(transform + layout.transform.y) >>> 2] };
    };
    const samples = [];
    const started = performance.now();
    do {
      samples.push({ elapsedMs: performance.now() - started,
        player: position(handles[0]), petals: handles.slice(1).map(position) });
      await new Promise((resolve) => setTimeout(resolve, 30));
    } while (performance.now() - started < durationMs);
    return samples;
  }, { layout: runtimeLayout, handles: [scene.player.handle, ...scene.petals.map((petal) => petal.handle)], durationMs });
}

// The existing observers only read the frozen client. This wrapper removes the
// W1 fixture's Garden-only predicate and checks each actual map resource.
export async function waitMapScene(page, mapType, { followedHandle, timeout = 15000 } = {}) {
  const deadline = Date.now() + timeout;
  let world, scene, combat;
  do {
    [world, scene, combat] = await Promise.all([
      readWorld(page),
      readWorldScene(page),
      readCombatScene(page),
    ]);
    const errors = await page.evaluate(() =>
      window.__worldProbe.events.filter((event) => ['error', 'rejection'].includes(event.event)),
    );
    assert.deepEqual(errors, [], 'The frozen client raised a runtime error');
    const controlled = combat.entities.find((entity) => entity.handle === world.followedHandle);
    if (
      world.mapType === mapType &&
      world.mapAsset &&
      world.mapInitialized &&
      world.viewCount === 1 &&
      world.regionCount === 1 &&
      world.now - world.lastDraw < 500 &&
      combat.now - (combat.labels['Loading...'] ?? -Infinity) > 500 &&
      combat.now - (combat.labels['Connecting...'] ?? -Infinity) > 500 &&
      scene.opaquePixels > 70000 &&
      scene.colors > 5 &&
      (!followedHandle || world.followedHandle === followedHandle) &&
      controlled?.player &&
      controlled.health > 0
    ) {
      return { world, scene, combat };
    }
    await new Promise((resolve) => setTimeout(resolve, 80));
  } while (Date.now() < deadline);
  throw new Error(`Map ${mapType} did not render: ${JSON.stringify({ world, scene })}`);
}
