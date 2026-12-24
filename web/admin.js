import { gameIcon, loadGameIcons, mapName, rarities } from './game-icons.js';
import { createSpawnEditor } from './admin-map.js';

const $ = (id) => document.getElementById(id);
const state = {
  users: [],
  usersPage: 0,
  usersPageSize: 10,
  catalog: [],
  mobs: [],
  inventories: { user: [], starter: [], settings: [] },
  user: null,
  starter: null,
  settings: null,
  authorized: false,
  loading: false,
  saving: false,
  sendingNotice: false,
  view: 'users',
  performanceLoading: false,
  syncedAt: { users: '', performance: '' },
};
const errors = {
  'invalid-token': '当前账号未登录或已失效，请先在同一地址登录游戏。',
  'admin-required': '当前账号没有管理员权限。',
  'version-conflict': '数据已发生变化。请重新载入后再修改，当前草稿尚未保存。',
  'invalid-request': '输入无效，请检查后重试。',
  'invalid-profile': '库存包含重复花瓣或无效数量。',
  'invalid-inventory': '初始花瓣包含重复项或无效数量。',
  'invalid-level': '等级超出可用范围。',
  'invalid-stars': 'Stars 须为 0 至 4294967295 之间的整数。',
  'invalid-daily-login-stars': '每日登录 Stars 须为 0 至 4294967295 之间的整数。',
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
};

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

function renderUsers() {
  const query = $('search').value.trim().toLowerCase();
  const filtered = state.users.filter(
    (user) =>
      (!$('online-only').checked || user.online) &&
      [user.name, user.id, user.map, user.guild?.name || '', user.guild?.tag || ''].some((value) =>
        value.toLowerCase().includes(query),
      ),
  );
  // ops: online-first - put players that are online at the top
  filtered.sort((a, b) => {
    const ao = a.online ? 1 : 0;
    const bo = b.online ? 1 : 0;
    if (ao !== bo) return bo - ao;
    return String(a.name || '').localeCompare(String(b.name || '')) || a.id.localeCompare(b.id);
  });
  const pages = Math.max(1, Math.ceil(filtered.length / state.usersPageSize));
  state.usersPage = Math.min(state.usersPage, pages - 1);
  const start = state.usersPage * state.usersPageSize;
  $('total-count').textContent = state.users.length;
  $('online-count').textContent = state.users.filter((user) => user.online).length;
  $('users').replaceChildren();
  for (const user of filtered.slice(start, start + state.usersPageSize)) {
    const row = document.createElement('tr');
    row.dataset.id = user.id;
    row.classList.toggle('selected', state.user?.id === user.id);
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
    const id = document.createElement('span');
    id.className = 'user-id';
    id.textContent = user.id.slice(0, 12);
    id.title = user.id;
    name.append(title, id);
    const status = cell(row, '', user.online ? '' : 'offline');
    const dot = document.createElement('i');
    dot.className = 'dot';
    status.append(dot, user.online ? '在线' : '离线');
    const map = cell(row, user.map || '—');
    if (!user.online) map.title = '最后所在地图';
    cell(row, user.guild ? `[${user.guild.tag}] ${user.guild.name}` : '—');
    cell(row, user.level, 'number');
    const edit = document.createElement('button');
    edit.type = 'button';
    edit.disabled = state.saving;
    edit.textContent = '编辑';
    edit.setAttribute('aria-label', `编辑 ${user.name || user.id.slice(0, 12)}`);
    edit.addEventListener('click', () => loadUser(user.id));
    cell(row, '').append(edit);
    $('users').append(row);
  }
  $('empty-users').hidden = filtered.length > 0;
  $('result-count').textContent = `${filtered.length} / ${state.users.length} 位用户`;
  $('users-page-info').textContent = `第 ${state.usersPage + 1} / ${pages} 页`;
  $('users-previous-page').disabled = state.usersPage === 0;
  $('users-next-page').disabled = state.usersPage === pages - 1;
  if (state.user) renderBan();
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
    divider.setAttribute('aria-valuemin', Math.round(minimum / available * 100));
    divider.setAttribute('aria-valuemax', Math.round(maximum / available * 100));
    divider.setAttribute('aria-valuenow', Math.round(left / available * 100));
    divider.setAttribute('aria-valuetext',
      `用户列表 ${Math.round(left / available * 100)}%，用户存档 ${Math.round((available - left) / available * 100)}%`);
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
    if (available > 0) apply(ratio === null ? available - 440 : available * ratio);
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
    const width = event.key === 'Home' ? minimum : event.key === 'End' ? maximum :
      $('users-roster').offsetWidth + (event.key === 'ArrowLeft' ? -step : step);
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

function dirty(kind) {
  $(`${kind}-dirty`).textContent = '有未保存修改';
  message(`${kind}-status`, '');
}

function paintInventory(kind) {
  $(`${kind}-inventory`).replaceChildren(...state.inventories[kind].map((item, index) => {
    const definition = state.catalog.find((petal) => petal.type === item.type);
    const tile = gameIcon('petals', item, definition);
    tile.classList.add('inventory-row');
    if (kind === 'user' && item.rarity === 9) {
      const protectedCount = state.user?.protectedUniques?.find((entry) => entry.type === item.type)?.count || 0;
      if (protectedCount > 0) {
        tile.setAttribute('aria-label', `${tile.title}；永久绑定 ${protectedCount} 个`);
        const badge = document.createElement('span');
        badge.className = 'protected-unique-badge';
        badge.textContent = `绑定 ×${protectedCount}`;
        tile.append(badge);
      }
    }
    tile.addEventListener('click', () => openItemPicker(kind, index));
    return tile;
  }));
}

function renderInventory(kind, items) {
  state.inventories[kind] = items.filter((item) => item.count > 0).map((item) => ({ ...item }));
  paintInventory(kind);
  $(`${kind}-dirty`).textContent = '';
}

function inventoryInput(kind) {
  return state.inventories[kind].map((item) => ({ ...item }));
}

const spawnEditor = createSpawnEditor({
  api,
  message: (text, error = false) => message('spawn-status', text, error),
  getMobs: () => state.mobs,
  choose: () => openItemPicker('spawn'),
});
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
  $('item-preview').replaceChildren(gameIcon(
    picker.kind === 'spawn' ? 'mobs' : 'petals', item, definition, { interactive: false },
  ));
  $('item-name').textContent = `${rarities[item.rarity]} ${definition?.name || '#' + item.type}`;
  $('item-save').disabled = !definition?.rarities.includes(item.rarity);
}
function paintPicker() {
  const query = $('item-search').value.trim().toLowerCase();
  $('item-rarities').replaceChildren(...rarities.map((name, rarity) => {
    const button = document.createElement('button');
    button.type = 'button';
    button.textContent = name;
    button.style.setProperty('--rarity-color', rarityColors[rarity]);
    button.setAttribute('aria-pressed', String(picker.item.rarity === rarity));
    button.disabled = !pickerCatalog().some((item) => item.rarities.includes(rarity));
    button.addEventListener('click', () => {
      picker.item.rarity = rarity;
      if (!pickerCatalog().find((item) =>
        item.type === picker.item.type && item.rarities.includes(rarity))) {
        picker.item.type = pickerCatalog().find((item) => item.rarities.includes(rarity))?.type;
      }
      paintPicker();
    });
    return button;
  }));
  const available = pickerCatalog().filter((item) =>
    item.rarities.includes(picker.item.rarity) &&
    (!query || item.name.toLowerCase().includes(query) || String(item.type) === query.replace(/^#/, '')),
  );
  $('item-catalog').replaceChildren(...available.map((definition) => {
    const item = { type: definition.type, rarity: picker.item.rarity, count: 1 };
    const tile = gameIcon(picker.kind === 'spawn' ? 'mobs' : 'petals', item, definition);
    tile.setAttribute('aria-pressed', String(item.type === picker.item.type));
    tile.addEventListener('click', () => {
      picker.item.type = item.type;
      for (const button of $('item-catalog').children)
        button.setAttribute('aria-pressed', String(Number(button.dataset.type) === item.type));
      paintPickerSelection();
    });
    return tile;
  }));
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
    kind, index,
    item: { ...(previous || { type: first.type, rarity: first.rarities[0], count: 1 }) },
  };
  $('item-dialog-title').textContent = mob ? '选择怪物' : index === null ? '添加花瓣' : '编辑花瓣';
  $('item-close').setAttribute('aria-label', mob ? '关闭怪物选择' : '关闭花瓣选择');
  $('item-search').value = '';
  $('item-count').value = picker.item.count;
  $('item-count').disabled = kind === 'settings';
  $('item-count-label').hidden = $('item-count').hidden = kind === 'settings';
  $('item-count').min = mob ? '1' : '0';
  $('item-count').max = mob ? String(spawnEditor.maxCount) : '4294967295';
  $('item-remove').hidden = mob || index === null;
  $('item-save').textContent = index === null && !mob ? '添加' : '应用';
  message('item-status', '');
  paintPicker();
  $('item-dialog').showModal();
  $('item-search').focus();
}
function removePickerItem() {
  state.inventories[picker.kind].splice(picker.index, 1);
  paintInventory(picker.kind);
  dirty(picker.kind);
  $('item-dialog').close();
}
$('item-search').addEventListener('input', paintPicker);
$('item-count').addEventListener('input', paintPickerSelection);
for (const id of ['item-close', 'item-cancel'])
  $(id).addEventListener('click', () => $('item-dialog').close());
$('item-remove').addEventListener('click', removePickerItem);
$('item-form').addEventListener('submit', (event) => {
  event.preventDefault();
  if (!picker || $('item-save').disabled) return;
  const item = { ...picker.item, count: picker.kind === 'settings' ? 1 : Number($('item-count').value) };
  if (picker.kind === 'spawn') {
    spawnEditor.setItem(item);
  } else {
    const inventory = state.inventories[picker.kind];
    const duplicate = inventory.findIndex((row, index) =>
      index !== picker.index && row.type === item.type && row.rarity === item.rarity,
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

let selection = 0;
function activeBan(user) {
  return user?.ban && (user.ban.permanent || user.ban.expiresAt * 1000 > Date.now());
}
function renderBan() {
  const banned = activeBan(state.user);
  $('ban-current').textContent = !banned ? '当前未封禁' : state.user.ban.permanent
    ? '当前为永久封禁' : '封禁至 ' + new Date(state.user.ban.expiresAt * 1000).toLocaleString('zh-CN', { hour12: false });
  $('unban-user').hidden = !banned;
}
function updateBanMode() {
  const permanent = $('ban-mode').value === 'permanent';
  $('ban-duration').disabled = permanent;
  $('ban-unit').disabled = permanent;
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
      method: 'PATCH', body: JSON.stringify({ version: user.banVersion, durationSeconds }),
    });
    // Preserve unsaved inventory/level edits and their original concurrency version.
    const current = await api('users/' + user.id);
    state.user = { ...user, banVersion: current.banVersion, ban: current.ban };
    renderBan();
    message('ban-status', durationSeconds === 0 ? '已解除封禁。' : '已封禁，原客户端将显示 BANNED。');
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
  const duration = $('ban-mode').value === 'permanent' ? null
    : Number($('ban-duration').value) * Number($('ban-unit').value);
  if (duration !== null && (!Number.isSafeInteger(duration) || duration < 1 || duration > 4294967295)) {
    message('ban-status', errors['invalid-ban-duration'], true);
    return;
  }
  saveBan(duration);
});
$('unban-user').addEventListener('click', () => saveBan(0));
async function loadUser(id) {
  const request = ++selection;
  $('user-fields').disabled = true;
  $('ban-fields').disabled = true;
  message('ban-status', '');
  message('user-status', '');
  try {
    const user = await api('users/' + id);
    if (request !== selection) return;
    state.user = user;
    renderBan();
    $('editor-placeholder').hidden = true;
    $('editor-content').hidden = false;
    $('editor-name').textContent = user.name || '未命名用户';
    $('editor-id').textContent = user.id;
    $('editor-meta').textContent =
      `${user.online ? '在线' : '离线'} · ${user.map || '无地图'} · ${user.guild?.name || '无公会'}`;
    $('level').value = user.level;
    $('stars').value = user.stars;
    $('experience').textContent = `${user.experience.toLocaleString()} XP`;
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

function openUniqueGrantDialog() {
  if (!state.user) return;
  const select = $('unique-grant-type');
  select.replaceChildren(...state.catalog.filter((petal) => petal.rarities.includes(9)).map((petal) => {
    const option = document.createElement('option');
    option.value = String(petal.type);
    option.textContent = `${petal.name} (#${petal.type})`;
    return option;
  }));
  $('unique-grant-protected').checked = false;
  $('unique-grant-submit').disabled = select.options.length === 0;
  message('unique-grant-status', '');
  $('unique-grant-dialog').showModal();
}
$('grant-user-unique').addEventListener('click', openUniqueGrantDialog);
for (const id of ['unique-grant-close', 'unique-grant-cancel'])
  $(id).addEventListener('click', () => $('unique-grant-dialog').close());
$('unique-grant-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  if (!state.user) return;
  const user = state.user;
  const button = $('unique-grant-submit');
  button.disabled = true;
  try {
    const result = await api('users/' + user.id + '/unique', {
      method: 'POST',
      body: JSON.stringify({
        version: user.version,
        type: Number($('unique-grant-type').value),
        protected: $('unique-grant-protected').checked,
      }),
    });
    await loadUser(user.id);
    $('unique-grant-dialog').close();
    message('user-status', result.protected
      ? '已发放永久绑定 Unique。'
      : '已发放普通 Unique。');
  } catch (error) {
    message('unique-grant-status', error.message, true);
  } finally {
    button.disabled = false;
  }
});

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
    $('squad-level-limit').value = state.settings.squadLevelLimit;
    $('forge-min-seconds').value = state.settings.forgeMinSeconds;
    $('forge-max-seconds').value = state.settings.forgeMaxSeconds;
    renderInventory('settings', state.settings.bugRewardPool);
    $('settings-dirty').textContent = '';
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
  const label = performance ? '刷新性能数据' : spawn ? '刷新地图' : '刷新用户列表';
  $('refresh').disabled = performance ? state.performanceLoading : spawn ? spawnEditor.loading : state.loading;
  $('refresh').title = label;
  $('refresh').setAttribute('aria-label', label);
  $('sync-time').textContent = spawn ? '' : state.syncedAt[performance ? 'performance' : 'users'];
}

function metric(value, suffix = '', digits = 1) {
  return Number.isFinite(value) ? value.toFixed(digits) + suffix : '—';
}

function renderPerformance(data) {
  $('performance-world-threads').textContent = data.worldThreads ?? '—';
  $('performance-worker-threads').textContent = data.worldWorkerThreads ?? '—';
  $('performance-thread-mode').textContent =
    data.pipeline?.enabled ? '模拟与发布流水线' : data.worldWorkerThreads === 0 ? '主事件线程执行模拟' : '';
  $('performance-cycle').querySelector('th span').textContent =
    data.pipeline?.enabled ? '端到端，允许跨轮重叠' : '模拟 + 本轮发布';
  $('performance-window').textContent = `最近 ${data.windowMs / 1000} 秒`;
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
  addPhase('发布冻结', data.pipeline?.snapshotOwnedBytesEstimate
    ? `${data.pipeline.snapshotWorlds} 张地图共享，约 ${metric(data.pipeline.snapshotOwnedBytesEstimate / 1048576, ' MiB')}`
    : '每次发布耗时', data.snapshotFreeze);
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
  $('performance-core-count').textContent =
    `${cpu.physicalCores ?? '—'} / ${cpu.logicalCores ?? '—'}`;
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

$('user-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  const user = state.user;
  if (!user) return;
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
    for (const [key, item] of before)
      if (item.count && !after.has(key)) changes.push({ ...item, count: 0 });
    const level = Number($('level').value);
    const stars = $('stars').valueAsNumber;
    if (!changes.length && level === user.level && stars === user.stars) {
      message('user-status', '没有需要保存的修改。');
      return;
    }
    const body = { version: user.version, inventory: changes };
    if (level !== user.level) body.level = level;
    if (stars !== user.stars) body.stars = stars;
    await api('users/' + user.id, { method: 'PATCH', body: JSON.stringify(body) });
    await loadUser(user.id);
    message('user-status', '已保存，在线玩家已同步。');
    await refreshUsers();
  } catch (error) {
    message('user-status', error.message, true);
  } finally {
    state.saving = false;
    $('close-editor').disabled = false;
    $('user-fields').disabled = false;
    $('ban-fields').disabled = false;
    renderUsers();
  }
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
        bugRewardPool: inventoryInput('settings'),
      }),
    });
    if (await loadSettings()) message('settings-status', '全局设置已保存。');
  } catch (error) {
    message('settings-status', error.message, true);
  } finally {
    $('settings-fields').disabled = false;
  }
});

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
    message(
      'notice-status',
      result.recipients
        ? `已发送至 ${result.recipients} 位在线玩家。`
        : '当前没有在线玩家，未发送通知。',
    );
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

function switchTab(view) {
  state.view = view;
  for (const name of ['users', 'spawn', 'notices', 'settings', 'performance']) {
    $(`${name}-view`).hidden = name !== view;
    $(`${name}-tab`).setAttribute('aria-pressed', String(name === view));
  }
  if (view === 'settings' && !state.starter) loadStarter();
  if (view === 'settings' && !state.settings) loadSettings();
  if (view === 'performance') refreshPerformance();
  if (view === 'spawn') spawnEditor.load();
  updateRefresh();
}
$('users-tab').addEventListener('click', () => switchTab('users'));
$('spawn-tab').addEventListener('click', () => switchTab('spawn'));
$('notices-tab').addEventListener('click', () => switchTab('notices'));
$('settings-tab').addEventListener('click', () => switchTab('settings'));
$('performance-tab').addEventListener('click', () => switchTab('performance'));
for (const [id, event] of [['search', 'input'], ['online-only', 'change']]) {
  $(id).addEventListener(event, () => {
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
$('refresh').addEventListener('click', () =>
  state.view === 'performance' ? refreshPerformance() :
    state.view === 'spawn' ? spawnEditor.load(true) : refreshUsers(),
);
$('reload-user').addEventListener('click', () => state.user && loadUser(state.user.id));
$('reload-starter').addEventListener('click', loadStarter);
$('reload-settings').addEventListener('click', loadSettings);
$('allow-guests').addEventListener('change', () => dirty('settings'));
$('cancel-mark-confinement').addEventListener('change', () => dirty('settings'));
$('base-drop-multiplier').addEventListener('input', () => dirty('settings'));
$('super-spawn-cooldown').addEventListener('input', () => dirty('settings'));
$('super-spawn-overrides').addEventListener('input', () => dirty('settings'));
$('area-per-mob').addEventListener('input', () => dirty('settings'));
$('area-per-mob-overrides').addEventListener('input', () => dirty('settings'));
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
setInterval(() => {
  if (state.authorized && !document.hidden && state.view === 'users') refreshUsers();
}, 5000);
setInterval(() => {
  if (state.view === 'performance') refreshPerformance();
}, 2000);
document.addEventListener('visibilitychange', () => {
  if (state.view === 'performance' && !document.hidden) refreshPerformance();
});
start();
