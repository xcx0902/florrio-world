const $ = (id) => document.getElementById(id);
const rarities = [
  'Common',
  'Unusual',
  'Rare',
  'Epic',
  'Legendary',
  'Mythic',
  'Ultra',
  'Super',
  'Eternal',
  'Unique',
];
const state = {
  users: [],
  catalog: [],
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
  'unknown-user': '用户不存在。',
  'admin-unavailable': '管理服务暂时不可用，请重试。',
  'invalid-notice': '通知须为 1 至 512 字节的有效文本，不能只含空白或包含控制字符。',
  'invalid-color': '请填写 #RRGGBB 格式的颜色。',
  'invalid-drop-multiplier': '掉落基础倍率须为至少 1 的整数。',
  'invalid-reward-pool': '奖励花瓣集合包含重复项或无效花瓣。',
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
  $('total-count').textContent = state.users.length;
  $('online-count').textContent = state.users.filter((user) => user.online).length;
  $('users').replaceChildren();
  for (const user of filtered) {
    const row = document.createElement('tr');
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
}

function dirty(kind) {
  $(`${kind}-dirty`).textContent = '有未保存修改';
  message(`${kind}-status`, '');
}

function option(value, text) {
  const node = document.createElement('option');
  node.value = value;
  node.textContent = text;
  return node;
}

function addRow(kind, item = { type: 1, rarity: 0, count: 1 }, mark = true) {
  const row = document.createElement('div');
  row.className = 'inventory-row';
  const type = document.createElement('select');
  type.setAttribute('aria-label', '花瓣');
  for (const petal of state.catalog)
    type.append(option(petal.type, `${petal.name} #${petal.type}`));
  type.value = item.type;
  const rarity = document.createElement('select');
  rarity.setAttribute('aria-label', '稀有度');
  function updateRarities(selected) {
    rarity.replaceChildren();
    const definition = state.catalog.find((petal) => petal.type === Number(type.value));
    const supported = new Set(definition?.rarities || []);
    // Retain a historical entry so an administrator can remove it.
    if (selected !== undefined) supported.add(Number(selected));
    for (const value of [...supported].sort((a, b) => a - b))
      rarity.append(option(value, rarities[value]));
    if (selected !== undefined) rarity.value = selected;
  }
  updateRarities(item.rarity);
  type.addEventListener('change', () => updateRarities());
  const count = document.createElement('input');
  count.type = 'number';
  count.min = '0';
  count.max = '4294967295';
  count.step = '1';
  count.required = true;
  count.value = item.count;
  count.setAttribute('aria-label', '数量');
  const remove = document.createElement('button');
  remove.type = 'button';
  remove.textContent = '×';
  remove.title = '移除花瓣';
  remove.setAttribute('aria-label', '移除花瓣');
  remove.addEventListener('click', () => {
    row.remove();
    dirty(kind);
  });
  row.append(type, rarity);
  if (kind !== 'settings') row.append(count);
  row.append(remove);
  row.addEventListener('input', () => dirty(kind));
  row.addEventListener('change', () => dirty(kind));
  $(`${kind}-inventory`).append(row);
  if (mark) dirty(kind);
}

function renderInventory(kind, items) {
  const labels = document.createElement('div');
  labels.className = 'inventory-labels';
  const columns = kind === 'settings' ? ['花瓣', '稀有度', ''] : ['花瓣', '稀有度', '数量', ''];
  for (const text of columns) {
    const label = document.createElement('span');
    label.textContent = text;
    labels.append(label);
  }
  $(`${kind}-inventory`).replaceChildren(labels);
  for (const item of items.filter((item) => item.count > 0)) addRow(kind, item, false);
  $(`${kind}-dirty`).textContent = '';
}

function inventoryInput(kind) {
  const result = [];
  const seen = new Set();
  for (const row of $(`${kind}-inventory`).querySelectorAll('.inventory-row')) {
    const [type, rarity] = row.querySelectorAll('select');
    const count = row.querySelector('input');
    const item = {
      type: Number(type.value),
      rarity: Number(rarity.value),
      count: kind === 'settings' ? 1 : Number(count.value),
    };
    if (
      (count && !count.checkValidity()) ||
      !Number.isInteger(item.count) ||
      !type.value ||
      !rarity.value
    ) {
      throw new Error('请填写有效的花瓣、稀有度和整数数量。');
    }
    const key = `${item.type}:${item.rarity}`;
    if (seen.has(key)) throw new Error('同一种花瓣和稀有度只能保留一行。');
    seen.add(key);
    result.push(item);
  }
  return result;
}

let selection = 0;
async function loadUser(id) {
  const request = ++selection;
  $('user-fields').disabled = true;
  message('user-status', '');
  try {
    const user = await api('users/' + id);
    if (request !== selection) return;
    state.user = user;
    $('editor-placeholder').hidden = true;
    $('editor-content').hidden = false;
    $('editor-name').textContent = user.name || '未命名用户';
    $('editor-id').textContent = user.id;
    $('editor-meta').textContent =
      `${user.online ? '在线' : '离线'} · ${user.map || '无地图'} · ${user.guild?.name || '无公会'}`;
    $('level').value = user.level;
    $('experience').textContent = `${user.experience.toLocaleString()} XP`;
    renderInventory('user', user.inventory);
    renderUsers();
  } catch (error) {
    message('global-status', error.message, true);
  } finally {
    if (request === selection) $('user-fields').disabled = false;
  }
}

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

async function loadSettings() {
  $('settings-fields').disabled = true;
  try {
    state.settings = await api('settings');
    $('allow-guests').checked = state.settings.allowGuests;
    $('base-drop-multiplier').value = state.settings.baseDropMultiplier;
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
  const label = performance ? '刷新性能数据' : '刷新用户列表';
  $('refresh').disabled = performance ? state.performanceLoading : state.loading;
  $('refresh').title = label;
  $('refresh').setAttribute('aria-label', label);
  $('sync-time').textContent = state.syncedAt[performance ? 'performance' : 'users'];
}

function metric(value, suffix = '', digits = 1) {
  return Number.isFinite(value) ? value.toFixed(digits) + suffix : '—';
}

function renderPerformance(data) {
  $('performance-world-threads').textContent = data.worldThreads ?? '—';
  $('performance-worker-threads').textContent = data.worldWorkerThreads ?? '—';
  $('performance-thread-mode').textContent =
    data.worldWorkerThreads === 0 ? '主事件线程执行模拟' : '';
  $('performance-window').textContent = `最近 ${data.windowMs / 1000} 秒`;
  for (const name of ['cycle', 'tick', 'publish']) {
    const summary = data[name] ?? {};
    for (const node of $(`performance-${name}`).querySelectorAll('[data-metric]')) {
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
  }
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
    if (!changes.length && level === user.level) {
      message('user-status', '没有需要保存的修改。');
      return;
    }
    const body = { version: user.version, inventory: changes };
    if (level !== user.level) body.level = level;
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
  $('settings-fields').disabled = true;
  try {
    await api('settings', {
      method: 'PUT',
      body: JSON.stringify({
        version: state.settings.version,
        allowGuests: $('allow-guests').checked,
        baseDropMultiplier: Number($('base-drop-multiplier').value),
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
  for (const name of ['users', 'starter', 'notices', 'settings', 'performance']) {
    $(`${name}-view`).hidden = name !== view;
    $(`${name}-tab`).setAttribute('aria-pressed', String(name === view));
  }
  if (view === 'starter' && !state.starter) loadStarter();
  if (view === 'settings' && !state.settings) loadSettings();
  if (view === 'performance') refreshPerformance();
  updateRefresh();
}
$('users-tab').addEventListener('click', () => switchTab('users'));
$('starter-tab').addEventListener('click', () => switchTab('starter'));
$('notices-tab').addEventListener('click', () => switchTab('notices'));
$('settings-tab').addEventListener('click', () => switchTab('settings'));
$('performance-tab').addEventListener('click', () => switchTab('performance'));
$('search').addEventListener('input', renderUsers);
$('online-only').addEventListener('change', renderUsers);
$('refresh').addEventListener('click', () =>
  state.view === 'performance' ? refreshPerformance() : refreshUsers(),
);
$('reload-user').addEventListener('click', () => state.user && loadUser(state.user.id));
$('reload-starter').addEventListener('click', loadStarter);
$('reload-settings').addEventListener('click', loadSettings);
$('allow-guests').addEventListener('change', () => dirty('settings'));
$('base-drop-multiplier').addEventListener('input', () => dirty('settings'));
$('add-user-item').addEventListener('click', () => addRow('user'));
$('add-starter-item').addEventListener('click', () => addRow('starter'));
$('add-reward-item').addEventListener('click', () => addRow('settings'));
$('level').addEventListener('input', () => dirty('user'));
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
    const result = await api('catalog');
    state.catalog = result.petals.sort((a, b) => a.type - b.type);
    $('level').max = result.maxLevel;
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
  if (state.authorized && !document.hidden && state.view !== 'performance') refreshUsers();
}, 5000);
setInterval(() => {
  if (state.view === 'performance') refreshPerformance();
}, 2000);
document.addEventListener('visibilitychange', () => {
  if (state.view === 'performance' && !document.hidden) refreshPerformance();
});
start();
