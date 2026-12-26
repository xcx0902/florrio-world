import { gameIcon, mapName, rarities } from './game-icons.js';
import { createWorldMap, loadTerrain } from './world-map.js';

export function createSpawnEditor({ api, message, getMobs, choose }) {
  const $ = (id) => document.getElementById(id);
  const canvas = $('spawn-canvas');
  const viewport = createWorldMap(canvas, { drawOverlay, onSelect: selectPoint });
  const { inside, redraw } = viewport;
  let map = null;
  let point = null;
  let item = null;
  let maxCount = 100;
  let busy = false;
  let sending = false;
  let request = 0;
  let lastSpawn = [];

  function updateSubmit() {
    $('spawn-submit').disabled = sending || busy || !map || !inside(point) || !item;
    $('spawn-submit').textContent = sending ? '正在生成…' : '刷怪';
  }
  function selectPoint(position, syncInputs = true) {
    point = position;
    if (syncInputs) {
      $('spawn-x').value = position ? position.x.toFixed(1) : '';
      $('spawn-y').value = position ? position.y.toFixed(1) : '';
    }
    $('map-position').textContent = position ?
      `X ${position.x.toFixed(1)}  Y ${position.y.toFixed(1)}` : '尚未选择坐标';
    updateSubmit();
    redraw();
  }
  function drawOverlay(context, view) {
    const marker = (position, color, radius) => {
      context.beginPath();
      context.arc(position.x * view.scale + view.x, position.y * view.scale + view.y, radius, 0, Math.PI * 2);
      context.fillStyle = color;
      context.fill();
      context.strokeStyle = '#fff';
      context.lineWidth = 1.5;
      context.stroke();
    };
    for (const checkpoint of map.checkpoints) marker(checkpoint, '#e4a51d', 4);
    for (const warp of map.warps) marker(warp, '#6552ac', 4);
    marker(map.spawn, '#f9fcfa', 5);
    for (const position of lastSpawn) marker(position, '#d35745', 4);
    if (point) {
      const x = point.x * view.scale + view.x;
      const y = point.y * view.scale + view.y;
      context.strokeStyle = '#fff';
      context.lineWidth = 4;
      for (const stroke of ['#fff', '#a32e36']) {
        context.strokeStyle = stroke;
        context.beginPath();
        context.arc(x, y, 8, 0, Math.PI * 2);
        context.moveTo(x - 14, y);
        context.lineTo(x + 14, y);
        context.moveTo(x, y - 14);
        context.lineTo(x, y + 14);
        context.stroke();
        context.lineWidth = 2;
      }
    }
  }
  for (const id of ['spawn-x', 'spawn-y']) $(id).addEventListener('input', () => {
    const x = $('spawn-x').valueAsNumber;
    const y = $('spawn-y').valueAsNumber;
    selectPoint(Number.isFinite(x) && Number.isFinite(y) ? { x, y } : null, false);
  });

  async function loadMap() {
    const current = ++request;
    busy = true;
    map = null;
    viewport.show(null);
    lastSpawn = [];
    selectPoint(null);
    $('spawn-fields').disabled = true;
    $('map-empty').hidden = false;
    $('map-empty').textContent = '正在加载地图…';
    $('spawn-map-name').textContent = '';
    $('map-dimensions').textContent = '';
    message('');
    try {
      const result = await api('maps/' + encodeURIComponent($('spawn-map').value));
      if (current !== request) return;
      const terrain = await loadTerrain(result);
      if (current !== request) return;
      map = result;
      for (const [axis, minimum, maximum] of [
        ['x', map.bounds.minX, map.bounds.maxX], ['y', map.bounds.minY, map.bounds.maxY],
      ]) {
        $(`spawn-${axis}`).min = minimum;
        $(`spawn-${axis}`).max = maximum;
      }
      $('spawn-map-name').textContent = mapName(map.id);
      $('map-dimensions').textContent =
        `${Math.round(map.bounds.maxX - map.bounds.minX)} \u00d7 ${Math.round(map.bounds.maxY - map.bounds.minY)}`;
      $('map-empty').hidden = true;
      $('spawn-fields').disabled = false;
      viewport.show(map, terrain);
    } catch (error) {
      if (current === request) {
        $('map-empty').textContent = '地图加载失败';
        message(error.message, true);
      }
    } finally {
      if (current === request) {
        busy = false;
        updateSubmit();
        redraw();
      }
    }
  }
  async function load(force = false) {
    if (busy || sending || (map && !force)) return;
    busy = true;
    updateSubmit();
    try {
      const data = await api('maps');
      maxCount = data.maxSpawnCount;
      const selected = $('spawn-map').value;
      $('spawn-map').replaceChildren(...data.maps.map((definition) => {
        const option = document.createElement('option');
        option.value = definition.id;
        option.textContent = `${mapName(definition.id)} \u00b7 ${definition.id}`;
        return option;
      }));
      if (data.maps.some((definition) => definition.id === selected)) $('spawn-map').value = selected;
      $('spawn-map').disabled = !data.maps.length;
      if (!item && getMobs().length) {
        const first = getMobs()[0];
        setItem({ type: first.type, rarity: first.rarities[0], count: 1 });
      }
      if (data.maps.length) await loadMap();
      else {
        $('map-empty').textContent = '暂无可用地图';
        $('spawn-fields').disabled = true;
      }
    } catch (error) {
      message(error.message, true);
      $('map-empty').textContent = '地图加载失败';
    } finally {
      busy = false;
      updateSubmit();
    }
  }
  function setItem(value) {
    item = { ...value };
    const definition = getMobs().find((mob) => mob.type === item.type);
    const tile = gameIcon('mobs', item, definition);
    tile.addEventListener('click', choose);
    $('spawn-mob').replaceChildren(tile);
    $('spawn-mob-name').textContent = `${rarities[item.rarity]} ${definition.name}`;
    updateSubmit();
  }
  $('spawn-map').addEventListener('change', loadMap);
  $('choose-spawn-mob').addEventListener('click', choose);
  $('spawn-form').addEventListener('submit', async (event) => {
    event.preventDefault();
    if (sending || busy || !inside(point) || !item) return;
    const selected = map;
    sending = true;
    $('spawn-map').disabled = true;
    $('spawn-fields').disabled = true;
    updateSubmit();
    message('');
    try {
      const result = await api('spawn', {
        method: 'POST',
        body: JSON.stringify({ map: selected.id, revision: selected.revision, ...item, ...point }),
      });
      lastSpawn = result.positions;
      message(`已在 ${mapName(selected.id)} 生成 ${result.spawned} / ${result.requested} 个怪物。`);
      redraw();
    } catch (error) {
      message(error.message, true);
    } finally {
      sending = false;
      $('spawn-map').disabled = false;
      $('spawn-fields').disabled = false;
      updateSubmit();
    }
  });
  return {
    load,
    setItem,
    get item() { return item; },
    get maxCount() { return maxCount; },
    get loading() { return busy || sending; },
  };
}
