import { gameIcon, loadGameIcons, mapName, rarities } from './game-icons.js';
import { createSpawnEditor } from './admin-map.js';

const $ = (id) => document.getElementById(id);
const state = {
  users: [],
  usersPage: 0,
  usersPageSize: 10,
  maxLevel: 200,
  catalog: [],
  mobs: [],
  inventories: { user: [], starter: [], settings: [], broadcast: [] },
  user: null,
  starter: null,
  settings: null,
  audit: [],
  lastBroadcast: null,
  authorized: false,
  loading: false,
  saving: false,
  sendingNotice: false,
  broadcastSending: false,
  auditLoading: false,
  auditUndoingId: 0,
  view: 'users',
  performanceLoading: false,
  syncedAt: { users: '', performance: '', settings: '', audit: '' },
};
const errors = {
  'invalid-token': '当前账号未登录或已失效，请先在同一地址登录游戏。',
  'admin-required': '当前账号没有管理员权限。',
  'version-conflict': '数据已发生变化（若玩家正在游玩，可点击「实时合并保存」直接生效，或重新载入后再修改）。',
  'invalid-request': '输入无效，请检查后重试。',
  'invalid-profile': '库存包含重复花瓣或无效数量。',
  'invalid-inventory': '初始花瓣包含重复项或无效数量。',
  'inventory-overflow': '花瓣数量超出上限（4294967295）。',
  'empty-update': '没有可应用的变化。',
  'invalid-level': '等级超出可用范围。',
  'invalid-stars': 'Stars 须为 0 至 4294967295 之间的整数。',
  'invalid-daily-login-stars': '每日登录 Stars 须为 0 至 4294967295 之间的整数。',
  'invalid-shop-settings': '商店各稀有度数量须为 0 至 10 的整数且总和为 10，刷新间隔须为 1 至 4294967295 秒的整数。',
  'unknown-user': '用户不存在。',
  'invalid-ban-duration': '封禁时长须为 1 至 4294967295 秒之间的整数。',
  'admin-unavailable': '管理服务暂时不可用，请重试。',
  'invalid-notice': '通知须为 1 至 512 字节的有效文本，不能只含空白或包含控制字符。',
  'invalid-color': '请填写 #RRGGBB 格式的颜色。',
  'invalid-drop-multiplier': '掉落基础倍率须为至少 1 的整数。',
  'invalid-super-spawn-cooldown': 'Super 自然生成冷却须为 0 至 4294967295 之间的整数。',
  'invalid-area-per-mob': '怪物面积基准须为 1 至 4294967295 之间的整数，请检查各地图设置。',
  'invalid-reward-pool': '奖励花瓣集合包含重复项或无效花瓣。',
  'invalid-initial-level': '初始等级须为有效范围内的整数。',
  'invalid-squad-level-limit': '组队等级限制须为有效范围内的整数。',
  'invalid-forge-cooldown': 'Forge 冷却须为非负整数，最短冷却不能超过最长冷却。',
  'unknown-map': '该地图不可用，请刷新地图列表。',
  'invalid-spawn': '请选择有效的怪物、稀有度和数量。',
  'invalid-spawn-point': '该位置无法容纳所选怪物，请重新选点。',
  'map-changed': '地图已经重建，请重新载入地图并选点。',
  'spawn-capacity': '当前地图的怪物数量已达上限。',
  'no-recipients': '当前范围内没有可发放的目标玩家。',
  'unknown-audit': '操作记录不存在。',
  'not-undoable': '该操作不支持撤销。',
  'already-undone': '该操作已被撤销。',
  'not-confined': '该玩家当前未被禁足，也不在地狱中。',
  'invalid-random-count': '随机抽取人数须为 1 至 100000 之间的整数。',
};

/* ==================== THEME & TOAST ==================== */
(function initTheme() {
  const key = 'world_admin_theme';
  const apply = (dark) => {
    document.documentElement.dataset.theme = dark ? 'dark' : 'light';
    const button = $('theme-toggle');
    if (button) button.textContent = dark ? '\u2600' : '\u263d';
  };
  let dark = false;
  try {
    dark = localStorage.getItem(key) === 'dark';
  } catch {}
  apply(dark);
  $('theme-toggle')?.addEventListener('click', () => {
    dark = !dark;
    apply(dark);
    try {
      localStorage.setItem(key, dark ? 'dark' : 'light');
    } catch {}
    drawPerformanceChart();
  });
})();

function toast(text, error = false) {
  const container = $('toast-container');
  if (!container || !text) return;
  const item = document.createElement('div');
  item.className = error ? 'toast error' : 'toast';
  item.textContent = text;
  container.append(item);
  while (container.children.length > 4) container.firstElementChild.remove();
  setTimeout(() => item.remove(), error ? 5000 : 3200);
}

function message(id, text, error = false) {
  const node = $(id);
  node.textContent = text;
  node.classList.toggle('error', error);
  node.hidden = !text;
}

function deny(text, retry = false) {
  state.authorized = false;
  $('console').hidden = true;
  $('access').hidden = false;
  $('access-title').textContent = retry ? '连接失败' : '无法进入管理页';
  $('access-message').textContent = text;
  $('login-link').hidden = retry;
  $('retry-access').hidden = !retry;
}

async function api(route, options = {}) {
  let token;
  try {
    token = localStorage.getItem('cp6_player_id');
  } catch {}
  if (!token) {
    deny(errors['invalid-token']);
    throw new Error(errors['invalid-token']);
  }
  const response = await fetch('/world/admin/' + route, {
    ...options,
    cache: 'no-store',
    credentials: 'omit',
    referrerPolicy: 'no-referrer',
    headers: { Authorization: 'Bearer ' + token, 'Content-Type': 'application/json' },
  });
  const result = await response.json().catch(() => ({}));
  if (!response.ok) {
    const text = errors[result.error] || `请求失败（${response.status}），请重试。`;
    if (response.status === 401 || response.status === 403) deny(text);
    throw new Error(text);
  }
  return result;
}

function cell(row, text, className = '') {
  const node = document.createElement('td');
  node.textContent = text;
  node.className = className;
  row.append(node);
  return node;
}

function activeBan(user) {
  return user?.ban && (user.ban.permanent || user.ban.expiresAt * 1000 > Date.now());
}

function activeHel(user) {
  return Number.isFinite(user?.helUntil) && user.helUntil * 1000 > Date.now();
}

function formatRemainingDuration(untilSeconds) {
  const remaining = Math.max(0, Math.ceil(untilSeconds - Date.now() / 1000));
  if (remaining < 60) return `${remaining} 秒`;
  const hours = Math.floor(remaining / 3600);
  const minutes = Math.floor((remaining % 3600) / 60);
  const seconds = remaining % 60;
  if (hours > 0) return `${hours} 小时 ${minutes} 分`;
  return seconds > 0 ? `${minutes} 分 ${seconds} 秒` : `${minutes} 分钟`;
}

/* ==================== USERS ROSTER ==================== */
function syncQuickFilterCards() {
  const onlineOnly = $('online-only').checked;
  const roleFilter = $('users-role-filter')?.value || 'all';
  const active = onlineOnly && roleFilter === 'all' ? 'online'
    : !onlineOnly && roleFilter === 'banned' ? 'banned'
      : !onlineOnly && roleFilter === 'admin' ? 'admin'
        : !onlineOnly && roleFilter === 'all' ? 'all' : '';
  for (const card of document.querySelectorAll('[data-quick-filter]')) {
    card.setAttribute('aria-pressed', String(card.dataset.quickFilter === active));
  }
}

function renderUsers() {
  const query = $('search').value.trim().toLowerCase();
  const onlineOnly = $('online-only').checked;
  const roleFilter = $('users-role-filter')?.value || 'all';
  const sortMode = $('users-sort')?.value || 'default';
  const filtered = state.users.filter((user) => {
    if (onlineOnly && !user.online) return false;
    if (roleFilter === 'banned' && !activeBan(user)) return false;
    if (roleFilter === 'hel' && !activeHel(user)) return false;
    if (roleFilter === 'admin' && !user.isAdmin) return false;
    return [user.name, user.id, user.map, user.guild?.name || '', user.guild?.tag || ''].some((value) =>
      value.toLowerCase().includes(query),
    );
  });

  filtered.sort((a, b) => {
    if (sortMode === 'level-desc') {
      if (a.level !== b.level) return b.level - a.level;
    } else if (sortMode === 'level-asc') {
      if (a.level !== b.level) return a.level - b.level;
    } else if (sortMode === 'newest') {
      const cmp = String(b.createdAt || '').localeCompare(String(a.createdAt || ''));
      if (cmp !== 0) return cmp;
    }
    const ao = a.online ? 1 : 0;
    const bo = b.online ? 1 : 0;
    if (ao !== bo) return bo - ao;
    return String(a.name || '').localeCompare(String(b.name || '')) || a.id.localeCompare(b.id);
  });

  const pages = Math.max(1, Math.ceil(filtered.length / state.usersPageSize));
  state.usersPage = Math.min(state.usersPage, pages - 1);
  const start = state.usersPage * state.usersPageSize;

  const onlineTotal = state.users.filter((user) => user.online).length;
  const bannedTotal = state.users.filter((user) => activeBan(user)).length;
  const helTotal = state.users.filter((user) => activeHel(user)).length;
  const adminTotal = state.users.filter((user) => user.isAdmin).length;
  $('total-count').textContent = state.users.length;
  $('online-count').textContent = onlineTotal;
  if ($('banned-count')) $('banned-count').textContent = bannedTotal;
  if ($('admin-count')) $('admin-count').textContent = adminTotal;
  if ($('users-filter-hel')) {
    $('users-filter-hel').textContent = helTotal > 0 ? `仅地狱禁足 (${helTotal})` : '仅地狱禁足';
  }
  const badge = $('tab-online-badge');
  if (badge) {
    badge.textContent = String(onlineTotal);
    badge.hidden = onlineTotal === 0;
  }
  syncQuickFilterCards();

  const tbody = $('users');
  tbody.replaceChildren();
  for (const user of filtered.slice(start, start + state.usersPageSize)) {
    const row = document.createElement('tr');
    row.dataset.id = user.id;
    row.classList.toggle('selected', state.user?.id === user.id);
    row.addEventListener('click', (event) => {
      if (event.target.closest('button') || state.saving) return;
      selectUser(user.id);
    });
    const name = cell(row, '');
    const title = document.createElement('span');
    title.className = 'user-name';
    title.textContent = user.name || '未命名用户';
    if (user.isAdmin) {
      const mark = document.createElement('span');
      mark.className = 'admin-mark';
      mark.textContent = '管理员';
      title.append(mark);
    }
    if (activeBan(user)) {
      const mark = document.createElement('span');
      mark.className = 'ban-mark';
      mark.textContent = user.ban.permanent ? '永久封禁' : '已封禁';
      title.append(mark);
    }
    if (activeHel(user)) {
      const mark = document.createElement('span');
      mark.className = 'hel-mark';
      mark.textContent = '地狱禁足';
      mark.title = `剩余 ${formatRemainingDuration(user.helUntil)}`;
      title.append(mark);
    }
    const id = document.createElement('span');
    id.className = 'user-id';
    id.textContent = user.id.slice(0, 12);
    id.title = user.id;
    name.append(title, id);
    const status = cell(row, '', user.online ? '' : 'offline');
    const dot = document.createElement('i');
    dot.className = 'dot';
    status.append(dot, user.online ? '在线' : '离线');
    const map = cell(row, user.map ? mapName(user.map) : '—');
    if (!user.online && user.map) map.title = '最后所在地图：' + user.map;
    cell(row, user.guild ? `[${user.guild.tag}] ${user.guild.name}` : '—');
    cell(row, user.level, 'number');
    const edit = document.createElement('button');
    edit.type = 'button';
    edit.disabled = state.saving;
    edit.textContent = '编辑';
    edit.setAttribute('aria-label', `编辑 ${user.name || user.id.slice(0, 12)}`);
    edit.addEventListener('click', () => selectUser(user.id));
    cell(row, '').append(edit);
    tbody.append(row);
  }
  $('empty-users').hidden = filtered.length > 0;
  $('result-count').textContent = `${filtered.length} / ${state.users.length} 位用户`;
  $('users-page-info').textContent = `第 ${state.usersPage + 1} / ${pages} 页`;
  $('users-previous-page').disabled = state.usersPage === 0;
  $('users-next-page').disabled = state.usersPage === pages - 1;
  if (state.user) {
    renderBan();
    renderHel();
  }
}

for (const card of document.querySelectorAll('[data-quick-filter]')) {
  card.addEventListener('click', () => {
    const mode = card.dataset.quickFilter;
    $('online-only').checked = mode === 'online';
    if ($('users-role-filter')) {
      $('users-role-filter').value = mode === 'banned' || mode === 'admin' ? mode : 'all';
    }
    state.usersPage = 0;
    renderUsers();
  });
}

function setupUserSplitter() {
  const workspace = $('users-workspace');
  const divider = $('users-divider');
  const desktop = matchMedia('(min-width: 1151px)');
  const storageKey = 'world_admin_roster_ratio';
  let ratio = null;
  let drag = null;
  try {
    const saved = Number(localStorage.getItem(storageKey));
    if (saved > 0 && saved < 1) ratio = saved;
  } catch {}
  function bounds() {
    const available = workspace.clientWidth - divider.offsetWidth;
    return { available, minimum: 360, maximum: available - 340 };
  }
  function apply(width) {
    const { available, minimum, maximum } = bounds();
    const left = Math.max(minimum, Math.min(maximum, width));
    workspace.style.setProperty('--user-editor-width', `${available - left}px`);
    divider.setAttribute('aria-valuemin', Math.round((minimum / available) * 100));
    divider.setAttribute('aria-valuemax', Math.round((maximum / available) * 100));
    divider.setAttribute('aria-valuenow', Math.round((left / available) * 100));
    divider.setAttribute(
      'aria-valuetext',
      `用户列表 ${Math.round((left / available) * 100)}%，用户存档 ${Math.round(((available - left) / available) * 100)}%`,
    );
    return left;
  }
  function persist() {
    try {
      if (ratio === null) localStorage.removeItem(storageKey);
      else localStorage.setItem(storageKey, ratio);
    } catch {}
  }
  function finish() {
    drag = null;
    document.body.classList.remove('resizing-users');
  }
  function resize() {
    if (!desktop.matches) {
      finish();
      return;
    }
    const { available } = bounds();
    if (available > 0) apply(ratio === null ? available - 460 : available * ratio);
  }
  divider.addEventListener('pointerdown', (event) => {
    if (!desktop.matches || event.button !== 0 || drag) return;
    event.preventDefault();
    divider.focus();
    divider.setPointerCapture(event.pointerId);
    drag = { id: event.pointerId, x: event.clientX, width: $('users-roster').offsetWidth };
    document.body.classList.add('resizing-users');
  });
  divider.addEventListener('pointermove', (event) => {
    if (event.pointerId !== drag?.id) return;
    ratio = apply(drag.width + event.clientX - drag.x) / bounds().available;
  });
  for (const name of ['pointerup', 'pointercancel', 'lostpointercapture']) {
    divider.addEventListener(name, (event) => {
      if (event.pointerId !== drag?.id) return;
      finish();
      persist();
    });
  }
  divider.addEventListener('keydown', (event) => {
    if (!desktop.matches || !['ArrowLeft', 'ArrowRight', 'Home', 'End'].includes(event.key)) return;
    event.preventDefault();
    const { available, minimum, maximum } = bounds();
    const step = event.shiftKey ? 60 : 20;
    const width = event.key === 'Home' ? minimum
      : event.key === 'End' ? maximum
        : $('users-roster').offsetWidth + (event.key === 'ArrowLeft' ? -step : step);
    ratio = apply(width) / available;
    persist();
  });
  divider.addEventListener('dblclick', () => {
    ratio = null;
    persist();
    resize();
  });
  new ResizeObserver(resize).observe(workspace);
}
setupUserSplitter();

/* ==================== INVENTORIES ==================== */
let userInventoryOpen = false;

function sameInventory(a, b) {
  const norm = (list) =>
    (list || [])
      .filter((item) => item.count > 0)
      .map((item) => `${item.type}:${item.rarity}:${item.count}`)
      .sort();
  const left = norm(a);
  const right = norm(b);
  return left.length === right.length && left.every((value, i) => value === right[i]);
}

function samePairs(a, b, keyName, valName) {
  const norm = (list) =>
    (list || []).map((item) => `${item[keyName]}:${item[valName]}`).sort();
  const left = norm(a);
  const right = norm(b);
  return left.length === right.length && left.every((value, i) => value === right[i]);
}

function hasDirtyChanges(kind) {
  if (kind === 'user') {
    if (!state.user) return false;
    return (
      Number($('level').value) !== state.user.level ||
      $('stars').valueAsNumber !== state.user.stars ||
      !sameInventory(state.inventories.user, state.user.inventory)
    );
  }
  if (kind === 'starter') {
    if (!state.starter) return false;
    return !sameInventory(state.inventories.starter, state.starter.inventory);
  }
  if (kind === 'settings') {
    if (!state.settings) return false;
    const s = state.settings;
    const areaOverrides = [...$('area-per-mob-overrides').querySelectorAll('input')]
      .filter((f) => f.value !== '')
      .map((f) => ({ map: f.dataset.map, areaPerMob: f.valueAsNumber }));
    const superOverrides = [...$('super-spawn-overrides').querySelectorAll('input')]
      .filter((f) => f.value !== '')
      .map((f) => ({ type: Number(f.dataset.type), seconds: f.valueAsNumber }));
    const uniqueOverrides = [...$('unique-fixed-cooldowns').querySelectorAll('input')]
      .filter((f) => f.value !== '')
      .map((f) => ({ type: Number(f.dataset.type), seconds: f.valueAsNumber }));
    return (
      $('allow-guests').checked !== s.allowGuests ||
      $('cancel-mark-confinement').checked !== s.cancelMarkConfinement ||
      Number($('base-drop-multiplier').value) !== s.baseDropMultiplier ||
      $('daily-login-stars').valueAsNumber !== s.dailyLoginStars ||
      $('shop-refresh-seconds').valueAsNumber !== s.shopRefreshSeconds ||
      shopCounts().some((count, i) => count !== s.shopRarityCounts[i]) ||
      $('area-per-mob').valueAsNumber !== s.areaPerMob ||
      $('super-spawn-cooldown').valueAsNumber !== s.superSpawnCooldownSeconds ||
      Number($('initial-level').value) !== s.initialLevel ||
      Number($('squad-level-limit').value) !== s.squadLevelLimit ||
      $('forge-min-seconds').valueAsNumber !== s.forgeMinSeconds ||
      $('forge-max-seconds').valueAsNumber !== s.forgeMaxSeconds ||
      !samePairs(areaOverrides, s.areaPerMobOverrides, 'map', 'areaPerMob') ||
      !samePairs(superOverrides, s.superSpawnCooldowns, 'type', 'seconds') ||
      !samePairs(uniqueOverrides, s.uniqueFixedCooldowns, 'type', 'seconds') ||
      !sameInventory(state.inventories.settings, s.bugRewardPool)
    );
  }
  return false;
}

function dirty(kind) {
  const el = $(`${kind}-dirty`);
  if (!el) return;
  const changed = hasDirtyChanges(kind);
  el.textContent = changed ? '有未保存修改' : '';
  if (changed) message(`${kind}-status`, '');
}

function setUserInventoryOpen(open) {
  userInventoryOpen = Boolean(open);
  const body = $('user-inventory-body');
  const toggle = $('toggle-user-inventory');
  if (body) body.hidden = !userInventoryOpen;
  if (toggle) {
    toggle.setAttribute('aria-expanded', String(userInventoryOpen));
    const total = state.inventories.user.length;
    toggle.textContent = userInventoryOpen ? `收起花瓣 (${total})` : `展开花瓣 (${total})`;
  }
  if (userInventoryOpen) paintInventory('user');
}

$('toggle-user-inventory')?.addEventListener('click', () => {
  setUserInventoryOpen(!userInventoryOpen);
});

function paintUserBreakdown(list) {
  const container = $('user-inventory-breakdown');
  if (!container) return;
  const counts = new Map();
  for (const item of list) counts.set(item.rarity, (counts.get(item.rarity) || 0) + 1);
  const currentFilter = $('user-inventory-rarity')?.value || 'all';
  const pills = [];
  for (let r = rarities.length - 1; r >= 0; --r) {
    const count = counts.get(r) || 0;
    if (!count) continue;
    const btn = document.createElement('button');
    btn.type = 'button';
    btn.className = 'rarity-pill';
    btn.style.setProperty('--rarity-color', rarityColors[r]);
    btn.setAttribute('aria-pressed', String(userInventoryOpen && currentFilter === String(r)));
    btn.textContent = `${rarities[r]} ${count}`;
    btn.title = `展开并筛选 ${rarities[r]} 花瓣`;
    btn.addEventListener('click', () => {
      if ($('user-inventory-rarity')) {
        $('user-inventory-rarity').value =
          userInventoryOpen && currentFilter === String(r) ? 'all' : String(r);
      }
      setUserInventoryOpen(true);
    });
    pills.push(btn);
  }
  container.replaceChildren(...pills);
}

function paintInventory(kind) {
  const list = state.inventories[kind];
  let entries = list.map((item, index) => ({
    item,
    index,
    definition: state.catalog.find((petal) => petal.type === item.type),
  }));
  if (kind === 'user') {
    const query = ($('user-inventory-search')?.value || '').trim().toLowerCase();
    const rarityFilter = $('user-inventory-rarity')?.value || 'all';
    const sortMode = $('user-inventory-sort')?.value || 'default';
    if (rarityFilter !== 'all') {
      const target = Number(rarityFilter);
      entries = entries.filter(({ item }) => item.rarity === target);
    }
    if (query) {
      const numeric = query.replace(/^#/, '');
      entries = entries.filter(({ item, definition }) =>
        (definition?.name || '').toLowerCase().includes(query) || String(item.type) === numeric,
      );
    }
    if (sortMode === 'rarity-desc') {
      entries.sort((a, b) => b.item.rarity - a.item.rarity || a.item.type - b.item.type);
    } else if (sortMode === 'count-desc') {
      entries.sort((a, b) => b.item.count - a.item.count || b.item.rarity - a.item.rarity || a.item.type - b.item.type);
    }
    const summary = $('user-inventory-summary');
    if (summary) {
      const uniqueCount = list.filter((item) => item.rarity === 9).length;
      const shownNote = userInventoryOpen && entries.length !== list.length ? `（当前筛选显示 ${entries.length} 项）` : '';
      summary.textContent = list.length
        ? `共 ${list.length} 项花瓣${uniqueCount ? ` · 含 ${uniqueCount} 项永久 Unique 副本` : ''}${shownNote}`
        : '暂无花瓣（可使用「批量发放」或「+ 添加花瓣」）';
    }
    paintUserBreakdown(list);
    const toggle = $('toggle-user-inventory');
    if (toggle) {
      toggle.textContent = userInventoryOpen ? `收起花瓣 (${list.length})` : `展开花瓣 (${list.length})`;
    }
    if (!userInventoryOpen) {
      $('user-inventory').replaceChildren();
      return;
    }
  }
  if (kind === 'broadcast') {
    if ($('broadcast-empty-items')) $('broadcast-empty-items').hidden = list.length > 0;
    if ($('broadcast-unique-callout')) {
      $('broadcast-unique-callout').hidden = !list.some((item) => item.rarity === 9);
    }
  }
  $(`${kind}-inventory`).replaceChildren(
    ...entries.map(({ item, index, definition }) => {
      const tile = gameIcon('petals', item, definition);
      tile.classList.add('inventory-row');
      tile.addEventListener('click', () => openItemPicker(kind, index));
      return tile;
    }),
  );
  if (kind === 'broadcast') updateBroadcastSummary();
}

function renderInventory(kind, items) {
  state.inventories[kind] = items.filter((item) => item.count > 0).map((item) => ({ ...item }));
  paintInventory(kind);
  $(`${kind}-dirty`).textContent = '';
}

function inventoryInput(kind) {
  return state.inventories[kind].map((item) => ({ ...item }));
}

for (const [id, ev] of [
  ['user-inventory-search', 'input'],
  ['user-inventory-rarity', 'change'],
  ['user-inventory-sort', 'change'],
]) {
  $(id)?.addEventListener(ev, () => {
    if (!userInventoryOpen) setUserInventoryOpen(true);
    else paintInventory('user');
  });
}

/* ==================== SPAWN EDITOR ==================== */
const spawnEditor = createSpawnEditor({
  api,
  message: (text, error = false) => message('spawn-status', text, error),
  toast,
  getMobs: () => state.mobs,
  choose: () => openItemPicker('spawn'),
  onAuditChanged: () => {
    if (state.view === 'audit') loadAudit();
  },
});

/* ==================== ITEM / MOB PICKER ==================== */
const rarityColors = [
  '#7eef6d', '#ffe65d', '#4d52e3', '#861fde', '#de1f1f',
  '#1fdbde', '#ff2b75', '#2bffa3', '#eeeeee', '#555555',
];
let picker = null;
function pickerCatalog() {
  return picker.kind === 'spawn' ? state.mobs : state.catalog;
}
function paintPickerSelection() {
  const definition = pickerCatalog().find((item) => item.type === picker.item.type);
  const count = Number($('item-count').value);
  const item = { ...picker.item, count: Number.isInteger(count) && count > 0 ? count : 1 };
  $('item-preview').replaceChildren(
    gameIcon(picker.kind === 'spawn' ? 'mobs' : 'petals', item, definition, { interactive: false }),
  );
  $('item-name').textContent = `${rarities[item.rarity]} ${definition?.name || '#' + item.type}`;
  $('item-save').disabled = !definition?.rarities.includes(item.rarity);
  const uniqueNote = $('item-unique-note');
  if (uniqueNote) uniqueNote.hidden = picker.kind === 'spawn' || item.rarity !== 9;
}
function buildPickerRarities() {
  $('item-rarities').replaceChildren(
    ...rarities.map((name, rarity) => {
      const button = document.createElement('button');
      button.type = 'button';
      button.textContent = name;
      button.dataset.rarity = String(rarity);
      button.style.setProperty('--rarity-color', rarityColors[rarity]);
      button.setAttribute('aria-pressed', String(picker.item.rarity === rarity));
      button.disabled = !pickerCatalog().some((item) => item.rarities.includes(rarity));
      button.addEventListener('click', () => {
        picker.item.rarity = rarity;
        if (!pickerCatalog().find((item) => item.type === picker.item.type && item.rarities.includes(rarity))) {
          picker.item.type = pickerCatalog().find((item) => item.rarities.includes(rarity))?.type;
        }
        updatePickerRarities();
        paintPickerCatalog();
      });
      return button;
    }),
  );
}
function updatePickerRarities() {
  for (const button of $('item-rarities').children) {
    button.setAttribute('aria-pressed', String(Number(button.dataset.rarity) === picker.item.rarity));
  }
}
function paintPickerCatalog() {
  const query = $('item-search').value.trim().toLowerCase();
  const available = pickerCatalog().filter(
    (item) =>
      item.rarities.includes(picker.item.rarity) &&
      (!query || item.name.toLowerCase().includes(query) || String(item.type) === query.replace(/^#/, '')),
  );
  $('item-catalog').replaceChildren(
    ...available.map((definition) => {
      const item = { type: definition.type, rarity: picker.item.rarity, count: 1 };
      const tile = gameIcon(picker.kind === 'spawn' ? 'mobs' : 'petals', item, definition);
      tile.setAttribute('aria-pressed', String(item.type === picker.item.type));
      tile.addEventListener('click', () => {
        picker.item.type = item.type;
        for (const button of $('item-catalog').children) {
          button.setAttribute('aria-pressed', String(Number(button.dataset.type) === item.type));
        }
        paintPickerSelection();
      });
      return tile;
    }),
  );
  $('item-empty').hidden = available.length > 0;
  paintPickerSelection();
}
function openItemPicker(kind, index = null) {
  const mob = kind === 'spawn';
  const catalog = mob ? state.mobs : state.catalog;
  const previous = mob ? spawnEditor.item : state.inventories[kind][index];
  const first = catalog[0];
  if (!first) return;
  picker = {
    kind,
    index,
    item: { ...(previous || { type: first.type, rarity: first.rarities[0], count: 1 }) },
  };
  $('item-dialog-title').textContent = mob ? '选择怪物' : index === null ? '添加花瓣' : '编辑花瓣';
  $('item-close').setAttribute('aria-label', mob ? '关闭怪物选择' : '关闭花瓣选择');
  $('item-search').value = '';
  $('item-count').value = picker.item.count;
  $('item-count').disabled = kind === 'settings';
  $('item-count-label').hidden = $('item-count').hidden = kind === 'settings';
  if ($('item-quick-counts')) $('item-quick-counts').hidden = kind === 'settings';
  $('item-count').min = mob || kind === 'broadcast' ? '1' : '0';
  $('item-count').max = mob ? String(spawnEditor.maxCount) : '4294967295';
  $('item-remove').hidden = mob || index === null;
  $('item-save').textContent = index === null && !mob ? '添加' : '应用';
  message('item-status', '');
  buildPickerRarities();
  paintPickerCatalog();
  $('item-dialog').showModal();
  $('item-search').focus();
}
function removePickerItem() {
  state.inventories[picker.kind].splice(picker.index, 1);
  paintInventory(picker.kind);
  dirty(picker.kind);
  $('item-dialog').close();
}
$('item-search').addEventListener('input', paintPickerCatalog);
$('item-count').addEventListener('input', paintPickerSelection);
for (const button of document.querySelectorAll('[data-quick-count]')) {
  button.addEventListener('click', () => {
    if (!picker) return;
    const max = Number($('item-count').max) || 4294967295;
    $('item-count').value = String(Math.min(max, Number(button.dataset.quickCount)));
    paintPickerSelection();
  });
}
for (const id of ['item-close', 'item-cancel']) {
  $(id).addEventListener('click', () => $('item-dialog').close());
}
$('item-remove').addEventListener('click', removePickerItem);
$('item-form').addEventListener('submit', (event) => {
  event.preventDefault();
  if (!picker || $('item-save').disabled) return;
  const item = { ...picker.item, count: picker.kind === 'settings' ? 1 : Number($('item-count').value) };
  if (picker.kind === 'spawn') {
    spawnEditor.setItem(item);
  } else {
    const inventory = state.inventories[picker.kind];
    const duplicate = inventory.findIndex(
      (row, index) => index !== picker.index && row.type === item.type && row.rarity === item.rarity,
    );
    if (duplicate >= 0 && item.count > 0) {
      const count = picker.kind === 'settings' ? 1 : inventory[duplicate].count + item.count;
      if (count > 4294967295) {
        message('item-status', '合并后的花瓣数量超出上限。', true);
        return;
      }
      inventory[duplicate].count = count;
      if (picker.index !== null) inventory.splice(picker.index, 1);
    } else if (picker.index !== null) {
      if (item.count === 0) inventory.splice(picker.index, 1);
      else inventory[picker.index] = item;
    } else if (item.count > 0) {
      inventory.push(item);
    }
    paintInventory(picker.kind);
    dirty(picker.kind);
  }
  $('item-dialog').close();
});

/* ==================== BULK GRANT DIALOG ==================== */
function populateBulkRaritySelects() {
  for (const id of ['bulk-rarity-min', 'bulk-rarity-max']) {
    const select = $(id);
    if (!select) continue;
    select.replaceChildren(
      ...rarities.map((name, rarity) => {
        const option = document.createElement('option');
        option.value = String(rarity);
        option.textContent = `${name} (${rarity})`;
        return option;
      }),
    );
  }
}
populateBulkRaritySelects();

function updateBulkSummary() {
  const mode = $('bulk-mode').value;
  const rMin = Number($('bulk-rarity-min').value);
  const rMax = Number($('bulk-rarity-max').value);
  const count = Number($('bulk-count').value);
  const summary = $('bulk-summary');
  const uniqueCallout = $('bulk-unique-callout');
  if (rMin > rMax) {
    summary.textContent = '最低稀有度不能高于最高稀有度。';
    $('bulk-submit').disabled = true;
    uniqueCallout.hidden = true;
    return;
  }
  const clearing = mode === 'set' && count === 0;
  let slots = 0;
  for (const petal of state.catalog) {
    for (let r = rMin; r <= rMax; ++r) {
      if (clearing || petal.rarities.includes(r)) ++slots;
    }
  }
  const modeText = clearing ? '清空（设为 0 并同步解除装备）'
    : mode === 'min' ? `补足至至少 ×${Number.isFinite(count) ? count.toLocaleString('zh-CN') : '?'}`
      : mode === 'set' ? `直接设为 ×${Number.isFinite(count) ? count.toLocaleString('zh-CN') : '?'}`
        : `累加 +${Number.isFinite(count) ? count.toLocaleString('zh-CN') : '?'}`;
  const extras = [];
  if ($('bulk-level').value !== '') extras.push(`等级 → ${$('bulk-level').value}`);
  if ($('bulk-stars').value !== '') extras.push(`Stars → ${$('bulk-stars').value}`);
  summary.textContent = `范围：${rarities[rMin]} ～ ${rarities[rMax]}（共 ${slots} 项） · 模式：${modeText}` +
    (extras.length ? ` · 同时设置：${extras.join('、')}` : '');
  uniqueCallout.hidden = clearing || rMax < 9;
  $('bulk-submit').disabled = state.saving || !Number.isInteger(count) || count < 0 || count > 4294967295;
  $('bulk-submit').textContent = clearing ? '确认清空全部花瓣' : '执行批量发放';
  $('bulk-submit').classList.toggle('danger', clearing);
  $('bulk-submit').classList.toggle('primary', !clearing);
}

function openBulkGrant() {
  if (!state.user || state.saving) return;
  $('bulk-grant-target').textContent =
    `目标玩家：${state.user.name || '未命名用户'} (${state.user.id.slice(0, 12)})`;
  $('bulk-mode').value = 'min';
  $('bulk-rarity-min').value = '0';
  $('bulk-rarity-max').value = '7';
  $('bulk-count').value = '999';
  $('bulk-level').max = String(state.maxLevel);
  $('bulk-level').value = '';
  $('bulk-stars').value = '';
  message(
    'bulk-status',
    $('user-dirty').textContent ? '提示：当前编辑区有未保存草稿，批量发放会直接提交到服务端并重新载入该玩家存档。' : '',
  );
  updateBulkSummary();
  $('bulk-grant-dialog').showModal();
}

$('open-bulk-grant')?.addEventListener('click', openBulkGrant);
for (const id of ['bulk-close', 'bulk-cancel']) {
  $(id)?.addEventListener('click', () => $('bulk-grant-dialog').close());
}
for (const id of ['bulk-mode', 'bulk-rarity-min', 'bulk-rarity-max', 'bulk-count', 'bulk-level', 'bulk-stars']) {
  $(id)?.addEventListener('input', updateBulkSummary);
  $(id)?.addEventListener('change', updateBulkSummary);
}
for (const button of document.querySelectorAll('[data-bulk-count]')) {
  button.addEventListener('click', () => {
    const value = Number(button.dataset.bulkCount);
    $('bulk-count').value = String(value);
    if (value === 0) $('bulk-mode').value = 'set';
    updateBulkSummary();
  });
}
for (const button of document.querySelectorAll('[data-bulk-preset]')) {
  button.addEventListener('click', () => {
    const preset = button.dataset.bulkPreset;
    $('bulk-level').value = '';
    $('bulk-stars').value = '';
    if (preset === 'super999') {
      $('bulk-mode').value = 'min';
      $('bulk-rarity-min').value = '0';
      $('bulk-rarity-max').value = '7';
      $('bulk-count').value = '999';
    } else if (preset === 'eternal999') {
      $('bulk-mode').value = 'min';
      $('bulk-rarity-min').value = '0';
      $('bulk-rarity-max').value = '8';
      $('bulk-count').value = '999';
    } else if (preset === 'unique1') {
      $('bulk-mode').value = 'min';
      $('bulk-rarity-min').value = '9';
      $('bulk-rarity-max').value = '9';
      $('bulk-count').value = '1';
    } else if (preset === 'testkit') {
      $('bulk-mode').value = 'min';
      $('bulk-rarity-min').value = '0';
      $('bulk-rarity-max').value = '7';
      $('bulk-count').value = '999';
      $('bulk-level').value = String(state.maxLevel);
    } else if (preset === 'clear') {
      $('bulk-mode').value = 'set';
      $('bulk-rarity-min').value = '0';
      $('bulk-rarity-max').value = '9';
      $('bulk-count').value = '0';
    }
    updateBulkSummary();
  });
}

$('bulk-grant-form')?.addEventListener('submit', async (event) => {
  event.preventDefault();
  const user = state.user;
  if (!user || state.saving) return;
  const mode = $('bulk-mode').value;
  const rarityMin = Number($('bulk-rarity-min').value);
  const rarityMax = Number($('bulk-rarity-max').value);
  const count = Number($('bulk-count').value);
  if (rarityMin > rarityMax) return;
  const clearing = mode === 'set' && count === 0;
  if (clearing && !window.confirm(`确定清空 ${user.name || user.id.slice(0, 12)} 选定稀有度的全部花瓣吗？`)) {
    return;
  }
  const useLiveMerge = mode === 'add' || mode === 'min';
  const body = useLiveMerge
    ? { ignoreVersion: true, mode, rarityMin, rarityMax, count }
    : { version: user.version, mode, rarityMin, rarityMax, count };
  if ($('bulk-level').value !== '') body.level = Number($('bulk-level').value);
  if ($('bulk-stars').value !== '') body.stars = Number($('bulk-stars').value);

  state.saving = true;
  $('bulk-submit').disabled = true;
  $('user-fields').disabled = true;
  $('ban-fields').disabled = true;
  $('close-editor').disabled = true;
  message('bulk-status', '');
  try {
    let result;
    try {
      result = await api('users/' + user.id + '/bulk-grant', {
        method: 'POST',
        body: JSON.stringify(body),
      });
    } catch (error) {
      if (!useLiveMerge && String(error.message || '').includes('数据已发生变化') &&
          window.confirm('该玩家正在游玩导致存档版本已变化，是否忽略版本冲突并直接执行？')) {
        result = await api('users/' + user.id + '/bulk-grant', {
          method: 'POST',
          body: JSON.stringify({ ...body, ignoreVersion: true }),
        });
      } else {
        throw error;
      }
    }
    $('bulk-grant-dialog').close();
    await loadUser(user.id);
    const doneText = clearing
      ? `已清空 ${result.updated} 项花瓣，在线玩家已同步。`
      : `已完成批量发放，共更新 ${result.updated} 项，在线玩家已同步。`;
    message('user-status', doneText);
    toast(doneText);
    await refreshUsers();
  } catch (error) {
    message('bulk-status', error.message, true);
  } finally {
    state.saving = false;
    $('user-fields').disabled = false;
    $('ban-fields').disabled = false;
    $('close-editor').disabled = false;
    updateBulkSummary();
    renderUsers();
  }
});

/* ==================== USER EDITOR & BAN ==================== */
let selection = 0;
function renderBan() {
  const banned = activeBan(state.user);
  $('ban-form')?.classList.toggle('is-banned', Boolean(banned));
  $('ban-current').textContent = !banned
    ? '当前未封禁'
    : state.user.ban.permanent
      ? '当前为永久封禁'
      : '封禁至 ' + new Date(state.user.ban.expiresAt * 1000).toLocaleString('zh-CN', { hour12: false });
  $('unban-user').hidden = !banned;
  const badges = $('editor-badges');
  if (badges && state.user) {
    const items = [];
    if (state.user.isAdmin) {
      const m = document.createElement('span');
      m.className = 'admin-mark';
      m.textContent = '管理员';
      items.push(m);
    }
    if (banned) {
      const m = document.createElement('span');
      m.className = 'ban-mark';
      m.textContent = state.user.ban.permanent ? '永久封禁' : '已封禁';
      items.push(m);
    }
    if (activeHel(state.user)) {
      const m = document.createElement('span');
      m.className = 'hel-mark';
      m.textContent = '地狱禁足';
      items.push(m);
    }
    badges.replaceChildren(...items);
  }
}
function renderHel() {
  const panel = $('hel-panel');
  if (!panel) return;
  const user = state.user;
  const confined = activeHel(user);
  const inHel = user?.map === 'hel';
  panel.hidden = !user || (!confined && !inHel);
  if (panel.hidden) return;
  panel.classList.toggle('is-confined', confined);
  $('hel-current').textContent = confined
    ? `禁足至 ${new Date(user.helUntil * 1000).toLocaleString('zh-CN', { hour12: false })}（剩余 ${formatRemainingDuration(user.helUntil)}）`
    : '当前位于地狱（无禁足）';
  $('hel-hint').textContent = confined
    ? '解除禁足会立即清除该玩家的客户端地狱倒计时并解锁地图选择；「送回花园」会同步将在线玩家传送或切回花园（可在操作记录中撤销禁足解除）。'
    : '该玩家当前位于地狱，但未处于禁足倒计时，可直接将其送回花园。';
  $('release-hel-only').hidden = !confined;
  $('release-hel-only').disabled = state.saving;
  $('release-hel-garden').textContent = confined ? '解除禁足并送回花园' : '送回花园';
  $('release-hel-garden').disabled = state.saving;
}
async function releaseHel(moveToGarden) {
  const user = state.user;
  if (!user || state.saving) return;
  state.saving = true;
  $('ban-fields').disabled = true;
  $('user-fields').disabled = true;
  $('close-editor').disabled = true;
  renderHel();
  renderUsers();
  message('hel-status', '');
  try {
    const result = await api('users/' + user.id + '/release-hel', {
      method: 'POST',
      body: JSON.stringify({ moveToGarden }),
    });
    const current = await api('users/' + user.id);
    state.user = {
      ...user,
      helUntil: current.helUntil,
      map: current.map,
      online: current.online,
      version: current.version,
    };
    $('editor-meta').textContent =
      `${state.user.online ? '在线' : '离线'} · ${state.user.map ? mapName(state.user.map) : '无地图'} · ${state.user.guild?.name || '无公会'}`;
    renderBan();
    renderHel();
    const note = moveToGarden
      ? (result.movedToGarden ? '已解除地狱禁足并将玩家送回花园。' : '已解除地狱禁足并重置目标地图为花园。')
      : '已解除地狱禁足（保留当前位置）。';
    message($('hel-panel')?.hidden ? 'user-status' : 'hel-status', note);
    toast(note);
    await refreshUsers();
  } catch (error) {
    message('hel-status', error.message, true);
  } finally {
    state.saving = false;
    $('ban-fields').disabled = false;
    $('user-fields').disabled = false;
    $('close-editor').disabled = false;
    renderHel();
    renderUsers();
  }
}
$('release-hel-only')?.addEventListener('click', () => releaseHel(false));
$('release-hel-garden')?.addEventListener('click', () => releaseHel(true));
function renderForgedUniques(forgedUniques) {
  const panel = $('user-forged-uniques-panel');
  const list = $('user-forged-uniques');
  if (!panel || !list) return;
  const items = Array.isArray(forgedUniques) ? forgedUniques : [];
  panel.hidden = items.length === 0;
  if (!items.length) return;
  const now = Date.now();
  list.replaceChildren(
    ...items.map((item) => {
      const def = state.catalog.find((p) => p.type === item.type);
      const chip = document.createElement('span');
      chip.className = 'forged-chip';
      const remainingMin = Math.max(0, Math.ceil((item.readyAtMs - now) / 60000));
      chip.textContent = `${def?.name || '#' + item.type}` + (remainingMin > 0 ? ` · 冷却 ${remainingMin}m` : ' · 可被重锻');
      return chip;
    }),
  );
}
function updateBanMode() {
  const permanent = $('ban-mode').value === 'permanent';
  $('ban-duration').disabled = permanent;
  $('ban-unit').disabled = permanent;
}
for (const button of document.querySelectorAll('[data-ban-preset]')) {
  button.addEventListener('click', () => {
    const parts = button.dataset.banPreset.split(':');
    $('ban-mode').value = parts[0];
    if (parts[0] === 'timed') {
      $('ban-duration').value = parts[1];
      $('ban-unit').value = parts[2];
    }
    updateBanMode();
  });
}
async function saveBan(durationSeconds) {
  const user = state.user;
  if (!user || state.saving) return;
  state.saving = true;
  $('ban-fields').disabled = true;
  $('user-fields').disabled = true;
  $('close-editor').disabled = true;
  renderUsers();
  message('ban-status', '');
  try {
    await api('users/' + user.id + '/ban', {
      method: 'PATCH',
      body: JSON.stringify({ version: user.banVersion, durationSeconds }),
    });
    // Preserve unsaved inventory/level edits and their original concurrency version.
    const current = await api('users/' + user.id);
    state.user = { ...user, banVersion: current.banVersion, ban: current.ban };
    renderBan();
    const note = durationSeconds === 0 ? '已解除封禁。' : '已封禁，原客户端将显示 BANNED。';
    message('ban-status', note);
    toast(note);
    await refreshUsers();
  } catch (error) {
    message('ban-status', error.message, true);
  } finally {
    state.saving = false;
    $('ban-fields').disabled = false;
    $('user-fields').disabled = false;
    $('close-editor').disabled = false;
    renderUsers();
  }
}
$('ban-mode').addEventListener('change', updateBanMode);
$('ban-form').addEventListener('submit', (event) => {
  event.preventDefault();
  const duration = $('ban-mode').value === 'permanent'
    ? null
    : Number($('ban-duration').value) * Number($('ban-unit').value);
  if (duration !== null && (!Number.isSafeInteger(duration) || duration < 1 || duration > 4294967295)) {
    message('ban-status', errors['invalid-ban-duration'], true);
    return;
  }
  saveBan(duration);
});
$('unban-user').addEventListener('click', () => saveBan(0));

function selectUser(id) {
  if (state.user && state.user.id !== id && $('user-dirty').textContent) {
    if (!window.confirm('当前用户有未保存修改，确定切换并放弃未保存的草稿吗？')) return;
  }
  loadUser(id);
}

async function loadUser(id) {
  const switching = state.user?.id !== id;
  const request = ++selection;
  $('user-fields').disabled = true;
  $('ban-fields').disabled = true;
  message('ban-status', '');
  message('hel-status', '');
  message('user-status', '');
  try {
    const user = await api('users/' + id);
    if (request !== selection) return;
    state.user = user;
    if (switching) {
      if ($('user-inventory-search')) $('user-inventory-search').value = '';
      if ($('user-inventory-rarity')) $('user-inventory-rarity').value = 'all';
      if ($('user-inventory-sort')) $('user-inventory-sort').value = 'default';
      setUserInventoryOpen(false);
    }
    renderBan();
    renderHel();
    renderForgedUniques(user.forgedUniques);
    $('editor-placeholder').hidden = true;
    $('editor-content').hidden = false;
    $('editor-name').textContent = user.name || '未命名用户';
    $('editor-id').textContent = user.id;
    $('editor-meta').textContent =
      `${user.online ? '在线' : '离线'} · ${user.map ? mapName(user.map) : '无地图'} · ${user.guild?.name || '无公会'}`;
    $('level').value = user.level;
    $('stars').value = user.stars;
    $('experience').textContent = `${user.experience.toLocaleString()} XP`;
    if ($('merge-save-user')) $('merge-save-user').hidden = !user.online;
    renderInventory('user', user.inventory);
    renderUsers();
  } catch (error) {
    message('global-status', error.message, true);
  } finally {
    if (request === selection) {
      $('user-fields').disabled = false;
      $('ban-fields').disabled = false;
    }
  }
}

$('copy-editor-id')?.addEventListener('click', async () => {
  if (!state.user) return;
  try {
    await navigator.clipboard.writeText(state.user.id);
    toast('已复制账号 ID');
  } catch {
    toast('复制失败，请手动选中复制', true);
  }
});
$('set-max-level')?.addEventListener('click', () => {
  $('level').value = String(state.maxLevel);
  dirty('user');
});
$('add-stars-10k')?.addEventListener('click', () => {
  const cur = Number($('stars').value) || 0;
  $('stars').value = String(Math.min(4294967295, cur + 10000));
  dirty('user');
});

async function quickGrantUserStars(amount) {
  const user = state.user;
  if (!user || state.saving) return;
  if (!Number.isInteger(amount) || amount < 1 || amount > 4294967295) {
    message('user-status', errors['invalid-stars'], true);
    return;
  }
  state.saving = true;
  $('user-fields').disabled = true;
  $('ban-fields').disabled = true;
  $('close-editor').disabled = true;
  message('user-status', '');
  try {
    const previousDraftStars = $('stars').valueAsNumber;
    const starsEdited = previousDraftStars !== user.stars;
    const result = await api('users/' + user.id, {
      method: 'PATCH',
      body: JSON.stringify({ merge: true, addStars: amount }),
    });
    const current = await api('users/' + user.id);
    const delta = current.stars - user.stars;
    state.user = { ...user, stars: current.stars, version: current.version };
    if (!starsEdited) {
      $('stars').value = String(current.stars);
    } else if (Number.isFinite(previousDraftStars)) {
      $('stars').value = String(Math.min(4294967295, Math.max(0, previousDraftStars + delta)));
    }
    const text = result.auditId
      ? `已向 ${user.name || user.id.slice(0, 12)} 发放 +${amount.toLocaleString('zh-CN')} Stars（当前 ${current.stars.toLocaleString('zh-CN')}，#${result.auditId}），在线玩家已同步。`
      : '该玩家 Stars 已达上限，未产生变动。';
    dirty('user');
    message('user-status', text);
    toast(text);
    await refreshUsers();
  } catch (error) {
    message('user-status', error.message, true);
  } finally {
    state.saving = false;
    $('user-fields').disabled = false;
    $('ban-fields').disabled = false;
    $('close-editor').disabled = false;
    renderHel();
    renderUsers();
  }
}

for (const button of document.querySelectorAll('[data-quick-grant-stars]')) {
  button.addEventListener('click', () => {
    quickGrantUserStars(Number(button.dataset.quickGrantStars));
  });
}
$('quick-grant-stars-btn')?.addEventListener('click', () => {
  const input = $('quick-grant-stars-input');
  const amount = Number(input?.value);
  if (!Number.isInteger(amount) || amount < 1 || amount > 4294967295) {
    message('user-status', '请输入 1 至 4294967295 之间的整数 Stars 数量。', true);
    input?.focus();
    return;
  }
  quickGrantUserStars(amount).then(() => {
    if (input) input.value = '';
  });
});

/* ==================== SETTINGS & STARTER ==================== */
async function loadStarter() {
  $('starter-fields').disabled = true;
  try {
    state.starter = await api('starter-grant');
    renderInventory('starter', state.starter.inventory);
    message('starter-status', '');
  } catch (error) {
    message('starter-status', error.message, true);
  } finally {
    $('starter-fields').disabled = false;
  }
}

function updateOverrideBadge(containerId, badgeId) {
  const container = $(containerId);
  const badge = $(badgeId);
  if (!container || !badge) return;
  const count = [...container.querySelectorAll('input')].filter((input) => input.value !== '').length;
  badge.textContent = count > 0 ? `已覆写 ${count} 项` : '';
}

function bindOverrideTools(containerId, filterId, clearId, badgeId) {
  $(filterId)?.addEventListener('input', () => {
    const query = $(filterId).value.trim().toLowerCase();
    for (const label of $(containerId).querySelectorAll('label')) {
      label.hidden = Boolean(query && !label.textContent.toLowerCase().includes(query));
    }
  });
  $(clearId)?.addEventListener('click', () => {
    let changed = false;
    for (const input of $(containerId).querySelectorAll('input')) {
      if (input.value !== '') {
        input.value = '';
        changed = true;
      }
    }
    if (changed) {
      dirty('settings');
      updateOverrideBadge(containerId, badgeId);
    }
  });
  $(containerId)?.addEventListener('input', () => {
    dirty('settings');
    updateOverrideBadge(containerId, badgeId);
  });
}
bindOverrideTools('area-per-mob-overrides', 'area-override-filter', 'clear-area-overrides', 'area-overrides-badge');
bindOverrideTools('super-spawn-overrides', 'super-override-filter', 'clear-super-overrides', 'super-overrides-badge');
bindOverrideTools('unique-fixed-cooldowns', 'unique-override-filter', 'clear-unique-overrides', 'unique-overrides-badge');

function renderSpawnAreas(settings) {
  $('area-per-mob').value = settings.areaPerMob;
  const overrides = new Map(settings.areaPerMobOverrides.map(({ map, areaPerMob }) => [map, areaPerMob]));
  const fields = $('area-per-mob-overrides');
  fields.replaceChildren();
  for (const map of settings.areaPerMobMaps) {
    const label = document.createElement('label');
    const input = document.createElement('input');
    input.type = 'number';
    input.min = '1';
    input.max = '4294967295';
    input.step = '1';
    input.placeholder = '默认';
    input.dataset.map = map;
    input.value = overrides.get(map) ?? '';
    label.append(mapName(map), input);
    fields.append(label);
  }
  updateOverrideBadge('area-per-mob-overrides', 'area-overrides-badge');
}

function renderSuperCooldowns(settings) {
  $('super-spawn-cooldown').value = settings.superSpawnCooldownSeconds;
  const overrides = new Map(settings.superSpawnCooldowns.map(({ type, seconds }) => [type, seconds]));
  const fields = $('super-spawn-overrides');
  const mobs = state.mobs.filter((mob) => mob.naturalSuper);
  fields.replaceChildren();
  for (const mob of mobs) {
    const label = document.createElement('label');
    const variant = mobs.some((other) => other !== mob && other.name === mob.name);
    const input = document.createElement('input');
    input.type = 'number';
    input.min = '0';
    input.max = '4294967295';
    input.placeholder = '默认';
    input.dataset.type = mob.type;
    input.value = overrides.get(mob.type) ?? '';
    label.append(variant ? `${mob.name} (${mob.sid})` : mob.name, input);
    fields.append(label);
  }
  updateOverrideBadge('super-spawn-overrides', 'super-overrides-badge');
}

function renderUniqueCooldowns(settings) {
  const overrides = new Map(settings.uniqueFixedCooldowns.map(({ type, seconds }) => [type, seconds]));
  const fields = $('unique-fixed-cooldowns');
  fields.replaceChildren();
  for (const petal of state.catalog.filter((petal) => petal.forgeableUnique)) {
    const label = document.createElement('label');
    const input = document.createElement('input');
    input.type = 'number';
    input.min = '0';
    input.max = '4294967295';
    input.step = '1';
    input.placeholder = '全局动态冷却';
    input.dataset.type = petal.type;
    input.value = overrides.get(petal.type) ?? '';
    label.append(petal.name, input);
    fields.append(label);
  }
  updateOverrideBadge('unique-fixed-cooldowns', 'unique-overrides-badge');
}

const shopCountIds = ['shop-legendary-count', 'shop-mythic-count', 'shop-ultra-count', 'shop-super-count'];
function shopCounts() {
  return shopCountIds.map((id) => $(id).valueAsNumber);
}
function updateShopCountTotal() {
  const counts = shopCounts();
  const total = counts.reduce((sum, count) => sum + count, 0);
  const valid = counts.every((count) => Number.isInteger(count) && count >= 0 && count <= 10) && total === 10;
  $('shop-count-total').textContent = '商品数量合计：' + (Number.isFinite(total) ? total : '—') + ' / 10';
  $(shopCountIds[0]).setCustomValidity(valid ? '' : errors['invalid-shop-settings']);
}

async function loadSettings() {
  $('settings-fields').disabled = true;
  try {
    state.settings = await api('settings');
    $('allow-guests').checked = state.settings.allowGuests;
    $('cancel-mark-confinement').checked = state.settings.cancelMarkConfinement;
    $('base-drop-multiplier').value = state.settings.baseDropMultiplier;
    renderSuperCooldowns(state.settings);
    renderSpawnAreas(state.settings);
    $('initial-level').value = state.settings.initialLevel;
    $('daily-login-stars').value = state.settings.dailyLoginStars;
    shopCountIds.forEach((id, i) => { $(id).value = state.settings.shopRarityCounts[i]; });
    $('shop-refresh-seconds').value = state.settings.shopRefreshSeconds;
    updateShopCountTotal();
    $('squad-level-limit').value = state.settings.squadLevelLimit;
    $('forge-min-seconds').value = state.settings.forgeMinSeconds;
    $('forge-max-seconds').value = state.settings.forgeMaxSeconds;
    renderUniqueCooldowns(state.settings);
    renderInventory('settings', state.settings.bugRewardPool);
    $('settings-dirty').textContent = '';
    state.syncedAt.settings = '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
    updateRefresh();
    message('settings-status', '');
    return true;
  } catch (error) {
    message('settings-status', error.message, true);
    return false;
  } finally {
    $('settings-fields').disabled = false;
  }
}

async function refreshUsers() {
  if (state.loading) return;
  state.loading = true;
  updateRefresh();
  try {
    const result = await api('users');
    state.users = result.users;
    renderUsers();
    state.syncedAt.users = '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
    updateBroadcastSummary();
    message('global-status', '');
  } catch (error) {
    message('global-status', error.message, true);
  } finally {
    state.loading = false;
    updateRefresh();
  }
}

function updateRefresh() {
  const performance = state.view === 'performance';
  const spawn = state.view === 'spawn';
  const settings = state.view === 'settings';
  const audit = state.view === 'audit';
  const label = performance ? '刷新性能数据'
    : spawn ? '刷新地图'
      : settings ? '刷新全局设置'
        : audit ? '刷新操作记录' : '刷新用户列表';
  $('refresh').disabled = performance ? state.performanceLoading
    : spawn ? spawnEditor.loading
      : audit ? state.auditLoading : state.loading;
  $('refresh').title = label;
  $('refresh').setAttribute('aria-label', label);
  $('sync-time').textContent = spawn
    ? ''
    : state.syncedAt[performance ? 'performance' : settings ? 'settings' : audit ? 'audit' : 'users'];
}

/* ==================== PERFORMANCE & TREND CHART ==================== */
const perfHistory = [];

function metric(value, suffix = '', digits = 1) {
  return Number.isFinite(value) ? value.toFixed(digits) + suffix : '—';
}

function drawPerformanceChart() {
  const canvas = $('performance-chart');
  if (!canvas || canvas.offsetParent === null) return;
  const rect = canvas.getBoundingClientRect();
  if (!rect.width || !rect.height) return;
  const ratio = Math.min(devicePixelRatio || 1, 2);
  canvas.width = Math.round(rect.width * ratio);
  canvas.height = Math.round(rect.height * ratio);
  const ctx = canvas.getContext('2d');
  ctx.setTransform(ratio, 0, 0, ratio, 0, 0);
  const w = rect.width;
  const h = rect.height;
  ctx.clearRect(0, 0, w, h);

  const style = getComputedStyle(document.documentElement);
  const border = style.getPropertyValue('--border').trim() || '#dce4df';
  const muted = style.getPropertyValue('--muted').trim() || '#6e7d75';
  const padL = 38;
  const padR = 36;
  const padT = 10;
  const padB = 20;
  const plotW = Math.max(10, w - padL - padR);
  const plotH = Math.max(10, h - padT - padB);

  ctx.strokeStyle = border;
  ctx.lineWidth = 1;
  for (let i = 0; i <= 4; ++i) {
    const y = padT + (plotH * i) / 4;
    ctx.beginPath();
    ctx.moveTo(padL, y);
    ctx.lineTo(w - padR, y);
    ctx.stroke();
  }

  if (!perfHistory.length) {
    ctx.fillStyle = muted;
    ctx.font = '12px system-ui, sans-serif';
    ctx.textAlign = 'center';
    ctx.fillText('正在采集性能样本…', w / 2, h / 2);
    return;
  }

  const maxMs = Math.max(
    30,
    ...perfHistory.map((p) => Math.max(p.budgetMs || 0, p.cycleP95 || 0, p.tickP95 || 0)),
  );
  const yMs = (ms) => padT + plotH - (Math.min(maxMs, Math.max(0, ms)) / maxMs) * plotH;
  const yCpu = (pct) => padT + plotH - (Math.min(100, Math.max(0, pct)) / 100) * plotH;
  const xAt = (i) =>
    perfHistory.length <= 1 ? padL + plotW : padL + (plotW * i) / (perfHistory.length - 1);

  ctx.fillStyle = muted;
  ctx.font = '10px ui-monospace, monospace';
  ctx.textAlign = 'right';
  ctx.fillText(`${Math.round(maxMs)}ms`, padL - 5, padT + 8);
  ctx.fillText('0ms', padL - 5, padT + plotH + 3);
  ctx.textAlign = 'left';
  ctx.fillText('100%', w - padR + 5, padT + 8);
  ctx.fillText('0%', w - padR + 5, padT + plotH + 3);

  const budget = perfHistory[perfHistory.length - 1]?.budgetMs;
  if (Number.isFinite(budget) && budget > 0) {
    const by = yMs(budget);
    ctx.save();
    ctx.setLineDash([4, 4]);
    ctx.strokeStyle = '#c0353a';
    ctx.beginPath();
    ctx.moveTo(padL, by);
    ctx.lineTo(w - padR, by);
    ctx.stroke();
    ctx.restore();
  }

  const plotLine = (selector, yFn, color) => {
    ctx.beginPath();
    let started = false;
    for (let i = 0; i < perfHistory.length; ++i) {
      const value = selector(perfHistory[i]);
      if (!Number.isFinite(value)) continue;
      const x = xAt(i);
      const y = yFn(value);
      if (!started) {
        ctx.moveTo(x, y);
        started = true;
      } else {
        ctx.lineTo(x, y);
      }
    }
    if (!started) return;
    ctx.strokeStyle = color;
    ctx.lineWidth = 2;
    ctx.stroke();
  };

  plotLine((p) => p.cpu, yCpu, '#d69e2e');
  plotLine((p) => p.cycleP95, yMs, '#3182ce');
  plotLine((p) => p.tickP95, yMs, '#2f855a');
}

function renderPerformance(data) {
  $('performance-world-threads').textContent = data.worldThreads ?? '—';
  $('performance-worker-threads').textContent = data.worldWorkerThreads ?? '—';
  $('performance-thread-mode').textContent =
    data.pipeline?.enabled ? '模拟与发布流水线' : data.worldWorkerThreads === 0 ? '主事件线程执行模拟' : '';
  $('performance-cycle').querySelector('th span').textContent =
    data.pipeline?.enabled ? '端到端，允许跨轮重叠' : '模拟 + 本轮发布';
  $('performance-window').textContent = `最近 ${data.windowMs / 1000} 秒`;

  perfHistory.push({
    budgetMs: data.cycle?.budgetMs,
    cycleP95: data.cycle?.p95Ms,
    tickP95: data.tick?.p95Ms,
    cpu: data.cpu?.usagePercent,
  });
  if (perfHistory.length > 60) perfHistory.shift();
  drawPerformanceChart();

  const renderTiming = (row, summary = {}) => {
    for (const node of row.querySelectorAll('[data-metric]')) {
      const key = node.dataset.metric;
      node.textContent =
        key === 'samples'
          ? summary.samples?.toLocaleString('zh-CN') ?? '—'
          : key === 'overBudgetPercent'
            ? metric(summary[key], '%', 3)
            : metric(summary[key], ' ms', 3);
      node.classList.toggle(
        'over-budget',
        key === 'overBudgetPercent' && summary.overBudgetPercent > 0,
      );
      node.title =
        key === 'overBudgetPercent' && Number.isFinite(summary.overBudgetPercent)
          ? `${summary.overBudgetSamples} / ${summary.samples} 个样本超预算`
          : '';
    }
  };
  for (const name of ['cycle', 'tick', 'publish']) {
    renderTiming($(`performance-${name}`), data[name]);
  }
  const rows = [];
  const addPhase = (label, detail, summary) => {
    if (!summary) return;
    const row = $('performance-tick').cloneNode(true);
    row.removeAttribute('id');
    const heading = row.querySelector('th');
    const description = heading.querySelector('span');
    description.textContent = detail;
    heading.replaceChildren(label, ' ', description);
    renderTiming(row, summary);
    rows.push(row);
  };
  addPhase('数据库回调', '模拟期间累计', data.databaseCallbacks);
  addPhase('发布准备', '转图、锻造、档案与输入', data.publishControl);
  addPhase(
    '发布冻结',
    data.pipeline?.snapshotOwnedBytesEstimate
      ? `${data.pipeline.snapshotWorlds} 张地图共享，${
          Number.isFinite(data.pipeline.snapshotEntities)
            ? data.pipeline.snapshotEntities.toLocaleString('zh-CN') + ' 个实体，'
            : ''
        }约 ${metric(data.pipeline.snapshotOwnedBytesEstimate / 1048576, ' MiB')}`
      : '每次发布耗时',
    data.snapshotFreeze,
  );
  addPhase('模拟回调等待', '含上一轮发布占用', data.simulationCallbackWait);
  addPhase('冻结数据回收', '本轮发布结束', data.snapshotRelease);
  addPhase('请求边界等待', '等待模拟结束后应用', data.boundaryRequestWait);
  addPhase('世界投影', '发布墙钟耗时', data.worldProjection);
  addPhase('视野查询', '每次发布累计', data.aoi);
  addPhase('快照编码', '每次发布累计', data.snapshotEncoding);
  for (const [map, summary] of Object.entries(data.maps ?? {})) {
    addPhase(map, '地图模拟，含等待', summary);
  }
  $('performance-phases').replaceChildren(...rows);
  const interval = data.tickInterval?.meanMs;
  $('performance-tick-rate').textContent = metric(interval > 0 ? 1000 / interval : null, ' Hz', 2);
  $('performance-tick-interval').textContent = metric(data.tickInterval?.p99Ms, ' ms', 3);
  $('performance-schedule-delay').textContent = metric(data.scheduleDelay?.p99Ms, ' ms', 3);
  const cpu = data.cpu;
  $('performance-core-count').textContent = `${cpu.physicalCores ?? '—'} / ${cpu.logicalCores ?? '—'}`;
  $('performance-cpu-model').textContent = cpu.model === 'unknown' ? 'CPU 型号不可用' : cpu.model;
  $('performance-cpu-usage').textContent = metric(cpu.usagePercent, '%');
  $('performance-cpu-sample').textContent =
    Number.isFinite(cpu.sampleWindowMs) && Number.isFinite(cpu.sampleAgeMs)
      ? `采样窗口 ${metric(cpu.sampleWindowMs / 1000, ' s')} · 样本年龄 ${metric(cpu.sampleAgeMs / 1000, ' s')}`
      : '等待 CPU 采样';
  const cores = document.createDocumentFragment();
  for (const core of cpu.cores) {
    const item = document.createElement('div');
    const available = Number.isFinite(core.usagePercent);
    item.className = available ? 'cpu-core' : 'cpu-core pending';
    const label = document.createElement('span');
    label.textContent = `CPU ${core.id}`;
    const usage = document.createElement('span');
    usage.textContent = metric(core.usagePercent, '%');
    const meter = document.createElement('meter');
    meter.min = 0;
    meter.max = 100;
    meter.low = 70;
    meter.high = 90;
    meter.optimum = 0;
    meter.value = available ? core.usagePercent : 0;
    meter.hidden = !available;
    meter.setAttribute('aria-label', `CPU ${core.id} 利用率`);
    item.append(label, usage, meter);
    cores.append(item);
  }
  $('performance-cpu-cores').replaceChildren(cores);
  $('performance-cpu-empty').hidden = cpu.cores.length > 0;
}

async function refreshPerformance() {
  if (state.performanceLoading || !state.authorized || document.hidden) return;
  state.performanceLoading = true;
  updateRefresh();
  try {
    const result = await api('performance', { signal: AbortSignal.timeout(10000) });
    if (!state.authorized) return;
    renderPerformance(result);
    state.syncedAt.performance =
      '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
    message('performance-status', '');
  } catch (error) {
    message('performance-status', '性能数据更新失败：' + error.message, true);
  } finally {
    state.performanceLoading = false;
    updateRefresh();
  }
}

/* ==================== FORM SUBMISSIONS ==================== */
async function submitUserEdit(merge = false) {
  const user = state.user;
  if (!user || state.saving) return;
  state.saving = true;
  $('close-editor').disabled = true;
  renderUsers();
  $('user-fields').disabled = true;
  $('ban-fields').disabled = true;
  try {
    const inventory = inventoryInput('user');
    const before = new Map(user.inventory.map((item) => [`${item.type}:${item.rarity}`, item]));
    const after = new Map(inventory.map((item) => [`${item.type}:${item.rarity}`, item]));
    const changes = inventory.filter(
      (item) => (before.get(`${item.type}:${item.rarity}`)?.count || 0) !== item.count,
    );
    for (const [key, item] of before) {
      if (item.count && !after.has(key)) changes.push({ ...item, count: 0 });
    }
    const level = Number($('level').value);
    const stars = $('stars').valueAsNumber;
    if (!changes.length && level === user.level && stars === user.stars) {
      $('user-dirty').textContent = '';
      message('user-status', '没有需要保存的修改。');
      return;
    }
    const body = merge
      ? {
          merge: true,
          inventoryDeltas: changes.map((item) => ({
            type: item.type,
            rarity: item.rarity,
            delta: item.count - (before.get(`${item.type}:${item.rarity}`)?.count || 0),
          })),
        }
      : { version: user.version, inventory: changes };
    if (level !== user.level) body.level = level;
    if (stars !== user.stars) body.stars = stars;
    await api('users/' + user.id, { method: 'PATCH', body: JSON.stringify(body) });
    await loadUser(user.id);
    const doneText = merge ? '已实时合并保存，在线玩家已同步。' : '已保存，在线玩家已同步。';
    message('user-status', doneText);
    toast(doneText);
    await refreshUsers();
  } catch (error) {
    if (!merge && String(error.message || '').includes('数据已发生变化') && $('merge-save-user')) {
      $('merge-save-user').hidden = false;
    }
    message('user-status', error.message, true);
  } finally {
    state.saving = false;
    $('close-editor').disabled = false;
    $('user-fields').disabled = false;
    $('ban-fields').disabled = false;
    renderUsers();
  }
}

$('user-form').addEventListener('submit', (event) => {
  event.preventDefault();
  submitUserEdit(false);
});
$('merge-save-user')?.addEventListener('click', () => {
  if (!$('user-form').reportValidity()) return;
  submitUserEdit(true);
});

$('starter-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  if (!state.starter) return;
  $('starter-fields').disabled = true;
  try {
    const inventory = inventoryInput('starter');
    await api('starter-grant', {
      method: 'PUT',
      body: JSON.stringify({ version: state.starter.version, inventory }),
    });
    await loadStarter();
    message('starter-status', '全局初始花瓣已保存。');
    toast('全局初始花瓣已保存。');
  } catch (error) {
    message('starter-status', error.message, true);
  } finally {
    $('starter-fields').disabled = false;
  }
});

$('settings-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  if (!state.settings) return;
  if ($('forge-min-seconds').valueAsNumber > $('forge-max-seconds').valueAsNumber) {
    message('settings-status', errors['invalid-forge-cooldown'], true);
    return;
  }
  $('settings-fields').disabled = true;
  try {
    await api('settings', {
      method: 'PUT',
      body: JSON.stringify({
        version: state.settings.version,
        allowGuests: $('allow-guests').checked,
        cancelMarkConfinement: $('cancel-mark-confinement').checked,
        baseDropMultiplier: Number($('base-drop-multiplier').value),
        dailyLoginStars: $('daily-login-stars').valueAsNumber,
        shopRarityCounts: shopCounts(),
        shopRefreshSeconds: $('shop-refresh-seconds').valueAsNumber,
        areaPerMob: $('area-per-mob').valueAsNumber,
        areaPerMobOverrides: [...$('area-per-mob-overrides').querySelectorAll('input')]
          .filter((field) => field.value !== '')
          .map((field) => ({ map: field.dataset.map, areaPerMob: field.valueAsNumber })),
        superSpawnCooldownSeconds: $('super-spawn-cooldown').valueAsNumber,
        superSpawnCooldowns: [...$('super-spawn-overrides').querySelectorAll('input')]
          .filter((field) => field.value !== '')
          .map((field) => ({ type: Number(field.dataset.type), seconds: field.valueAsNumber })),
        initialLevel: Number($('initial-level').value),
        squadLevelLimit: Number($('squad-level-limit').value),
        forgeMinSeconds: $('forge-min-seconds').valueAsNumber,
        forgeMaxSeconds: $('forge-max-seconds').valueAsNumber,
        uniqueFixedCooldowns: [...$('unique-fixed-cooldowns').querySelectorAll('input')]
          .filter((field) => field.value !== '')
          .map((field) => ({ type: Number(field.dataset.type), seconds: field.valueAsNumber })),
        bugRewardPool: inventoryInput('settings'),
      }),
    });
    if (await loadSettings()) {
      message('settings-status', '全局设置已保存。');
      toast('全局设置已保存。');
    }
  } catch (error) {
    message('settings-status', error.message, true);
  } finally {
    $('settings-fields').disabled = false;
  }
});

$('refresh-shop-now').addEventListener('click', async () => {
  $('refresh-shop-now').disabled = true;
  try {
    await api('shop/refresh', { method: 'POST', body: JSON.stringify({}) });
    message('shop-refresh-status', '商店已刷新，倒计时已重置。');
    toast('商店已刷新。');
  } catch (error) {
    message('shop-refresh-status', error.message, true);
  } finally {
    $('refresh-shop-now').disabled = false;
  }
});

shopCountIds.forEach((id) => $(id).addEventListener('input', () => {
  updateShopCountTotal();
  dirty('settings');
}));
$('shop-refresh-seconds').addEventListener('input', () => dirty('settings'));

/* ==================== NOTICES ==================== */
function updateNotice() {
  const text = $('notice-message').value;
  const bytes = new TextEncoder().encode(text).length;
  const invalidText = !text.trim() || /[\u0000-\u0009\u000b-\u001f\u007f]/.test(text);
  const validColor = /^#[0-9a-fA-F]{6}$/.test($('notice-color-hex').value);
  $('notice-length').textContent = `${bytes} / 512 字节`;
  $('notice-message').setCustomValidity(
    bytes > 512 || (text && invalidText) ? errors['invalid-notice'] : '',
  );
  $('notice-preview').textContent = text || '通知预览';
  $('notice-preview').style.color = $('notice-color').value;
  $('send-notice').disabled = state.sendingNotice || invalidText || bytes > 512 || !validColor;
}
$('notice-message').addEventListener('input', () => {
  message('notice-status', '');
  updateNotice();
});
$('notice-color').addEventListener('input', () => {
  $('notice-color-hex').value = $('notice-color').value;
  message('notice-status', '');
  updateNotice();
});
$('notice-color-hex').addEventListener('input', () => {
  const color = $('notice-color-hex').value;
  if (/^#[0-9a-fA-F]{6}$/.test(color)) $('notice-color').value = color;
  message('notice-status', '');
  updateNotice();
});
for (const swatch of document.querySelectorAll('.swatch[data-color]')) {
  swatch.addEventListener('click', () => {
    const color = swatch.dataset.color;
    $('notice-color').value = color;
    $('notice-color-hex').value = color;
    message('notice-status', '');
    updateNotice();
  });
}
for (const tpl of document.querySelectorAll('[data-notice-tpl]')) {
  tpl.addEventListener('click', () => {
    const [text, color] = tpl.dataset.noticeTpl.split('|');
    $('notice-message').value = text;
    if (color) {
      $('notice-color').value = color;
      $('notice-color-hex').value = color;
    }
    message('notice-status', '');
    updateNotice();
    $('notice-message').focus();
  });
}
$('notice-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  if (state.sendingNotice || !$('notice-form').reportValidity()) return;
  state.sendingNotice = true;
  $('notice-fields').disabled = true;
  updateNotice();
  message('notice-status', '');
  try {
    const result = await api('notices', {
      method: 'POST',
      body: JSON.stringify({
        message: $('notice-message').value,
        color: $('notice-color-hex').value,
      }),
    });
    const text = result.recipients
      ? `已发送至 ${result.recipients} 位在线玩家。`
      : '当前没有在线玩家，未发送通知。';
    message('notice-status', text);
    toast(text);
    if (result.recipients) $('notice-message').value = '';
  } catch (error) {
    message('notice-status', error.message, true);
  } finally {
    state.sendingNotice = false;
    $('notice-fields').disabled = false;
    updateNotice();
  }
});
updateNotice();

/* ==================== BROADCAST GRANT ==================== */
function updateBroadcastSummary() {
  const scopeEl = $('broadcast-scope');
  if (!scopeEl) return;
  const mode = scopeEl.value;
  const isRandom = mode === 'random-all' || mode === 'random-online';
  const onlineOnly = mode === 'online' || mode === 'random-online';
  const excludeBanned = Boolean(isRandom && $('broadcast-exclude-banned')?.checked);
  if ($('broadcast-random-row')) $('broadcast-random-row').hidden = !isRandom;
  const items = state.inventories.broadcast;
  const stars = Number($('broadcast-stars')?.value) || 0;
  const randomCount = Number($('broadcast-random-count')?.value) || 0;
  const eligibleUsers = state.users.filter((u) => {
    if (onlineOnly && !u.online) return false;
    if (excludeBanned && activeBan(u)) return false;
    return true;
  }).length;
  const targetCount = isRandom ? Math.min(Math.max(0, randomCount), eligibleUsers) : eligibleUsers;
  if ($('broadcast-scope-hint')) {
    if (isRandom) {
      $('broadcast-scope-hint').textContent =
        `候选池约 ${eligibleUsers} 人（最多实发 ${targetCount} 人）`;
    } else {
      $('broadcast-scope-hint').textContent = onlineOnly
        ? `当前约 ${eligibleUsers} 位在线玩家`
        : `当前共 ${eligibleUsers} 位注册用户`;
    }
  }
  const parts = [];
  if (items.length) {
    const preview = items.slice(0, 3).map((item) => {
      const def = state.catalog.find((p) => p.type === item.type);
      return `${rarities[item.rarity]} ${def?.name || '#' + item.type} ×${item.count.toLocaleString('zh-CN')}`;
    });
    parts.push(items.length > 3 ? `${preview.join('、')} 等共 ${items.length} 项花瓣` : preview.join('、'));
  }
  if (stars > 0) parts.push(`+${stars.toLocaleString('zh-CN')} Stars`);
  const validStars = Number.isInteger(stars) && stars >= 0 && stars <= 4294967295;
  const validRandom = !isRandom || (Number.isInteger(randomCount) && randomCount >= 1 && randomCount <= 100000);
  const ready = validStars && validRandom && (items.length > 0 || stars > 0);
  if (!validRandom) {
    $('broadcast-summary').textContent = errors['invalid-random-count'];
  } else if (!ready) {
    $('broadcast-summary').textContent = '请选择至少一项花瓣或填写 Stars。';
  } else if (isRandom) {
    const poolName = onlineOnly ? '在线玩家' : '全服玩家';
    $('broadcast-summary').textContent =
      `将从「${poolName}${excludeBanned ? '（不含封禁）' : ''}」（约 ${eligibleUsers} 人）中随机抽取 ${randomCount} 人发放：${parts.join('，')}`;
  } else {
    const scopeName = onlineOnly ? '当前在线玩家' : '全部注册用户';
    $('broadcast-summary').textContent =
      `将向「${scopeName}」（约 ${targetCount} 人）发放：${parts.join('，')}`;
  }
  $('broadcast-submit').textContent = isRandom ? '执行随机发放' : '执行全服发放';
  $('broadcast-submit').disabled = state.broadcastSending || !ready;
}

$('add-broadcast-item')?.addEventListener('click', () => openItemPicker('broadcast'));
$('clear-broadcast-items')?.addEventListener('click', () => {
  state.inventories.broadcast = [];
  paintInventory('broadcast');
  message('broadcast-status', '');
});
$('broadcast-scope')?.addEventListener('change', updateBroadcastSummary);
$('broadcast-random-count')?.addEventListener('input', updateBroadcastSummary);
$('broadcast-exclude-banned')?.addEventListener('change', updateBroadcastSummary);
$('broadcast-stars')?.addEventListener('input', updateBroadcastSummary);
for (const button of document.querySelectorAll('[data-broadcast-random]')) {
  button.addEventListener('click', () => {
    const input = $('broadcast-random-count');
    if (!input) return;
    input.value = button.dataset.broadcastRandom;
    updateBroadcastSummary();
  });
}
for (const button of document.querySelectorAll('[data-broadcast-stars]')) {
  button.addEventListener('click', () => {
    const delta = Number(button.dataset.broadcastStars);
    const input = $('broadcast-stars');
    if (!input) return;
    if (delta === 0) input.value = '0';
    else input.value = String(Math.min(4294967295, (Number(input.value) || 0) + delta));
    updateBroadcastSummary();
  });
}

$('broadcast-form')?.addEventListener('submit', async (event) => {
  event.preventDefault();
  if (state.broadcastSending) return;
  const mode = $('broadcast-scope').value;
  const isRandom = mode === 'random-all' || mode === 'random-online';
  const scope = mode === 'online' || mode === 'random-online' ? 'online' : 'all';
  const randomCount = Number($('broadcast-random-count')?.value) || 0;
  const excludeBanned = Boolean(isRandom && $('broadcast-exclude-banned')?.checked);
  const items = inventoryInput('broadcast');
  const stars = Number($('broadcast-stars').value) || 0;
  const note = ($('broadcast-note')?.value || '').trim();
  if (!items.length && stars <= 0) return;
  if (isRandom && (!Number.isInteger(randomCount) || randomCount < 1 || randomCount > 100000)) {
    message('broadcast-status', errors['invalid-random-count'], true);
    return;
  }
  const summaryText = $('broadcast-summary').textContent;
  if (!window.confirm(`${summaryText}\n\n确认立即执行吗？（完成后可一键撤销）`)) return;
  state.broadcastSending = true;
  $('broadcast-fields').disabled = true;
  updateBroadcastSummary();
  message('broadcast-status', '');
  try {
    const body = { scope, items, stars };
    if (isRandom) {
      body.randomCount = randomCount;
      body.excludeBanned = excludeBanned;
    }
    if (note) body.note = note;
    const result = await api('broadcast-grant', {
      method: 'POST',
      body: JSON.stringify(body),
    });
    const winners = Array.isArray(result.recipients) ? result.recipients : [];
    const winnerPreview = winners.length
      ? ` 中奖玩家：${winners.slice(0, 6).map((w) => w.name || w.id.slice(0, 8)).join('、')}${result.affectedAccounts > 6 ? ' 等' : ''}。`
      : '';
    const text = `${isRandom ? '随机发放' : '全服发放'}完成：共发放给 ${result.affectedAccounts} 位玩家（更新 ${result.updatedEntries} 项花瓣），在线玩家已即时同步。${winnerPreview}`;
    message('broadcast-status', text);
    toast(text);
    state.lastBroadcast = {
      auditId: Number(result.auditId) || 0,
      text: `${summaryText} · 实际影响 ${result.affectedAccounts} 人`,
      recipients: winners,
    };
    if ($('broadcast-last-card') && state.lastBroadcast.auditId) {
      $('broadcast-last-id').textContent = `#${state.lastBroadcast.auditId}`;
      $('broadcast-last-text').textContent = state.lastBroadcast.text;
      const listEl = $('broadcast-last-recipients');
      if (listEl) {
        listEl.hidden = winners.length === 0;
        listEl.replaceChildren(
          ...winners.map((w) => {
            const chip = document.createElement('span');
            chip.className = 'winner-chip';
            chip.textContent = `${w.name || '未命名'} (${w.id.slice(0, 8)})`;
            chip.title = w.id;
            return chip;
          }),
        );
      }
      $('broadcast-last-card').hidden = false;
      $('undo-last-broadcast').disabled = false;
    }
    if (state.user) loadUser(state.user.id);
    if (state.view === 'audit') loadAudit();
    await refreshUsers();
  } catch (error) {
    message('broadcast-status', error.message, true);
  } finally {
    state.broadcastSending = false;
    $('broadcast-fields').disabled = false;
    updateBroadcastSummary();
  }
});

$('undo-last-broadcast')?.addEventListener('click', async () => {
  if (!state.lastBroadcast?.auditId) return;
  const ok = await undoAuditEntry(state.lastBroadcast.auditId);
  if (ok) {
    state.lastBroadcast = null;
    if ($('broadcast-last-card')) $('broadcast-last-card').hidden = true;
  }
});

/* ==================== AUDIT LOG & UNDO ==================== */
const auditActionLabels = {
  spawn: '刷怪',
  broadcast_grant: '全服发放',
  bulk_grant: '单人批量发放',
  user_edit: '存档修改',
  ban: '账号封禁',
  unban: '解除封禁',
  hel_release: '解除地狱禁足',
  starter_grant: '初始花瓣',
  notice: '系统通知',
  settings: '全局设置',
  shop_refresh: '商店刷新',
  unique_cooldown: 'Unique 冷却',
};

function formatAuditTime(raw) {
  if (!raw) return '—';
  const iso = raw.includes('T') ? raw : raw.replace(' ', 'T') + 'Z';
  const date = new Date(iso);
  return Number.isNaN(date.getTime())
    ? raw
    : date.toLocaleString('zh-CN', { hour12: false });
}

function renderAudit() {
  const tbody = $('audit-list');
  if (!tbody) return;
  const query = ($('audit-search')?.value || '').trim().toLowerCase();
  const actionFilter = $('audit-action-filter')?.value || '';
  const undoableOnly = Boolean($('audit-undoable-only')?.checked);
  const filtered = state.audit.filter((entry) => {
    if (actionFilter && entry.action !== actionFilter) return false;
    if (undoableOnly && (!entry.undoable || entry.undoneAt)) return false;
    if (!query) return true;
    return [
      String(entry.id),
      entry.actorName,
      entry.actorId,
      entry.summary,
      entry.targetName,
      entry.targetId,
      auditActionLabels[entry.action] || entry.action,
    ].some((val) => String(val || '').toLowerCase().includes(query));
  });

  tbody.replaceChildren();
  for (const entry of filtered) {
    const row = document.createElement('tr');
    cell(row, `#${entry.id}`);
    cell(row, formatAuditTime(entry.createdAt));

    const actorCell = cell(row, '');
    const actorName = document.createElement('div');
    actorName.textContent = entry.actorName || '未命名';
    const actorId = document.createElement('span');
    actorId.className = 'user-id';
    actorId.textContent = entry.actorId ? entry.actorId.slice(0, 10) : '';
    actorId.title = entry.actorId || '';
    actorCell.append(actorName, actorId);

    const typeCell = cell(row, '');
    const badge = document.createElement('span');
    badge.className = 'audit-badge';
    badge.dataset.action = entry.action;
    badge.textContent = auditActionLabels[entry.action] || entry.action;
    typeCell.append(badge);

    cell(row, entry.summary, 'audit-summary-cell');

    const targetText = entry.action === 'spawn' && entry.targetName
      ? mapName(entry.targetName)
      : entry.targetName || (entry.targetId ? entry.targetId.slice(0, 12) : '—');
    const targetCell = cell(row, targetText);
    if (entry.targetId) targetCell.title = entry.targetId;

    const actionCell = cell(row, '');
    if (entry.undoneAt) {
      const tag = document.createElement('span');
      tag.className = 'audit-undone-tag';
      tag.textContent = '已撤销';
      tag.title = `由 ${entry.undoneByName || entry.undoneById || '管理员'} 于 ${formatAuditTime(entry.undoneAt)} 撤销`;
      actionCell.append(tag);
    } else if (entry.undoable) {
      const btn = document.createElement('button');
      btn.type = 'button';
      btn.className = 'audit-undo-btn';
      btn.disabled = state.auditUndoingId === entry.id;
      btn.textContent = state.auditUndoingId === entry.id ? '撤销中…' : '撤销';
      btn.addEventListener('click', () => undoAuditEntry(entry.id));
      actionCell.append(btn);
    } else {
      const tag = document.createElement('span');
      tag.className = 'muted';
      tag.textContent = '仅记录';
      actionCell.append(tag);
    }
    tbody.append(row);
  }
  $('audit-empty').hidden = filtered.length > 0;
  if ($('audit-count')) {
    $('audit-count').textContent = `显示 ${filtered.length} / ${state.audit.length} 条记录`;
  }
}

async function loadAudit() {
  if (state.auditLoading || !state.authorized) return;
  state.auditLoading = true;
  updateRefresh();
  try {
    const result = await api('audit?limit=150');
    state.audit = result.entries || [];
    state.syncedAt.audit = '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
    renderAudit();
    message('audit-status', '');
  } catch (error) {
    message('audit-status', error.message, true);
  } finally {
    state.auditLoading = false;
    updateRefresh();
  }
}

async function undoAuditEntry(id) {
  if (state.auditUndoingId) return false;
  const entry = state.audit.find((item) => item.id === id);
  const promptText = entry
    ? `确定撤销操作 #${id}（${entry.summary}）吗？`
    : `确定撤销操作 #${id} 吗？`;
  if (!window.confirm(promptText)) return false;
  state.auditUndoingId = id;
  renderAudit();
  message('audit-status', '');
  try {
    const result = await api(`audit/${id}/undo`, { method: 'POST', body: '{}' });
    const doneText = result.action === 'spawn'
      ? `已撤销刷怪 #${id}，共清除 ${result.despawned} 只存活怪物。`
      : result.action === 'starter_grant'
        ? `已撤销初始花瓣修改 #${id}。`
        : `已撤销操作 #${id}，共回滚 ${result.restoredAccounts} 个账号，在线玩家已同步。`;
    toast(doneText);
    if (state.view === 'audit') message('audit-status', doneText);
    if (state.view === 'broadcast') message('broadcast-status', doneText);
    spawnEditor.clearUndo(id);
    if (state.lastBroadcast?.auditId === id) {
      state.lastBroadcast = null;
      if ($('broadcast-last-card')) $('broadcast-last-card').hidden = true;
    }
    if (state.user) loadUser(state.user.id);
    if (result.action === 'starter_grant' && state.starter) loadStarter();
    await Promise.all([loadAudit(), refreshUsers()]);
    return true;
  } catch (error) {
    toast(error.message, true);
    if (state.view === 'audit') message('audit-status', error.message, true);
    if (state.view === 'broadcast') message('broadcast-status', error.message, true);
    return false;
  } finally {
    state.auditUndoingId = 0;
    renderAudit();
  }
}

for (const [id, ev] of [
  ['audit-search', 'input'],
  ['audit-action-filter', 'change'],
  ['audit-undoable-only', 'change'],
]) {
  $(id)?.addEventListener(ev, renderAudit);
}

/* ==================== TABS & EVENTS ==================== */
function switchTab(view) {
  state.view = view;
  for (const name of ['users', 'broadcast', 'spawn', 'notices', 'settings', 'audit', 'performance']) {
    $(`${name}-view`).hidden = name !== view;
    $(`${name}-tab`).setAttribute('aria-pressed', String(name === view));
  }
  if (view === 'broadcast') {
    paintInventory('broadcast');
    updateBroadcastSummary();
  }
  if (view === 'settings' && !state.starter) loadStarter();
  if (view === 'settings' && !state.settings) loadSettings();
  if (view === 'audit') loadAudit();
  if (view === 'performance') {
    refreshPerformance();
    requestAnimationFrame(drawPerformanceChart);
  }
  if (view === 'spawn') spawnEditor.load();
  updateRefresh();
}
$('users-tab').addEventListener('click', () => switchTab('users'));
$('broadcast-tab').addEventListener('click', () => switchTab('broadcast'));
$('spawn-tab').addEventListener('click', () => switchTab('spawn'));
$('notices-tab').addEventListener('click', () => switchTab('notices'));
$('settings-tab').addEventListener('click', () => switchTab('settings'));
$('audit-tab').addEventListener('click', () => switchTab('audit'));
$('performance-tab').addEventListener('click', () => switchTab('performance'));

for (const [id, event] of [
  ['search', 'input'],
  ['online-only', 'change'],
  ['users-role-filter', 'change'],
  ['users-sort', 'change'],
]) {
  $(id)?.addEventListener(event, () => {
    state.usersPage = 0;
    renderUsers();
  });
}
$('users-page-size').addEventListener('change', () => {
  state.usersPageSize = Number($('users-page-size').value);
  state.usersPage = 0;
  renderUsers();
});
$('users-previous-page').addEventListener('click', () => {
  --state.usersPage;
  renderUsers();
});
$('users-next-page').addEventListener('click', () => {
  ++state.usersPage;
  renderUsers();
});
$('refresh').addEventListener('click', () => {
  if (state.view === 'performance') refreshPerformance();
  else if (state.view === 'spawn') spawnEditor.load(true);
  else if (state.view === 'audit') loadAudit();
  else if (state.view === 'settings') {
    loadSettings();
    loadStarter();
  } else refreshUsers();
});
$('reload-user').addEventListener('click', () => state.user && loadUser(state.user.id));
$('reload-starter').addEventListener('click', loadStarter);
$('reload-settings').addEventListener('click', loadSettings);
$('allow-guests').addEventListener('change', () => dirty('settings'));
$('cancel-mark-confinement').addEventListener('change', () => dirty('settings'));
$('base-drop-multiplier').addEventListener('input', () => dirty('settings'));
$('super-spawn-cooldown').addEventListener('input', () => dirty('settings'));
$('area-per-mob').addEventListener('input', () => dirty('settings'));
$('initial-level').addEventListener('input', () => dirty('settings'));
$('daily-login-stars').addEventListener('input', () => dirty('settings'));
$('squad-level-limit').addEventListener('input', () => dirty('settings'));
$('forge-min-seconds').addEventListener('input', () => dirty('settings'));
$('forge-max-seconds').addEventListener('input', () => dirty('settings'));
$('add-user-item').addEventListener('click', () => openItemPicker('user'));
$('add-starter-item').addEventListener('click', () => openItemPicker('starter'));
$('add-reward-item').addEventListener('click', () => openItemPicker('settings'));
$('level').addEventListener('input', () => dirty('user'));
$('stars').addEventListener('input', () => dirty('user'));
$('close-editor').addEventListener('click', () => {
  if ($('user-dirty').textContent && !window.confirm('当前用户有未保存修改，确定关闭并放弃草稿吗？')) {
    return;
  }
  ++selection;
  state.user = null;
  $('editor-content').hidden = true;
  $('editor-placeholder').hidden = false;
  renderUsers();
});

async function start() {
  $('retry-access').hidden = true;
  try {
    const [result] = await Promise.all([api('catalog'), loadGameIcons()]);
    state.catalog = result.petals.sort((a, b) => a.type - b.type);
    state.mobs = result.mobs.sort((a, b) => a.type - b.type);
    state.maxLevel = result.maxLevel;
    $('level').max = result.maxLevel;
    $('initial-level').max = result.maxLevel;
    $('squad-level-limit').max = result.maxLevel - 1;
    state.authorized = true;
    $('access').hidden = true;
    $('console').hidden = false;
    await refreshUsers();
  } catch (error) {
    if (!$('retry-access').hidden || $('access-title').textContent === '无法进入管理页') return;
    deny('无法连接管理服务，请稍后重试。', true);
  }
}
$('retry-access').addEventListener('click', start);
window.addEventListener('storage', (event) => {
  if (event.key === 'cp6_player_id' || event.key === null) location.reload();
});
window.addEventListener('beforeunload', (event) => {
  if (['user', 'starter', 'settings'].some((kind) => $(`${kind}-dirty`).textContent)) {
    event.preventDefault();
    event.returnValue = '';
  }
});
window.addEventListener('resize', () => {
  if (state.view === 'performance') drawPerformanceChart();
});
setInterval(() => {
  if (state.authorized && !document.hidden && state.view === 'users') refreshUsers();
}, 5000);
setInterval(() => {
  if (state.authorized && !document.hidden && state.view === 'spawn') spawnEditor.refreshPlayers();
}, 3000);
setInterval(() => {
  if (state.view === 'performance') refreshPerformance();
}, 2000);
document.addEventListener('visibilitychange', () => {
  if (state.view === 'performance' && !document.hidden) refreshPerformance();
  if (state.view === 'spawn' && !document.hidden) spawnEditor.refreshPlayers();
});
start();
