import { gameIcon, loadGameIcons, mapName, rarities } from './game-icons.js';
import { createWorldMap, loadTerrain } from './world-map.js';

const $ = (id) => document.getElementById(id);
const selector = $('map');
const entries = new Map();
const viewport = createWorldMap($('map-canvas'), { drawOverlay: placeMarkers });
let background;
let timers = [];
let request;
let refresh;
let nextListing = 0;

async function read(path, signal) {
  const response = await fetch('/world/mobs' + path, { signal });
  if (!response.ok) throw new Error('地图暂时不可用');
  return response.json();
}

function status(text, state = '') {
  $('status').textContent = text;
  $('status').className = state;
}

function placeMarkers() {
  const { view } = viewport;
  for (const { marker, position } of entries.values()) {
    marker.style.left = `${view.x + position.x * view.scale}px`;
    marker.style.top = `${view.y + position.y * view.scale}px`;
  }
}

function selectMob(id, center) {
  for (const [key, { row, marker }] of entries) {
    row.setAttribute('aria-pressed', key === id);
    marker.setAttribute('aria-pressed', key === id);
  }
  const entry = entries.get(id);
  if (center) viewport.focus(entry.position);
  else entry.row.scrollIntoView({ block: 'nearest' });
}

function mobRow(mob, interactive) {
  const row = document.createElement(interactive ? 'button' : 'div');
  row.className = 'mob';
  const icon = gameIcon('mobs', mob, mob, { interactive: false });
  icon.setAttribute('aria-hidden', 'true');
  const name = document.createElement('strong');
  name.textContent = `${rarities[mob.rarity]} ${mob.name}`;
  const label = document.createElement('span');
  label.append(name);
  const detail = document.createElement('small');
  row.append(icon, label);
  if (interactive) label.append(detail);
  else row.append(detail);
  return { row, detail };
}

function renderMobs(mobs) {
  const current = new Set(mobs.map((mob) => mob.id));
  for (const [id, entry] of entries) {
    if (current.has(id)) continue;
    entry.row.remove();
    entry.marker.remove();
    entries.delete(id);
  }
  for (const mob of mobs) {
    let entry = entries.get(mob.id);
    if (!entry) {
      const { row, detail } = mobRow(mob, true);
      const marker = gameIcon('mobs', mob, mob);
      marker.tabIndex = -1;
      row.addEventListener('click', () => selectMob(mob.id, true));
      marker.addEventListener('click', () => selectMob(mob.id, false));
      $('markers').append(marker);
      $('roster').append(row);
      entry = { row, detail, marker };
      entries.set(mob.id, entry);
    }
    entry.position = mob.position;
    const coords = `X ${Math.round(mob.position.x)} · Y ${Math.round(mob.position.y)}`;
    entry.detail.textContent = coords;
    entry.marker.title = `${rarities[mob.rarity]} ${mob.name} · ${coords}`;
  }
  $('count').textContent = mobs.length;
  $('no-mobs').hidden = mobs.length > 0;
  placeMarkers();
}

function tick() {
  const now = performance.now();
  timers = timers.filter(({ row, detail, until }) => {
    const seconds = Math.ceil((until - now) / 1000);
    if (seconds <= 0) {
      row.remove();
      return false;
    }
    detail.textContent = [Math.floor(seconds / 3600), Math.floor(seconds / 60) % 60, seconds % 60]
      .map((part) => String(part).padStart(2, '0')).join(':');
    return true;
  });
  $('cooling-count').textContent = timers.length;
  $('no-cooldowns').hidden = timers.length > 0;
}

function renderCooldowns(cooldowns, sampledAt) {
  timers = cooldowns.sort((a, b) => a.remainingMs - b.remainingMs).map((mob) => ({
    ...mobRow(mob, false), until: sampledAt + mob.remainingMs,
  }));
  $('cooldowns').replaceChildren(...timers.map(({ row }) => row));
  tick();
}

function clearMap() {
  background = null;
  viewport.show(null);
  renderMobs([]);
  renderCooldowns([], 0);
  $('no-mobs').hidden = $('no-cooldowns').hidden = true;
  $('count').textContent = $('cooling-count').textContent = '';
  status('正在加载地图…');
}

async function update() {
  clearTimeout(refresh);
  request?.abort();
  if (document.hidden) return;
  request = new AbortController();
  const { signal } = request;
  try {
    if (performance.now() >= nextListing) {
      const { maps } = await read('', signal);
      if (signal.aborted) return;
      const previous = selector.value;
      if (!maps.length) throw new Error('暂无可用地图');
      if (maps.length !== selector.length || maps.some(({ id }, i) => selector.options[i].value !== id)) {
        selector.replaceChildren(...maps.map(({ id }) => {
          const name = id.startsWith('mound-') ? '白蚁丘' : mapName(id);
          return new Option(`${name} · ${id}`, id);
        }));
      }
      if (maps.some(({ id }) => id === previous)) selector.value = previous;
      else if (maps.some(({ id }) => id === 'garden')) selector.value = 'garden';
      if (selector.value !== previous) clearMap();
      selector.disabled = false;
      nextListing = performance.now() + 30000;
    }
    const path = '/' + encodeURIComponent(selector.value);
    const snapshot = await read(path, signal);
    const sampledAt = performance.now();
    if (signal.aborted) return;
    if (!background || background.revision !== snapshot.revision) {
      const map = await read(path + '/map', signal);
      if (signal.aborted || map.revision !== snapshot.revision) return;
      const terrain = await loadTerrain(map);
      if (signal.aborted) return;
      background = map;
      viewport.show(map, terrain);
    }
    renderMobs(snapshot.mobs);
    renderCooldowns(snapshot.cooldowns, sampledAt);
    status(snapshot.instance ? '每 3 秒更新' : '地图尚未启动', snapshot.instance ? 'live' : '');
  } catch {
    if (signal.aborted) return;
    nextListing = 0;
    status('更新失败，正在重试…', 'error');
  } finally {
    if (!signal.aborted) refresh = setTimeout(update, 3000);
  }
}

selector.addEventListener('change', () => {
  clearMap();
  update();
});
try {
  await loadGameIcons();
  document.addEventListener('visibilitychange', update);
  setInterval(() => {
    if (timers.length && !document.hidden) tick();
  }, 1000);
  update();
} catch (error) {
  status(error.message, 'error');
}
