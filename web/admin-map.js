import { gameIcon, mapName, rarities } from './game-icons.js';
import { createWorldMap, loadTerrain } from './world-map.js';

export function createSpawnEditor({ api, message, toast, getMobs, choose, onAuditChanged }) {
  const $ = (id) => document.getElementById(id);
  const canvas = $('spawn-canvas');
  const viewport = createWorldMap(canvas, { drawOverlay, onSelect: selectPoint });
  const { inside, redraw, focus } = viewport;
  let map = null;
  let point = null;
  let item = null;
  let maxCount = 100;
  let busy = false;
  let sending = false;
  let undoing = false;
  let playersLoading = false;
  let request = 0;
  let lastSpawn = [];
  let lastSpawnAuditId = 0;
  let players = [];
  const recent = [];

  function updateSubmit() {
    $('spawn-submit').disabled = sending || busy || undoing || !map || !inside(point) || !item;
    $('spawn-submit').textContent = sending ? '正在生成…' : '刷怪';
    const undoBtn = $('spawn-undo');
    if (undoBtn) {
      undoBtn.hidden = !lastSpawnAuditId;
      undoBtn.disabled = sending || busy || undoing;
      undoBtn.textContent = undoing ? '正在撤销…' : '撤销上次刷怪';
    }
  }
  function selectPoint(position, syncInputs = true) {
    point = position;
    if (syncInputs) {
      $('spawn-x').value = position ? position.x.toFixed(1) : '';
      $('spawn-y').value = position ? position.y.toFixed(1) : '';
    }
    $('map-position').textContent = position
      ? `X ${position.x.toFixed(1)}  Y ${position.y.toFixed(1)}`
      : '尚未选择坐标';
    updateSubmit();
    redraw();
  }
  function renderPlayers() {
    const container = $('spawn-players');
    const countNode = $('spawn-players-count');
    if (countNode) countNode.textContent = String(players.length);
    if (!container) return;
    if (!players.length) {
      const empty = document.createElement('p');
      empty.className = 'muted';
      empty.textContent = '当前地图暂无在线玩家';
      container.replaceChildren(empty);
      return;
    }
    container.replaceChildren(
      ...players.map((player) => {
        const btn = document.createElement('button');
        btn.type = 'button';
        btn.className = 'spawn-player-btn';
        const main = document.createElement('span');
        main.className = 'spawn-player-main';
        const dot = document.createElement('i');
        dot.className = 'dot';
        if (!player.alive) dot.style.background = '#9aa7a0';
        main.append(dot, `${player.name || '未命名'} (Lv.${player.level})`);
        const coords = document.createElement('span');
        coords.className = 'spawn-player-coords';
        coords.textContent = `${Math.round(player.x)}, ${Math.round(player.y)}`;
        btn.append(main, coords);
        btn.title = `定位到 ${player.name || player.id} 并填入坐标`;
        btn.addEventListener('click', () => {
          const target = { x: player.x, y: player.y };
          selectPoint(target);
          focus(target);
        });
        return btn;
      }),
    );
  }
  function renderRecent() {
    const card = $('spawn-recent-card');
    const container = $('spawn-recent');
    if (!card || !container) return;
    card.hidden = !recent.length;
    container.replaceChildren(
      ...recent.map((entry) => {
        const def = getMobs().find((m) => m.type === entry.type);
        const btn = document.createElement('button');
        btn.type = 'button';
        btn.className = 'chip-btn';
        btn.textContent = `${rarities[entry.rarity]} ${def?.name || '#' + entry.type} ×${entry.count}`;
        btn.addEventListener('click', () => setItem(entry));
        return btn;
      }),
    );
  }
  function recordRecent(value) {
    const key = `${value.type}:${value.rarity}:${value.count}`;
    const existing = recent.findIndex((e) => `${e.type}:${e.rarity}:${e.count}` === key);
    if (existing >= 0) recent.splice(existing, 1);
    recent.unshift({ ...value });
    if (recent.length > 6) recent.pop();
    renderRecent();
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
    for (const player of players) {
      const px = player.x * view.scale + view.x;
      const py = player.y * view.scale + view.y;
      marker(player, player.alive ? '#10b981' : '#8e9c95', 5.5);
      const label = player.name || player.id.slice(0, 6);
      context.font = '600 11px system-ui, sans-serif';
      const w = context.measureText(label).width;
      context.fillStyle = 'rgba(15, 24, 19, 0.78)';
      context.fillRect(px - w / 2 - 4, py - 21, w + 8, 15);
      context.fillStyle = '#ffffff';
      context.textAlign = 'center';
      context.textBaseline = 'middle';
      context.fillText(label, px, py - 13.5);
    }
    if (point) {
      const x = point.x * view.scale + view.x;
      const y = point.y * view.scale + view.y;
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
  for (const id of ['spawn-x', 'spawn-y']) {
    $(id).addEventListener('input', () => {
      const x = $('spawn-x').valueAsNumber;
      const y = $('spawn-y').valueAsNumber;
      selectPoint(Number.isFinite(x) && Number.isFinite(y) ? { x, y } : null, false);
    });
  }
  $('spawn-use-origin')?.addEventListener('click', () => {
    if (!map?.spawn) return;
    selectPoint({ x: map.spawn.x, y: map.spawn.y });
    focus(map.spawn);
  });
  for (const button of document.querySelectorAll('[data-spawn-count]')) {
    button.addEventListener('click', () => {
      if (!item) return;
      const count = Math.min(maxCount, Math.max(1, Number(button.dataset.spawnCount)));
      setItem({ ...item, count });
    });
  }

  async function refreshPlayers() {
    if (!map || busy || playersLoading) return;
    const mapId = map.id;
    playersLoading = true;
    try {
      const data = await api('maps/' + encodeURIComponent(mapId) + '/players');
      if (map?.id !== mapId) return;
      if (data.revision) map.revision = data.revision;
      players = Array.isArray(data.players) ? data.players : [];
      renderPlayers();
      redraw();
    } catch {
      // Non-fatal background refresh; explicit loadMap reports hard errors.
    } finally {
      playersLoading = false;
    }
  }
  $('refresh-spawn-players')?.addEventListener('click', refreshPlayers);

  async function loadMap() {
    const current = ++request;
    busy = true;
    map = null;
    players = [];
    renderPlayers();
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
      players = Array.isArray(result.players) ? result.players : [];
      renderPlayers();
      for (const [axis, minimum, maximum] of [
        ['x', map.bounds.minX, map.bounds.maxX],
        ['y', map.bounds.minY, map.bounds.maxY],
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
      $('spawn-map').replaceChildren(
        ...data.maps.map((definition) => {
          const option = document.createElement('option');
          option.value = definition.id;
          option.textContent = `${mapName(definition.id)} \u00b7 ${definition.id}`;
          return option;
        }),
      );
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
      lastSpawnAuditId = Number(result.auditId) || 0;
      recordRecent(item);
      const summary = `已在 ${mapName(selected.id)} 生成 ${result.spawned} / ${result.requested} 个怪物。`;
      message(summary);
      toast?.(summary);
      onAuditChanged?.();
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
  $('spawn-undo')?.addEventListener('click', async () => {
    if (!lastSpawnAuditId || undoing || sending || busy) return;
    if (!window.confirm('确定撤销上次刷怪并清除该批次仍然存活的怪物吗？')) return;
    undoing = true;
    updateSubmit();
    message('');
    try {
      const result = await api(`audit/${lastSpawnAuditId}/undo`, { method: 'POST', body: '{}' });
      lastSpawn = [];
      lastSpawnAuditId = 0;
      const summary = `已撤销上次刷怪，共清除 ${result.despawned} 只存活怪物。`;
      message(summary);
      toast?.(summary);
      onAuditChanged?.();
      redraw();
    } catch (error) {
      message(error.message, true);
    } finally {
      undoing = false;
      updateSubmit();
    }
  });
  return {
    load,
    refreshPlayers,
    setItem,
    clearUndo(auditId) {
      if (lastSpawnAuditId && (!auditId || lastSpawnAuditId === auditId)) {
        lastSpawnAuditId = 0;
        lastSpawn = [];
        updateSubmit();
        redraw();
      }
    },
    get item() { return item; },
    get maxCount() { return maxCount; },
    get loading() { return busy || sending || undoing; },
  };
}
