import { runtimeLayout } from './runtime-layout.mjs';

// Read-only observations of the frozen original runtime and its own render state.
export async function readCombatScene(page) {
  return page.evaluate((layout) => {
    const root = layout.globals.world;
    const u32 = (pointer) => Module.HEAPU32[pointer >>> 2];
    const count = (pointer, maximum, name) => {
      const value = u32(pointer);
      if (!Number.isInteger(value) || value > maximum) {
        throw new Error(`Invalid original-runtime ${name} count ${value} at ${pointer} (${layout.buildHash})`);
      }
      return value;
    };
    const handleOf = (pointer) => pointer ? u32(pointer + layout.entity.handle) : 0;
    // Before a native world is active, its first entity chunk has no ECS owner.
    // Reading a component count relative to zero would inspect static memory.
    const firstChunk = Module.HEAPU8[layout.globals.active]
      ? u32(root + layout.world.entityChunks) : 0;
    const componentRoot = firstChunk ? u32(firstChunk) : 0;
    const webs = new Map();
    // Native web components use a separate ECS collection from mob state.
    for (let index = 0; index < (componentRoot ? count(componentRoot + layout.ecs.webCount, 32768, 'web') : 0); ++index) {
      const pointer = u32(u32(componentRoot + layout.ecs.webs) + index * 4);
      if (!pointer) continue;
      const owner = u32(pointer);
      webs.set(owner, { pointer, flags: Module.HEAPU8[pointer + layout.web.flags],
        opacity: Module.HEAPF32[(pointer + layout.web.opacity) >>> 2] });
    }
    const result = [];
    for (let group = 0; componentRoot && group < layout.entity.chunkCount; ++group) {
      const chunk = u32(root + layout.world.entityChunks + group * 4);
      if (!chunk || chunk + layout.entity.chunkSize * layout.entity.bytes > Module.HEAPU8.length) continue;
      for (let index = 0; index < layout.entity.chunkSize; ++index) {
        // Slot zero is the original client's fallback entity. The local host
        // reserves it, and stale sentinel components are not world entities.
        if (group === 0 && index === 0) continue;
        const entity = chunk + index * layout.entity.bytes;
        const handle = handleOf(entity);
        if (handle <= layout.entity.indexMask ||
            (handle & layout.entity.indexMask) !== group * layout.entity.chunkSize + index) continue;
        const transform = u32(entity + layout.entity.transform);
        if (!transform) continue;
        const player = u32(entity + layout.entity.player);
        const petal = u32(entity + layout.entity.petal), health = u32(entity + layout.entity.health);
        const radius = u32(entity + layout.entity.radius), projectile = u32(entity + layout.entity.projectile);
        const style = u32(entity + layout.entity.style), mob = u32(entity + layout.entity.mob);
        const drop = u32(entity + layout.entity.drop), effects = u32(entity + layout.entity.effects);
        const linked = Module.HEAPU8[entity + layout.entity.linkedFlags] & layout.entity.linkedMask;
        const petalOwner = linked ? u32(entity + layout.entity.petalOwner) : 0;
        const transformFollow = linked ? u32(entity + layout.entity.transformFollow) : 0;
        result.push({
          handle, entity, player, transform,
          radius: radius ? Module.HEAPF32[(radius + layout.radius.value) >>> 2] : null,
          effectFlags: effects ? Module.HEAPU16[(effects + layout.effects.flags) >>> 1] : 0,
          gaze: player ? Module.HEAPU8[player + layout.player.gaze] : null,
          mana: player ? Module.HEAPU8[player + layout.player.mana] : null,
          orbitSpeed: player ? Module.HEAPF32[(player + layout.player.orbitSpeed) >>> 2] : null,
          actions: player ? u32(player + layout.player.flags) & 3 : null,
          faceRender: player ? {
            mouth: Module.HEAPF32[(player + layout.player.mouth) >>> 2],
            expression: Module.HEAPF32[(player + layout.player.expression) >>> 2],
            poison: Module.HEAPF32[(player + layout.player.poison) >>> 2],
            dandelion: Module.HEAPF32[(player + layout.player.dandelion) >>> 2],
            otherTint: Module.HEAPF32[(player + layout.player.otherTint) >>> 2],
          } : null,
          equipment: player ? Array.from({ length: layout.player.equipmentSlots }, (_, slot) => ({
            type: Module.HEAPU8[player + layout.player.equipment + slot * layout.player.descriptorBytes],
            rarity: Module.HEAPU8[player + layout.player.equipment + slot * layout.player.descriptorBytes + 1],
          })) : null,
          style: style ? {
            pointer: style, flags: Module.HEAPU8[style + layout.style.flags],
            type: Module.HEAPU8[style + layout.style.layer],
            visible: Module.HEAPU8[style + layout.style.visible],
          } : null,
          x: Module.HEAPF32[(transform + layout.transform.x) >>> 2],
          y: Module.HEAPF32[(transform + layout.transform.y) >>> 2],
          angle: Module.HEAPF64[(transform + layout.transform.angle) >>> 3],
          transformFollow: handleOf(transformFollow),
          worldTransform: {
            valid: Boolean(Module.HEAPU8[transform + layout.transform.worldValid]),
            x: Module.HEAPF64[(transform + layout.transform.worldX) >>> 3],
            y: Module.HEAPF64[(transform + layout.transform.worldY) >>> 3],
            angle: Module.HEAPF64[(transform + layout.transform.worldAngle) >>> 3],
          },
          health: health ? Module.HEAPU8[health + layout.health.amount] : null,
          secondaryHealth: health ? Module.HEAPU8[health + layout.health.shield] : null,
          healthFlags: health ? Module.HEAPU8[health + layout.health.flags] : null,
          petal: petal ? {
            flags: Module.HEAPU8[petal + layout.petal.flags],
            pointer: petal, type: Module.HEAPU8[petal + layout.petal.type],
            rarity: Module.HEAPU8[petal + layout.petal.rarity], renderer: u32(petal + layout.petal.renderer),
            owner: handleOf(petalOwner),
          } : null,
          nativeProjectile: projectile ? {
            pointer: projectile, flags: Module.HEAPU8[projectile + layout.projectile.flags],
            type: Module.HEAPU8[projectile + layout.projectile.type],
            renderer: u32(projectile + layout.projectile.renderer),
            vtable: u32(projectile + layout.projectile.renderer)
              ? u32(u32(projectile + layout.projectile.renderer)) : 0,
            source: handleOf(petalOwner),
          } : null,
          nativeWeb: webs.has(entity) ? { ...webs.get(entity), source: handleOf(petalOwner) } : null,
          mob: mob ? {
            pointer: mob, type: Module.HEAPU8[mob + layout.mob.type],
            rarity: Module.HEAPU8[mob + layout.mob.rarity], renderer: u32(mob + layout.mob.renderer),
          } : null,
          drop: drop ? {
            pointer: drop, type: Module.HEAPU8[drop + layout.drop.type],
            rarity: Module.HEAPU8[drop + layout.drop.rarity], variant: Module.HEAPU8[drop + layout.drop.variant],
            collected: Module.HEAPU8[drop + layout.drop.collected], count: u32(drop + layout.drop.count),
            renderer: u32(drop + layout.drop.renderer),
          } : null,
        });
      }
    }
    const recharge = Array.from({ length: componentRoot ? count(componentRoot + layout.ecs.rechargeCount, 32768, 'recharge') : 0 }, (_, index) => {
      const slot = u32(u32(componentRoot + layout.ecs.recharge) + index * 4);
      return {
        slot: Module.HEAPU8[slot + layout.recharge.index],
        flags: Module.HEAPU8[slot + layout.recharge.flags],
        health: Module.HEAPU8[slot + layout.recharge.health],
        progress: Module.HEAPU16[(slot + layout.recharge.progress) >>> 1],
        // Frozen f533 walks eight resolved entity references at +24, +36, ... +108.
        petals: Array.from({ length: 8 }, (_, copy) => handleOf(u32(slot + 24 + copy * 12))),
      };
    });
    const rechargeWidgets = Array.from({ length: count(layout.globals.rechargeWidgetCount, 1024, 'recharge widget') }, (_, index) => {
      const widget = u32(layout.globals.rechargeWidgets) + index * layout.rechargeWidget.bytes;
      return {
        slot: Module.HEAP32[(widget + layout.rechargeWidget.index) >>> 2],
        type: Module.HEAPU8[widget + layout.rechargeWidget.type],
        copiedType: Module.HEAPU8[widget + layout.rechargeWidget.copiedType],
        health: Module.HEAPF32[(widget + layout.rechargeWidget.health) >>> 2],
        progress: Module.HEAPF32[(widget + layout.rechargeWidget.progress) >>> 2],
      };
    });
    const inventory = Array.from(Module.HEAPU32.subarray(layout.globals.inventory >>> 2,
      (layout.globals.inventory >>> 2) + layout.inventory.types * layout.inventory.rarities));
    const rendererOwner = componentRoot ? u32(root + layout.world.rendererOwner) : 0;
    const renderer = rendererOwner ? rendererOwner + layout.renderer.ownerOffset : 0;
    const lightningEffects = renderer ? Array.from(
      { length: count(renderer + layout.renderer.lightningCount, 4096, 'lightning effect') }, (_, index) => {
        const effect = u32(renderer + layout.renderer.lightningEffects) + index * layout.renderer.lightningBytes;
        return { pointer: effect, created: Module.HEAPF64[(effect + layout.renderer.lightningCreated) >>> 3] };
      }) : [];
    return {
      entities: result,
      memoryRoots: { root, componentRoot, webCount: componentRoot ? u32(componentRoot + layout.ecs.webCount) : 0,
        rendererOwner, renderer },
      nativeWebPathReady: Boolean(Module.HEAPU8[layout.globals.nativeWebPathReady]),
      lightningEffects,
      recharge,
      rechargeWidgets,
      inventory,
      nonzeroInventory: inventory.flatMap((count, index) => count ? [{
        type: Math.floor(index / layout.inventory.rarities), rarity: index % layout.inventory.rarities, count,
      }] : []),
      now: performance.now(),
      lastDraw: window.__worldProbe.canvasLastDraw,
      labels: { ...window.__worldProbe.labelLastSeen },
    };
  }, runtimeLayout);
}

// Observe original Canvas calls without issuing a draw or changing arguments.
// The frozen client expands Lightning's 2.5-unit stroke to a filled Path2D.
// Sample pixels immediately after that original draw, before the next clear.
export async function installNativeCanvasProbe(page) {
  await page.evaluate(() => {
    const paths = new WeakMap(), current = new WeakMap(), circles = new WeakMap();
    const sourceIds = new WeakMap();
    let nextSourceId = 1;
    const strokes = [], dots = [], discs = [], draws = [], images = [], stats = {};
    const observePath = (prototype, storage, name) => {
      const original = prototype[name];
      prototype[name] = function(...args) {
        const [x, y] = args.slice(-2);
        const points = storage.get(this) ?? [];
        if (Number.isFinite(x) && Number.isFinite(y) && points.length < 512) {
          points.push({ command: name, x, y, args });
        }
        storage.set(this, points);
        return original.apply(this, args);
      };
    };
    for (const name of ['moveTo', 'lineTo', 'quadraticCurveTo', 'bezierCurveTo']) {
      observePath(Path2D.prototype, paths, name);
      observePath(CanvasRenderingContext2D.prototype, current, name);
    }
    const beginPath = CanvasRenderingContext2D.prototype.beginPath;
    CanvasRenderingContext2D.prototype.beginPath = function(...args) {
      current.set(this, []);
      circles.set(this, []);
      return beginPath.apply(this, args);
    };
    const arc = CanvasRenderingContext2D.prototype.arc;
    CanvasRenderingContext2D.prototype.arc = function(...args) {
      const values = circles.get(this) ?? [];
      values.push(args);
      circles.set(this, values);
      return arc.apply(this, args);
    };
    const drawImage = CanvasRenderingContext2D.prototype.drawImage;
    CanvasRenderingContext2D.prototype.drawImage = function(...args) {
      const result = drawImage.apply(this, args);
      if (this.canvas.id === 'canvas' && this.globalAlpha > 0.01) {
        const [source] = args;
        if (!sourceIds.has(source)) sourceIds.set(source, nextSourceId++);
        const destination = args.length === 9 ? args.slice(5) : args.length === 5
          ? args.slice(1) : [...args.slice(1), source.width, source.height];
        const matrix = this.getTransform();
        const [x, y, width, height] = destination;
        const centerX = matrix.a * (x + width / 2) + matrix.c * (y + height / 2) + matrix.e;
        const centerY = matrix.b * (x + width / 2) + matrix.d * (y + height / 2) + matrix.f;
        const originPixel = matrix.e >= 0 && matrix.f >= 0 &&
          matrix.e < this.canvas.width && matrix.f < this.canvas.height
          ? Array.from(this.getImageData(Math.round(matrix.e), Math.round(matrix.f), 1, 1).data)
          : null;
        images.push({ now: performance.now(), alpha: this.globalAlpha,
          source: { id: sourceIds.get(source), type: source.constructor.name,
            width: source.width, height: source.height },
          destination, centerX, centerY, originPixel,
          matrix: [matrix.a, matrix.b, matrix.c, matrix.d, matrix.e, matrix.f] });
        if (images.length > 2000) images.splice(0, images.length - 2000);
      }
      return result;
    };
    const observeDraw = method => {
      const original = CanvasRenderingContext2D.prototype[method];
      CanvasRenderingContext2D.prototype[method] = function(...args) {
        const result = original.apply(this, args);
        const points = args[0] instanceof Path2D ? paths.get(args[0]) : current.get(this);
        const style = method === 'fill' ? this.fillStyle : this.strokeStyle;
        const key = `${method}|${style}|${this.lineWidth}|${args[0]?.constructor.name ?? 'current'}|${points?.length ?? 0}`;
        stats[key] = (stats[key] ?? 0) + 1;
        if (this.canvas.id === 'canvas') {
          const matrix = this.getTransform();
          const transform = [matrix.a, matrix.b, matrix.c, matrix.d, matrix.e, matrix.f];
          if (method === 'fill' && !(args[0] instanceof Path2D)) {
            for (const [x, y, radius, from, to] of circles.get(this) ?? []) {
              if (radius < 0.1 || radius > 80 || Math.abs(to - from - Math.PI * 2) > 0.001) continue;
              const screenX = matrix.a * x + matrix.c * y + matrix.e;
              const screenY = matrix.b * x + matrix.d * y + matrix.f;
              if (screenX < 0 || screenY < 0 || screenX >= this.canvas.width || screenY >= this.canvas.height) continue;
              const pixel = Array.from(this.getImageData(Math.round(screenX), Math.round(screenY), 1, 1).data);
              discs.push({ now: performance.now(), style, alpha: this.globalAlpha, radius,
                x, y, screenX, screenY, pixel, matrix: transform });
            }
            if (discs.length > 2000) discs.splice(0, discs.length - 2000);
          }
          if (this.globalAlpha > 0.01 && (args[0] instanceof Path2D ||
              (points?.length > 1 && points.length < 512))) {
            const xs = points?.map(point => point.x), ys = points?.map(point => point.y);
            draws.push({ now: performance.now(), method, style, alpha: this.globalAlpha,
              path: args[0] instanceof Path2D,
              bounds: xs?.length ? { minX: Math.min(...xs), maxX: Math.max(...xs),
                minY: Math.min(...ys), maxY: Math.max(...ys) } : null,
              first: points?.[0], count: points?.length ?? 0, matrix: transform });
            if (draws.length > 2000) draws.splice(0, draws.length - 2000);
          }
        }
        if (method === 'fill' && this.canvas.id === 'canvas' && style === '#000000' &&
            Math.abs(this.globalAlpha - 0.2) < 0.001) {
          const matrix = this.getTransform();
          for (const [x, y, radius, from, to] of circles.get(this) ?? []) {
            if (Math.abs(to - from - Math.PI * 2) > 0.001) continue;
            const screenX = matrix.a * x + matrix.c * y + matrix.e;
            const screenY = matrix.b * x + matrix.d * y + matrix.f;
            const pixel = Array.from(this.getImageData(Math.round(screenX), Math.round(screenY), 1, 1).data);
            dots.push({ now: performance.now(), alpha: this.globalAlpha, radius, x: screenX, y: screenY,
              pixel, matrix: [matrix.a, matrix.b, matrix.c, matrix.d, matrix.e, matrix.f] });
          }
          if (dots.length > 1000) dots.splice(0, dots.length - 1000);
        }
        if (!points || points.length < 2 ||
            !/^(?:#fff(?:fff)?|rgba?\(255,\s*255,\s*255(?:,|\)))/i.test(style)) return result;
        // The outline has two rounded end caps, each four quadratic pieces.
        // Opposite cap endpoints measure the original width and their midpoint
        // recovers the command-73 endpoint without depending on ctx.lineWidth.
        const caps = [];
        for (let index = 1; index < points.length; ++index) {
          if (points[index].command !== 'quadraticCurveTo') continue;
          const begin = index;
          while (index + 1 < points.length && points[index + 1].command === 'quadraticCurveTo') ++index;
          if (index - begin !== 3) continue;
          const from = points[begin - 1], to = points[index];
          caps.push({ x: (from.x + to.x) / 2, y: (from.y + to.y) / 2,
            width: Math.hypot(to.x - from.x, to.y - from.y) });
        }
        if (method === 'fill' && (caps.length !== 2 ||
            caps.some(cap => Math.abs(cap.width - 2.5) > 0.01))) return result;
        if (method === 'stroke' && Math.abs(this.lineWidth - 2.5) > 0.001) return result;
        const matrix = this.getTransform();
        const screen = points.map(point => ({
          x: matrix.a * point.x + matrix.c * point.y + matrix.e,
          y: matrix.b * point.x + matrix.d * point.y + matrix.f,
        }));
        let whitePixels = 0, sampledPixels = 0;
        for (let index = 1; index < screen.length; ++index) {
          if (points[index].command !== 'lineTo') continue;
          const from = screen[index - 1], to = screen[index];
          const samples = Math.min(200, Math.max(1, Math.ceil(Math.hypot(to.x - from.x, to.y - from.y))));
          for (let sample = 0; sample <= samples; ++sample) {
            const x = Math.round(from.x + (to.x - from.x) * sample / samples);
            const y = Math.round(from.y + (to.y - from.y) * sample / samples);
            if (x < 0 || y < 0 || x >= this.canvas.width || y >= this.canvas.height) continue;
            const [r, g, b, a] = this.getImageData(x, y, 1, 1).data;
            ++sampledPixels;
            if (r > 220 && g > 220 && b > 220 && a > 240) ++whitePixels;
          }
        }
        strokes.push({ method, now: performance.now(), alpha: this.globalAlpha,
          width: method === 'fill' ? (caps[0].width + caps[1].width) / 2 : this.lineWidth,
          endpoints: method === 'fill' ? [caps[1], caps[0]] : [points[0], points.at(-1)],
          canvas: { id: this.canvas.id, width: this.canvas.width, height: this.canvas.height },
          points, matrix: [matrix.a, matrix.b, matrix.c, matrix.d, matrix.e, matrix.f],
          whitePixels, sampledPixels });
        if (strokes.length > 1000) strokes.splice(0, strokes.length - 1000);
        return result;
      };
    };
    observeDraw('fill');
    observeDraw('stroke');
    window.__nativeCanvasProbe = { strokes, dots, discs, draws, images, stats };
  });
}

export async function readNativeCanvasProbe(page) {
  return page.evaluate(() => {
    // Failure captures may run before the case reaches probe installation.
    // Preserve that case's original error instead of masking it with a read.
    const probe = window.__nativeCanvasProbe;
    return probe ? { now: performance.now(), strokes: probe.strokes, dots: probe.dots,
      discs: probe.discs, draws: probe.draws, images: probe.images, stats: probe.stats } : null;
  });
}
