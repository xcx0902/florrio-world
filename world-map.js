const tileMask = 0x0fffffff;
const overviewSize = 16;

async function readJson(url) {
  const response = await fetch(new URL(url.replace(/^\//, ''), import.meta.url));
  if (!response.ok) throw new Error('无法加载地图资源。');
  return response.json();
}

async function readLayer(layer) {
  const bytes = Uint8Array.from(atob(layer.data), (char) => char.charCodeAt(0));
  const stream = new Blob([bytes]).stream().pipeThrough(new DecompressionStream(layer.compression));
  return new Uint32Array(await new Response(stream).arrayBuffer());
}

async function loadTile(file) {
  const image = new Image();
  image.crossOrigin = 'anonymous';
  image.src = new URL('./static/tiles/' + file, import.meta.url).href;
  window.__worldCdnWatch?.(image);
  await image.decode();
  const tile = document.createElement('canvas');
  tile.width = tile.height = 256;
  tile.getContext('2d').drawImage(image, 0, 0, 256, 256);
  return tile;
}

export async function loadTerrain(map) {
  const [tileset, tiled] = await Promise.all([
    readJson('/static/tiles/tileset.tsj'),
    map.resource ? readJson(map.resource) : null,
  ]);
  const layers = tiled ? await Promise.all(tiled.layers.map(readLayer)) : map.layers;
  const { width, height, tileSize } = map;
  const first = tiled ? tiled.tilesets[0].firstgid : 1;
  const files = new Map(tileset.tiles.map((tile) => [first + tile.id, tile.image]));
  const used = new Set();
  for (const layer of layers) {
    if (layer.length !== width * height) throw new Error('地图尺寸不匹配。');
    for (const gid of layer) if (gid) used.add(gid & tileMask);
  }
  const tiles = new Map();
  await Promise.all([...used].map(async (id) => tiles.set(id, await loadTile(files.get(id)))));

  function paint(context, left, top, size) {
    const minX = Math.max(0, Math.floor(-left / size));
    const minY = Math.max(0, Math.floor(-top / size));
    const maxX = Math.min(width, Math.ceil((context.canvas.width - left) / size));
    const maxY = Math.min(height, Math.ceil((context.canvas.height - top) / size));
    for (const layer of layers) {
      for (let y = minY; y < maxY; y++) {
        const y0 = Math.round(top + y * size);
        const y1 = Math.round(top + (y + 1) * size);
        for (let x = minX; x < maxX; x++) {
          const gid = layer[y * width + x];
          if (!gid) continue;
          const x0 = Math.round(left + x * size);
          const x1 = Math.round(left + (x + 1) * size);
          // Tiled swaps axes before flipping. Snap shared edges to device pixels.
          const dx = gid & 0x80000000 ? x0 - x1 : x1 - x0;
          const dy = gid & 0x40000000 ? y0 - y1 : y1 - y0;
          const tx = dx < 0 ? x1 : x0;
          const ty = dy < 0 ? y1 : y0;
          if (gid & 0x20000000) context.setTransform(0, dy, dx, 0, tx, ty);
          else context.setTransform(dx, 0, 0, dy, tx, ty);
          context.drawImage(tiles.get(gid & tileMask), 0, 0, 1, 1);
        }
      }
    }
  }

  // Cache the full-map view once. At higher zoom only paint visible cells.
  const overview = document.createElement('canvas');
  overview.width = width * overviewSize;
  overview.height = height * overviewSize;
  paint(overview.getContext('2d'), 0, 0, overviewSize);
  return {
    draw(context, view, ratio) {
      const size = tileSize * view.scale;
      if (size * ratio <= overviewSize) {
        context.drawImage(overview, view.x, view.y, width * size, height * size);
      } else {
        context.save();
        paint(context, view.x * ratio, view.y * ratio, size * ratio);
        context.restore();
      }
    },
  };
}

export function createWorldMap(canvas, { drawOverlay, onSelect }) {
  const $ = (id) => document.getElementById(id);
  const context = canvas.getContext('2d');
  const view = { x: 0, y: 0, scale: 1, fit: 1, width: 1, height: 1 };
  let map = null;
  let terrain = null;
  let frame = 0;
  let drag = null;
  const pointers = new Map();

  function worldAt(x, y) {
    return { x: (x - view.x) / view.scale, y: (y - view.y) / view.scale };
  }
  function inside(position) {
    const bounds = map?.bounds;
    return bounds && Number.isFinite(position?.x) && Number.isFinite(position?.y) &&
      position.x >= bounds.minX && position.x <= bounds.maxX &&
      position.y >= bounds.minY && position.y <= bounds.maxY;
  }
  function redraw() {
    if (!frame) frame = requestAnimationFrame(draw);
  }
  function draw() {
    frame = 0;
    const ratio = Math.min(devicePixelRatio || 1, 2);
    context.setTransform(ratio, 0, 0, ratio, 0, 0);
    context.clearRect(0, 0, view.width, view.height);
    if (!map) return;
    terrain.draw(context, view, ratio);
    drawOverlay(context, view);
    $('map-scale').value = `${Math.round(view.scale / view.fit * 100)}%`;
  }
  function fit() {
    if (!map) return;
    const { minX, minY, maxX, maxY } = map.bounds;
    view.fit = Math.min((view.width - 32) / (maxX - minX), (view.height - 32) / (maxY - minY));
    view.scale = view.fit;
    view.x = view.width / 2 - (minX + maxX) / 2 * view.scale;
    view.y = view.height / 2 - (minY + maxY) / 2 * view.scale;
    redraw();
  }
  function zoom(factor, x = view.width / 2, y = view.height / 2) {
    if (!map) return;
    const position = worldAt(x, y);
    view.scale = Math.max(view.fit, Math.min(view.fit * 48, view.scale * factor));
    view.x = x - position.x * view.scale;
    view.y = y - position.y * view.scale;
    redraw();
  }
  function resize() {
    const bounds = canvas.getBoundingClientRect();
    if (!bounds.width || !bounds.height) return;
    const center = worldAt(view.width / 2, view.height / 2);
    const magnification = view.scale / view.fit;
    view.width = bounds.width;
    view.height = bounds.height;
    const ratio = Math.min(devicePixelRatio || 1, 2);
    canvas.width = Math.round(bounds.width * ratio);
    canvas.height = Math.round(bounds.height * ratio);
    fit();
    if (magnification > 1) {
      view.scale = view.fit * magnification;
      view.x = view.width / 2 - center.x * view.scale;
      view.y = view.height / 2 - center.y * view.scale;
    }
    redraw();
  }
  new ResizeObserver(resize).observe(canvas);
  $('map-zoom-in').addEventListener('click', () => zoom(1.5));
  $('map-zoom-out').addEventListener('click', () => zoom(1 / 1.5));
  $('map-fit').addEventListener('click', fit);
  canvas.parentElement.addEventListener('wheel', (event) => {
    if (!map) return;
    event.preventDefault();
    const bounds = canvas.getBoundingClientRect();
    zoom(Math.exp(-Math.max(-300, Math.min(300, event.deltaY)) * 0.002),
      event.clientX - bounds.left, event.clientY - bounds.top);
  }, { passive: false });
  canvas.addEventListener('keydown', (event) => {
    if (event.key === '+' || event.key === '=') zoom(1.5);
    else if (event.key === '-') zoom(1 / 1.5);
    else if (event.key === '0') fit();
    else return;
    event.preventDefault();
  });
  const local = (event) => {
    const bounds = canvas.getBoundingClientRect();
    return { x: event.clientX - bounds.left, y: event.clientY - bounds.top };
  };
  canvas.addEventListener('pointerdown', (event) => {
    if (!map || event.button !== 0) return;
    canvas.setPointerCapture(event.pointerId);
    const position = local(event);
    pointers.set(event.pointerId, position);
    drag = { start: position, moved: pointers.size > 1 };
  });
  canvas.addEventListener('pointermove', (event) => {
    if (!pointers.has(event.pointerId)) return;
    const previous = pointers.get(event.pointerId);
    const position = local(event);
    if (pointers.size === 2) {
      const other = [...pointers.entries()].find(([id]) => id !== event.pointerId)[1];
      const before = Math.hypot(previous.x - other.x, previous.y - other.y);
      const after = Math.hypot(position.x - other.x, position.y - other.y);
      if (before > 0) zoom(after / before, (position.x + other.x) / 2, (position.y + other.y) / 2);
      drag.moved = true;
    } else {
      if (Math.hypot(position.x - drag.start.x, position.y - drag.start.y) > 5) drag.moved = true;
      if (drag.moved) {
        view.x += position.x - previous.x;
        view.y += position.y - previous.y;
      }
    }
    pointers.set(event.pointerId, position);
    canvas.classList.toggle('dragging', drag.moved);
    redraw();
  });
  function release(event) {
    if (!pointers.has(event.pointerId)) return;
    if (event.type === 'pointerup' && !drag.moved) {
      const position = local(event);
      const candidate = worldAt(position.x, position.y);
      if (inside(candidate)) onSelect?.(candidate);
    }
    pointers.delete(event.pointerId);
    if (!pointers.size) drag = null;
    canvas.classList.remove('dragging');
  }
  canvas.addEventListener('pointerup', release);
  canvas.addEventListener('pointercancel', release);
  canvas.addEventListener('lostpointercapture', release);

  function show(next, background) {
    map = next;
    terrain = background;
    pointers.clear();
    drag = null;
    canvas.classList.remove('dragging');
    if (!next) $('map-scale').value = '100%';
    resize();
    fit();
  }
  function focus(position) {
    view.scale = Math.max(view.scale, view.fit * 3);
    view.x = view.width / 2 - position.x * view.scale;
    view.y = view.height / 2 - position.y * view.scale;
    redraw();
  }
  return { show, inside, redraw, focus, view };
}
