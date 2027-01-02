import { gameIcon, loadGameIcons, mapName, rarities } from './game-icons.js';
import { createSpawnEditor } from './admin-map.js';

// Compat shim for older Android System WebViews (< Chrome 86) lacking ParentNode.replaceChildren.
if (typeof Element !== 'undefined' && typeof Element.prototype.replaceChildren !== 'function') {
  const replaceChildrenPolyfill = function (...nodes) {
    while (this.firstChild) this.removeChild(this.firstChild);
    for (const node of nodes) {
      this.appendChild(typeof node === 'string' ? document.createTextNode(node) : node);
    }
  };
  Element.prototype.replaceChildren = replaceChildrenPolyfill;
  if (typeof DocumentFragment !== 'undefined' && typeof DocumentFragment.prototype.replaceChildren !== 'function') {
    DocumentFragment.prototype.replaceChildren = replaceChildrenPolyfill;
  }
}

const $ = (id) => document.getElementById(id);
const state = {
  users: [],
  usersPage: 0,
  usersPageSize: 10,
  selectedUserIds: new Set(),
  lastFilteredUsers: [],
  usersFilteredReady: false,
  userById: new Map(),
  usersByNameLow: new Map(),
  maxLevel: 200,
  selfId: '',
  catalog: [],
  mobs: [],
  inventories: { user: [], starter: [], settings: [], broadcast: [] },
  user: null,
  starter: null,
  settings: null,
  shopLive: null,
  shopOffersDraft: [],
  shopPricingDraft: null,
  shopPriceFilter: 'unpriced',
  shopSelectedPetalType: 4,
  audit: [],
  opsStatus: null,
  lastBroadcast: null,
  authorized: false,
  loading: false,
  saving: false,
  sendingNotice: false,
  broadcastSending: false,
  auditLoading: false,
  auditUndoingId: 0,
  opsLoading: false,
  view: 'users',
  performanceLoading: false,
  syncedAt: { users: '', shop: '', performance: '', settings: '', audit: '', ops: '', activity: '' },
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
  'invalid-shop-offers': '商店商品配置无效：必须包含 10 格，且每格花瓣在所选稀有度需有大于 0 的有效价格。',
  'invalid-shop-pricing': '商店定价参数无效：请检查稀有度基准价（1 ~ 100000000）及花瓣倍率（0 ~ 100000）。',
  'insufficient-shoppable-petals': '可参与随机商店轮换的花瓣数量不足以满足当前商店格数设置，请减少禁售花瓣或调整格数。',
  'unknown-user': '用户不存在。',
  'invalid-ban-duration': '封禁时长须为 1 至 4294967295 秒之间的整数。',
  'admin-unavailable': '管理服务暂时不可用，请重试。',
  'invalid-notice': '通知须为 1 至 512 字节的有效文本，不能只含空白或包含控制字符。',
  'invalid-color': '请填写 #RRGGBB 格式的颜色。',
  'invalid-drop-multiplier': '掉落基础倍率须为至少 1 的整数。',
  'invalid-progression': '等级上限须为 1 至 320 的整数，天赋点倍率须为 1 至 1000 的整数。',
  'invalid-gameplay-tuning': '实时玩法与物理参数超出允许范围，请检查数值后重试。',
  'invalid-super-spawn-cooldown': 'Super 自然生成冷却须为 0 至 4294967295 之间的整数。',
  'invalid-area-per-mob': '怪物面积基准须为 1 至 4294967295 之间的整数，请检查各地图设置。',
  'invalid-reward-pool': '奖励花瓣集合包含重复项或无效花瓣。',
  'invalid-initial-level': '初始等级须为有效范围内的整数。',
  'invalid-squad-level-limit': '组队等级限制须为有效范围内的整数。',
  'invalid-forge-cooldown': 'Forge 冷却须为非负整数，最短冷却不能超过最长冷却。',
  'unknown-map': '该地图不可用，请刷新地图列表。',
  'invalid-spawn': '请选择有效的怪物、稀有度和数量。',
  'invalid-spawn-point': '该位置无法容纳所选怪物，请重新选点。',
  'invalid-spawn-zone': '区域刷怪参数超出允许范围（密度倍率 0~50，固定上限 0~2000，延迟 0~3600 秒，难度偏移 -100~100）。',
  'unknown-spawn-zone': '目标刷怪区域不存在于当前地图，请刷新区域列表。',
  'map-changed': '地图已经重建，请重新载入地图并选点。',
  'spawn-capacity': '当前地图的怪物数量已达上限。',
  'no-recipients': '当前范围内没有可发放的目标玩家。',
  'unknown-audit': '操作记录不存在。',
  'unknown-snapshot': '该快照不存在或已被清理。',
  'not-undoable': '该操作不支持撤销。',
  'already-undone': '该操作已被撤销。',
  'not-confined': '该玩家当前未被禁足，也不在地狱中。',
  'invalid-random-count': '随机抽取人数须为 1 至 100000 之间的整数。',
  'invalid-delay': '倒计时须为 0 至 300 之间的整数秒。',
  'lifecycle-unavailable': '当前运行模式不支持进程启停控制。',
  'no-scheduled-action': '当前没有计划中的重启或关服任务。',
  'update-in-progress': '已有更新任务正在进行中，请等待当前任务完成。',
  'update-check-failed': '检查远程更新失败，请查看网络或稍后重试。',
  'gitee-not-synced': 'Gitee 尚未与 GitHub 同步，已暂停更新。',
  'git-diverged-or-dirty': '本地存在未提交修改或分支分叉，如需强行覆盖请勾选「分叉时强制对齐远程」。',
  'cdn-sync-timeout': 'Cloudflare Pages CDN 同步超时，请稍后重试。',
  'cannot-demote-self': '不能撤销自己的管理员权限。',
  'cannot-kick-self': '不能踢出当前正在操作的自己。',
  'cannot-reset-self-password': '不能在后台强改自己的密码，请前往 /register 页面自助重设。',
  'invalid-password': '密码长度须为 8 至 128 个 UTF-8 字节，且不能包含空字符。',
  'player-offline': '目标玩家当前不在线。',
  'player-not-playing': '目标玩家尚未进入地图。',
  'player-not-alive': '目标玩家当前未处于存活状态。',
  'invalid-destination': '目标坐标无效或位于墙体内部。',
  'already-shifting': '金字塔正在流沙换图中，请稍候。',
  'unsupported-map-action': '该地图不支持此操作。',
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
    drawNetworkChart();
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
function debounce(fn, delay = 120) {
  let timer = null;
  return (...args) => {
    clearTimeout(timer);
    timer = setTimeout(() => {
      timer = null;
      fn(...args);
    }, delay);
  };
}

function fastCompareStr(a, b) {
  return a < b ? -1 : a > b ? 1 : 0;
}

function isSpammer(user) {
  return (user?.chatSpamHits || 0) > 0 || (user?.peakSocialRate || 0) >= 6;
}

function isUnplayedUser(user) {
  return user?.hasGameplay === false;
}

function spamScore(user) {
  return (user?.peakSocialRate || 0) * 1000 + (user?.chatSpamHits || 0) * 10 + (user?.chatMessages || 0);
}

function canBatchSelectUser(user) {
  return Boolean(user && !user.isAdmin && user.id !== state.selfId);
}

function indexUsers(users) {
  const nowMs = Date.now();
  const counts = {
    total: users.length,
    online: 0,
    playing: 0,
    lobby: 0,
    bannedOnline: 0,
    banned: 0,
    hel: 0,
    admin: 0,
    spam: 0,
    unplayed: 0,
  };
  const validIds = new Set();
  const byId = new Map();
  const byNameLow = new Map();
  for (let i = 0; i < users.length; ++i) {
    const u = users[i];
    const nameStr = u.name || '';
    u._nameLow = nameStr.toLowerCase();
    u._search = `${nameStr}\0${u.id}\0${u.map || ''}\0${u.guild?.name || ''}\0${u.guild?.tag || ''}`.toLowerCase();
    const rawCreated = u.createdAt || '';
    u._createdMs = rawCreated ? Date.parse(rawCreated.includes('T') ? rawCreated : rawCreated.replace(' ', 'T') + 'Z') || 0 : 0;
    u._spamScore = spamScore(u);
    u._banned = Boolean(u.ban && (u.ban.permanent || u.ban.expiresAt * 1000 > nowMs));
    u._hel = Number.isFinite(u.helUntil) && u.helUntil * 1000 > nowMs;
    u._spam = isSpammer(u);
    u._unplayed = u.hasGameplay === false;
    u._canBatch = !u.isAdmin && u.id !== state.selfId;
    byId.set(u.id, u);
    if (u._nameLow) {
      let list = byNameLow.get(u._nameLow);
      if (!list) {
        list = [];
        byNameLow.set(u._nameLow, list);
      }
      list.push(u);
    }
    if (u._canBatch) validIds.add(u.id);
    if (u.online) {
      ++counts.online;
      if (u.playing) ++counts.playing;
      else ++counts.lobby;
      if (u._banned) ++counts.bannedOnline;
    }
    if (u._banned) ++counts.banned;
    if (u._hel) ++counts.hel;
    if (u.isAdmin) ++counts.admin;
    if (u._spam) ++counts.spam;
    if (u._unplayed && !u.isAdmin) ++counts.unplayed;
  }
  for (const id of [...state.selectedUserIds]) {
    if (!validIds.has(id)) state.selectedUserIds.delete(id);
  }
  state.userById = byId;
  state.usersByNameLow = byNameLow;
  state.userCounts = counts;
  state.usersFilteredReady = false;
}

function updateUsersBatchBar() {
  const bar = $('users-batch-bar');
  const countEl = $('users-batch-count');
  const pageCheck = $('users-select-page');
  const selected = state.selectedUserIds.size;
  if (bar) bar.hidden = selected === 0;
  if (countEl) countEl.textContent = `已选 ${selected} 人`;
  if (pageCheck) {
    const start = state.usersPage * state.usersPageSize;
    const pageUsers = state.lastFilteredUsers
      .slice(start, start + state.usersPageSize)
      .filter(canBatchSelectUser);
    const checkedOnPage = pageUsers.filter((u) => state.selectedUserIds.has(u.id)).length;
    pageCheck.disabled = pageUsers.length === 0;
    pageCheck.checked = pageUsers.length > 0 && checkedOnPage === pageUsers.length;
    pageCheck.indeterminate = checkedOnPage > 0 && checkedOnPage < pageUsers.length;
  }
}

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

function renderUsers(recompute = true) {
  if (!state.userCounts && state.users.length > 0) indexUsers(state.users);
  if (recompute || !state.usersFilteredReady) {
    const query = $('search').value.trim().toLowerCase();
    const onlineOnly = $('online-only').checked;
    const roleFilter = $('users-role-filter')?.value || 'all';
    const sortMode = $('users-sort')?.value || 'default';
    const filtered = [];
    for (let i = 0; i < state.users.length; ++i) {
      const user = state.users[i];
      if (onlineOnly && !user.online) continue;
      if (roleFilter === 'playing' && (!user.online || !user.playing)) continue;
      if (roleFilter === 'lobby' && (!user.online || user.playing)) continue;
      if (roleFilter === 'spam' && !user._spam) continue;
      if (roleFilter === 'unplayed' && !user._unplayed) continue;
      if (roleFilter === 'banned' && !user._banned) continue;
      if (roleFilter === 'hel' && !user._hel) continue;
      if (roleFilter === 'admin' && !user.isAdmin) continue;
      if (query && !user._search.includes(query)) continue;
      filtered.push(user);
    }

    filtered.sort((a, b) => {
      if (sortMode === 'spam-desc') {
        const diff = b._spamScore - a._spamScore;
        if (diff !== 0) return diff;
      } else if (sortMode === 'level-desc') {
        if (a.level !== b.level) return b.level - a.level;
      } else if (sortMode === 'level-asc') {
        if (a.level !== b.level) return a.level - b.level;
      } else if (sortMode === 'newest') {
        const diff = b._createdMs - a._createdMs;
        if (diff !== 0) return diff;
      }
      const ao = a.online ? (a.playing ? 2 : 1) : 0;
      const bo = b.online ? (b.playing ? 2 : 1) : 0;
      if (ao !== bo) return bo - ao;
      return fastCompareStr(a._nameLow, b._nameLow) || fastCompareStr(a.id, b.id);
    });
    state.lastFilteredUsers = filtered;
    state.usersFilteredReady = true;
  }

  const filtered = state.lastFilteredUsers;
  const pages = Math.max(1, Math.ceil(filtered.length / state.usersPageSize));
  state.usersPage = Math.min(state.usersPage, pages - 1);
  const start = state.usersPage * state.usersPageSize;

  const counts = state.userCounts || {
    total: 0, online: 0, playing: 0, lobby: 0, bannedOnline: 0, banned: 0, hel: 0, admin: 0, spam: 0, unplayed: 0,
  };
  const onlineTotal = counts.online;
  const playingTotal = counts.playing;
  const lobbyTotal = counts.lobby;
  const bannedOnlineTotal = counts.bannedOnline;
  const bannedTotal = counts.banned;
  const helTotal = counts.hel;
  const adminTotal = counts.admin;
  const spamTotal = counts.spam;
  const unplayedTotal = counts.unplayed;
  $('total-count').textContent = state.users.length;
  $('online-count').textContent = onlineTotal;
  const breakdown = $('online-breakdown');
  if (breakdown) {
    breakdown.hidden = onlineTotal === 0;
    breakdown.textContent = lobbyTotal > 0 ? `进图 ${playingTotal} · 标题页 ${lobbyTotal}` : `全部在地图中`;
  }
  const kickBannedBtn = $('kick-banned-online');
  if (kickBannedBtn) {
    kickBannedBtn.hidden = bannedOnlineTotal === 0;
    kickBannedBtn.textContent = `踢出已封禁连接 (${bannedOnlineTotal})`;
  }
  if ($('banned-count')) $('banned-count').textContent = bannedTotal;
  if ($('admin-count')) $('admin-count').textContent = adminTotal;
  if ($('users-filter-playing')) {
    $('users-filter-playing').textContent = playingTotal > 0 ? `仅游戏中（已进图 ${playingTotal}）` : '仅游戏中（已进图）';
  }
  if ($('users-filter-lobby')) {
    $('users-filter-lobby').textContent = lobbyTotal > 0 ? `仅标题页挂机（未进图 ${lobbyTotal}）` : '仅标题页挂机（未进图）';
  }
  if ($('users-filter-spam')) {
    $('users-filter-spam').textContent = spamTotal > 0 ? `仅高频刷屏 / 异常发言 (${spamTotal})` : '仅高频刷屏 / 异常发言';
  }
  if ($('users-filter-unplayed')) {
    $('users-filter-unplayed').textContent = unplayedTotal > 0 ? `仅 0 击杀新号 (${unplayedTotal})` : '仅 0 击杀新号';
  }
  if ($('users-filter-hel')) {
    $('users-filter-hel').textContent = helTotal > 0 ? `仅地狱禁足 (${helTotal})` : '仅地狱禁足';
  }
  if ($('bb-spam-count')) {
    $('bb-spam-count').textContent = spamTotal > 0 ? `(${spamTotal})` : '';
  }
  const badge = $('tab-online-badge');
  if (badge) {
    badge.textContent = String(playingTotal > 0 ? playingTotal : onlineTotal);
    badge.title = lobbyTotal > 0 ? `地图中 ${playingTotal} 人 · 标题页 ${lobbyTotal} 连接` : `在线 ${onlineTotal} 人`;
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
      if (event.target.closest('button, input, label') || state.saving) return;
      selectUser(user.id);
    });

    const selectCell = cell(row, '', 'user-select-col');
    const check = document.createElement('input');
    check.type = 'checkbox';
    check.className = 'user-row-check';
    const selectable = canBatchSelectUser(user);
    check.disabled = !selectable;
    check.checked = selectable && state.selectedUserIds.has(user.id);
    check.title = selectable ? `勾选 ${user.name || user.id.slice(0, 12)}` : '管理员不可批量封禁';
    check.setAttribute('aria-label', check.title);
    check.addEventListener('click', (event) => event.stopPropagation());
    check.addEventListener('change', () => {
      if (check.checked) state.selectedUserIds.add(user.id);
      else state.selectedUserIds.delete(user.id);
      updateUsersBatchBar();
    });
    selectCell.append(check);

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
    if (isSpammer(user)) {
      const mark = document.createElement('span');
      mark.className = 'spam-mark';
      const peak = user.peakSocialRate || 0;
      const hits = user.chatSpamHits || 0;
      mark.textContent = peak >= 2 && hits > 0
        ? `刷屏 ${peak}/s · 拦截${hits}`
        : peak >= 2
          ? `高频 ${peak}/s`
          : `限流 ×${hits}`;
      mark.title = `峰值 ${peak} 条/秒 · 触发限流 ${hits} 次 · 累计聊天 ${user.chatMessages || 0} 条`;
      title.append(mark);
    } else if (isUnplayedUser(user) && !user.isAdmin) {
      const mark = document.createElement('span');
      mark.className = 'unplayed-mark';
      mark.textContent = '0 击杀';
      mark.title = '尚无打怪或经验成长记录';
      title.append(mark);
    }
    const id = document.createElement('span');
    id.className = 'user-id';
    id.textContent = user.id.slice(0, 12);
    id.title = user.id;
    name.append(title, id);
    const statusClass = !user.online ? 'offline' : user.playing ? '' : 'lobby-status';
    const status = cell(row, '', statusClass);
    const dot = document.createElement('i');
    dot.className = 'dot';
    status.append(dot, !user.online ? '离线' : user.playing ? '游戏中' : '标题页');
    if (user.online && !user.playing) status.title = 'WebSocket 已连接，但未进入地图（停在标题界面或封禁页）';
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
  updateUsersBatchBar();
  if (state.user) {
    renderBan();
    renderHel();
  }
}

async function executeBatchBan(userIds, durationRaw, note, statusId) {
  const uniqueIds = [...new Set((userIds || []).map((s) => String(s).trim()).filter(Boolean))];
  if (!uniqueIds.length) {
    message(statusId, '请先选择或填写至少一位目标玩家。', true);
    return null;
  }
  const isUnban = durationRaw === '0' || durationRaw === 0;
  const isPermanent = durationRaw === 'permanent' || durationRaw === null;
  const durationSeconds = isUnban ? 0 : isPermanent ? null : Math.floor(Number(durationRaw));
  if (!isUnban && !isPermanent && (!Number.isInteger(durationSeconds) || durationSeconds < 1)) {
    message(statusId, errors['invalid-ban-duration'], true);
    return null;
  }
  const actionLabel = isUnban
    ? '批量解除封禁'
    : isPermanent
      ? '永久封禁'
      : `限时封禁（${formatRemainingDuration(Date.now() / 1000 + durationSeconds)}）`;
  const ok = window.confirm(
    `确定对选中的 ${uniqueIds.length} 个账号执行「${actionLabel}」吗？\n\n管理员账号会自动跳过；被封禁在线账号将立即踢下线，完成后可在「操作记录」中一键撤销。`,
  );
  if (!ok) return null;
  message(statusId, '');
  try {
    const body = { userIds: uniqueIds, durationSeconds };
    if (note) body.note = note;
    const result = await api('batch-ban', {
      method: 'POST',
      body: JSON.stringify(body),
    });
    const skippedParts = [];
    if (result.skippedAdmins) skippedParts.push(`跳过管理员 ${result.skippedAdmins} 个`);
    if (result.missingCount) skippedParts.push(`未匹配 ${result.missingCount} 项`);
    const skippedNote = skippedParts.length ? `（${skippedParts.join('，')}）` : '';
    const auditNote = result.auditId ? ` · 记录 #${result.auditId}（可一键撤销）` : '';
    const text = `${isUnban ? '批量解封' : '批量封禁'}完成：生效 ${result.affectedAccounts} 人${skippedNote}${auditNote}。`;
    message(statusId, text);
    toast(text);
    state.selectedUserIds.clear();
    updateUsersBatchBar();
    if (state.user) loadUser(state.user.id);
    if (state.view === 'audit') loadAudit();
    await refreshUsers();
    return result;
  } catch (error) {
    message(statusId, error.message, true);
    toast(error.message, true);
    return null;
  }
}

$('users-select-page')?.addEventListener('change', () => {
  const checked = Boolean($('users-select-page').checked);
  const start = state.usersPage * state.usersPageSize;
  const pageUsers = state.lastFilteredUsers
    .slice(start, start + state.usersPageSize)
    .filter(canBatchSelectUser);
  for (const user of pageUsers) {
    if (checked) state.selectedUserIds.add(user.id);
    else state.selectedUserIds.delete(user.id);
  }
  renderUsers(false);
});

$('users-select-all-filtered')?.addEventListener('click', () => {
  let added = 0;
  for (const user of state.lastFilteredUsers) {
    if (!canBatchSelectUser(user)) continue;
    if (state.selectedUserIds.size >= 1000) break;
    if (!state.selectedUserIds.has(user.id)) {
      state.selectedUserIds.add(user.id);
      ++added;
    }
  }
  if (state.lastFilteredUsers.filter(canBatchSelectUser).length > 1000) {
    toast('单次批量操作最多支持 1000 人，已选取前 1000 位筛选结果。');
  } else if (added > 0) {
    toast(`已全选当前筛选结果（共 ${state.selectedUserIds.size} 人）。`);
  }
  renderUsers(false);
});

$('users-select-clear')?.addEventListener('click', () => {
  state.selectedUserIds.clear();
  renderUsers(false);
});

$('users-batch-ban-btn')?.addEventListener('click', async () => {
  const btn = $('users-batch-ban-btn');
  btn.disabled = true;
  try {
    await executeBatchBan(
      [...state.selectedUserIds],
      $('users-batch-duration')?.value || 'permanent',
      ($('users-batch-note')?.value || '').trim(),
      'users-batch-status',
    );
  } finally {
    btn.disabled = false;
  }
});

$('users-batch-unban-btn')?.addEventListener('click', async () => {
  const btn = $('users-batch-unban-btn');
  btn.disabled = true;
  try {
    await executeBatchBan(
      [...state.selectedUserIds],
      '0',
      ($('users-batch-note')?.value || '').trim(),
      'users-batch-status',
    );
  } finally {
    btn.disabled = false;
  }
});

/* ==================== BATCH BAN DIALOG ==================== */
const batchBanDialog = $('batch-ban-dialog');
const bbCheckedIds = new Set();
let bbOnlySpam = false;
let bbCurrentMatches = [];

function parseBatchBanRawNames() {
  const raw = ($('bb-raw-names')?.value || '').trim();
  if (!raw) return [];
  return [...new Set(raw.split(/[\r\n,，;；\s]+/).map((s) => s.trim()).filter(Boolean))];
}

function updateBatchBanSubmitState() {
  const btn = $('bb-submit');
  if (!btn) return;
  const rawCount = parseBatchBanRawNames().length;
  const total = new Set([...bbCheckedIds, ...parseBatchBanRawNames()]).size;
  const isUnban = ($('bb-duration')?.value || 'permanent') === '0';
  btn.disabled = total === 0;
  btn.classList.toggle('danger', !isUnban);
  btn.classList.toggle('primary', isUnban);
  btn.textContent = isUnban
    ? `确认批量解封${total > 0 ? ` (${total})` : ''}`
    : `确认批量封禁${total > 0 ? ` (${total})` : ''}`;
  if (rawCount > 0 && $('bb-match-summary')) {
    const base = $('bb-match-summary').dataset.base || '';
    $('bb-match-summary').textContent = `${base} · 手动粘贴 ${rawCount} 项`;
  }
}

function renderBatchBanMatches(autoCheck = false) {
  const listEl = $('bb-match-list');
  const summaryEl = $('bb-match-summary');
  if (!listEl || !summaryEl) return;

  const query = ($('bb-query')?.value || '').trim();
  const onlyUnplayed = Boolean($('bb-only-unplayed')?.checked);
  const onlyOnline = Boolean($('bb-only-online')?.checked);
  const onlyUnbanned = Boolean($('bb-only-unbanned')?.checked);
  const useRegex = Boolean($('bb-use-regex')?.checked);

  let regex = null;
  if (useRegex && query) {
    try {
      regex = new RegExp(query, 'i');
      message('bb-status', '');
    } catch {
      message('bb-status', '正则表达式格式无效，请检查后重试。', true);
      listEl.replaceChildren();
      bbCurrentMatches = [];
      summaryEl.dataset.base = '匹配 0 人';
      summaryEl.textContent = '匹配 0 人';
      updateBatchBanSubmitState();
      return;
    }
  } else {
    message('bb-status', '');
  }

  const lowerQuery = query.toLowerCase();
  bbCurrentMatches = state.users
    .filter((user) => {
      if (!canBatchSelectUser(user)) return false;
      if (bbOnlySpam && !isSpammer(user)) return false;
      if (onlyUnplayed && !isUnplayedUser(user)) return false;
      if (onlyOnline && !user.online) return false;
      if (onlyUnbanned && activeBan(user)) return false;
      if (!query) return true;
      if (regex) return regex.test(user.name || '') || regex.test(user.id || '');
      return (user.name || '').toLowerCase().includes(lowerQuery) ||
        (user.id || '').toLowerCase().includes(lowerQuery);
    })
    .sort((a, b) => (b._spamScore - a._spamScore) || (b.online ? 1 : 0) - (a.online ? 1 : 0) || fastCompareStr(a._nameLow || '', b._nameLow || ''));

  if (autoCheck) {
    bbCheckedIds.clear();
    for (const user of bbCurrentMatches.slice(0, 1000)) {
      bbCheckedIds.add(user.id);
    }
  }

  const checkedInMatches = bbCurrentMatches.filter((u) => bbCheckedIds.has(u.id)).length;
  const presetTag = bbOnlySpam ? '（仅高频刷屏号）' : '';
  const baseText = `匹配 ${bbCurrentMatches.length} 人${presetTag} · 已勾选 ${bbCheckedIds.size} 人${checkedInMatches !== bbCheckedIds.size ? `（含当前列表外 ${bbCheckedIds.size - checkedInMatches} 人）` : ''}`;
  summaryEl.dataset.base = baseText;
  summaryEl.textContent = baseText;

  listEl.replaceChildren();
  if (bbCurrentMatches.length === 0) {
    const empty = document.createElement('p');
    empty.className = 'muted';
    empty.style.gridColumn = '1 / -1';
    empty.style.margin = '8px';
    empty.textContent = bbOnlySpam
      ? '当前没有检测到触发刷屏/高频限流记录的账号。'
      : '没有匹配的非管理员账号，可调整筛选条件或下方手动粘贴名单。';
    listEl.append(empty);
    updateBatchBanSubmitState();
    return;
  }

  const renderLimit = 300;
  for (const user of bbCurrentMatches.slice(0, renderLimit)) {
    const label = document.createElement('label');
    label.className = 'bb-match-item';
    const input = document.createElement('input');
    input.type = 'checkbox';
    input.checked = bbCheckedIds.has(user.id);
    input.addEventListener('change', () => {
      if (input.checked) bbCheckedIds.add(user.id);
      else bbCheckedIds.delete(user.id);
      renderBatchBanMatches(false);
    });
    const text = document.createElement('span');
    const tags = [];
    if (user.online) tags.push('在线');
    if (isSpammer(user)) tags.push(`${user.peakSocialRate || 0}/s·拦${user.chatSpamHits || 0}`);
    else if (isUnplayedUser(user)) tags.push('0击杀');
    if (activeBan(user)) tags.push('已封');
    text.textContent = `${user.name || user.id.slice(0, 10)}${tags.length ? ' [' + tags.join('/') + ']' : ''}`;
    text.title = `${user.name || '未命名'} (${user.id}) · Lv.${user.level} · 峰值 ${user.peakSocialRate || 0}/s · 拦截 ${user.chatSpamHits || 0}`;
    label.append(input, text);
    listEl.append(label);
  }
  if (bbCurrentMatches.length > renderLimit) {
    const note = document.createElement('p');
    note.className = 'muted';
    note.style.gridColumn = '1 / -1';
    note.style.margin = '4px 6px';
    note.textContent = `仅展示前 ${renderLimit} 位，点「全选匹配」可一键勾选全部匹配账号（单次上限 1000 人）。`;
    listEl.append(note);
  }
  updateBatchBanSubmitState();
}

function openBatchBanDialog(initialPreset = '') {
  if (!batchBanDialog) return;
  bbOnlySpam = false;
  bbCheckedIds.clear();
  for (const id of state.selectedUserIds) bbCheckedIds.add(id);
  if ($('bb-query')) $('bb-query').value = '';
  if ($('bb-only-unplayed')) $('bb-only-unplayed').checked = false;
  if ($('bb-only-online')) $('bb-only-online').checked = false;
  if ($('bb-only-unbanned')) $('bb-only-unbanned').checked = true;
  if ($('bb-use-regex')) $('bb-use-regex').checked = false;
  if ($('bb-raw-names')) $('bb-raw-names').value = '';
  if ($('bb-duration')) $('bb-duration').value = 'permanent';
  if ($('bb-note')) $('bb-note').value = '';
  message('bb-status', '');
  if (initialPreset) {
    applyBatchBanPreset(initialPreset);
  } else if (state.selectedUserIds.size === 0 && state.users.some((u) => canBatchSelectUser(u) && isSpammer(u) && !activeBan(u))) {
    applyBatchBanPreset('spam');
  } else {
    renderBatchBanMatches(false);
  }
  batchBanDialog.showModal();
}

function applyBatchBanPreset(preset) {
  bbOnlySpam = false;
  if (preset === 'spam') {
    bbOnlySpam = true;
    if ($('bb-query')) $('bb-query').value = '';
    if ($('bb-only-unplayed')) $('bb-only-unplayed').checked = false;
    if ($('bb-only-online')) $('bb-only-online').checked = false;
    if ($('bb-only-unbanned')) $('bb-only-unbanned').checked = true;
    if ($('bb-use-regex')) $('bb-use-regex').checked = false;
    if ($('bb-note') && !$('bb-note').value) $('bb-note').value = '清理高频刷屏账号';
    renderBatchBanMatches(true);
  } else if (preset === 'unplayed-online') {
    if ($('bb-query')) $('bb-query').value = '';
    if ($('bb-only-unplayed')) $('bb-only-unplayed').checked = true;
    if ($('bb-only-online')) $('bb-only-online').checked = true;
    if ($('bb-only-unbanned')) $('bb-only-unbanned').checked = true;
    if ($('bb-use-regex')) $('bb-use-regex').checked = false;
    if ($('bb-note') && !$('bb-note').value) $('bb-note').value = '清理在线 0 击杀刷屏小号';
    renderBatchBanMatches(true);
  } else if (preset === 'hex-bots') {
    if ($('bb-query')) $('bb-query').value = '^f[0-9a-f]{10}$';
    if ($('bb-only-unplayed')) $('bb-only-unplayed').checked = false;
    if ($('bb-only-online')) $('bb-only-online').checked = false;
    if ($('bb-only-unbanned')) $('bb-only-unbanned').checked = true;
    if ($('bb-use-regex')) $('bb-use-regex').checked = true;
    if ($('bb-note') && !$('bb-note').value) $('bb-note').value = '清理十六进制脚本账号';
    renderBatchBanMatches(true);
  } else if (preset === 'selected') {
    bbCheckedIds.clear();
    for (const id of state.selectedUserIds) bbCheckedIds.add(id);
    if ($('bb-query')) $('bb-query').value = '';
    if ($('bb-only-unplayed')) $('bb-only-unplayed').checked = false;
    if ($('bb-only-online')) $('bb-only-online').checked = false;
    if ($('bb-only-unbanned')) $('bb-only-unbanned').checked = false;
    if ($('bb-use-regex')) $('bb-use-regex').checked = false;
    renderBatchBanMatches(false);
  }
  for (const btn of document.querySelectorAll('[data-bb-preset]')) {
    btn.classList.toggle('active', btn.dataset.bbPreset === preset);
  }
}

$('open-batch-ban')?.addEventListener('click', () => openBatchBanDialog());
$('kick-banned-online')?.addEventListener('click', async () => {
  const btn = $('kick-banned-online');
  if (!window.confirm('确定立即断开所有已被封禁但仍连着标题页的在线连接吗？（不影响正常玩家）')) return;
  btn.disabled = true;
  try {
    const result = await api('server/kick-banned', { method: 'POST', body: '{}' });
    const text = result.kicked > 0
      ? `已踢出 ${result.kicked} 个已封禁的在线连接。`
      : '当前没有需要踢出的已封禁在线连接。';
    message('users-batch-status', text);
    toast(text);
    if (state.view === 'audit') loadAudit();
    await refreshUsers();
  } catch (error) {
    message('users-batch-status', error.message, true);
    toast(error.message, true);
  } finally {
    btn.disabled = false;
  }
});
$('batch-ban-close')?.addEventListener('click', () => batchBanDialog?.close());
$('bb-cancel')?.addEventListener('click', () => batchBanDialog?.close());
batchBanDialog?.addEventListener('click', (event) => {
  if (event.target === batchBanDialog) batchBanDialog.close();
});
for (const btn of document.querySelectorAll('[data-bb-preset]')) {
  btn.addEventListener('click', () => applyBatchBanPreset(btn.dataset.bbPreset));
}
const debouncedBbSearch = debounce(() => {
  if ($('bb-query')?.value.trim()) bbOnlySpam = false;
  renderBatchBanMatches(false);
}, 120);
$('bb-query')?.addEventListener('input', debouncedBbSearch);
for (const id of ['bb-only-unplayed', 'bb-only-online', 'bb-only-unbanned', 'bb-use-regex']) {
  $(id)?.addEventListener('change', () => renderBatchBanMatches(false));
}
$('bb-raw-names')?.addEventListener('input', updateBatchBanSubmitState);
$('bb-duration')?.addEventListener('change', updateBatchBanSubmitState);
$('bb-check-all')?.addEventListener('click', () => {
  for (const user of bbCurrentMatches) {
    if (bbCheckedIds.size >= 1000) break;
    bbCheckedIds.add(user.id);
  }
  renderBatchBanMatches(false);
});
$('bb-uncheck-all')?.addEventListener('click', () => {
  bbCheckedIds.clear();
  renderBatchBanMatches(false);
});
$('bb-submit')?.addEventListener('click', async () => {
  const btn = $('bb-submit');
  const targets = [...new Set([...bbCheckedIds, ...parseBatchBanRawNames()])];
  if (targets.length > 1000) {
    message('bb-status', '单次最多处理 1000 个账号，请分批执行。', true);
    return;
  }
  btn.disabled = true;
  try {
    const result = await executeBatchBan(
      targets,
      $('bb-duration')?.value || 'permanent',
      ($('bb-note')?.value || '').trim(),
      'bb-status',
    );
    if (result) batchBanDialog?.close();
  } finally {
    updateBatchBanSubmitState();
  }
});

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

const defaultCraftChances = Object.freeze([0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.001]);

const defaultGameplayTuning = Object.freeze({
  crownSummonRarity: 6,
  playerRestitution: 0.2,
  playerBaseKick: 60,
  playerPlayerKick: 0,
  bubbleWallBounce: 0.5,
  petalAttractionScale: 1.0,
  petalMaxAttractionFactor: 7.5,
  petalMassMultiplier: 3.0,
  moonMassMultiplier: 16.0,
  heavyMassMultiplier: 12.0,
  mobMassMultiplier: 1.5,
  moundChargeSeconds: 1.0,
  lootRecipientScale: 1.0,
  lootDamageThresholdScale: 1.0,
  uniqueCorruptionLocksSlot: true,
  uniqueCorruptionCancelsBandage: true,
  ultraCorruptionPvpEnabled: false,
  superCorruptionPvpEnabled: false,
  eternalCorruptionPvpEnabled: false,
  uniqueCorruptionPvpEnabled: true,
  corruptionPvpMinLevel: 20,
  corruptionAuraRadius: 1200,
  relicAuraRadius: 2000,
  summonSizeMultiplier: 1.0,
  crownSummonSizeMultiplier: 1.5,
  craftChances: defaultCraftChances,
  spawnExclusionRadius: 500,
  allowSplitSquads: true,
  splitSingleSquadSlot: true,
  dailyStarsMinLevel: 0,
  dailyStarsMaxPerIp: 0,
  maxPlayingPerIp: 0,
});

const gameplayTuningFields = [
  ['gt-crown-rarity', 'crownSummonRarity', 'int'],
  ['gt-summon-size', 'summonSizeMultiplier', 'num'],
  ['gt-crown-summon-size', 'crownSummonSizeMultiplier', 'num'],
  ['gt-player-restitution', 'playerRestitution', 'num'],
  ['gt-player-base-kick', 'playerBaseKick', 'num'],
  ['gt-player-player-kick', 'playerPlayerKick', 'num'],
  ['gt-bubble-wall-bounce', 'bubbleWallBounce', 'num'],
  ['gt-petal-attraction-scale', 'petalAttractionScale', 'num'],
  ['gt-petal-max-factor', 'petalMaxAttractionFactor', 'num'],
  ['gt-petal-mass', 'petalMassMultiplier', 'num'],
  ['gt-moon-mass', 'moonMassMultiplier', 'num'],
  ['gt-heavy-mass', 'heavyMassMultiplier', 'num'],
  ['gt-mob-mass', 'mobMassMultiplier', 'num'],
  ['gt-mound-charge', 'moundChargeSeconds', 'num'],
  ['gt-loot-recipient-scale', 'lootRecipientScale', 'num'],
  ['gt-loot-threshold-scale', 'lootDamageThresholdScale', 'num'],
  ['gt-spawn-exclusion', 'spawnExclusionRadius', 'num'],
  ['gt-allow-split-squads', 'allowSplitSquads', 'bool'],
  ['gt-split-single-slot', 'splitSingleSquadSlot', 'bool'],
  ['gt-daily-stars-min-level', 'dailyStarsMinLevel', 'int'],
  ['gt-daily-stars-max-per-ip', 'dailyStarsMaxPerIp', 'int'],
  ['gt-max-playing-per-ip', 'maxPlayingPerIp', 'int'],
  ['gt-qcorr-locks-slot', 'uniqueCorruptionLocksSlot', 'bool'],
  ['gt-qcorr-cancels-bandage', 'uniqueCorruptionCancelsBandage', 'bool'],
  ['gt-ucorr-pvp', 'ultraCorruptionPvpEnabled', 'bool'],
  ['gt-scorr-pvp', 'superCorruptionPvpEnabled', 'bool'],
  ['gt-etcorr-pvp', 'eternalCorruptionPvpEnabled', 'bool'],
  ['gt-qcorr-pvp', 'uniqueCorruptionPvpEnabled', 'bool'],
  ['gt-corr-min-level', 'corruptionPvpMinLevel', 'int'],
  ['gt-corr-aura-radius', 'corruptionAuraRadius', 'num'],
  ['gt-relic-aura-radius', 'relicAuraRadius', 'num'],
];

function applyGameplayTuningToForm(tuning) {
  const source = { ...defaultGameplayTuning, ...(tuning || {}) };
  for (const [id, key, type] of gameplayTuningFields) {
    const el = $(id);
    if (!el) continue;
    if (type === 'bool') el.checked = Boolean(source[key]);
    else el.value = String(source[key]);
  }
  const chances = Array.isArray(source.craftChances) && source.craftChances.length === 8
    ? source.craftChances
    : defaultCraftChances;
  for (let i = 0; i < 8; ++i) {
    const el = $('gt-craft-' + i);
    if (el) el.value = String(chances[i]);
  }
}

function readGameplayTuningFromForm() {
  const out = {};
  for (const [id, key, type] of gameplayTuningFields) {
    const el = $(id);
    if (!el) continue;
    if (type === 'bool') out[key] = Boolean(el.checked);
    else if (type === 'int') out[key] = Number.parseInt(el.value, 10);
    else out[key] = Number(el.value);
  }
  const craftChances = [];
  for (let i = 0; i < 8; ++i) {
    const el = $('gt-craft-' + i);
    craftChances.push(el ? Number(el.value) : defaultCraftChances[i]);
  }
  out.craftChances = craftChances;
  return out;
}

function sameGameplayTuning(left, right) {
  const a = { ...defaultGameplayTuning, ...(left || {}) };
  const b = { ...defaultGameplayTuning, ...(right || {}) };
  for (const [, key, type] of gameplayTuningFields) {
    if (type === 'bool') {
      if (Boolean(a[key]) !== Boolean(b[key])) return false;
    } else if (Math.abs(Number(a[key]) - Number(b[key])) > 1e-6) {
      return false;
    }
  }
  const ac = Array.isArray(a.craftChances) && a.craftChances.length === 8 ? a.craftChances : defaultCraftChances;
  const bc = Array.isArray(b.craftChances) && b.craftChances.length === 8 ? b.craftChances : defaultCraftChances;
  for (let i = 0; i < 8; ++i) {
    if (Math.abs(Number(ac[i]) - Number(bc[i])) > 1e-6) return false;
  }
  return true;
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
      shopCounts().some((count, i) => count !== normalizeShopRarityCounts(s.shopRarityCounts)[i]) ||
      $('area-per-mob').valueAsNumber !== s.areaPerMob ||
      $('super-spawn-cooldown').valueAsNumber !== s.superSpawnCooldownSeconds ||
      Number($('initial-level').value) !== s.initialLevel ||
      Number($('squad-level-limit').value) !== s.squadLevelLimit ||
      $('forge-min-seconds').valueAsNumber !== s.forgeMinSeconds ||
      $('forge-max-seconds').valueAsNumber !== s.forgeMaxSeconds ||
      !sameGameplayTuning(readGameplayTuningFromForm(), s.gameplayTuning) ||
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

/* ==================== CATALOG DISAMBIGUATION & SORTING ==================== */
const PETAL_DISPLAY_OVERRIDES = {
  antennae: 'Antennae',
  mecha_antennae: 'Mecha Antennae',
  bubble: 'Bubble',
  magic_bubble: 'Magic Bubble',
  cactus: 'Cactus',
  magic_cactus: 'Magic Cactus',
  cotton: 'Cotton',
  magic_cotton: 'Magic Cotton',
  pharaoh_crown: "Pharaoh's Crown",
  champion_crown: "Champion's Crown",
  beetle_egg: 'Beetle Egg',
  ant_egg: 'Ant Egg',
  leaf: 'Leaf',
  magic_leaf: 'Magic Leaf',
  golden_leaf: 'Golden Leaf',
  dead_leaf: 'Dead Leaf',
  missile: 'Missile',
  magic_missile: 'Magic Missile',
  mecha_missile: 'Mecha Missile',
  stick: 'Stick',
  magic_stick: 'Magic Stick',
  stinger: 'Stinger',
  blood_stinger: 'Blood Stinger',
  magic_stinger: 'Magic Stinger',
  web: 'Web',
  electric_web: 'Electric Web',
};

const MOB_DISPLAY_OVERRIDES = {
  beetle: 'Beetle',
  beetle_hel: 'Hel Beetle',
  beetle_nazar: 'Nazar Beetle',
  beetle_mummy: 'Mummy Beetle',
  beetle_pharaoh: 'Pharaoh Beetle',
  centipede: 'Centipede',
  centipede_evil: 'Evil Centipede',
  centipede_desert: 'Desert Centipede',
  centipede_hel: 'Hel Centipede',
  crab: 'Crab',
  crab_mecha: 'Mecha Crab',
  firefly: 'Firefly',
  firefly_magic: 'Magic Firefly',
  ladybug: 'Ladybug',
  ladybug_dark: 'Dark Ladybug',
  ladybug_shiny: 'Shiny Ladybug',
  leafbug: 'Leafbug',
  leafbug_shiny: 'Shiny Leafbug',
  ant_soldier: 'Soldier Ant',
  ant_soldier_diver: 'Diver Soldier Ant',
  spider: 'Spider',
  spider_hel: 'Hel Spider',
  spider_mecha: 'Mecha Spider',
  wasp: 'Wasp',
  wasp_hel: 'Hel Wasp',
  wasp_mecha: 'Mecha Wasp',
};

function normalizeCatalogPetal(petal) {
  const rawName = petal.rawName || petal.name || `#${petal.type}`;
  const sid = petal.sid || '';
  const name = (sid && PETAL_DISPLAY_OVERRIDES[sid]) || rawName;
  return { ...petal, rawName, name };
}

function normalizeCatalogMob(mob) {
  const rawName = mob.rawName || mob.name || `#${mob.type}`;
  const sid = mob.sid || '';
  const name = (sid && MOB_DISPLAY_OVERRIDES[sid]) || rawName;
  return { ...mob, rawName, name };
}

function compareByDisplayName(a, b) {
  const cmp = (a.name || '').localeCompare(b.name || '', 'en', { sensitivity: 'base' });
  return cmp !== 0 ? cmp : (a.type || 0) - (b.type || 0);
}

function matchesCatalogQuery(entry, query) {
  if (!query) return true;
  const clean = query.replace(/^#/, '');
  return (
    (entry.name || '').toLowerCase().includes(query) ||
    (entry.rawName || '').toLowerCase().includes(query) ||
    (entry.sid || '').toLowerCase().includes(query) ||
    String(entry.type) === clean
  );
}

/* ==================== SPAWN EDITOR ==================== */
const spawnEditor = createSpawnEditor({
  api,
  message: (text, error = false) => message('spawn-status', text, error),
  zoneMessage: (text, error = false) => message('spawn-zones-status', text, error),
  toast,
  getMobs: () => state.mobs,
  getPetals: () => state.catalog,
  choose: () => openItemPicker('spawn'),
  chooseZoneMob: (excludeSids, onSelect) => openItemPicker('zone-mob', { excludeSids, onSelect }),
  chooseCustomPetal: (initial, onSelect) => openItemPicker('custom-petal', { initial, onSelect }),
  onAuditChanged: () => {
    if (state.view === 'audit') loadAudit();
  },
  onSettingsChanged: () => {
    if (state.settings) loadSettings();
  },
});

/* ==================== ITEM / MOB PICKER ==================== */
const rarityColors = [
  '#7eef6d', '#ffe65d', '#4d52e3', '#861fde', '#de1f1f',
  '#1fdbde', '#ff2b75', '#2bffa3', '#eeeeee', '#555555',
];
let picker = null;
function pickerIsMob() {
  return picker?.kind === 'spawn' || picker?.kind === 'zone-mob';
}
function pickerCatalog() {
  if (picker?.kind === 'zone-mob') {
    const exclude = picker.excludeSids;
    return exclude ? state.mobs.filter((m) => m.sid && !exclude.has(m.sid)) : state.mobs;
  }
  return pickerIsMob() ? state.mobs : state.catalog;
}
function pickerSupportsRarity(item, rarity) {
  if (picker?.kind === 'zone-mob') return true;
  if (picker?.kind === 'custom-petal') return rarity >= 0 && rarity <= 9;
  return item.rarities.includes(rarity);
}
function paintPickerSelection() {
  const catalog = pickerCatalog();
  const definition = catalog.find((item) => item.type === picker.item.type);
  const count = Number($('item-count').value);
  const isZoneMob = picker.kind === 'zone-mob';
  const previewRarity = isZoneMob
    ? (definition?.rarities?.includes(4) ? 4 : (definition?.rarities?.[0] ?? 0))
    : picker.item.rarity;
  const item = {
    type: picker.item.type,
    rarity: previewRarity,
    count: isZoneMob || picker.kind === 'settings' ? 1 : (Number.isInteger(count) && count > 0 ? count : 1),
  };
  $('item-preview').replaceChildren(
    definition
      ? gameIcon(pickerIsMob() ? 'mobs' : 'petals', item, definition, { interactive: false })
      : document.createElement('span'),
  );
  $('item-name').textContent = isZoneMob
    ? (definition ? `${definition.name} (${definition.sid})` : '未选择怪物')
    : `${rarities[item.rarity]} ${definition?.name || '#' + item.type}`;
  $('item-save').disabled = !definition || !pickerSupportsRarity(definition, item.rarity);
  const uniqueNote = $('item-unique-note');
  if (uniqueNote) {
    uniqueNote.hidden = pickerIsMob() || picker.kind === 'custom-petal' || item.rarity !== 9;
  }
}
function buildPickerRarities() {
  const isZoneMob = picker.kind === 'zone-mob';
  $('item-rarities').hidden = isZoneMob;
  if (isZoneMob) {
    $('item-rarities').replaceChildren();
    return;
  }
  const allowAll = picker.kind === 'custom-petal';
  $('item-rarities').replaceChildren(
    ...rarities.map((name, rarity) => {
      const button = document.createElement('button');
      button.type = 'button';
      button.textContent = name;
      button.dataset.rarity = String(rarity);
      button.style.setProperty('--rarity-color', rarityColors[rarity]);
      button.setAttribute('aria-pressed', String(picker.item.rarity === rarity));
      button.disabled = !allowAll && !pickerCatalog().some((item) => item.rarities.includes(rarity));
      button.addEventListener('click', () => {
        picker.item.rarity = rarity;
        if (!allowAll && !pickerCatalog().find((item) => item.type === picker.item.type && item.rarities.includes(rarity))) {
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
  const isZoneMob = picker.kind === 'zone-mob';
  const group = pickerIsMob() ? 'mobs' : 'petals';
  const available = pickerCatalog().filter(
    (item) => pickerSupportsRarity(item, picker.item.rarity) && matchesCatalogQuery(item, query),
  );
  $('item-catalog').replaceChildren(
    ...available.map((definition) => {
      const tileRarity = isZoneMob
        ? (definition.rarities?.includes(4) ? 4 : (definition.rarities?.[0] ?? 0))
        : picker.item.rarity;
      const item = { type: definition.type, rarity: tileRarity, count: 1 };
      const tile = document.createElement('button');
      tile.type = 'button';
      tile.className = 'item-picker-tile';
      tile.dataset.type = String(definition.type);
      tile.setAttribute('aria-pressed', String(definition.type === picker.item.type));
      tile.title = `${isZoneMob ? '' : rarities[tileRarity] + ' '}${definition.name} (${definition.sid || '#' + definition.type})`;

      const iconWrap = document.createElement('span');
      iconWrap.className = 'item-picker-tile-icon';
      iconWrap.append(gameIcon(group, item, definition, { interactive: false }));

      const caption = document.createElement('span');
      caption.className = 'item-picker-caption';
      caption.textContent = definition.name;

      tile.append(iconWrap, caption);
      tile.addEventListener('click', () => {
        picker.item.type = definition.type;
        for (const button of $('item-catalog').children) {
          button.setAttribute('aria-pressed', String(Number(button.dataset.type) === definition.type));
        }
        paintPickerSelection();
      });
      if (isZoneMob) {
        tile.addEventListener('dblclick', () => {
          picker.item.type = definition.type;
          paintPickerSelection();
          if (!$('item-save').disabled) $('item-form').requestSubmit();
        });
      }
      return tile;
    }),
  );
  $('item-empty').hidden = available.length > 0;
  paintPickerSelection();
}
function openItemPicker(kind, indexOrOpts = null) {
  const isZoneMob = kind === 'zone-mob';
  const isCustomPetal = kind === 'custom-petal';
  const mob = kind === 'spawn' || isZoneMob;
  const opts = (isZoneMob || isCustomPetal) && indexOrOpts && typeof indexOrOpts === 'object' ? indexOrOpts : null;
  const index = opts ? null : indexOrOpts;
  const excludeSids = isZoneMob && opts?.excludeSids ? new Set(opts.excludeSids) : null;
  const catalog = isZoneMob
    ? state.mobs.filter((m) => m.sid && (!excludeSids || !excludeSids.has(m.sid)))
    : mob
      ? state.mobs
      : state.catalog;
  const previous = isCustomPetal
    ? opts?.initial
    : kind === 'spawn'
      ? spawnEditor.item
      : isZoneMob
        ? null
        : state.inventories[kind][index];
  const first = catalog[0];
  if (!first) {
    if (isZoneMob) toast('所有怪物都已在此刷怪区列表中。');
    return;
  }
  picker = {
    kind,
    index,
    excludeSids,
    onSelect: opts?.onSelect || null,
    item: { ...(previous || { type: first.type, rarity: first.rarities?.[0] ?? 0, count: 1 }) },
  };
  $('item-dialog-title').textContent = isZoneMob
    ? '添加怪物到刷怪区'
    : kind === 'spawn'
      ? '选择怪物'
      : isCustomPetal
        ? '选择转换机配方花瓣'
        : index === null
          ? '添加花瓣'
          : '编辑花瓣';
  $('item-close').setAttribute('aria-label', mob ? '关闭怪物选择' : '关闭花瓣选择');
  $('item-search').placeholder = mob
    ? '搜索怪物名称、变体或 ID（如 Ladybug / Shiny / #3）'
    : '搜索花瓣名称、变体或 ID（如 Leaf / Golden / #22）';
  $('item-search').value = '';
  const hideCount = kind === 'settings' || isZoneMob;
  $('item-count').value = String(picker.item.count ?? 1);
  $('item-count').disabled = hideCount;
  $('item-count-label').hidden = $('item-count').hidden = hideCount;
  if ($('item-quick-counts')) $('item-quick-counts').hidden = hideCount;
  $('item-count').min = mob || kind === 'broadcast' || isCustomPetal ? '1' : '0';
  $('item-count').max = kind === 'spawn'
    ? String(spawnEditor.maxCount)
    : isCustomPetal
      ? '10000000'
      : '4294967295';
  $('item-remove').hidden = mob || isCustomPetal || index === null;
  $('item-save').textContent = isZoneMob || (index === null && !mob && !isCustomPetal) ? '添加' : '应用';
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
  if (picker.kind === 'zone-mob') {
    const def = pickerCatalog().find((m) => m.type === picker.item.type);
    const cb = picker.onSelect;
    $('item-dialog').close();
    if (def && cb) cb(def);
    return;
  }
  const item = { ...picker.item, count: picker.kind === 'settings' ? 1 : Number($('item-count').value) };
  if (picker.kind === 'custom-petal') {
    const cb = picker.onSelect;
    $('item-dialog').close();
    if (cb) cb(item);
    return;
  }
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
    renderUsers(false);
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
  renderUsers(false);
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
    renderUsers(false);
  }
}
$('release-hel-only')?.addEventListener('click', () => releaseHel(false));
$('release-hel-garden')?.addEventListener('click', () => releaseHel(true));

const defaultTeleportMaps = [
  'garden',
  'desert',
  'ocean',
  'jungle',
  'ant_hell',
  'sewers',
  'pyramid',
  'factory',
  'hel',
  'training_grounds',
];

function populateUserTeleportMaps(mapIds = defaultTeleportMaps) {
  const select = $('user-op-map');
  if (!select) return;
  const previous = select.value;
  select.replaceChildren();
  for (const id of mapIds) {
    const option = document.createElement('option');
    option.value = id;
    option.textContent = `${mapName(id)} (${id})`;
    select.append(option);
  }
  if (previous && mapIds.includes(previous)) select.value = previous;
}
populateUserTeleportMaps();

function renderUserOps() {
  const user = state.user;
  if (!user || !$('user-ops-panel')) return;
  const isSelf = Boolean(state.selfId && user.id === state.selfId);
  const online = Boolean(user.online);
  const ipTag = user.ip ? ` · IP ${user.ip}` : '';
  $('user-ops-hint').textContent = isSelf
    ? `当前账号（自己）${ipTag}`
    : online
      ? `在线 · ${user.map ? mapName(user.map) : '大厅'}${ipTag}`
      : '离线（仅账号级操作可用）';
  $('user-op-heal').disabled = state.saving || !online;
  $('user-op-kill').disabled = state.saving || !online;
  $('user-op-kick').disabled = state.saving || !online || isSelf;
  $('user-op-map').disabled = state.saving || !online;
  $('user-op-teleport').disabled = state.saving || !online;
  $('user-op-reset-talents').disabled = state.saving;
  if ($('user-op-reset-skin')) $('user-op-reset-skin').disabled = state.saving;
  if ($('user-op-lookup-ip')) $('user-op-lookup-ip').disabled = state.saving;
  if ($('user-op-activity')) $('user-op-activity').disabled = state.saving;
  if ($('user-op-snapshots')) $('user-op-snapshots').disabled = state.saving;
  const toggleAdmin = $('user-op-toggle-admin');
  toggleAdmin.textContent = user.isAdmin ? '撤销管理员' : '设为管理员';
  toggleAdmin.classList.toggle('danger', Boolean(user.isAdmin));
  toggleAdmin.disabled = state.saving || (isSelf && Boolean(user.isAdmin));
  toggleAdmin.title = isSelf && user.isAdmin ? '不能撤销自己的管理员权限' : '';
}

async function runUserOp(route, options, confirmText, successFormatter) {
  const user = state.user;
  if (!user || state.saving) return;
  if (confirmText && !window.confirm(confirmText)) return;
  state.saving = true;
  renderUserOps();
  message('user-ops-status', '');
  try {
    const result = await api(`users/${user.id}/${route}`, options);
    const note = successFormatter(result, user);
    message('user-ops-status', note);
    toast(note);
    await refreshUsers();
    if (state.user?.id === user.id) {
      const refreshed = await api('users/' + user.id);
      state.user = { ...state.user, ...refreshed };
      $('editor-meta').textContent =
        `${state.user.online ? '在线' : '离线'} · ${state.user.map ? mapName(state.user.map) : '无地图'} · ${state.user.guild?.name || '无公会'}`;
      renderBan();
      renderHel();
    }
  } catch (error) {
    message('user-ops-status', error.message, true);
  } finally {
    state.saving = false;
    renderUserOps();
    renderUsers(false);
  }
}

$('user-op-heal')?.addEventListener('click', () =>
  runUserOp('heal', { method: 'POST', body: '{}' }, '', (r) => `已恢复满血 / 复活（#${r.auditId}）。`),
);
$('user-op-kill')?.addEventListener('click', () =>
  runUserOp(
    'kill',
    { method: 'POST', body: '{}' },
    `确定强制击杀在线玩家 ${state.user?.name || state.user?.id} 吗？`,
    (r) => `已击杀该玩家（#${r.auditId}）。`,
  ),
);
$('user-op-kick')?.addEventListener('click', () => {
  const user = state.user;
  if (!user) return;
  const reason = window.prompt(`踢出在线玩家 ${user.name || user.id} 的原因（可留空）：`, '');
  if (reason === null) return;
  runUserOp(
    'kick',
    { method: 'POST', body: JSON.stringify({ reason: reason.trim() }) },
    '',
    (r) => `已踢出玩家，断开 ${r.kicked} 个连接（#${r.auditId}）。`,
  );
});
$('user-op-teleport')?.addEventListener('click', () => {
  const map = $('user-op-map')?.value;
  if (!map) return;
  runUserOp(
    'teleport',
    { method: 'POST', body: JSON.stringify({ map }) },
    '',
    (r) => `已传送至 ${mapName(r.map)}（#${r.auditId}）。`,
  );
});
$('user-op-reset-talents')?.addEventListener('click', () =>
  runUserOp(
    'reset-talents',
    { method: 'POST', body: '{}' },
    `确定重置 ${state.user?.name || state.user?.id} 的全部天赋点吗？（支持在操作记录中撤销）`,
    (r) => `已重置玩家天赋（#${r.auditId}，可在操作记录中撤销）。`,
  ),
);
$('user-op-reset-skin')?.addEventListener('click', async () => {
  const user = state.user;
  if (!user || state.saving) return;
  if (!window.confirm(`确定重置 ${user.name || user.id} 的自定义皮肤吗？（含离线及所有地图残留）`)) {
    return;
  }
  state.saving = true;
  renderUserOps();
  message('user-ops-status', '');
  try {
    const r = await api('skins/reset', {
      method: 'POST',
      body: JSON.stringify({ userId: user.id }),
    });
    const note = r.cleared > 0
      ? `已重置皮肤，清除 ${r.cleared} 条地图记录（覆盖 ${r.worlds} 张地图，#${r.auditId}）。`
      : `已扫描全部 ${r.worlds} 张地图，该玩家当前无自定义皮肤记录（#${r.auditId}）。`;
    message('user-ops-status', note);
    toast(note);
  } catch (error) {
    message('user-ops-status', error.message, true);
  } finally {
    state.saving = false;
    renderUserOps();
  }
});
$('user-op-lookup-ip')?.addEventListener('click', () => {
  const user = state.user;
  if (!user) return;
  openMultiIpDialog(user.ip || user.name || user.id);
});
$('user-op-toggle-admin')?.addEventListener('click', () => {
  const user = state.user;
  if (!user) return;
  const nextAdmin = !user.isAdmin;
  runUserOp(
    'admin',
    { method: 'PATCH', body: JSON.stringify({ isAdmin: nextAdmin }) },
    nextAdmin
      ? `确定授予 ${user.name || user.id} 管理员权限吗？`
      : `确定撤销 ${user.name || user.id} 的管理员权限吗？`,
    (r) => `${r.isAdmin ? '已授予' : '已撤销'}管理员权限（#${r.auditId}）。`,
  );
});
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
  renderUsers(false);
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
    renderUsers(false);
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

function generateStrongPassword(length = 12) {
  const alphabet = 'ABCDEFGHJKLMNPQRSTUVWXYZabcdefghijkmnopqrstuvwxyz23456789';
  const bytes = new Uint8Array(length);
  if (window.crypto?.getRandomValues) {
    window.crypto.getRandomValues(bytes);
  } else {
    for (let i = 0; i < length; ++i) bytes[i] = Math.floor(Math.random() * 256);
  }
  let out = '';
  for (let i = 0; i < length; ++i) out += alphabet[bytes[i] % alphabet.length];
  return out;
}

function renderPasswordResetPanel(resetInputs = false) {
  const form = $('password-reset-form');
  const fields = $('password-reset-fields');
  if (!form || !fields) return;
  const user = state.user;
  const isSelf = Boolean(user && state.selfId && user.id === state.selfId);
  const passkeys = Math.max(0, Number(user?.passkeyCount) || 0);
  const hasPw = Boolean(user?.hasPassword);
  const pill = $('password-auth-pill');
  if (pill) {
    if (!user) {
      pill.textContent = '';
      pill.classList.remove('has-passkey', 'no-password');
    } else {
      const pwText = hasPw ? '已设密码' : '未设密码(游客)';
      const pkText = passkeys > 0 ? `Passkey ×${passkeys}` : '无 Passkey';
      const rotText = user.tokenRotated ? ' · 曾改密/轮换 Token' : '';
      pill.textContent = `${pwText} · ${pkText}${rotText}`;
      pill.classList.toggle('has-passkey', passkeys > 0);
      pill.classList.toggle('no-password', !hasPw);
      pill.title =
        passkeys > 0
          ? '该账号已绑定 Passkey；若疑似被盗号，请保持勾选「同时清除 Passkey」以防盗号者回登。'
          : '该账号当前未绑定 Passkey。';
    }
  }
  const hint = $('password-reset-hint');
  if (hint) {
    hint.textContent = isSelf
      ? '当前为自己账号，不能在管理页强制改密；请前往 /register 页面自助重设密码。'
      : '强制改密会立即轮换登录 Token 并踢出该账号所有在线会话；审计记录不保存明文密码。';
  }
  fields.disabled = state.saving || !user || isSelf;
  if (resetInputs) {
    const input = $('admin-reset-password');
    if (input) {
      input.value = '';
      input.type = 'password';
    }
    const toggle = $('admin-reset-pw-toggle');
    if (toggle) {
      toggle.textContent = '显示';
      toggle.setAttribute('aria-pressed', 'false');
    }
    if ($('admin-reset-pw-note')) $('admin-reset-pw-note').value = '';
    if ($('admin-reset-clear-passkeys')) $('admin-reset-clear-passkeys').checked = true;
    if ($('admin-reset-pw-result')) $('admin-reset-pw-result').hidden = true;
    if ($('admin-reset-pw-output')) $('admin-reset-pw-output').textContent = '';
    message('password-reset-status', '');
  }
}

$('admin-reset-pw-toggle')?.addEventListener('click', (event) => {
  const input = $('admin-reset-password');
  if (!input) return;
  const shown = input.type === 'password';
  input.type = shown ? 'text' : 'password';
  event.currentTarget.textContent = shown ? '隐藏' : '显示';
  event.currentTarget.setAttribute('aria-pressed', String(shown));
});

$('admin-reset-pw-gen')?.addEventListener('click', () => {
  const input = $('admin-reset-password');
  if (!input) return;
  input.value = generateStrongPassword(12);
  input.type = 'text';
  const toggle = $('admin-reset-pw-toggle');
  if (toggle) {
    toggle.textContent = '隐藏';
    toggle.setAttribute('aria-pressed', 'true');
  }
  input.focus();
  input.select();
  message('password-reset-status', '');
});

$('admin-reset-pw-copy')?.addEventListener('click', async () => {
  const val = $('admin-reset-password')?.value || '';
  if (!val) {
    toast('请先输入或随机生成新密码');
    return;
  }
  try {
    await navigator.clipboard.writeText(val);
    toast('已复制新密码');
  } catch {
    toast('复制失败，请手动选中复制');
  }
});

$('admin-reset-pw-copy-out')?.addEventListener('click', async () => {
  const val = $('admin-reset-pw-output')?.textContent || '';
  if (!val) return;
  try {
    await navigator.clipboard.writeText(val);
    toast('已复制生效密码');
  } catch {
    toast('复制失败，请手动选中复制');
  }
});

$('admin-reset-pw-dismiss')?.addEventListener('click', () => {
  if ($('admin-reset-pw-result')) $('admin-reset-pw-result').hidden = true;
  if ($('admin-reset-pw-output')) $('admin-reset-pw-output').textContent = '';
});

$('password-reset-form')?.addEventListener('submit', async (event) => {
  event.preventDefault();
  const user = state.user;
  if (!user || state.saving) return;
  const password = $('admin-reset-password')?.value || '';
  const byteLen = new TextEncoder().encode(password).length;
  if (byteLen < 8 || byteLen > 128 || password.includes('\0')) {
    message('password-reset-status', errors['invalid-password'], true);
    return;
  }
  const clearPasskeys = Boolean($('admin-reset-clear-passkeys')?.checked);
  const note = ($('admin-reset-pw-note')?.value || '').trim();
  const targetLabel = user.name || user.id.slice(0, 12);
  const confirmMsg =
    `确定强制重设 ${targetLabel} 的密码吗？\n\n` +
    `• 原密码和旧登录 Token 会立即失效\n` +
    `• 当前在线连接会立即被踢下线\n` +
    (clearPasskeys ? '• 该账号已绑定的 Passkey 将被一并清除\n' : '• 保留该账号已绑定的 Passkey\n') +
    `• 审计日志不记录明文密码，请妥善将新密码发给玩家本人`;
  if (!window.confirm(confirmMsg)) return;

  state.saving = true;
  renderPasswordResetPanel(false);
  renderUserOps();
  if ($('ban-fields')) $('ban-fields').disabled = true;
  if ($('user-fields')) $('user-fields').disabled = true;
  if ($('close-editor')) $('close-editor').disabled = true;
  message('password-reset-status', '');
  try {
    const body = { password, clearPasskeys };
    if (note) body.note = note;
    const result = await api(`users/${user.id}/reset-password`, {
      method: 'POST',
      body: JSON.stringify(body),
    });
    const parts = [
      '已强制改密并轮换 Token',
      result.kicked > 0 ? `踢出 ${result.kicked} 个在线连接` : '目标当前离线',
      clearPasskeys
        ? result.clearedPasskeys > 0
          ? `清除 ${result.clearedPasskeys} 个 Passkey`
          : '无绑定 Passkey'
        : '保留原 Passkey',
      `#${result.auditId}`,
    ];
    const summary = parts.join(' · ') + '。';
    message('password-reset-status', summary);
    toast(summary);
    if ($('admin-reset-pw-output')) $('admin-reset-pw-output').textContent = password;
    if ($('admin-reset-pw-result')) $('admin-reset-pw-result').hidden = false;
    if ($('admin-reset-password')) $('admin-reset-password').value = '';
    if ($('admin-reset-pw-note')) $('admin-reset-pw-note').value = '';
    await refreshUsers();
    if (state.user?.id === user.id) {
      const refreshed = await api('users/' + user.id);
      state.user = { ...state.user, ...refreshed };
      $('editor-meta').textContent =
        `${state.user.online ? '在线' : '离线'} · ${state.user.map ? mapName(state.user.map) : '无地图'} · ${state.user.guild?.name || '无公会'}`;
      renderBan();
      renderHel();
    }
  } catch (error) {
    message('password-reset-status', error.message, true);
  } finally {
    state.saving = false;
    if ($('ban-fields')) $('ban-fields').disabled = false;
    if ($('user-fields')) $('user-fields').disabled = false;
    if ($('close-editor')) $('close-editor').disabled = false;
    renderPasswordResetPanel(false);
    renderUserOps();
    renderUsers(false);
  }
});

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
  message('user-ops-status', '');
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
    renderUserOps();
    renderPasswordResetPanel(switching);
    loadUserSnapshots(user.id);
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
    renderUsers(false);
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
for (const btn of document.querySelectorAll('[data-user-level-op]')) {
  btn.addEventListener('click', () => {
    const op = btn.dataset.userLevelOp || '';
    const cur = Math.max(1, Number($('level').value) || 1);
    let next = cur;
    if (op.startsWith('set:')) next = Number(op.slice(4));
    else if (op === 'half') next = Math.max(1, Math.round(cur / 2));
    else if (op.startsWith('delta:')) next = cur + Number(op.slice(6));
    next = Math.max(1, Math.min(state.maxLevel, Math.round(next)));
    $('level').value = String(next);
    dirty('user');
  });
}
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
    renderUsers(false);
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

const shopCountIds = [
  'shop-common-count',
  'shop-unusual-count',
  'shop-rare-count',
  'shop-epic-count',
  'shop-legendary-count',
  'shop-mythic-count',
  'shop-ultra-count',
  'shop-super-count',
  'shop-eternal-count',
  'shop-unique-count',
];
function normalizeShopRarityCounts(counts) {
  if (Array.isArray(counts) && counts.length === 10) return counts.map((n) => Number(n) || 0);
  if (Array.isArray(counts) && counts.length === 4) {
    return [0, 0, 0, 0, ...counts.map((n) => Number(n) || 0), 0, 0];
  }
  return [0, 0, 0, 0, 0, 0, 2, 8, 0, 0];
}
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

function baseTalentPoints(level) {
  const lv = Math.max(1, Math.floor(Number(level) || 1));
  return lv - 1 + Math.floor(lv / 5) + 8 * Math.floor(lv / 10);
}

function updateProgressionPreview() {
  const el = $('progression-preview');
  const cap = Math.max(1, Math.min(320, Math.floor(Number($('level-cap')?.value) || 200)));
  const mult = Math.max(1, Math.min(1000, Math.floor(Number($('tp-multiplier')?.value) || 1)));
  if (el) {
    const tp100 = baseTalentPoints(Math.min(100, cap)) * mult;
    const tpCap = baseTalentPoints(cap) * mult;
    el.textContent = `天赋点预览：100 级 = ${tp100.toLocaleString('zh-CN')} TP · 上限 ${cap} 级 = ${tpCap.toLocaleString('zh-CN')} TP（原版 200 级 ×1 为 399 TP）`;
  }
  const badge = $('blvl-current-progression');
  if (badge) {
    badge.textContent = `当前上限 Lv.${cap} · 天赋 ×${mult}`;
  }
}

function pulseHighlight(el) {
  if (!el) return;
  el.classList.remove('pulse-highlight');
  void el.offsetWidth;
  el.classList.add('pulse-highlight');
  setTimeout(() => el.classList.remove('pulse-highlight'), 1600);
}

function applyMaxLevelBounds(cap) {
  if (!Number.isInteger(cap) || cap < 1) return;
  state.maxLevel = cap;
  if ($('level')) $('level').max = String(cap);
  if ($('bulk-level')) $('bulk-level').max = String(cap);
  if ($('initial-level')) $('initial-level').max = String(cap);
  if ($('squad-level-limit')) $('squad-level-limit').max = String(Math.max(0, cap - 1));
}

async function loadSettings() {
  $('settings-fields').disabled = true;
  if ($('shop-rules-fields')) $('shop-rules-fields').disabled = true;
  try {
    state.settings = await api('settings');
    $('allow-guests').checked = state.settings.allowGuests;
    $('cancel-mark-confinement').checked = state.settings.cancelMarkConfinement;
    $('base-drop-multiplier').value = state.settings.baseDropMultiplier;
    if (Number.isInteger(state.settings.levelCap)) {
      applyMaxLevelBounds(state.settings.levelCap);
      if ($('level-cap')) $('level-cap').value = String(state.settings.levelCap);
    }
    if (Number.isInteger(state.settings.tpMultiplier) && $('tp-multiplier')) {
      $('tp-multiplier').value = String(state.settings.tpMultiplier);
    }
    updateProgressionPreview();
    renderSuperCooldowns(state.settings);
    renderSpawnAreas(state.settings);
    $('initial-level').value = state.settings.initialLevel;
    $('daily-login-stars').value = state.settings.dailyLoginStars;
    const shopRarityCounts = normalizeShopRarityCounts(state.settings.shopRarityCounts);
    shopCountIds.forEach((id, i) => { $(id).value = shopRarityCounts[i]; });
    $('shop-refresh-seconds').value = state.settings.shopRefreshSeconds;
    updateShopCountTotal();
    $('squad-level-limit').value = state.settings.squadLevelLimit;
    $('forge-min-seconds').value = state.settings.forgeMinSeconds;
    $('forge-max-seconds').value = state.settings.forgeMaxSeconds;
    applyGameplayTuningToForm(state.settings.gameplayTuning);
    renderUniqueCooldowns(state.settings);
    renderInventory('settings', state.settings.bugRewardPool);
    $('settings-dirty').textContent = '';
    if ($('shop-rules-dirty')) $('shop-rules-dirty').textContent = '';
    state.syncedAt.settings = '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
    updateRefresh();
    message('settings-status', '');
    message('shop-rules-status', '');
    if (!state.shopLive) loadShopLive();
    return true;
  } catch (error) {
    message('settings-status', error.message, true);
    message('shop-rules-status', error.message, true);
    return false;
  } finally {
    $('settings-fields').disabled = false;
    if ($('shop-rules-fields')) $('shop-rules-fields').disabled = false;
  }
}

async function refreshUsers() {
  if (state.loading) return;
  state.loading = true;
  updateRefresh();
  try {
    const result = await api('users');
    state.users = result.users;
    indexUsers(state.users);
    renderUsers(true);
    state.syncedAt.users = '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
    if (state.view === 'broadcast') {
      updateBroadcastSummary();
      updateBatchLevelSummary();
    }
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
  const shop = state.view === 'shop';
  const settings = state.view === 'settings';
  const audit = state.view === 'audit';
  const activity = state.view === 'activity';
  const ops = state.view === 'ops';
  const label = performance ? '刷新性能数据'
    : spawn ? '刷新地图'
      : shop ? '刷新商店数据'
        : settings ? '刷新全局设置'
          : ops ? '刷新运维状态'
            : audit ? '刷新操作记录'
              : activity ? '刷新玩家日志' : '刷新用户列表';
  $('refresh').disabled = performance ? state.performanceLoading
    : spawn ? spawnEditor.loading
      : ops ? state.opsLoading
        : audit ? state.auditLoading
          : activity ? activityState.loading : state.loading;
  $('refresh').title = label;
  $('refresh').setAttribute('aria-label', label);
  $('sync-time').textContent = spawn
    ? ''
    : state.syncedAt[performance ? 'performance' : shop ? 'shop' : settings ? 'settings' : ops ? 'ops' : audit ? 'audit' : activity ? 'activity' : 'users'];
}

/* ==================== PERFORMANCE & TREND CHART ==================== */
const perfHistory = [];
const netHistory = [];

function metric(value, suffix = '', digits = 1) {
  return Number.isFinite(value) ? value.toFixed(digits) + suffix : '—';
}

function drawNetworkChart() {
  const canvas = $('network-chart');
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
  const padL = 52;
  const padR = 44;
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

  if (!netHistory.length) {
    ctx.fillStyle = muted;
    ctx.font = '12px system-ui, sans-serif';
    ctx.textAlign = 'center';
    ctx.fillText('正在采集网络与带宽样本…', w / 2, h / 2);
    return;
  }

  const peakMbps = Math.max(
    1,
    ...netHistory.map((p) => Math.max(p.publicTx || 0, p.wsTotal || 0, p.worldDelta || 0)),
  );
  const maxMbps = peakMbps <= 10 ? Math.ceil(peakMbps * 1.25) : Math.ceil((peakMbps * 1.15) / 10) * 10;
  const peakRetrans = Math.max(0, ...netHistory.map((p) => p.retransPct || 0));
  const maxRetrans = Math.max(2, Math.ceil(peakRetrans * 1.25));

  const yMbps = (v) => padT + plotH - (Math.min(maxMbps, Math.max(0, v)) / maxMbps) * plotH;
  const yRetrans = (pct) => padT + plotH - (Math.min(maxRetrans, Math.max(0, pct)) / maxRetrans) * plotH;
  const xAt = (i) =>
    netHistory.length <= 1 ? padL + plotW : padL + (plotW * i) / (netHistory.length - 1);

  ctx.fillStyle = muted;
  ctx.font = '10px ui-monospace, monospace';
  ctx.textAlign = 'right';
  ctx.fillText(`${maxMbps}M`, padL - 5, padT + 8);
  ctx.fillText(`${Math.round(maxMbps / 2)}M`, padL - 5, padT + plotH / 2 + 3);
  ctx.fillText('0M', padL - 5, padT + plotH + 3);
  ctx.textAlign = 'left';
  ctx.fillText(`${maxRetrans}%`, w - padR + 5, padT + 8);
  ctx.fillText('0%', w - padR + 5, padT + plotH + 3);

  const plotLine = (selector, yFn, color, dashed = false) => {
    ctx.save();
    if (dashed) ctx.setLineDash([4, 3]);
    ctx.beginPath();
    let started = false;
    for (let i = 0; i < netHistory.length; ++i) {
      const value = selector(netHistory[i]);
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
    if (started) {
      ctx.strokeStyle = color;
      ctx.lineWidth = 2;
      ctx.stroke();
    }
    ctx.restore();
  };

  plotLine((p) => p.retransPct, yRetrans, '#c0353a', true);
  plotLine((p) => p.worldDelta, yMbps, '#805ad5');
  plotLine((p) => p.wsTotal, yMbps, '#3182ce');
  plotLine((p) => p.publicTx, yMbps, '#2f855a');
}

function renderNetworkSection(data) {
  const hn = data.hostNetwork ?? {};
  const bw = data.bandwidth ?? {};
  const hostAvailable = Boolean(hn.available);
  const playing = bw.playingSessions ?? 0;
  const conns = bw.connections ?? 0;

  netHistory.push({
    publicTx: hostAvailable ? hn.publicTxMbps : null,
    wsTotal: bw.totalMbps,
    worldDelta: bw.worldDeltaMbps,
    retransPct: hostAvailable ? hn.tcpRetransPercent : null,
  });
  if (netHistory.length > 60) netHistory.shift();
  drawNetworkChart();

  const metaEl = $('performance-network-meta');
  if (metaEl) {
    const parts = [];
    if (hostAvailable) {
      parts.push(`网卡 ${hn.interface || 'eth'}`);
      if (Number.isFinite(hn.sampleWindowMs) && hn.sampleWindowMs > 0) {
        parts.push(`采样 ${(hn.sampleWindowMs / 1000).toFixed(1)}s`);
      }
    } else {
      parts.push('宿主机网卡仅 Linux 可用');
    }
    parts.push(`${conns.toLocaleString('zh-CN')} 连接 / ${playing.toLocaleString('zh-CN')} 在图`);
    metaEl.textContent = parts.join(' · ');
  }

  const txEl = $('net-public-tx');
  const txSub = $('net-public-tx-sub');
  const rxEl = $('net-public-rx');
  const loSub = $('net-loopback-sub');
  const retEl = $('net-tcp-retrans');
  const retSub = $('net-tcp-segs-sub');
  if (txEl) txEl.textContent = hostAvailable ? metric(hn.publicTxMbps, ' Mbps', 2) : '—';
  if (txSub) {
    txSub.textContent = hostAvailable
      ? `主网卡 ${hn.interface || '公网'}`
      : '仅 Linux /proc/net/dev 支持';
  }
  if (rxEl) rxEl.textContent = hostAvailable ? metric(hn.publicRxMbps, ' Mbps', 2) : '—';
  if (loSub) {
    loSub.textContent = hostAvailable
      ? `本机回环 lo：${metric(hn.loopbackMbps, ' Mbps', 2)}`
      : '本机回环 lo：—';
  }
  if (retEl) {
    retEl.classList.remove('net-status-ok', 'net-status-warn', 'net-status-danger');
    if (hostAvailable && Number.isFinite(hn.tcpRetransPercent)) {
      retEl.textContent = metric(hn.tcpRetransPercent, '%', 2);
      retEl.classList.add(
        hn.tcpRetransPercent > 1.5
          ? 'net-status-danger'
          : hn.tcpRetransPercent > 0.5
            ? 'net-status-warn'
            : 'net-status-ok',
      );
    } else {
      retEl.textContent = '—';
    }
  }
  if (retSub) {
    retSub.textContent = hostAvailable
      ? `${metric(hn.tcpRetransPerSec, ' 重传/s', 1)} · ${Math.round(hn.tcpOutSegsPerSec || 0).toLocaleString('zh-CN')} 包/s`
      : '仅 Linux /proc/net/snmp 支持';
  }

  const wsTotal = Number.isFinite(bw.totalMbps) ? bw.totalMbps : 0;
  const perPlayerKbps = playing > 0 ? (wsTotal * 1000) / playing : null;
  const wsEl = $('net-ws-total');
  const wsSub = $('net-ws-sub');
  if (wsEl) wsEl.textContent = metric(bw.totalMbps, ' Mbps', 2);
  if (wsSub) {
    const kbpsText = Number.isFinite(perPlayerKbps) ? `${perPlayerKbps.toFixed(1)} Kbps/人` : '0 在图';
    const fpsText = Number.isFinite(bw.framesPerSec)
      ? `${Math.round(bw.framesPerSec).toLocaleString('zh-CN')} 帧/s`
      : '0 帧/s';
    const avgBText = Number.isFinite(bw.avgFrameBytes) ? `均帧 ${Math.round(bw.avgFrameBytes)} B` : '';
    wsSub.textContent = [kbpsText, fpsText, avgBText].filter(Boolean).join(' · ');
  }

  const winEl = $('net-ws-window');
  if (winEl) {
    winEl.textContent =
      Number.isFinite(bw.windowSec) && bw.windowSec > 0
        ? `统计窗口 ${bw.windowSec.toFixed(1)}s`
        : '暂无流量样本';
  }

  const categories = [
    {
      key: 'worldDelta',
      label: '世界增量 (World Delta)',
      desc: '视野内实体移动、血量、状态及嵌入战斗反馈',
      mbps: bw.worldDeltaMbps ?? 0,
      color: '#805ad5',
      sub: {
        label: '└ 其中：战斗/特效指令',
        desc: '伤害飘字、闪电弧等（已计入世界增量，不重复累加）',
        mbps: bw.combatCmdMbps ?? 0,
      },
    },
    {
      key: 'profile',
      label: '档案同步 (Profile)',
      desc: '背包、掉落拾取、天赋、货币与经验增量',
      mbps: bw.profileMbps ?? 0,
      color: '#3182ce',
    },
    {
      key: 'other',
      label: '其他 / 协议帧头 (Other)',
      desc: '心跳时钟、请求回执、编码与帧封包开销',
      mbps: bw.otherMbps ?? 0,
      color: '#718096',
    },
    {
      key: 'socialOther',
      label: '社交与聊天 (Social)',
      desc: '聊天消息、小队面板与系统公告',
      mbps: bw.socialOtherMbps ?? 0,
      color: '#38a169',
    },
    {
      key: 'worldBaseline',
      label: '地图基线 (Baseline)',
      desc: '进图、切图或复活时的全量视野初始化',
      mbps: bw.worldBaselineMbps ?? 0,
      color: '#d69e2e',
    },
    {
      key: 'resume',
      label: '断线重连 (Resume)',
      desc: '断线恢复握手与会话状态重放',
      mbps: bw.resumeMbps ?? 0,
      color: '#dd6b20',
    },
    {
      key: 'guild',
      label: '公会列表 (Guild)',
      desc: '公会成员在线状态与稀疏增量同步',
      mbps: bw.guildMbps ?? 0,
      color: '#319795',
    },
  ].sort((a, b) => b.mbps - a.mbps);

  const barEl = $('net-ws-bar');
  if (barEl) {
    const barFrag = document.createDocumentFragment();
    const denom = wsTotal > 0 ? wsTotal : categories.reduce((acc, c) => acc + Math.max(0, c.mbps), 0);
    for (const c of categories) {
      if (c.mbps <= 0 || denom <= 0) continue;
      const pct = (c.mbps / denom) * 100;
      const seg = document.createElement('div');
      seg.className = 'net-stacked-seg';
      seg.style.width = `${pct.toFixed(2)}%`;
      seg.style.background = c.color;
      seg.title = `${c.label}：${c.mbps.toFixed(2)} Mbps (${pct.toFixed(1)}%)`;
      barFrag.appendChild(seg);
    }
    barEl.replaceChildren(barFrag);
  }

  const tbody = $('net-ws-breakdown');
  if (tbody) {
    const denom = wsTotal > 0 ? wsTotal : 0;
    const frag = document.createDocumentFragment();
    const appendRow = (label, desc, mbps, color, rowClass = '') => {
      const tr = document.createElement('tr');
      if (rowClass) tr.className = rowClass;
      const th = document.createElement('th');
      th.scope = 'row';
      if (color) {
        const dot = document.createElement('i');
        dot.className = 'net-cat-dot';
        dot.style.background = color;
        th.appendChild(dot);
      }
      th.append(label);
      const tdDesc = document.createElement('td');
      tdDesc.className = 'muted';
      tdDesc.textContent = desc;
      const tdMbps = document.createElement('td');
      tdMbps.className = 'number';
      tdMbps.textContent = metric(mbps, ' Mbps', 3);
      const tdPct = document.createElement('td');
      tdPct.className = 'number';
      tdPct.textContent = denom > 0 ? `${((mbps / denom) * 100).toFixed(1)}%` : '—';
      const tdKbps = document.createElement('td');
      tdKbps.className = 'number';
      tdKbps.textContent = playing > 0 ? `${((mbps * 1000) / playing).toFixed(1)} Kbps` : '—';
      tr.append(th, tdDesc, tdMbps, tdPct, tdKbps);
      frag.appendChild(tr);
    };
    for (const c of categories) {
      appendRow(c.label, c.desc, c.mbps, c.color);
      if (c.sub) {
        appendRow(c.sub.label, c.sub.desc, c.sub.mbps, null, 'net-sub-row');
      }
    }
    appendRow(
      'WS 应用出网合计',
      `${conns.toLocaleString('zh-CN')} 活跃连接 · ${playing.toLocaleString('zh-CN')} 在图玩家`,
      wsTotal,
      null,
      'net-total-row',
    );
    tbody.replaceChildren(frag);
  }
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
  renderNetworkSection(data);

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
  addPhase('档案批量读取', '发布前 WAL 读取', data.publishProfileRead);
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
  addPhase('请求边界等待', `峰值队列 ${data.pipeline?.boundaryQueuePeak ?? 0}`, data.boundaryRequestWait);
  addPhase('边界队列执行', '帧边界应用收包与HTTP', data.boundaryDrain);
  addPhase('世界投影', '发布墙钟耗时', data.worldProjection);
  addPhase('社会/公会收尾', '公会标签与频道投影', data.socialFinish);
  addPhase('会话投递', '写入发送队列', data.delivery);
  addPhase('视野查询', '每次发布累计', data.aoi);
  addPhase('快照编码', '每次发布累计', data.snapshotEncoding);
  for (const [map, summary] of Object.entries(data.maps ?? {})) {
    addPhase(map, '地图模拟，含等待', summary);
  }
  $('performance-phases').replaceChildren(...rows);

  const moundEl = $('performance-mound-count');
  if (moundEl) {
    moundEl.textContent = `活跃蚁丘实例：${data.pipeline?.activeMounds ?? 0}`;
  }
  const mapDiagBody = $('performance-map-breakdown');
  const mapDiagEmpty = $('performance-map-breakdown-empty');
  if (mapDiagBody) {
    const diags = [...(data.mapDiagnostics ?? [])].sort((a, b) => (b.totalMs ?? 0) - (a.totalMs ?? 0));
    const frag = document.createDocumentFragment();
    for (const d of diags) {
      const tr = document.createElement('tr');
      const phases = [
        d.inputsMs, d.petalsMs, d.mobsMs, d.projectilesMs, d.groundPetalsMs ?? 0, d.contactsMs, d.dropsMs, d.spawningMs,
      ];
      const hot = Math.max(...phases.filter(Number.isFinite), 0);
      const cells = [
        { text: d.map, num: false },
        { text: Number.isFinite(d.tick) ? `#${d.tick.toLocaleString('zh-CN')}` : '—', num: true },
        { text: (d.players ?? 0).toLocaleString('zh-CN'), num: true },
        { text: (d.wildMobs ?? 0).toLocaleString('zh-CN'), num: true },
        { text: (d.drops ?? 0).toLocaleString('zh-CN'), num: true },
        { text: (d.entities ?? 0).toLocaleString('zh-CN'), num: true },
        ...phases.map((v, idx) => ({
          text: metric(v, '', 2),
          num: true,
          hot: hot >= 2 && v === hot,
          title:
            idx === 3 && Number.isFinite(d.projectiles)
              ? `活跃弹幕：${d.projectiles.toLocaleString('zh-CN')}`
              : idx === 4 && Number.isFinite(d.groundPetals)
                ? `活跃地面花瓣：${d.groundPetals.toLocaleString('zh-CN')}`
                : '',
        })),
        { text: metric(d.totalMs, ' ms', 2), num: true, hot: (d.totalMs ?? 0) > (data.tick?.budgetMs ?? 55) },
      ];
      for (const c of cells) {
        const td = document.createElement(c.num ? 'td' : 'th');
        if (c.num) td.className = 'number' + (c.hot ? ' over-budget' : '');
        if (c.title) td.title = c.title;
        td.textContent = c.text;
        tr.appendChild(td);
      }
      frag.appendChild(tr);
    }
    mapDiagBody.replaceChildren(frag);
    if (mapDiagEmpty) mapDiagEmpty.hidden = diags.length > 0;
  }

  const spikesBody = $('performance-spikes');
  const spikesEmpty = $('performance-spikes-empty');
  const spikesSummary = $('performance-spikes-summary');
  if (spikesBody) {
    const spikes = data.recentSpikes ?? [];
    if (spikesSummary) {
      spikesSummary.textContent = spikes.length ? `共捕获 ${spikes.length} 条尖峰` : '无超预算尖峰';
    }
    const triggerLabels = {
      cycle: '整轮超预算',
      tick: 'Tick 超预算',
      boundary_wait: '边界等待超预算',
      boundary_drain: '边界执行慢',
    };
    const phaseLabels = {
      inputs: '输入/状态',
      petals: '花瓣',
      mobs: '怪物AI',
      projectiles: '弹幕',
      ground_petals: '地面花瓣',
      contacts: '碰撞/伤害',
      drops: '掉落结算',
      spawning: '刷怪',
    };
    const frag = document.createDocumentFragment();
    for (const s of spikes) {
      const tr = document.createElement('tr');
      const timeText = typeof s.iso === 'string' && s.iso.length >= 19 ? s.iso.slice(11, 23) : '—';
      const bottleneck = s.slowestMap
        ? `${s.slowestMap} (${metric(s.slowestMapMs, 'ms', 1)}) · ${phaseLabels[s.slowestMapPhase] || s.slowestMapPhase} ${metric(s.slowestMapPhaseMs, 'ms', 1)}`
        : '—';
      const loadText = `${s.onlinePlayers ?? 0}人 / ${s.totalMobs ?? 0}怪 / ${s.totalDrops ?? 0}掉 / ${s.activeMounds ?? 0}丘`;
      const cells = [
        { text: timeText, num: false },
        { text: triggerLabels[s.trigger] || s.trigger, num: false, hot: true },
        { text: metric(s.cycleMs, ' ms', 1), num: true, hot: (s.cycleMs ?? 0) > (data.cycle?.budgetMs ?? 55) },
        { text: metric(s.tickMs, ' ms', 1), num: true, hot: (s.tickMs ?? 0) > (data.tick?.budgetMs ?? 55) },
        { text: metric(s.publishMs, ' ms', 1), num: true },
        { text: `${metric(s.maxBoundaryWaitMs, 'ms', 1)} / ${metric(s.boundaryDrainMs, 'ms', 1)} (${s.boundaryActions ?? 0})`, num: true },
        { text: metric(s.databaseMs, ' ms', 1), num: true },
        { text: bottleneck, num: false },
        { text: loadText, num: true },
      ];
      for (const c of cells) {
        const td = document.createElement('td');
        td.className = (c.num ? 'number' : '') + (c.hot ? ' over-budget' : '');
        td.textContent = c.text;
        tr.appendChild(td);
      }
      frag.appendChild(tr);
    }
    spikesBody.replaceChildren(frag);
    if (spikesEmpty) spikesEmpty.hidden = spikes.length > 0;
  }
  const interval = data.tickInterval?.meanMs;
  const budgetMs = data.tick?.budgetMs;
  const actualHz = interval > 0 ? 1000 / interval : null;
  const targetHz = budgetMs > 0 ? 1000 / budgetMs : null;
  const ratePct =
    Number.isFinite(actualHz) && Number.isFinite(targetHz) && targetHz > 0
      ? Math.min(100, (actualHz / targetHz) * 100)
      : null;
  const tickRateEl = $('performance-tick-rate');
  if (tickRateEl) {
    tickRateEl.classList.remove('net-status-ok', 'net-status-warn', 'net-status-danger');
    tickRateEl.textContent = Number.isFinite(actualHz)
      ? (Number.isFinite(targetHz) ? `${actualHz.toFixed(2)} / ${targetHz.toFixed(2)} Hz` : `${actualHz.toFixed(2)} Hz`)
      : '—';
    if (Number.isFinite(ratePct)) {
      tickRateEl.classList.add(
        ratePct >= 95 ? 'net-status-ok' : ratePct >= 80 ? 'net-status-warn' : 'net-status-danger',
      );
    }
  }
  const tickRateSub = $('performance-tick-rate-sub');
  if (tickRateSub) {
    const parts = [];
    if (Number.isFinite(ratePct)) parts.push(`达成率 ${ratePct.toFixed(1)}%`);
    if (Number.isFinite(budgetMs)) parts.push(`目标周期 ${budgetMs.toFixed(0)} ms`);
    tickRateSub.textContent = parts.length ? parts.join(' · ') : '—';
  }
  const worldTickEl = $('performance-world-tick');
  const worldTickSub = $('performance-world-tick-sub');
  if (worldTickEl) {
    worldTickEl.textContent = Number.isFinite(data.worldTick)
      ? `#${data.worldTick.toLocaleString('zh-CN')}`
      : '—';
  }
  if (worldTickSub) {
    const meanTickMs = data.tick?.meanMs;
    const p95TickMs = data.tick?.p95Ms;
    worldTickSub.textContent =
      Number.isFinite(meanTickMs) && Number.isFinite(p95TickMs)
        ? `模拟均值 ${meanTickMs.toFixed(1)} ms · p95 ${p95TickMs.toFixed(1)} ms`
        : '—';
  }
  const liveTickEl = $('performance-live-tick');
  if (liveTickEl) {
    const bits = [];
    if (Number.isFinite(data.worldTick)) bits.push(`Tick #${data.worldTick.toLocaleString('zh-CN')}`);
    if (Number.isFinite(actualHz)) {
      bits.push(
        Number.isFinite(targetHz)
          ? `${actualHz.toFixed(2)} / ${targetHz.toFixed(2)} Hz`
          : `${actualHz.toFixed(2)} Hz`,
      );
    }
    if (Number.isFinite(data.tick?.meanMs)) bits.push(`模拟 ${data.tick.meanMs.toFixed(1)} ms`);
    liveTickEl.textContent = bits.join(' · ');
  }
  $('performance-tick-interval').textContent = metric(data.tickInterval?.p99Ms, ' ms', 3);
  const tickIntervalSub = $('performance-tick-interval-sub');
  if (tickIntervalSub) {
    tickIntervalSub.textContent = Number.isFinite(interval) ? `实际均间隔 ${interval.toFixed(2)} ms` : '—';
  }
  $('performance-schedule-delay').textContent = metric(data.scheduleDelay?.p99Ms, ' ms', 3);
  const delaySub = $('performance-schedule-delay-sub');
  if (delaySub) {
    delaySub.textContent = Number.isFinite(data.scheduleDelay?.meanMs)
      ? `平均迟到 ${data.scheduleDelay.meanMs.toFixed(2)} ms`
      : '—';
  }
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
    const perfOpts =
      typeof AbortSignal !== 'undefined' && typeof AbortSignal.timeout === 'function'
        ? { signal: AbortSignal.timeout(10000) }
        : {};
    const result = await api('performance', perfOpts);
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
  renderUsers(false);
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
    renderUsers(false);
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

function buildSettingsPayload() {
  return {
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
    levelCap: Number($('level-cap')?.value || state.maxLevel),
    tpMultiplier: Number($('tp-multiplier')?.value || 1),
    forgeMinSeconds: $('forge-min-seconds').valueAsNumber,
    forgeMaxSeconds: $('forge-max-seconds').valueAsNumber,
    uniqueFixedCooldowns: [...$('unique-fixed-cooldowns').querySelectorAll('input')]
      .filter((field) => field.value !== '')
      .map((field) => ({ type: Number(field.dataset.type), seconds: field.valueAsNumber })),
    gameplayTuning: readGameplayTuningFromForm(),
    bugRewardPool: inventoryInput('settings'),
  };
}

async function submitSettingsUpdate({ statusId = 'settings-status', successText = '全局设置已保存。' } = {}) {
  if (!state.settings) return;
  if ($('forge-min-seconds').valueAsNumber > $('forge-max-seconds').valueAsNumber) {
    message(statusId, errors['invalid-forge-cooldown'], true);
    return;
  }
  $('settings-fields').disabled = true;
  if ($('shop-rules-fields')) $('shop-rules-fields').disabled = true;
  try {
    await api('settings', {
      method: 'PUT',
      body: JSON.stringify(buildSettingsPayload()),
    });
    if (await loadSettings()) {
      message(statusId, successText);
      toast(successText);
    }
  } catch (error) {
    message(statusId, error.message, true);
  } finally {
    $('settings-fields').disabled = false;
    if ($('shop-rules-fields')) $('shop-rules-fields').disabled = false;
  }
}

$('settings-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  await submitSettingsUpdate({ statusId: 'settings-status', successText: '全局设置已保存。' });
});

$('shop-rules-form')?.addEventListener('submit', async (event) => {
  event.preventDefault();
  await submitSettingsUpdate({ statusId: 'shop-rules-status', successText: '商店轮换规则已保存。' });
});

async function triggerShopRefreshNow(statusId) {
  const btns = [$('refresh-shop-now'), $('shop-view-refresh-now')].filter(Boolean);
  btns.forEach((b) => { b.disabled = true; });
  try {
    await api('shop/refresh', { method: 'POST', body: JSON.stringify({}) });
    message(statusId, '商店已随机刷新，倒计时已重置。');
    toast('商店已随机刷新。');
    await loadShopLive();
  } catch (error) {
    message(statusId, error.message, true);
    toast(error.message, true);
  } finally {
    btns.forEach((b) => { b.disabled = false; });
  }
}

$('refresh-shop-now')?.addEventListener('click', () => triggerShopRefreshNow('shop-refresh-status'));
$('shop-view-refresh-now')?.addEventListener('click', () => triggerShopRefreshNow('shop-view-refresh-status'));

/* ==================== LIVE SHOP OFFERS & FREE PETAL PRICING ==================== */
const allShopTierLabels = [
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
const allShopTierShort = ['C', 'Un', 'R', 'E', 'L', 'M', 'U', 'S', 'Et', 'Q'];
const shopPayLabels = ['100%', '90%', '80%', '50%'];
const defaultAllShopBasePrices = [1, 2, 5, 10, 20, 400, 12000, 600000, 30000000, 100000000];
const shopBaseIds = Array.from({ length: 10 }, (_, r) => 'shop-base-' + r);

function petalAllPrices(petal) {
  if (!petal) return Array(10).fill(0);
  if (Array.isArray(petal.allPrices) && petal.allPrices.length === 10) return petal.allPrices;
  const legacy = Array.isArray(petal.prices) ? petal.prices : [0, 0, 0, 0];
  return [0, 0, 0, 0, legacy[0] || 0, legacy[1] || 0, legacy[2] || 0, legacy[3] || 0, 0, 0];
}

function petalAllExisting(petal) {
  if (!petal) return Array(10).fill(false);
  if (Array.isArray(petal.allExistingRarities) && petal.allExistingRarities.length === 10) {
    return petal.allExistingRarities;
  }
  const legacy = Array.isArray(petal.existingRarities) ? petal.existingRarities : [false, false, false, false];
  return [false, false, false, false, Boolean(legacy[0]), Boolean(legacy[1]), Boolean(legacy[2]), Boolean(legacy[3]), false, false];
}

function petalAllCustomRarityPrices(petal) {
  if (!petal) return Array(10).fill(null);
  if (Array.isArray(petal.allCustomRarityPrices) && petal.allCustomRarityPrices.length === 10) {
    return petal.allCustomRarityPrices;
  }
  const legacy = Array.isArray(petal.customRarityPrices) ? petal.customRarityPrices : [null, null, null, null];
  return [null, null, null, null, legacy[0] ?? null, legacy[1] ?? null, legacy[2] ?? null, legacy[3] ?? null, null, null];
}

function discountCodeToPercent(code) {
  const c = Number(code) || 0;
  if (c === 1) return 10;
  if (c === 2) return 20;
  if (c === 3) return 50;
  if (c >= 101 && c <= 199) return c - 100;
  return 0;
}

function percentToDiscountCode(percent) {
  const p = Math.round(Number(percent) || 0);
  if (p <= 0) return 0;
  if (p === 10) return 1;
  if (p === 20) return 2;
  if (p === 50) return 3;
  return 100 + Math.min(99, Math.max(1, p));
}

function discountCodeToPayPercent(code) {
  return 100 - discountCodeToPercent(code);
}

function payPercentToDiscountCode(payPercent) {
  const p = Math.round(Number(payPercent));
  if (!Number.isFinite(p) || p >= 100) return 0;
  const clamped = Math.min(100, Math.max(1, p));
  return percentToDiscountCode(100 - clamped);
}

function formatDiscountBadge(code) {
  const payPct = discountCodeToPayPercent(code);
  return payPct < 100 ? `${payPct}% 价` : '100% 原价';
}

function isCustomDiscountCode(code) {
  const c = Number(code) || 0;
  return c >= 101 && c <= 199;
}

function clonePetalRarityPrices(raw) {
  const out = {};
  if (!raw || typeof raw !== 'object') return out;
  for (const [k, arr] of Object.entries(raw)) {
    if (!Array.isArray(arr) || (arr.length !== 4 && arr.length !== 10)) continue;
    const norm = Array(10).fill(null);
    const offset = arr.length === 4 ? 4 : 0;
    for (let i = 0; i < arr.length; ++i) {
      const v = arr[i];
      if (v === null || v === undefined || v === '') continue;
      const n = Math.floor(Number(v));
      if (Number.isFinite(n) && n >= 0 && n <= 4294967294) norm[offset + i] = n;
    }
    if (norm.some((v) => v !== null)) out[String(k)] = norm;
  }
  return out;
}

function setDraftRarityPrice(type, rarity, value) {
  if (!state.shopPricingDraft) return;
  if (!state.shopPricingDraft.petalRarityPrices) state.shopPricingDraft.petalRarityPrices = {};
  const key = String(type);
  const existing = state.shopPricingDraft.petalRarityPrices[key]
    ? [...state.shopPricingDraft.petalRarityPrices[key]]
    : Array(10).fill(null);
  existing[rarity] = value === null || value === undefined ? null : Math.floor(Number(value));
  if (existing.every((v) => v === null)) {
    delete state.shopPricingDraft.petalRarityPrices[key];
  } else {
    state.shopPricingDraft.petalRarityPrices[key] = existing;
  }
}

function formatCompactStars(amount) {
  const n = Math.floor(Number(amount) || 0);
  if (n <= 0) return '—';
  if (n >= 1000000000) return `${(n / 1000000000).toFixed(2).replace(/\.?0+$/, '')}b`;
  if (n >= 1000000) return `${(n / 1000000).toFixed(2).replace(/\.?0+$/, '')}m`;
  if (n >= 10000) return `${(n / 1000).toFixed(1).replace(/\.0$/, '')}k`;
  return n.toLocaleString('zh-CN');
}

function computeShopPrice(basePrice, discount) {
  const b = Math.floor(Number(basePrice) || 0);
  if (b <= 0) return 0;
  const pct = discountCodeToPercent(discount);
  if (pct <= 0) return b;
  return Math.max(1, Math.floor((b * (100 - pct)) / 100));
}

function shopPetalByType(type) {
  return state.shopLive?.petals?.find((p) => p.type === type) || null;
}

function shopPetalDefByType(type, fallbackName = '') {
  return (
    state.catalog.find((c) => c.type === type) ||
    shopPetalByType(type) || { type, name: fallbackName || `#${type}` }
  );
}

function updateShopOffersDirty() {
  const el = $('shop-offers-dirty');
  if (!el || !state.shopLive) return;
  const saved = state.shopLive.offers || [];
  const changed =
    saved.length !== state.shopOffersDraft.length ||
    state.shopOffersDraft.some(
      (o, i) => !saved[i] || o.type !== saved[i].type || o.rarity !== saved[i].rarity || o.discount !== saved[i].discount,
    );
  el.textContent = changed ? '有未保存的商品修改' : '';
}

function effectivePetalPricesForDraft(petal, pricingDraft, overrideMult = undefined) {
  const bases = pricingDraft?.allRarityBasePrices || defaultAllShopBasePrices;
  const mults = pricingDraft?.petalMultipliers || {};
  const rarityMap = pricingDraft?.petalRarityPrices || {};
  const key = String(petal.type);
  const hasCustomMult = Object.prototype.hasOwnProperty.call(mults, key);
  const rawRp = Array.isArray(rarityMap[key]) && rarityMap[key].length === 10
    ? rarityMap[key]
    : Array(10).fill(null);
  const hasCustomRarity = rawRp.some((v) => v !== null && v !== undefined);
  const mult =
    overrideMult !== undefined
      ? Math.fround(Number(overrideMult))
      : hasCustomMult
        ? Math.fround(Number(mults[key]))
        : Math.fround(petal.defaultMultiplier == null ? 0 : Number(petal.defaultMultiplier));
  const useCustomMultGate =
    overrideMult !== undefined
      ? hasCustomMult ||
        petal.defaultMultiplier === null ||
        Math.abs(mult - Math.fround(Number(petal.defaultMultiplier))) > 1e-6
      : hasCustomMult;
  const existing = petalAllExisting(petal);
  const prices = Array(10).fill(0);
  for (let r = 0; r < 10; ++r) {
    if (!existing[r]) continue;
    const exact = rawRp[r];
    if (exact !== null && exact !== undefined) {
      prices[r] = exact === 0 ? 0 : Math.min(4294967294, Math.floor(Number(exact)));
      continue;
    }
    if (mult <= 0) continue;
    const isRandomTier = r >= 4 && r <= 7;
    if (isRandomTier && !useCustomMultGate && !petal.nativeShoppable?.[r - 4]) continue;
    const raw = Math.floor(Number(bases[r]) * mult);
    if (raw >= 1 && raw <= 4294967295) prices[r] = raw;
  }
  return {
    hasCustom: hasCustomMult || hasCustomRarity,
    hasCustomMult,
    hasCustomRarity,
    mult,
    rarityPrices: rawRp,
    prices,
  };
}

function formatShopCountdown(nextRefreshAt, now) {
  if (!Number.isFinite(nextRefreshAt) || nextRefreshAt <= 0) return '—';
  const rem = Math.max(0, Math.round(nextRefreshAt - now));
  const h = Math.floor(rem / 3600);
  const m = Math.floor((rem % 3600) / 60);
  const s = rem % 60;
  const dt = new Date(nextRefreshAt * 1000).toLocaleString('zh-CN', { hour12: false });
  return `${dt}（剩余 ${h} 时 ${m} 分 ${s} 秒）`;
}

function renderShopLiveOffers() {
  const container = $('shop-live-offers');
  if (!container || !state.shopLive) return;
  const meta = $('shop-live-meta');
  if (meta) {
    meta.textContent = `当前第 #${state.shopLive.rotation} 轮 · 下次自动刷新：${formatShopCountdown(
      state.shopLive.nextRefreshAt,
      state.shopLive.now,
    )}`;
  }
  container.replaceChildren();
  const petals = state.shopLive.petals || [];
  state.shopOffersDraft.forEach((offer, slotIndex) => {
    const r = Number(offer.rarity);
    let petal = shopPetalByType(offer.type);
    if (!petal || petalAllPrices(petal)[r] <= 0) {
      const fallback = petals.find((p) => petalAllPrices(p)[r] > 0);
      if (fallback) {
        offer.type = fallback.type;
        petal = fallback;
      }
    }
    const rarityColor = rarityColors[r] || '#888';
    const base = petal ? petalAllPrices(petal)[r] : 0;
    const pct = discountCodeToPercent(offer.discount);
    const payPct = 100 - pct;
    const finalPrice = computeShopPrice(base, offer.discount);
    const def = shopPetalDefByType(offer.type, petal?.name || '');

    const card = document.createElement('div');
    card.className = 'shop-slot-card';
    card.style.setProperty('--slot-rarity', rarityColor);
    if (base <= 0) card.classList.add('is-invalid');

    const head = document.createElement('div');
    head.className = 'shop-slot-head';

    const badge = document.createElement('span');
    badge.className = 'shop-slot-badge';
    badge.textContent = `#${slotIndex + 1}`;

    const rarityPill = document.createElement('span');
    rarityPill.className = 'shop-slot-rarity-pill';
    rarityPill.textContent = allShopTierLabels[r] || `R${r}`;

    head.append(badge, rarityPill);

    if (payPct < 100) {
      const ribbon = document.createElement('span');
      ribbon.className =
        'shop-slot-ribbon' +
        (payPct <= 50 ? ' half-off' : isCustomDiscountCode(offer.discount) ? ' custom-disc' : '');
      ribbon.textContent = `${payPct}% 价`;
      ribbon.title = `按原价的 ${payPct}% 出售（游戏内角标显示 -${pct}%）`;
      head.append(ribbon);
    }

    const bodyBtn = document.createElement('button');
    bodyBtn.type = 'button';
    bodyBtn.className = 'shop-slot-body';
    bodyBtn.setAttribute(
      'aria-label',
      `编辑第 ${slotIndex + 1} 格：${allShopTierLabels[r] || ''} ${def.name}，当前价格 ${finalPrice.toLocaleString('zh-CN')} Stars`,
    );
    bodyBtn.title = `点击可视化更换第 #${slotIndex + 1} 格商品`;

    const iconStage = document.createElement('div');
    iconStage.className = 'shop-slot-icon';
    iconStage.append(
      gameIcon('petals', { type: offer.type, rarity: offer.rarity, count: 1 }, def, { interactive: false }),
    );

    const nameEl = document.createElement('div');
    nameEl.className = 'shop-slot-name';
    nameEl.textContent = def.name || `#${offer.type}`;

    const idEl = document.createElement('span');
    idEl.className = 'shop-slot-id';
    idEl.textContent = `#${offer.type}`;

    const titleLine = document.createElement('div');
    titleLine.className = 'shop-slot-title-line';
    titleLine.append(nameEl, idEl);

    const pricePill = document.createElement('div');
    pricePill.className = 'shop-slot-price-pill';
    if (base <= 0 || finalPrice <= 0) {
      pricePill.classList.add('is-blocked');
      pricePill.textContent = '不可售';
    } else {
      pricePill.title =
        payPct < 100 && finalPrice < base
          ? `原价 ${base.toLocaleString('zh-CN')} ★ × ${payPct}% = ${finalPrice.toLocaleString('zh-CN')} ★（游戏内 -${pct}%）`
          : `${finalPrice.toLocaleString('zh-CN')} ★`;
      const star = document.createElement('span');
      star.className = 'shop-star-glyph';
      star.textContent = '★';
      if (payPct < 100 && finalPrice < base) {
        const struck = document.createElement('s');
        struck.textContent = formatCompactStars(base);
        const nowVal = document.createElement('strong');
        nowVal.textContent = formatCompactStars(finalPrice);
        pricePill.append(star, struck, nowVal);
      } else {
        const nowVal = document.createElement('strong');
        nowVal.textContent = formatCompactStars(finalPrice);
        pricePill.append(star, nowVal);
      }
    }

    const editHint = document.createElement('span');
    editHint.className = 'shop-slot-edit-hint';
    editHint.textContent = '点击更换';

    bodyBtn.append(iconStage, titleLine, pricePill, editHint);
    bodyBtn.addEventListener('click', () => openShopOfferPicker(slotIndex));

    const discWrap = document.createElement('div');
    discWrap.className = 'shop-slot-discounts-wrap';

    const discBar = document.createElement('div');
    discBar.className = 'shop-slot-discounts';
    discBar.setAttribute('role', 'group');
    discBar.setAttribute('aria-label', `第 ${slotIndex + 1} 格快捷售价比例`);
    shopPayLabels.forEach((label, discIdx) => {
      const btn = document.createElement('button');
      btn.type = 'button';
      btn.className = 'shop-disc-btn' + (offer.discount === discIdx ? ' active' : '');
      btn.textContent = label;
      btn.title = discIdx === 0 ? '100% 原价' : `按原价的 ${label} 出售`;
      btn.setAttribute('aria-pressed', String(offer.discount === discIdx));
      btn.addEventListener('click', () => {
        offer.discount = discIdx;
        renderShopLiveOffers();
      });
      discBar.append(btn);
    });

    const customRow = document.createElement('label');
    customRow.className = 'shop-slot-custom-disc';
    const customPrefix = document.createElement('span');
    customPrefix.textContent = '售价';
    const customInput = document.createElement('input');
    customInput.type = 'number';
    customInput.min = '1';
    customInput.max = '100';
    customInput.step = '1';
    customInput.placeholder = '1~100';
    customInput.value = String(payPct);
    customInput.setAttribute('aria-label', `第 ${slotIndex + 1} 格自定义售价百分比（1~100%）`);
    const customSuffix = document.createElement('span');
    customSuffix.textContent = '%';
    customInput.addEventListener('change', () => {
      const raw = customInput.value.trim();
      const val = raw === '' ? 100 : Math.floor(Number(raw));
      if (!Number.isFinite(val) || val < 1 || val > 100) {
        customInput.value = String(payPct);
        return;
      }
      offer.discount = payPercentToDiscountCode(val);
      renderShopLiveOffers();
    });
    customRow.append(customPrefix, customInput, customSuffix);

    discWrap.append(discBar, customRow);
    card.append(head, bodyBtn, discWrap);
    container.append(card);
  });
  updateShopOffersDirty();
}

for (const btn of document.querySelectorAll('[data-shop-all-discount]')) {
  btn.addEventListener('click', () => {
    if (!state.shopOffersDraft?.length) return;
    const disc = Number(btn.dataset.shopAllDiscount);
    if (!Number.isInteger(disc) || disc < 0 || disc > 3) return;
    for (const offer of state.shopOffersDraft) offer.discount = disc;
    renderShopLiveOffers();
  });
}

$('apply-shop-all-custom-discount')?.addEventListener('click', () => {
  if (!state.shopOffersDraft?.length) return;
  const raw = ($('shop-all-custom-discount')?.value || '').trim();
  const payPct = raw === '' ? 100 : Math.floor(Number(raw));
  if (!Number.isFinite(payPct) || payPct < 1 || payPct > 100) {
    message('shop-offers-status', '售价比例请输入 1 ~ 100 之间的整数百分比（如 50 = 半价，100 = 原价）。', true);
    return;
  }
  const code = payPercentToDiscountCode(payPct);
  for (const offer of state.shopOffersDraft) offer.discount = code;
  renderShopLiveOffers();
  message('shop-offers-status', '');
});

/* ==================== VISUAL SHOP OFFER PICKER DIALOG ==================== */
let shopPicker = null;

function shopEligiblePetalsForRarity(rarity) {
  return (state.shopLive?.petals || []).filter((p) => petalAllPrices(p)[rarity] > 0);
}

function paintShopPickerRarities() {
  const container = $('shop-picker-rarities');
  if (!container || !shopPicker) return;
  container.replaceChildren(
    ...allShopTierLabels.map((label, rarity) => {
      const eligibleCount = shopEligiblePetalsForRarity(rarity).length;
      const btn = document.createElement('button');
      btn.type = 'button';
      btn.dataset.rarity = String(rarity);
      btn.style.setProperty('--rarity-color', rarityColors[rarity]);
      btn.setAttribute('aria-pressed', String(shopPicker.rarity === rarity));
      btn.disabled = eligibleCount === 0;
      btn.textContent = `${label} (${eligibleCount})`;
      btn.addEventListener('click', () => {
        shopPicker.rarity = rarity;
        const pool = shopEligiblePetalsForRarity(rarity);
        if (!pool.some((p) => p.type === shopPicker.type) && pool.length > 0) {
          shopPicker.type = pool[0].type;
        }
        paintShopPickerRarities();
        paintShopPickerCatalog();
      });
      return btn;
    }),
  );
}

function paintShopPickerPreview() {
  if (!shopPicker) return;
  const r = shopPicker.rarity;
  const petal = shopPetalByType(shopPicker.type);
  const def = shopPetalDefByType(shopPicker.type, petal?.name || '');
  const base = petal ? petalAllPrices(petal)[r] : 0;
  const pct = discountCodeToPercent(shopPicker.discount);
  const payPct = 100 - pct;
  const finalPrice = computeShopPrice(base, shopPicker.discount);

  const previewWrap = $('shop-picker-preview');
  if (previewWrap) {
    previewWrap.replaceChildren(
      gameIcon('petals', { type: shopPicker.type, rarity: r, count: 1 }, def, { interactive: false }),
    );
    if (payPct < 100) {
      const tag = document.createElement('span');
      tag.className =
        'shop-slot-ribbon' +
        (payPct <= 50 ? ' half-off' : isCustomDiscountCode(shopPicker.discount) ? ' custom-disc' : '');
      tag.textContent = `${payPct}% 价`;
      tag.title = `按原价的 ${payPct}% 出售（游戏内角标显示 -${pct}%）`;
      previewWrap.append(tag);
    }
  }
  if ($('shop-picker-name')) {
    $('shop-picker-name').textContent = `${allShopTierLabels[r] || ''} ${def.name || '#' + shopPicker.type} (#${shopPicker.type})`;
  }
  const priceEl = $('shop-picker-price');
  if (priceEl) {
    priceEl.replaceChildren();
    if (base <= 0 || finalPrice <= 0) {
      priceEl.textContent = '不可售';
    } else if (payPct < 100 && finalPrice < base) {
      const s = document.createElement('s');
      s.textContent = `${base.toLocaleString('zh-CN')} ★`;
      const strong = document.createElement('strong');
      strong.textContent = `${finalPrice.toLocaleString('zh-CN')} ★`;
      const hint = document.createElement('span');
      hint.className = 'muted';
      hint.textContent = `（${payPct}% 价 · 游戏内 -${pct}%）`;
      priceEl.append(s, ' → ', strong, hint);
    } else {
      const strong = document.createElement('strong');
      strong.textContent = `${finalPrice.toLocaleString('zh-CN')} ★`;
      priceEl.append(strong);
    }
  }
  for (const btn of document.querySelectorAll('[data-shop-picker-discount]')) {
    const active = Number(btn.dataset.shopPickerDiscount) === shopPicker.discount;
    btn.classList.toggle('active', active);
    btn.setAttribute('aria-pressed', String(active));
  }
  const customDiscInput = $('shop-picker-custom-discount');
  if (customDiscInput && document.activeElement !== customDiscInput) {
    customDiscInput.value = String(payPct);
  }
  if ($('shop-picker-apply')) {
    $('shop-picker-apply').disabled = base <= 0 || finalPrice <= 0;
    $('shop-picker-apply').textContent = `应用到第 #${shopPicker.slotIndex + 1} 格`;
  }
}

function commitShopPickerToDraft() {
  if (!shopPicker || !state.shopOffersDraft[shopPicker.slotIndex]) return false;
  const r = shopPicker.rarity;
  const petal = shopPetalByType(shopPicker.type);
  if (!petal || petalAllPrices(petal)[r] <= 0) return false;
  state.shopOffersDraft[shopPicker.slotIndex] = {
    type: shopPicker.type,
    rarity: r,
    discount: shopPicker.discount,
  };
  renderShopLiveOffers();
  return true;
}

function paintShopPickerCatalog() {
  const catalogEl = $('shop-picker-catalog');
  if (!catalogEl || !shopPicker) return;
  const query = ($('shop-picker-search')?.value || '').trim().toLowerCase();
  const r = shopPicker.rarity;
  const eligible = shopEligiblePetalsForRarity(r).filter((p) => matchesCatalogQuery(p, query));
  catalogEl.replaceChildren(
    ...eligible.map((petal) => {
      const def = shopPetalDefByType(petal.type, petal.name);
      const priceVal = petalAllPrices(petal)[r];
      const tile = document.createElement('button');
      tile.type = 'button';
      tile.className = 'shop-picker-tile' + (petal.type === shopPicker.type ? ' selected' : '');
      tile.dataset.type = String(petal.type);
      tile.setAttribute('aria-pressed', String(petal.type === shopPicker.type));
      tile.title = `${allShopTierLabels[r]} ${petal.name} (#${petal.type}) · 原价 ${priceVal.toLocaleString('zh-CN')} ★`;

      const iconWrap = document.createElement('span');
      iconWrap.className = 'shop-picker-tile-icon';
      iconWrap.append(
        gameIcon('petals', { type: petal.type, rarity: r, count: 1 }, def, { interactive: false }),
      );

      const name = document.createElement('span');
      name.className = 'shop-picker-tile-name';
      name.textContent = petal.name;

      const price = document.createElement('span');
      price.className = 'shop-picker-tile-price';
      price.textContent = `${formatCompactStars(priceVal)} ★`;

      tile.append(iconWrap, name, price);
      const customRp = petalAllCustomRarityPrices(petal);
      const hasCustomTier = petal.customMultiplier !== null || customRp[r] !== null;
      if (hasCustomTier) {
        const customDot = document.createElement('span');
        customDot.className = 'shop-picker-custom-dot';
        customDot.title = '自定义定价';
        tile.append(customDot);
      }

      tile.addEventListener('click', () => {
        shopPicker.type = petal.type;
        for (const node of catalogEl.children) {
          const isSel = Number(node.dataset.type) === petal.type;
          node.classList.toggle('selected', isSel);
          node.setAttribute('aria-pressed', String(isSel));
        }
        paintShopPickerPreview();
      });
      tile.addEventListener('dblclick', () => {
        shopPicker.type = petal.type;
        if (commitShopPickerToDraft()) $('shop-offer-dialog')?.close();
      });
      return tile;
    }),
  );
  if ($('shop-picker-empty')) $('shop-picker-empty').hidden = eligible.length > 0;
  paintShopPickerPreview();
}

function loadShopPickerSlot(slotIndex) {
  const offer = state.shopOffersDraft[slotIndex];
  if (!offer) return;
  shopPicker = {
    slotIndex,
    rarity: offer.rarity,
    type: offer.type,
    discount: offer.discount,
  };
  if ($('shop-picker-title')) $('shop-picker-title').textContent = `选择第 #${slotIndex + 1} 格商品`;
  if ($('shop-picker-prev')) $('shop-picker-prev').disabled = slotIndex <= 0;
  if ($('shop-picker-next')) $('shop-picker-next').disabled = slotIndex >= state.shopOffersDraft.length - 1;
  paintShopPickerRarities();
  paintShopPickerCatalog();
}

function openShopOfferPicker(slotIndex) {
  const dialog = $('shop-offer-dialog');
  if (!dialog || !state.shopLive || !state.shopOffersDraft[slotIndex]) return;
  if ($('shop-picker-search')) $('shop-picker-search').value = '';
  loadShopPickerSlot(slotIndex);
  if (!dialog.open) dialog.showModal();
  $('shop-picker-search')?.focus();
}

$('shop-picker-search')?.addEventListener('input', paintShopPickerCatalog);
for (const btn of document.querySelectorAll('[data-shop-picker-discount]')) {
  btn.addEventListener('click', () => {
    if (!shopPicker) return;
    shopPicker.discount = Number(btn.dataset.shopPickerDiscount);
    if ($('shop-picker-custom-discount')) {
      $('shop-picker-custom-discount').value = String(discountCodeToPayPercent(shopPicker.discount));
    }
    paintShopPickerPreview();
  });
}
$('shop-picker-custom-discount')?.addEventListener('input', () => {
  if (!shopPicker) return;
  const raw = ($('shop-picker-custom-discount')?.value || '').trim();
  if (raw === '') {
    shopPicker.discount = 0;
    paintShopPickerPreview();
    return;
  }
  const payPct = Math.floor(Number(raw));
  if (Number.isFinite(payPct) && payPct >= 1 && payPct <= 100) {
    shopPicker.discount = payPercentToDiscountCode(payPct);
    paintShopPickerPreview();
  }
});
$('shop-picker-edit-pricing')?.addEventListener('click', () => {
  if (!shopPicker) return;
  const targetType = shopPicker.type;
  $('shop-offer-dialog')?.close();
  state.shopPriceFilter = 'all';
  if ($('shop-price-search')) $('shop-price-search').value = '';
  state.shopSelectedPetalType = targetType;
  renderShopPetalGrid(targetType);
  const card = $('shop-pricing-card');
  card?.scrollIntoView({ behavior: 'smooth', block: 'start' });
  pulseHighlight(card);
});
$('shop-picker-prev')?.addEventListener('click', () => {
  if (!shopPicker || shopPicker.slotIndex <= 0) return;
  commitShopPickerToDraft();
  loadShopPickerSlot(shopPicker.slotIndex - 1);
});
$('shop-picker-next')?.addEventListener('click', () => {
  if (!shopPicker || shopPicker.slotIndex >= state.shopOffersDraft.length - 1) return;
  commitShopPickerToDraft();
  loadShopPickerSlot(shopPicker.slotIndex + 1);
});
for (const id of ['shop-picker-close', 'shop-picker-cancel']) {
  $(id)?.addEventListener('click', () => $('shop-offer-dialog')?.close());
}
$('shop-offer-form')?.addEventListener('submit', (event) => {
  event.preventDefault();
  if (commitShopPickerToDraft()) $('shop-offer-dialog')?.close();
});

function shopPetalPreviewRarity(petal) {
  const existing = petalAllExisting(petal);
  for (let r = 7; r >= 0; --r) {
    if (existing[r]) return r;
  }
  for (let r = 9; r >= 8; --r) {
    if (existing[r]) return r;
  }
  const def = state.catalog.find((c) => c.type === petal?.type);
  return def?.rarities?.[def.rarities.length - 1] ?? 4;
}

function makeShopPetalIcon(petal) {
  const def = state.catalog.find((c) => c.type === petal.type) || { type: petal.type, name: petal.name };
  return gameIcon(
    'petals',
    { type: petal.type, rarity: shopPetalPreviewRarity(petal), count: 1 },
    def,
    { interactive: false },
  );
}

function savedAllShopBasePrices() {
  if (Array.isArray(state.shopLive?.allRarityBasePrices) && state.shopLive.allRarityBasePrices.length === 10) {
    return [...state.shopLive.allRarityBasePrices];
  }
  const out = [...defaultAllShopBasePrices];
  const leg = state.shopLive?.rarityBasePrices;
  if (Array.isArray(leg) && leg.length === 4) {
    for (let i = 0; i < 4; ++i) out[4 + i] = leg[i];
  }
  return out;
}

function updateShopPricingDirty() {
  const el = $('shop-pricing-dirty');
  if (!el || !state.shopLive || !state.shopPricingDraft) return;
  const saved = {
    allRarityBasePrices: savedAllShopBasePrices(),
    petalMultipliers: state.shopLive.petalMultipliers,
    petalRarityPrices: clonePetalRarityPrices(state.shopLive.petalRarityPrices || {}),
    customPricedPetalsInRandomShop: state.shopLive.customPricedPetalsInRandomShop,
  };
  const draft = {
    allRarityBasePrices: state.shopPricingDraft.allRarityBasePrices,
    petalMultipliers: state.shopPricingDraft.petalMultipliers,
    petalRarityPrices: state.shopPricingDraft.petalRarityPrices,
    customPricedPetalsInRandomShop: state.shopPricingDraft.customPricedPetalsInRandomShop,
  };
  const changed = JSON.stringify(saved) !== JSON.stringify(draft);
  el.textContent = changed ? '有未保存的定价修改' : '';
}

function renderShopPetalGrid(preserveType) {
  const grid = $('shop-petal-grid');
  if (!grid || !state.shopLive || !state.shopPricingDraft) return;
  const query = ($('shop-price-search')?.value || '').trim().toLowerCase();
  const mults = state.shopPricingDraft.petalMultipliers || {};
  const rarityPrices = state.shopPricingDraft.petalRarityPrices || {};
  const allPetals = (state.shopLive.petals || []).filter((p) => petalAllExisting(p).some(Boolean));
  const unpricedPetals = allPetals.filter((p) => p.defaultMultiplier === null);
  const customPetals = allPetals.filter(
    (p) =>
      Object.prototype.hasOwnProperty.call(mults, String(p.type)) ||
      Object.prototype.hasOwnProperty.call(rarityPrices, String(p.type)),
  );

  if ($('shop-filter-count-unpriced')) $('shop-filter-count-unpriced').textContent = `(${unpricedPetals.length})`;
  if ($('shop-filter-count-custom')) $('shop-filter-count-custom').textContent = `(${customPetals.length})`;
  if ($('shop-filter-count-all')) $('shop-filter-count-all').textContent = `(${allPetals.length})`;

  for (const tab of document.querySelectorAll('[data-shop-filter]')) {
    tab.classList.toggle('active', tab.dataset.shopFilter === state.shopPriceFilter);
  }

  let pool = allPetals;
  if (!query) {
    if (state.shopPriceFilter === 'unpriced') pool = unpricedPetals;
    else if (state.shopPriceFilter === 'custom') pool = customPetals;
  }
  const filtered = query
    ? allPetals.filter((p) => matchesCatalogQuery(p, query))
    : pool;

  const targetType = preserveType ?? state.shopSelectedPetalType;
  if (filtered.length > 0 && !filtered.some((p) => p.type === targetType)) {
    state.shopSelectedPetalType = filtered[0].type;
  } else if (filtered.some((p) => p.type === targetType)) {
    state.shopSelectedPetalType = targetType;
  }

  grid.replaceChildren();
  if (filtered.length === 0) {
    const empty = document.createElement('p');
    empty.className = 'muted';
    empty.style.gridColumn = '1 / -1';
    empty.style.margin = '12px 4px';
    empty.textContent = state.shopPriceFilter === 'custom' && !query
      ? '暂无已自定义定价的花瓣，可切换到「原版未定价」或「全部」挑选。'
      : '没有匹配的可定价花瓣。';
    grid.append(empty);
    syncShopPriceEditorFromSelection();
    return;
  }

  for (const p of filtered) {
    const key = String(p.type);
    const hasCustomMult = Object.prototype.hasOwnProperty.call(mults, key);
    const hasCustomRarity = Object.prototype.hasOwnProperty.call(rarityPrices, key);
    const effMult = hasCustomMult ? Number(mults[key]) : (p.defaultMultiplier == null ? 0 : Number(p.defaultMultiplier));

    const tile = document.createElement('button');
    tile.type = 'button';
    tile.className = 'shop-petal-tile' + (p.type === state.shopSelectedPetalType ? ' selected' : '');
    tile.setAttribute('role', 'option');
    tile.setAttribute('aria-selected', String(p.type === state.shopSelectedPetalType));

    const iconWrap = document.createElement('span');
    iconWrap.className = 'shop-petal-tile-icon';
    iconWrap.append(makeShopPetalIcon(p));

    const info = document.createElement('span');
    info.className = 'shop-petal-tile-info';
    const nameEl = document.createElement('span');
    nameEl.className = 'shop-petal-tile-name';
    nameEl.textContent = p.name;
    nameEl.title = `#${p.type} ${p.name}`;

    const badge = document.createElement('span');
    badge.className = 'shop-petal-tile-badge';
    if (hasCustomRarity && hasCustomMult) {
      badge.classList.add('custom');
      badge.textContent = `×${effMult} + 独立价`;
    } else if (hasCustomRarity) {
      badge.classList.add('custom');
      badge.textContent = '独立稀有度价';
    } else if (hasCustomMult) {
      if (effMult <= 0) {
        badge.classList.add('disabled');
        badge.textContent = '禁售 (0)';
      } else {
        badge.classList.add('custom');
        badge.textContent = `自定义 ×${effMult}`;
      }
    } else if (p.defaultMultiplier === null) {
      badge.classList.add('disabled');
      badge.textContent = '不可购';
    } else {
      badge.textContent = `默认 ×${p.defaultMultiplier}`;
    }

    info.append(nameEl, badge);
    tile.append(iconWrap, info);
    tile.addEventListener('click', () => {
      state.shopSelectedPetalType = p.type;
      for (const el of grid.querySelectorAll('.shop-petal-tile')) {
        el.classList.remove('selected');
        el.setAttribute('aria-selected', 'false');
      }
      tile.classList.add('selected');
      tile.setAttribute('aria-selected', 'true');
      syncShopPriceEditorFromSelection();
    });
    grid.append(tile);
  }
  syncShopPriceEditorFromSelection();
}

function buildShopTierCards(petal) {
  const tierCards = $('shop-price-tier-cards');
  if (!tierCards) return;
  tierCards.replaceChildren();
  if (!petal) return;
  const rp = state.shopPricingDraft?.petalRarityPrices?.[String(petal.type)] || Array(10).fill(null);
  const existing = petalAllExisting(petal);
  allShopTierLabels.forEach((label, r) => {
    const exists = Boolean(existing[r]);
    const card = document.createElement('div');
    card.className = 'shop-tier-card';
    card.dataset.tierIdx = String(r);

    const top = document.createElement('div');
    top.className = 'shop-tier-card-top';
    const lbl = document.createElement('span');
    lbl.className = 'shop-tier-card-label';
    lbl.textContent = label;
    lbl.style.color = rarityColors[r];
    const modeTag = document.createElement('span');
    modeTag.className = 'shop-tier-card-mode';
    top.append(lbl, modeTag);

    const val = document.createElement('div');
    val.className = 'shop-tier-card-price';

    card.append(top, val);

    if (exists) {
      const inputWrap = document.createElement('div');
      inputWrap.className = 'shop-tier-card-input-wrap';
      const input = document.createElement('input');
      input.type = 'number';
      input.min = '0';
      input.max = '4294967294';
      input.step = '1';
      input.placeholder = '按倍率';
      input.value = rp[r] !== null && rp[r] !== undefined ? String(rp[r]) : '';
      input.setAttribute('aria-label', `${petal.name} ${label} 独立 Stars 价格（留空按倍率，0 单独禁售）`);
      input.addEventListener('input', () => {
        const raw = input.value.trim();
        if (raw === '') {
          setDraftRarityPrice(petal.type, r, null);
        } else {
          const parsed = Math.floor(Number(raw));
          if (Number.isFinite(parsed) && parsed >= 0 && parsed <= 4294967294) {
            setDraftRarityPrice(petal.type, r, parsed);
          }
        }
        updateShopPricePreview();
        updateShopPricingDirty();
        renderShopPriceOverridesList();
      });

      const resetBtn = document.createElement('button');
      resetBtn.type = 'button';
      resetBtn.className = 'shop-tier-reset-btn';
      resetBtn.title = '清空独立价，恢复按倍率计算';
      resetBtn.textContent = '×';
      resetBtn.addEventListener('click', () => {
        input.value = '';
        setDraftRarityPrice(petal.type, r, null);
        updateShopPricePreview();
        updateShopPricingDirty();
        renderShopPriceOverridesList();
      });

      inputWrap.append(input, resetBtn);
      card.append(inputWrap);
    }
    tierCards.append(card);
  });
}

function updateShopPricePreview() {
  const preview = $('shop-price-preview');
  const tierCards = $('shop-price-tier-cards');
  if (!state.shopLive || !state.shopPricingDraft) return;
  const petal = shopPetalByType(state.shopSelectedPetalType);
  if (!petal) {
    if (preview) preview.textContent = '请选择左侧花瓣进行定价。';
    if (tierCards) tierCards.replaceChildren();
    return;
  }
  const rawMult = $('shop-price-mult')?.value ?? '';
  const mult = rawMult === '' ? null : Number(rawMult);

  for (const chip of document.querySelectorAll('[data-shop-mult]')) {
    const chipVal = Number(chip.dataset.shopMult);
    chip.classList.toggle('active', mult !== null && Number.isFinite(mult) && Math.abs(mult - chipVal) < 1e-6);
  }

  const validMult = mult !== null && Number.isFinite(mult) && mult >= 0 && mult <= 100000;
  const f32 = validMult ? Math.fround(mult) : null;
  const info = effectivePetalPricesForDraft(petal, state.shopPricingDraft, f32 ?? 0);
  const existing = petalAllExisting(petal);

  if (tierCards) {
    for (const card of tierCards.children) {
      const idx = Number(card.dataset.tierIdx);
      const exists = Boolean(existing[idx]);
      const exact = info.rarityPrices[idx];
      const hasOverride = exact !== null && exact !== undefined;
      const price = info.prices[idx];
      const blocked = !exists || price <= 0;
      card.classList.toggle('blocked', blocked);
      card.classList.toggle('is-override', exists && hasOverride);

      const modeTag = card.querySelector('.shop-tier-card-mode');
      if (modeTag) {
        if (!exists) modeTag.textContent = '无此级';
        else if (hasOverride) modeTag.textContent = exact === 0 ? '单独禁售' : '独立价';
        else modeTag.textContent = '按倍率';
      }
      const val = card.querySelector('.shop-tier-card-price');
      if (val) {
        if (!exists) val.textContent = '—';
        else if (price <= 0) val.textContent = '不可购买';
        else val.textContent = `${price.toLocaleString('zh-CN')} ★`;
      }
      const resetBtn = card.querySelector('.shop-tier-reset-btn');
      if (resetBtn) resetBtn.hidden = !hasOverride;
    }
  }

  if ($('remove-shop-price-petal')) {
    $('remove-shop-price-petal').disabled = !info.hasCustom;
  }

  if (!preview) return;
  if (!validMult && !info.hasCustomRarity) {
    preview.textContent = `${petal.name} (#${petal.type})：请输入 0 ~ 100000 之间的价格倍率，或直接为单个稀有度填入独立 Stars 价格。`;
    return;
  }
  const anySellable = info.prices.some((p) => p > 0);
  if (!anySellable) {
    preview.textContent = `${petal.name} (#${petal.type})：当前全稀有度均不可购买 / 商店禁售。`;
    return;
  }
  const overrideCount = info.rarityPrices.filter((v) => v !== null && v !== undefined).length;
  const overrideNote = overrideCount > 0 ? ` · 已独立设定 ${overrideCount} 个稀有度价格` : '';
  const randomNote =
    petal.defaultMultiplier === null && !state.shopPricingDraft.customPricedPetalsInRandomShop
      ? '（保存后可手动上架；若需参与随机轮换请勾选上方随机轮换开关）'
      : '（点击下方「保存此花瓣定价」后即时生效并同步客户端）';
  preview.textContent = `${petal.name} (#${petal.type}) 通用倍率 ×${f32 ?? 0}${overrideNote} ${randomNote}`;
}

function syncShopPriceEditorFromSelection() {
  if (!state.shopLive || !state.shopPricingDraft) return;
  const petal = shopPetalByType(state.shopSelectedPetalType);
  const iconEl = $('shop-editor-icon');
  const titleEl = $('shop-editor-title');
  const badgesEl = $('shop-editor-badges');
  if (!petal) {
    if (iconEl) iconEl.replaceChildren();
    if (titleEl) titleEl.textContent = '请选择左侧花瓣';
    if (badgesEl) badgesEl.replaceChildren();
    buildShopTierCards(null);
    updateShopPricePreview();
    return;
  }
  if (iconEl) iconEl.replaceChildren(makeShopPetalIcon(petal));
  if (titleEl) titleEl.textContent = `${petal.name} (#${petal.type})`;
  const mults = state.shopPricingDraft.petalMultipliers;
  const key = String(petal.type);
  const hasCustomMult = Object.prototype.hasOwnProperty.call(mults, key);
  const hasCustomRarity = Object.prototype.hasOwnProperty.call(state.shopPricingDraft.petalRarityPrices || {}, key);
  const value = hasCustomMult
    ? mults[key]
    : petal.defaultMultiplier == null
      ? 0
      : petal.defaultMultiplier;
  if (badgesEl) {
    badgesEl.replaceChildren();
    const addBadge = (text, cls = 'shop-tag') => {
      const span = document.createElement('span');
      span.className = cls;
      span.textContent = text;
      badgesEl.append(span);
    };
    if (petal.defaultMultiplier === null) addBadge('原版未定价（默认不可购）', 'shop-tag');
    else addBadge(`原版默认 ×${petal.defaultMultiplier}`, 'shop-tag');
    if (hasCustomMult) {
      addBadge(Number(mults[key]) === 0 ? '自定义倍率：禁售' : `自定义倍率：×${mults[key]}`, Number(mults[key]) === 0 ? 'shop-tag disabled' : 'shop-tag');
    }
    if (hasCustomRarity) {
      addBadge('含独立稀有度价', 'shop-tag');
    }
  }
  if ($('shop-price-mult')) $('shop-price-mult').value = String(value);
  if ($('shop-price-target-stars')) $('shop-price-target-stars').value = '';
  if ($('remove-shop-price-petal')) $('remove-shop-price-petal').disabled = !(hasCustomMult || hasCustomRarity);
  buildShopTierCards(petal);
  updateShopPricePreview();
}

async function saveShopPricingPayload(successText) {
  if (!state.shopPricingDraft) return false;
  const bases = shopBaseIds.map((id) => Math.floor(Number($(id)?.value)));
  if (bases.some((v) => !Number.isInteger(v) || v < 1 || v > 1000000000)) {
    message('shop-pricing-status', errors['invalid-shop-pricing'], true);
    return false;
  }
  state.shopPricingDraft.allRarityBasePrices = bases;
  state.shopPricingDraft.rarityBasePrices = bases.slice(4, 8);
  const buttons = ['save-shop-pricing', 'add-shop-price-override', 'disable-shop-price-petal', 'remove-shop-price-petal']
    .map((id) => $(id))
    .filter(Boolean);
  buttons.forEach((b) => { b.disabled = true; });
  message('shop-pricing-status', '');
  try {
    const result = await api('shop/pricing', {
      method: 'PUT',
      body: JSON.stringify(state.shopPricingDraft),
    });
    applyShopLiveState(result);
    const text = successText || '花瓣自由定价已保存并即时生效（客户端商店已自动同步价格）。';
    message('shop-pricing-status', text);
    toast(text);
    return true;
  } catch (error) {
    message('shop-pricing-status', error.message, true);
    toast(error.message, true);
    return false;
  } finally {
    buttons.forEach((b) => { b.disabled = false; });
    syncShopPriceEditorFromSelection();
  }
}

function renderShopPriceOverridesList() {
  const container = $('shop-price-overrides');
  const countEl = $('shop-overrides-count');
  if (!container || !state.shopLive || !state.shopPricingDraft) return;
  const mults = state.shopPricingDraft.petalMultipliers || {};
  const rarityMap = state.shopPricingDraft.petalRarityPrices || {};
  const allTypes = [...new Set([...Object.keys(mults), ...Object.keys(rarityMap)].map(Number))]
    .filter((n) => Number.isInteger(n) && n >= 1)
    .sort((a, b) => a - b);
  if (countEl) countEl.textContent = allTypes.length ? `${allTypes.length} 项` : '0 项';
  container.replaceChildren();
  if (allTypes.length === 0) {
    const empty = document.createElement('p');
    empty.className = 'muted';
    empty.textContent = '暂无自定义花瓣定价（原版未定价花瓣默认不可购买）。';
    container.append(empty);
    updateShopPricingDirty();
    return;
  }
  for (const type of allTypes) {
    const key = String(type);
    const petal = shopPetalByType(type);
    const hasCustomMult = Object.prototype.hasOwnProperty.call(mults, key);
    const hasCustomRarity = Object.prototype.hasOwnProperty.call(rarityMap, key);
    const mult = hasCustomMult
      ? Number(mults[key])
      : petal?.defaultMultiplier == null
        ? 0
        : Number(petal.defaultMultiplier);

    const row = document.createElement('div');
    row.className = 'shop-override-row';

    const iconWrap = document.createElement('span');
    iconWrap.className = 'shop-override-icon';
    if (petal) iconWrap.append(makeShopPetalIcon(petal));

    const nameEl = document.createElement('span');
    nameEl.className = 'shop-override-name';
    nameEl.textContent = `#${type} ${petal ? petal.name : ''}`;
    nameEl.style.cursor = 'pointer';
    nameEl.title = '点击在上方编辑此花瓣';
    nameEl.addEventListener('click', () => {
      state.shopPriceFilter = 'custom';
      state.shopSelectedPetalType = type;
      renderShopPetalGrid(type);
    });
    if (petal && petal.defaultMultiplier === null) {
      const tag = document.createElement('span');
      tag.className = 'shop-tag';
      tag.textContent = '原版未定价';
      nameEl.append(tag);
    }
    if (hasCustomRarity) {
      const tag = document.createElement('span');
      tag.className = 'shop-tag';
      tag.textContent = '独立稀有度价';
      nameEl.append(tag);
    }
    if (hasCustomMult && mult === 0 && !hasCustomRarity) {
      const tag = document.createElement('span');
      tag.className = 'shop-tag disabled';
      tag.textContent = '禁售';
      nameEl.append(tag);
    }

    const multInput = document.createElement('input');
    multInput.type = 'number';
    multInput.min = '0';
    multInput.max = '100000';
    multInput.step = 'any';
    multInput.className = 'shop-override-mult';
    multInput.value = String(mult);
    multInput.setAttribute('aria-label', `${petal ? petal.name : '#' + type} 价格倍率`);

    const pricesEl = document.createElement('span');
    pricesEl.className = 'shop-override-prices';
    const paintRowPrices = () => {
      if (!petal) {
        pricesEl.textContent = '';
        return;
      }
      const info = effectivePetalPricesForDraft(petal, state.shopPricingDraft);
      const parts = [];
      allShopTierShort.forEach((shortLbl, r) => {
        if (info.prices[r] > 0) {
          const mark = info.rarityPrices[r] !== null && info.rarityPrices[r] !== undefined ? '*' : '';
          parts.push(`${shortLbl}${mark}:${formatCompactStars(info.prices[r])}★`);
        }
      });
      pricesEl.textContent = parts.length ? parts.join(' · ') : '商店禁售';
    };
    paintRowPrices();

    multInput.addEventListener('input', () => {
      const parsed = Number(multInput.value);
      if (Number.isFinite(parsed) && parsed >= 0 && parsed <= 100000) {
        state.shopPricingDraft.petalMultipliers[key] = Math.fround(parsed);
        paintRowPrices();
        updateShopPricingDirty();
        if (state.shopSelectedPetalType === type && $('shop-price-mult')) {
          $('shop-price-mult').value = String(Math.fround(parsed));
          updateShopPricePreview();
        }
      }
    });

    const saveRowBtn = document.createElement('button');
    saveRowBtn.type = 'button';
    saveRowBtn.className = 'chip-btn accent';
    saveRowBtn.textContent = '保存';
    saveRowBtn.addEventListener('click', () => {
      const parsed = Number(multInput.value);
      if (!Number.isFinite(parsed) || parsed < 0 || parsed > 100000) {
        message('shop-pricing-status', errors['invalid-shop-pricing'], true);
        return;
      }
      if (hasCustomMult || !hasCustomRarity || Math.abs(Math.fround(parsed) - mult) > 1e-6) {
        state.shopPricingDraft.petalMultipliers[key] = Math.fround(parsed);
      }
      saveShopPricingPayload(`已保存 ${petal ? petal.name : '#' + type} 定价。`);
    });

    const removeBtn = document.createElement('button');
    removeBtn.type = 'button';
    removeBtn.className = 'chip-btn';
    removeBtn.textContent = '恢复默认';
    removeBtn.addEventListener('click', () => {
      delete state.shopPricingDraft.petalMultipliers[key];
      delete state.shopPricingDraft.petalRarityPrices[key];
      saveShopPricingPayload(`已将 ${petal ? petal.name : '#' + type} 恢复为原版默认定价。`);
    });

    row.append(iconWrap, nameEl, multInput, pricesEl, saveRowBtn, removeBtn);
    container.append(row);
  }
  updateShopPricingDirty();
}

function applyShopLiveState(data) {
  const byType = new Map((state.catalog || []).map((p) => [p.type, p]));
  const normalizedPetals = (data.petals || [])
    .map((p) => {
      const cat = byType.get(p.type);
      const rawName = p.rawName || p.name || cat?.rawName || `#${p.type}`;
      const sid = p.sid || cat?.sid || '';
      const name = cat?.name || (sid && PETAL_DISPLAY_OVERRIDES[sid]) || rawName;
      return { ...p, sid, rawName, name };
    })
    .sort(compareByDisplayName);
  const normalizedData = { ...data, petals: normalizedPetals };
  state.shopLive = normalizedData;
  state.shopOffersDraft = (normalizedData.offers || []).map((offer) => ({
    type: offer.type,
    rarity: offer.rarity,
    discount: offer.discount,
  }));
  const allBases = savedAllShopBasePrices();
  state.shopPricingDraft = {
    allRarityBasePrices: allBases,
    rarityBasePrices: allBases.slice(4, 8),
    petalMultipliers: { ...(normalizedData.petalMultipliers || {}) },
    petalRarityPrices: clonePetalRarityPrices(normalizedData.petalRarityPrices || {}),
    customPricedPetalsInRandomShop: Boolean(normalizedData.customPricedPetalsInRandomShop),
  };
  if (state.settings && normalizedData.settingsVersion) {
    state.settings.version = normalizedData.settingsVersion;
  }
  shopBaseIds.forEach((id, r) => {
    if ($(id)) $(id).value = String(state.shopPricingDraft.allRarityBasePrices[r]);
  });
  if ($('shop-custom-in-random')) {
    $('shop-custom-in-random').checked = state.shopPricingDraft.customPricedPetalsInRandomShop;
  }
  renderShopLiveOffers();
  renderShopPetalGrid(state.shopSelectedPetalType);
  renderShopPriceOverridesList();
  state.lockedShops = Array.isArray(normalizedData.lockedGroups) ? normalizedData.lockedGroups : [];
  state.lockedShopsTotal = Number(normalizedData.totalLockedAccounts || 0);
  pruneLockedShopSelection();
  renderLockedShops();
}

const lockedShopSelected = new Set();
const lockedShopExpanded = new Set();

function pruneLockedShopSelection() {
  const valid = new Set((state.lockedShops || []).map((g) => g.signature));
  for (const sig of [...lockedShopSelected]) {
    if (!valid.has(sig)) lockedShopSelected.delete(sig);
  }
  for (const sig of [...lockedShopExpanded]) {
    if (!valid.has(sig)) lockedShopExpanded.delete(sig);
  }
}

function filteredLockedShopGroups() {
  const groups = state.lockedShops || [];
  const rawQuery = ($('locked-shop-search')?.value || '').trim().toLowerCase();
  const rarityVal = $('locked-shop-rarity')?.value || '';
  const discountVal = $('locked-shop-discount')?.value || '';
  const wantRarity = rarityVal === '' ? -1 : Number(rarityVal);
  return groups.filter((group) => {
    if (wantRarity >= 0 && !(group.offers || []).some((o) => o.rarity === wantRarity)) {
      return false;
    }
    if (discountVal === 'all50') {
      if (!group.offers?.length || group.halfOffCount !== group.offers.length) return false;
    } else if (discountVal === 'has50') {
      if (!group.halfOffCount) return false;
    } else if (discountVal === 'custom') {
      if (!(group.offers || []).some((o) => isCustomDiscountCode(o.discount))) return false;
    } else if (discountVal === 'none') {
      if ((group.offers || []).some((o) => discountCodeToPercent(o.discount) > 0)) return false;
    }
    if (rawQuery) {
      const rotStr = `#${group.rotation}`;
      const matchRot = rotStr.includes(rawQuery) || String(group.rotation).includes(rawQuery);
      const matchOffer = (group.offers || []).some((o) => {
        const def = shopPetalDefByType(o.type, o.name || '');
        return (
          (o.name || '').toLowerCase().includes(rawQuery) ||
          (def?.name || '').toLowerCase().includes(rawQuery) ||
          (def?.sid || '').toLowerCase().includes(rawQuery) ||
          `#${o.type}` === rawQuery
        );
      });
      const matchName = (group.sampleNames || []).some((n) => n.toLowerCase().includes(rawQuery));
      const matchId = (group.sampleIds || []).some((id) => id.toLowerCase().includes(rawQuery));
      if (!matchRot && !matchOffer && !matchName && !matchId) return false;
    }
    return true;
  });
}

function updateLockedShopActionBar() {
  const groups = state.lockedShops || [];
  const totalAccounts = groups.reduce((acc, g) => acc + (g.accountCount || 0), 0);
  const filtered = filteredLockedShopGroups();
  if ($('locked-shops-summary')) {
    $('locked-shops-summary').textContent =
      filtered.length === groups.length
        ? `${groups.length} 个排版 · ${totalAccounts} 人`
        : `筛选 ${filtered.length}/${groups.length} 排版 · 共 ${totalAccounts} 人`;
  }
  if ($('shop-nav-locked-count')) {
    $('shop-nav-locked-count').textContent = groups.length > 0 ? String(groups.length) : '';
  }
  const toggleAllBtn = $('locked-shop-toggle-all');
  if (toggleAllBtn) {
    const anyCollapsed = filtered.some((g) => !lockedShopExpanded.has(g.signature));
    toggleAllBtn.disabled = filtered.length === 0;
    toggleAllBtn.textContent = anyCollapsed ? '全部展开' : '全部收起';
  }
  let selAccounts = 0;
  for (const g of groups) {
    if (lockedShopSelected.has(g.signature)) selAccounts += g.accountCount || 0;
  }
  const btn = $('locked-shop-unlock-selected');
  if (btn) {
    btn.disabled = lockedShopSelected.size === 0;
    btn.textContent =
      lockedShopSelected.size > 0
        ? `一键解锁已选（${lockedShopSelected.size} 排版 / ${selAccounts} 人）`
        : '一键解锁已选';
  }
}

function renderLockedShops() {
  const container = $('locked-shop-groups');
  const emptyEl = $('locked-shop-empty');
  if (!container) return;
  const filtered = filteredLockedShopGroups();
  updateLockedShopActionBar();
  container.replaceChildren();
  if (emptyEl) emptyEl.hidden = filtered.length > 0;
  const tierShort = allShopTierShort;
  for (const group of filtered) {
    const expanded = lockedShopExpanded.has(group.signature);
    const card = document.createElement('div');
    card.className = 'locked-shop-group' + (expanded ? '' : ' is-collapsed');
    if (lockedShopSelected.has(group.signature)) card.classList.add('selected');

    const head = document.createElement('div');
    head.className = 'locked-shop-group-head';

    const left = document.createElement('label');
    left.className = 'locked-shop-group-check';
    const cb = document.createElement('input');
    cb.type = 'checkbox';
    cb.checked = lockedShopSelected.has(group.signature);
    cb.addEventListener('change', () => {
      if (cb.checked) lockedShopSelected.add(group.signature);
      else lockedShopSelected.delete(group.signature);
      card.classList.toggle('selected', cb.checked);
      updateLockedShopActionBar();
    });
    const title = document.createElement('strong');
    title.textContent = `第 #${group.rotation} 轮 · ${group.accountCount} 人锁定`;
    left.append(cb, title);

    if (group.halfOffCount > 0) {
      const hasUnder50 = (group.offers || []).some((o) => discountCodeToPayPercent(o.discount) < 50);
      const discWord = hasUnder50 ? '≤50% 价' : '50% 价';
      const tag = document.createElement('span');
      tag.className =
        group.halfOffCount === (group.offers || []).length
          ? 'locked-shop-badge danger'
          : 'locked-shop-badge accent';
      tag.textContent =
        group.halfOffCount === (group.offers || []).length
          ? `全部 ${discWord} (${group.halfOffCount}/${group.offers.length})`
          : `含 ${group.halfOffCount} 格 ${discWord}`;
      left.append(tag);
    }

    const miniStrip = document.createElement('div');
    miniStrip.className = 'locked-shop-mini-strip';
    for (const offer of group.offers || []) {
      const color = rarityColors[offer.rarity] || '#888';
      const def = shopPetalDefByType(offer.type, offer.name || '');
      const dispName = def.name || offer.name || `#${offer.type}`;
      const payPct = discountCodeToPayPercent(offer.discount);
      const mini = document.createElement('span');
      mini.className = 'locked-shop-mini-item';
      mini.style.setProperty('--slot-rarity', color);
      mini.title = `${allShopTierLabels[offer.rarity] || ''} ${dispName}${payPct < 100 ? ` (${payPct}% 价)` : ''}${offer.price > 0 ? ` · ${offer.price.toLocaleString('zh-CN')} ★` : ''}`;
      mini.append(gameIcon('petals', { type: offer.type, rarity: offer.rarity, count: 1 }, def, { interactive: false }));
      if (payPct < 100) {
        const discTag = document.createElement('span');
        discTag.className = 'locked-shop-mini-disc';
        discTag.textContent = `${payPct}`;
        mini.append(discTag);
      }
      miniStrip.append(mini);
    }

    const actions = document.createElement('div');
    actions.className = 'locked-shop-head-actions';

    const toggleBtn = document.createElement('button');
    toggleBtn.type = 'button';
    toggleBtn.className = 'chip-btn';
    toggleBtn.textContent = expanded ? '收起' : '展开';
    toggleBtn.addEventListener('click', () => {
      if (lockedShopExpanded.has(group.signature)) lockedShopExpanded.delete(group.signature);
      else lockedShopExpanded.add(group.signature);
      const isExp = lockedShopExpanded.has(group.signature);
      card.classList.toggle('is-collapsed', !isExp);
      toggleBtn.textContent = isExp ? '收起' : '展开';
      updateLockedShopActionBar();
    });

    const unlockOneBtn = document.createElement('button');
    unlockOneBtn.type = 'button';
    unlockOneBtn.className = 'chip-btn danger';
    unlockOneBtn.textContent = `仅解锁此排版（${group.accountCount} 人）`;
    unlockOneBtn.addEventListener('click', () => {
      unlockLockedShopSignatures(
        [group.signature],
        `第 #${group.rotation} 轮排版（${group.accountCount} 人）`,
      );
    });

    actions.append(toggleBtn, unlockOneBtn);
    head.append(left, miniStrip, actions);

    const grid = document.createElement('div');
    grid.className = 'locked-shop-grid';
    for (const offer of group.offers || []) {
      const slotEl = document.createElement('div');
      slotEl.className = 'locked-shop-slot';
      const color = rarityColors[offer.rarity] || '#888';
      slotEl.style.setProperty('--slot-rarity', color);
      const def = shopPetalDefByType(offer.type, offer.name || '');

      const iconWrap = document.createElement('div');
      iconWrap.className = 'locked-shop-slot-icon';
      iconWrap.append(
        gameIcon('petals', { type: offer.type, rarity: offer.rarity, count: 1 }, def, { interactive: false }),
      );

      const info = document.createElement('div');
      info.className = 'locked-shop-slot-info';

      const topRow = document.createElement('div');
      topRow.className = 'locked-shop-slot-top';
      const tierEl = document.createElement('span');
      tierEl.className = 'locked-shop-tier';
      tierEl.style.color = color;
      tierEl.textContent = tierShort[offer.rarity] || `R${offer.rarity}`;
      topRow.append(tierEl);
      const pct = discountCodeToPercent(offer.discount);
      const payPct = 100 - pct;
      if (payPct < 100) {
        const disc = document.createElement('span');
        disc.className =
          'locked-shop-disc' +
          (payPct <= 50 ? ' half-off' : isCustomDiscountCode(offer.discount) ? ' custom-disc' : '');
        disc.textContent = `${payPct}%`;
        disc.title = `按原价的 ${payPct}% 出售（游戏内 -${pct}%）`;
        topRow.append(disc);
      }

      const nameEl = document.createElement('div');
      nameEl.className = 'locked-shop-slot-name';
      nameEl.textContent = def.name || offer.name || `#${offer.type}`;
      nameEl.title = `${allShopTierLabels[offer.rarity] || ''} ${nameEl.textContent}`;

      const priceEl = document.createElement('div');
      priceEl.className = 'locked-shop-slot-price';
      priceEl.textContent = offer.price > 0 ? `${formatCompactStars(offer.price)} ★` : '—';
      if (offer.price > 0) priceEl.title = `${offer.price.toLocaleString('zh-CN')} ★`;

      info.append(topRow, nameEl, priceEl);
      slotEl.append(iconWrap, info);
      grid.append(slotEl);
    }

    const playersEl = document.createElement('div');
    playersEl.className = 'locked-shop-players muted';
    const samples = group.sampleNames || [];
    const shown = samples.slice(0, 12).join('、');
    const extra = group.accountCount > samples.slice(0, 12).length
      ? ` 等共 ${group.accountCount} 人`
      : `（共 ${group.accountCount} 人）`;
    playersEl.textContent = samples.length ? `锁定玩家：${shown}${extra}` : `共 ${group.accountCount} 人锁定`;

    card.append(head, grid, playersEl);
    container.append(card);
  }
}

async function loadLockedShops() {
  if (!$('locked-shops-section') || !state.authorized) return;
  try {
    const data = await api('shop/locked');
    state.lockedShops = Array.isArray(data.lockedGroups) ? data.lockedGroups : [];
    state.lockedShopsTotal = Number(data.totalLockedAccounts || 0);
    pruneLockedShopSelection();
    renderLockedShops();
    message('locked-shop-status', '');
  } catch (error) {
    message('locked-shop-status', error.message, true);
  }
}

async function unlockLockedShopSignatures(signatures, label) {
  if (!signatures.length) return;
  const note = window.prompt(
    `确定强制解锁「${label}」的个人锁定商店吗？\n解锁后这些玩家将立即同步最新公共商店，其他锁定商店不受影响，且支持一键撤销。\n\n可填写备注（留空跳过）：`,
    '',
  );
  if (note === null) return;
  const btn = $('locked-shop-unlock-selected');
  if (btn) btn.disabled = true;
  message('locked-shop-status', '');
  try {
    const res = await api('shop/unlock-locked', {
      method: 'POST',
      body: JSON.stringify({ signatures, note: note.trim() }),
    });
    for (const sig of signatures) lockedShopSelected.delete(sig);
    state.lastShopUnlock = {
      auditId: res.auditId,
      matchedGroups: res.matchedGroups,
      unlockedAccounts: res.unlockedAccounts,
    };
    const banner = $('locked-shop-last-undo');
    if (banner) {
      banner.hidden = false;
      $('locked-shop-last-undo-text').textContent =
        `刚刚解锁了 ${res.matchedGroups} 个排版（${res.unlockedAccounts} 人已同步新商店 · 记录 #${res.auditId}）`;
    }
    const text = `已精准解锁 ${res.matchedGroups} 个排版，共 ${res.unlockedAccounts} 名玩家已切换至当前商店（#${res.auditId}，可撤销）。`;
    message('locked-shop-status', text);
    toast(text);
    await loadLockedShops();
  } catch (error) {
    message('locked-shop-status', error.message, true);
    toast(error.message, true);
  } finally {
    updateLockedShopActionBar();
  }
}

$('reload-locked-shops')?.addEventListener('click', loadLockedShops);
$('locked-shop-search')?.addEventListener('input', renderLockedShops);
$('locked-shop-rarity')?.addEventListener('change', renderLockedShops);
$('locked-shop-discount')?.addEventListener('change', renderLockedShops);
$('locked-shop-select-all')?.addEventListener('click', () => {
  for (const g of filteredLockedShopGroups()) lockedShopSelected.add(g.signature);
  renderLockedShops();
});
$('locked-shop-clear-sel')?.addEventListener('click', () => {
  lockedShopSelected.clear();
  renderLockedShops();
});
$('locked-shop-toggle-all')?.addEventListener('click', () => {
  const filtered = filteredLockedShopGroups();
  const anyCollapsed = filtered.some((g) => !lockedShopExpanded.has(g.signature));
  if (anyCollapsed) {
    for (const g of filtered) lockedShopExpanded.add(g.signature);
  } else {
    for (const g of filtered) lockedShopExpanded.delete(g.signature);
  }
  renderLockedShops();
});
$('locked-shop-unlock-selected')?.addEventListener('click', () => {
  const sigs = [...lockedShopSelected];
  if (!sigs.length) return;
  const accounts = (state.lockedShops || [])
    .filter((g) => lockedShopSelected.has(g.signature))
    .reduce((sum, g) => sum + (g.accountCount || 0), 0);
  unlockLockedShopSignatures(sigs, `已选 ${sigs.length} 个排版（${accounts} 人）`);
});
$('locked-shop-last-undo-btn')?.addEventListener('click', async () => {
  if (!state.lastShopUnlock?.auditId) return;
  const ok = await undoAuditEntry(state.lastShopUnlock.auditId);
  if (ok) {
    state.lastShopUnlock = null;
    if ($('locked-shop-last-undo')) $('locked-shop-last-undo').hidden = true;
    await loadLockedShops();
  }
});

async function loadShopLive() {
  if (!$('shop-live-card') || !state.authorized) return;
  try {
    const data = await api('shop');
    applyShopLiveState(data);
    state.syncedAt.shop = '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
    updateRefresh();
    message('shop-offers-status', '');
    message('shop-pricing-status', '');
  } catch (error) {
    message('shop-offers-status', error.message, true);
  }
}

$('reload-shop-live')?.addEventListener('click', loadShopLive);

$('save-shop-offers')?.addEventListener('click', async () => {
  if (!state.shopLive || state.shopOffersDraft.length !== 10) return;
  const btn = $('save-shop-offers');
  btn.disabled = true;
  message('shop-offers-status', '');
  try {
    const result = await api('shop', {
      method: 'PUT',
      body: JSON.stringify({
        offers: state.shopOffersDraft,
        resetTimer: Boolean($('shop-reset-timer')?.checked),
      }),
    });
    applyShopLiveState(result);
    const text = '实时商店在售商品已保存并推送至所有在线玩家。';
    message('shop-offers-status', text);
    toast(text);
  } catch (error) {
    message('shop-offers-status', error.message, true);
  } finally {
    btn.disabled = false;
  }
});

shopBaseIds.forEach((id, r) => {
  $(id)?.addEventListener('input', () => {
    if (!state.shopPricingDraft) return;
    const val = Math.floor(Number($(id).value));
    if (Number.isInteger(val) && val >= 1 && val <= 1000000000) {
      state.shopPricingDraft.allRarityBasePrices[r] = val;
      state.shopPricingDraft.rarityBasePrices = state.shopPricingDraft.allRarityBasePrices.slice(4, 8);
      updateShopPricePreview();
      renderShopPriceOverridesList();
    }
  });
});

$('reset-shop-base-prices')?.addEventListener('click', () => {
  if (!state.shopPricingDraft) return;
  state.shopPricingDraft.allRarityBasePrices = [...defaultAllShopBasePrices];
  state.shopPricingDraft.rarityBasePrices = defaultAllShopBasePrices.slice(4, 8);
  shopBaseIds.forEach((id, r) => {
    if ($(id)) $(id).value = String(defaultAllShopBasePrices[r]);
  });
  updateShopPricePreview();
  renderShopPriceOverridesList();
});

$('shop-custom-in-random')?.addEventListener('change', () => {
  if (!state.shopPricingDraft) return;
  state.shopPricingDraft.customPricedPetalsInRandomShop = Boolean($('shop-custom-in-random').checked);
  updateShopPricePreview();
  updateShopPricingDirty();
});

for (const tab of document.querySelectorAll('[data-shop-filter]')) {
  tab.addEventListener('click', () => {
    state.shopPriceFilter = tab.dataset.shopFilter || 'unpriced';
    if ($('shop-price-search')) $('shop-price-search').value = '';
    renderShopPetalGrid();
  });
}

$('shop-price-search')?.addEventListener('input', () => renderShopPetalGrid());
$('shop-price-mult')?.addEventListener('input', updateShopPricePreview);

for (const chip of document.querySelectorAll('[data-shop-mult]')) {
  chip.addEventListener('click', () => {
    if ($('shop-price-mult')) $('shop-price-mult').value = chip.dataset.shopMult;
    if ($('shop-price-target-stars')) $('shop-price-target-stars').value = '';
    updateShopPricePreview();
  });
}

function applyTargetStarsToMult() {
  if (!state.shopPricingDraft) return;
  const rawStars = $('shop-price-target-stars')?.value ?? '';
  if (rawStars === '') return;
  const stars = Number(rawStars);
  const rarity = Number($('shop-price-target-rarity')?.value || 7);
  const base = state.shopPricingDraft.allRarityBasePrices[rarity];
  if (!Number.isFinite(stars) || stars < 0 || !base) return;
  const mult = stars === 0 ? 0 : Math.fround(stars / base);
  if ($('shop-price-mult')) $('shop-price-mult').value = String(mult);
  updateShopPricePreview();
}
$('shop-price-target-stars')?.addEventListener('input', applyTargetStarsToMult);
$('shop-price-target-rarity')?.addEventListener('change', applyTargetStarsToMult);

$('add-shop-price-override')?.addEventListener('click', async () => {
  if (!state.shopPricingDraft) return;
  const type = Number(state.shopSelectedPetalType);
  const rawMult = $('shop-price-mult')?.value ?? '';
  const mult = rawMult === '' ? 0 : Number(rawMult);
  if (!Number.isInteger(type) || type < 1 || type > 118 || !Number.isFinite(mult) || mult < 0 || mult > 100000) {
    message('shop-pricing-status', errors['invalid-shop-pricing'], true);
    return;
  }
  const petal = shopPetalByType(type);
  const key = String(type);
  const f32 = Math.fround(mult);
  const hasCustomRarity = Object.prototype.hasOwnProperty.call(
    state.shopPricingDraft.petalRarityPrices || {},
    key,
  );
  const defaultMult = petal?.defaultMultiplier == null ? null : Math.fround(Number(petal.defaultMultiplier));
  const multChangedFromDefault =
    defaultMult === null ? f32 > 0 || !hasCustomRarity : Math.abs(f32 - defaultMult) > 1e-6;
  if (multChangedFromDefault) {
    state.shopPricingDraft.petalMultipliers[key] = f32;
  } else if (hasCustomRarity && !Object.prototype.hasOwnProperty.call(state.shopPricingDraft.petalMultipliers, key)) {
    // Keep only petalRarityPrices when multiplier stays at vanilla default.
  } else if (defaultMult !== null && Math.abs(f32 - defaultMult) <= 1e-6) {
    delete state.shopPricingDraft.petalMultipliers[key];
  } else {
    state.shopPricingDraft.petalMultipliers[key] = f32;
  }
  await saveShopPricingPayload(
    hasCustomRarity
      ? `已保存 ${petal ? petal.name : '#' + type} 定价（含独立稀有度价格）并同步客户端商店。`
      : f32 === 0
        ? `已将 ${petal ? petal.name : '#' + type} 设为禁售并保存生效。`
        : `已保存 ${petal ? petal.name : '#' + type} 定价（×${f32}）并同步客户端商店。`,
  );
});

$('disable-shop-price-petal')?.addEventListener('click', async () => {
  if (!state.shopPricingDraft) return;
  const type = Number(state.shopSelectedPetalType);
  if (!Number.isInteger(type) || type < 1 || type > 118) return;
  const petal = shopPetalByType(type);
  const key = String(type);
  state.shopPricingDraft.petalMultipliers[key] = 0;
  delete state.shopPricingDraft.petalRarityPrices[key];
  if ($('shop-price-mult')) $('shop-price-mult').value = '0';
  await saveShopPricingPayload(`已将 ${petal ? petal.name : '#' + type} 设为禁售并保存生效。`);
});

$('remove-shop-price-petal')?.addEventListener('click', async () => {
  if (!state.shopPricingDraft) return;
  const type = Number(state.shopSelectedPetalType);
  if (!Number.isInteger(type) || type < 1 || type > 118) return;
  const petal = shopPetalByType(type);
  const key = String(type);
  delete state.shopPricingDraft.petalMultipliers[key];
  delete state.shopPricingDraft.petalRarityPrices[key];
  await saveShopPricingPayload(`已将 ${petal ? petal.name : '#' + type} 恢复为原版默认定价。`);
});

$('clear-shop-price-overrides')?.addEventListener('click', async () => {
  if (!state.shopPricingDraft) return;
  if (
    Object.keys(state.shopPricingDraft.petalMultipliers).length === 0 &&
    Object.keys(state.shopPricingDraft.petalRarityPrices || {}).length === 0
  ) {
    return;
  }
  if (!window.confirm('确定清空全部自定义花瓣定价（含独立稀有度价格）并立即保存生效吗？')) return;
  state.shopPricingDraft.petalMultipliers = {};
  state.shopPricingDraft.petalRarityPrices = {};
  await saveShopPricingPayload('已清空全部自定义花瓣定价并恢复默认。');
});

$('save-shop-pricing')?.addEventListener('click', async () => {
  await saveShopPricingPayload();
});

shopCountIds.forEach((id) => $(id).addEventListener('input', () => {
  updateShopCountTotal();
  dirty('settings');
  if ($('shop-rules-dirty')) $('shop-rules-dirty').textContent = '有未保存的轮换规则修改';
}));
$('shop-refresh-seconds').addEventListener('input', () => {
  dirty('settings');
  if ($('shop-rules-dirty')) $('shop-rules-dirty').textContent = '有未保存的轮换规则修改';
});
for (const [id, , type] of gameplayTuningFields) {
  $(id)?.addEventListener(type === 'bool' || id === 'gt-crown-rarity' ? 'change' : 'input', () => dirty('settings'));
}
for (let i = 0; i < 8; ++i) {
  $('gt-craft-' + i)?.addEventListener('input', () => dirty('settings'));
}
$('reset-gameplay-tuning')?.addEventListener('click', () => {
  applyGameplayTuningToForm(defaultGameplayTuning);
  dirty('settings');
  toast('已填入推荐默认玩法参数，点击底部「保存全局设置」生效。');
});
$('level-cap')?.addEventListener('input', () => {
  updateProgressionPreview();
  const cap = Number($('level-cap').value);
  if (Number.isInteger(cap) && cap >= 1 && cap <= 320) applyMaxLevelBounds(cap);
  dirty('settings');
});
$('tp-multiplier')?.addEventListener('input', () => {
  updateProgressionPreview();
  dirty('settings');
});
for (const btn of document.querySelectorAll('[data-level-cap]')) {
  btn.addEventListener('click', () => {
    if (!$('level-cap')) return;
    $('level-cap').value = btn.dataset.levelCap;
    applyMaxLevelBounds(Number(btn.dataset.levelCap));
    updateProgressionPreview();
    dirty('settings');
  });
}
for (const btn of document.querySelectorAll('[data-tp-mult]')) {
  btn.addEventListener('click', () => {
    if (!$('tp-multiplier')) return;
    $('tp-multiplier').value = btn.dataset.tpMult;
    updateProgressionPreview();
    dirty('settings');
  });
}
$('open-batch-level')?.addEventListener('click', () => {
  switchTab('broadcast');
  setTimeout(() => {
    const form = $('broadcast-level-form');
    form?.scrollIntoView({ behavior: 'smooth', block: 'start' });
    pulseHighlight(form);
  }, 60);
});

/* ==================== NOTICES ==================== */
function noticeCharWidth(cp) {
  if (
    (cp >= 0x1100 && cp <= 0x115f) ||
    (cp >= 0x2e80 && cp <= 0xa4cf) ||
    (cp >= 0xac00 && cp <= 0xd7a3) ||
    (cp >= 0xf900 && cp <= 0xfaff) ||
    (cp >= 0xfe10 && cp <= 0xfe6f) ||
    (cp >= 0xff00 && cp <= 0xff60) ||
    (cp >= 0xffe0 && cp <= 0xffe6) ||
    cp >= 0x1f300
  ) {
    return 2;
  }
  return 1;
}

function wrapNoticeLines(text, maxCols = 46) {
  const normalized = String(text || '').replace(/\r\n/g, '\n').replace(/\r/g, '\n');
  const rawParagraphs = normalized.split('\n');
  const out = [];
  const isBreakAfter = (ch) =>
    ch === ' ' ||
    ch === '，' ||
    ch === '。' ||
    ch === '、' ||
    ch === '；' ||
    ch === '：' ||
    ch === '！' ||
    ch === '？' ||
    ch === '）' ||
    ch === '】' ||
    ch === ',' ||
    ch === '.' ||
    ch === ';' ||
    ch === '!' ||
    ch === '?';
  for (const para of rawParagraphs) {
    const trimmed = para.trimEnd();
    if (!trimmed) continue;
    const chars = [...trimmed];
    let pos = 0;
    while (pos < chars.length) {
      let cols = 0;
      let end = pos;
      let lastBreak = -1;
      while (end < chars.length) {
        const w = noticeCharWidth(chars[end].codePointAt(0));
        if (cols + w > maxCols && end > pos) break;
        cols += w;
        if (isBreakAfter(chars[end])) lastBreak = end + 1;
        ++end;
      }
      if (end < chars.length && lastBreak > pos && lastBreak - pos >= Math.floor((end - pos) / 2)) {
        end = lastBreak;
      }
      const line = chars.slice(pos, end).join('').trimEnd();
      if (line) out.push(line);
      pos = end;
      while (pos < chars.length && chars[pos] === ' ') ++pos;
    }
  }
  return out;
}

function updateNotice() {
  const text = $('notice-message').value;
  const bytes = new TextEncoder().encode(text).length;
  const lines = wrapNoticeLines(text, 46);
  const invalidText = !text.trim() || /[\u0000-\u0008\u000b\u000c\u000e-\u001f\u007f]/.test(text);
  const tooManyLines = lines.length > 16;
  const validColor = /^#[0-9a-fA-F]{6}$/.test($('notice-color-hex').value);
  $('notice-length').textContent =
    `${bytes} / 2048 字节 · ${lines.length} / 16 行` + (tooManyLines ? '（超出 16 行上限）' : '');
  $('notice-message').setCustomValidity(
    bytes > 2048 || tooManyLines || (text && invalidText) ? errors['invalid-notice'] : '',
  );
  const preview = $('notice-preview');
  if (preview) {
    preview.style.color = $('notice-color').value;
    if (lines.length === 0) {
      preview.textContent = '通知预览';
    } else {
      preview.replaceChildren(
        ...lines.map((line) => {
          const span = document.createElement('span');
          span.className = 'notice-preview-line';
          span.textContent = line;
          return span;
        }),
      );
    }
  }
  if ($('notice-preview-lines')) {
    $('notice-preview-lines').textContent =
      lines.length > 1 ? `（自动拆分为 ${lines.length} 行依次发送，避免客户端超宽）` : '';
  }
  $('send-notice').disabled =
    state.sendingNotice || invalidText || bytes > 2048 || tooManyLines || lines.length === 0 || !validColor;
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
    const lineInfo = Number(result.lines) > 1 ? `（共 ${result.lines} 行）` : '';
    const text = result.recipients
      ? `已发送至 ${result.recipients} 位在线玩家${lineInfo}。`
      : `当前没有在线玩家，未发送通知${lineInfo}。`;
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

/* ==================== BATCH LEVEL ADJUST ==================== */
function parseTargetUserQueries() {
  const raw = ($('blvl-users')?.value || '').trim();
  if (!raw) return [];
  return [...new Set(raw.split(/[\r\n,，;；\s]+/).map((s) => s.trim()).filter(Boolean))];
}

function setTargetUserQueries(list) {
  const el = $('blvl-users');
  if (!el) return;
  const deduped = [...new Set(list.map((s) => String(s).trim()).filter(Boolean))];
  el.value = deduped.join('\n');
  renderBatchLevelSelectedChips();
  renderBatchLevelCandidates();
  updateBatchLevelSummary();
}

function findUserForBatchQuery(query) {
  const q = String(query || '').trim();
  if (!q) return null;
  const byId = state.userById.get(q);
  if (byId) return byId;
  const byName = state.usersByNameLow.get(q.toLowerCase());
  return byName?.[0] || null;
}

function renderBatchLevelSelectedChips() {
  const container = $('blvl-selected-chips');
  const clearBtn = $('blvl-users-clear');
  if (!container) return;
  const queries = parseTargetUserQueries();
  if (clearBtn) {
    clearBtn.hidden = queries.length === 0;
    clearBtn.textContent = queries.length > 0 ? `清空已选 (${queries.length})` : '清空已选';
  }
  container.hidden = queries.length === 0;
  container.replaceChildren();
  const limit = 40;
  for (const q of queries.slice(0, limit)) {
    const matched = findUserForBatchQuery(q);
    const chip = document.createElement('button');
    chip.type = 'button';
    chip.className = 'winner-chip';
    chip.style.cursor = 'pointer';
    chip.textContent = matched
      ? `${matched.name || matched.id.slice(0, 8)} (Lv.${matched.level}) ×`
      : `${q} ×`;
    chip.title = matched ? `点击移除 ${matched.name} (${matched.id})` : `点击移除 ${q}`;
    chip.addEventListener('click', () => {
      setTargetUserQueries(queries.filter((item) => item !== q));
    });
    container.append(chip);
  }
  if (queries.length > limit) {
    const more = document.createElement('span');
    more.className = 'count-pill';
    more.textContent = `… 还有 ${queries.length - limit} 人（共 ${queries.length} 人）`;
    container.append(more);
  }
}

function parseUserCreatedMs(raw) {
  if (!raw) return NaN;
  const iso = raw.includes('T') ? raw : raw.replace(' ', 'T') + 'Z';
  return Date.parse(iso);
}

function getBatchLevelConditionMatches() {
  const rawMin = ($('blvl-filter-min-lv')?.value || '').trim();
  const rawMax = ($('blvl-filter-max-lv')?.value || '').trim();
  const minLv = rawMin === '' ? null : Number(rawMin);
  const maxLv = rawMax === '' ? null : Number(rawMax);
  const rawAfter = ($('blvl-filter-after')?.value || '').trim();
  const afterMs = rawAfter ? Date.parse(rawAfter) : NaN;
  const onlyOnline = Boolean($('blvl-filter-online')?.checked);
  const onlyUnplayed = Boolean($('blvl-filter-unplayed')?.checked);
  const excludeBanned = Boolean($('blvl-exclude-banned')?.checked);
  const hasAnyFilter =
    minLv !== null || maxLv !== null || Number.isFinite(afterMs) || onlyOnline || onlyUnplayed;
  if (!hasAnyFilter) return { hasAnyFilter: false, users: [] };
  const users = state.users.filter((u) => {
    if (excludeBanned && u._banned) return false;
    if (onlyOnline && !u.online) return false;
    if (onlyUnplayed && !u._unplayed) return false;
    const lv = Number(u.level) || 1;
    if (minLv !== null && Number.isFinite(minLv) && lv < minLv) return false;
    if (maxLv !== null && Number.isFinite(maxLv) && lv > maxLv) return false;
    if (Number.isFinite(afterMs)) {
      if (!u._createdMs || u._createdMs < afterMs) return false;
    }
    return true;
  });
  return { hasAnyFilter: true, users };
}

function updateBatchLevelConditionPreview() {
  const countEl = $('blvl-filter-count');
  const replaceBtn = $('blvl-filter-replace');
  const appendBtn = $('blvl-filter-append');
  if (!countEl || !replaceBtn || !appendBtn) return;
  const { hasAnyFilter, users } = getBatchLevelConditionMatches();
  countEl.textContent = hasAnyFilter
    ? `符合条件：${users.length} 人`
    : '请设置等级区间、时间或点击上方快捷条件';
  replaceBtn.disabled = !hasAnyFilter || users.length === 0;
  appendBtn.disabled = !hasAnyFilter || users.length === 0;
  replaceBtn.textContent = `一键选入 (${users.length})`;
}

function renderBatchLevelCandidates() {
  const box = $('blvl-user-candidates');
  if (!box) return;
  const scope = $('blvl-scope')?.value || 'all';
  if (scope !== 'users') {
    box.hidden = true;
    return;
  }
  const query = ($('blvl-user-search')?.value || '').trim().toLowerCase();
  const selected = new Set(parseTargetUserQueries());
  const candidates = state.users
    .filter((u) => {
      if (selected.has(u.id) || (u.name && selected.has(u.name))) return false;
      if (!query) return u.online;
      return (u._nameLow || '').includes(query) || u.id.includes(query);
    })
    .sort((a, b) => (b.online ? 1 : 0) - (a.online ? 1 : 0) || b.level - a.level)
    .slice(0, 12);

  box.replaceChildren();
  if (candidates.length === 0) {
    box.hidden = !query;
    if (query) {
      const empty = document.createElement('span');
      empty.className = 'muted';
      empty.textContent = '没有找到匹配的未选玩家。';
      box.append(empty);
    }
    return;
  }
  box.hidden = false;
  for (const user of candidates) {
    const btn = document.createElement('button');
    btn.type = 'button';
    btn.className = 'blvl-candidate-btn';
    const dot = document.createElement('i');
    dot.className = 'dot' + (user.online ? ' online' : '');
    const text = document.createElement('span');
    text.textContent = `${user.name || user.id.slice(0, 8)} · Lv.${user.level}`;
    btn.title = `点击添加 ${user.name || '未命名'} (${user.id})`;
    btn.append(dot, text);
    btn.addEventListener('click', () => {
      const current = parseTargetUserQueries();
      current.push(user.id);
      setTargetUserQueries(current);
    });
    box.append(btn);
  }
}

const batchLevelValueConfigs = {
  cap: {
    label: '封顶目标等级',
    chips: [
      { label: '50 级', val: '50' },
      { label: '100 级', val: '100' },
      { label: '120 级', val: '120' },
      { label: '150 级', val: '150' },
      { label: '200 级', val: '200' },
    ],
  },
  set: {
    label: '统一设为等级',
    chips: [
      { label: '1 级', val: '1' },
      { label: '50 级', val: '50' },
      { label: '100 级', val: '100' },
      { label: '120 级', val: '120' },
      { label: '200 级', val: '200' },
    ],
  },
  delta: {
    label: '等级增减量（负数=降级）',
    chips: [
      { label: '-100 级', val: '-100' },
      { label: '-50 级', val: '-50' },
      { label: '-20 级', val: '-20' },
      { label: '+10 级', val: '10' },
      { label: '+50 级', val: '50' },
    ],
  },
  scale: {
    label: '等级缩放倍率（如 0.5 减半）',
    chips: [
      { label: '×0.25', val: '0.25' },
      { label: '×0.5（减半）', val: '0.5' },
      { label: '×0.75', val: '0.75' },
      { label: '×1.5', val: '1.5' },
      { label: '×2', val: '2' },
    ],
  },
};

function renderBatchLevelValueChips() {
  const mode = $('blvl-mode')?.value || 'cap';
  const cfg = batchLevelValueConfigs[mode] || batchLevelValueConfigs.cap;
  if ($('blvl-value-label')) $('blvl-value-label').textContent = cfg.label;
  const container = $('blvl-value-chips');
  if (!container) return;
  const currentVal = String($('blvl-value')?.value || '').trim();
  container.replaceChildren();
  const lbl = document.createElement('span');
  lbl.className = 'muted';
  lbl.textContent = '快捷数值：';
  container.append(lbl);
  for (const item of cfg.chips) {
    const btn = document.createElement('button');
    btn.type = 'button';
    btn.className = 'chip-btn' + (currentVal === item.val ? ' active' : '');
    btn.textContent = item.label;
    btn.addEventListener('click', () => {
      if ($('blvl-value')) $('blvl-value').value = item.val;
      updateBatchLevelSummary();
    });
    container.append(btn);
  }
}

function estimateBatchLevelAffected(scope, mode, rawVal, excludeBanned) {
  let pool = state.users;
  if (scope === 'online') {
    pool = pool.filter((u) => u.online);
  } else if (scope === 'users') {
    const queries = parseTargetUserQueries();
    const matched = new Map();
    for (let i = 0; i < queries.length; ++i) {
      const q = queries[i];
      const byId = state.userById.get(q);
      if (byId) matched.set(byId.id, byId);
      const byName = state.usersByNameLow.get(q.toLowerCase());
      if (byName) {
        for (let j = 0; j < byName.length; ++j) matched.set(byName[j].id, byName[j]);
      }
    }
    pool = [...matched.values()];
  }
  if (excludeBanned) pool = pool.filter((u) => !u._banned);
  let affected = 0;
  for (const u of pool) {
    const cur = u.level || 1;
    let next = cur;
    if (mode === 'set') next = Math.max(1, Math.min(state.maxLevel, rawVal));
    else if (mode === 'cap') next = cur > rawVal ? Math.max(1, Math.min(state.maxLevel, rawVal)) : cur;
    else if (mode === 'delta') next = Math.max(1, Math.min(state.maxLevel, cur + rawVal));
    else if (mode === 'scale') next = Math.max(1, Math.min(state.maxLevel, Math.round(cur * rawVal)));
    if (next !== cur) ++affected;
  }
  return { poolCount: pool.length, affected };
}

function updateBatchLevelSummary() {
  if (!$('blvl-summary')) return;
  const scope = $('blvl-scope')?.value || 'all';
  const mode = $('blvl-mode')?.value || 'cap';
  const rawVal = Number($('blvl-value')?.value);
  const excludeBanned = Boolean($('blvl-exclude-banned')?.checked);
  const resetTalents = Boolean($('blvl-reset-talents')?.checked);
  if ($('blvl-users-wrap')) $('blvl-users-wrap').hidden = scope !== 'users';

  renderBatchLevelValueChips();
  renderBatchLevelSelectedChips();
  renderBatchLevelCandidates();
  updateBatchLevelConditionPreview();

  const curPreset = `${scope}:${mode}:${($('blvl-value')?.value || '').trim()}`;
  for (const btn of document.querySelectorAll('[data-level-preset]')) {
    btn.classList.toggle('active', btn.dataset.levelPreset === curPreset);
  }

  let validVal = Number.isFinite(rawVal);
  let desc = '';
  if (mode === 'set') {
    validVal = Number.isInteger(rawVal) && rawVal >= 1 && rawVal <= state.maxLevel;
    desc = `统一设为 ${rawVal} 级`;
  } else if (mode === 'cap') {
    validVal = Number.isInteger(rawVal) && rawVal >= 1 && rawVal <= state.maxLevel;
    desc = `将高于 ${rawVal} 级的玩家降至 ${rawVal} 级（低于或等于者保持不变）`;
  } else if (mode === 'delta') {
    validVal = Number.isInteger(rawVal) && rawVal !== 0 && rawVal >= -320 && rawVal <= 320;
    desc = rawVal >= 0 ? `等级 +${rawVal}（最高 ${state.maxLevel}）` : `等级 ${rawVal}（最低 1）`;
  } else if (mode === 'scale') {
    validVal = Number.isFinite(rawVal) && rawVal >= 0.05 && rawVal <= 10;
    desc = `按 ×${rawVal} 缩放等级（四舍五入，范围 1~${state.maxLevel}）`;
  }

  let scopeText = '全部玩家';
  let ready = validVal;
  const stats = validVal ? estimateBatchLevelAffected(scope, mode, rawVal, excludeBanned) : { poolCount: 0, affected: 0 };
  if (scope === 'online') {
    scopeText = `当前在线玩家（共 ${stats.poolCount} 人）`;
  } else if (scope === 'users') {
    const queries = parseTargetUserQueries();
    scopeText = `指定玩家（已选 ${queries.length} 项 · 匹配 ${stats.poolCount} 人）`;
    if (queries.length === 0) ready = false;
  } else {
    scopeText = `全部玩家（共 ${stats.poolCount} 人）`;
  }

  if (!validVal) {
    $('blvl-summary').textContent = mode === 'scale'
      ? '请填写有效倍率（0.05 ~ 10，例如 0.5 表示减半）。'
      : mode === 'delta'
        ? '请填写非零整数等级差（例如 -100 表示降低 100 级）。'
        : `请填写有效目标等级（1 ~ ${state.maxLevel}）。`;
  } else if (scope === 'users' && !parseTargetUserQueries().length) {
    $('blvl-summary').textContent = '请在上方搜索点选或粘贴至少一位目标玩家的昵称或公开 ID。';
  } else {
    const impactNote = `预计实际变级 ${stats.affected} 人`;
    $('blvl-summary').textContent =
      `将对「${scopeText}${excludeBanned ? ' · 不含封禁' : ''}」执行：${desc}（${impactNote}，${resetTalents ? '并强制重置天赋' : '不超预算则保留原天赋'}）。`;
  }
  if ($('blvl-submit')) $('blvl-submit').disabled = Boolean(state.blvlSending) || !ready;
}

$('blvl-open-settings')?.addEventListener('click', () => {
  switchTab('settings');
  setTimeout(() => {
    const target = $('level-cap')?.closest('.settings-card') || $('level-cap');
    target?.scrollIntoView({ behavior: 'smooth', block: 'center' });
    pulseHighlight(target);
  }, 60);
});
$('blvl-user-search')?.addEventListener('input', debounce(renderBatchLevelCandidates, 120));
$('blvl-users-clear')?.addEventListener('click', () => setTargetUserQueries([]));

function applyBatchLevelCondition(mode) {
  const { users } = getBatchLevelConditionMatches();
  if (users.length === 0) {
    toast('当前筛选条件没有匹配到任何玩家。', true);
    return;
  }
  const ids = users.map((u) => u.id);
  if (mode === 'append') {
    setTargetUserQueries([...parseTargetUserQueries(), ...ids]);
    toast(`已追加 ${ids.length} 位符合条件的玩家（当前共选 ${parseTargetUserQueries().length} 人）。`);
  } else {
    setTargetUserQueries(ids);
    toast(`已选入 ${ids.length} 位符合条件的玩家。`);
  }
}

for (const [id, ev] of [
  ['blvl-filter-min-lv', 'input'],
  ['blvl-filter-max-lv', 'input'],
  ['blvl-filter-after', 'input'],
  ['blvl-filter-online', 'change'],
  ['blvl-filter-unplayed', 'change'],
]) {
  $(id)?.addEventListener(ev, updateBatchLevelConditionPreview);
}

for (const btn of document.querySelectorAll('[data-blvl-cond]')) {
  btn.addEventListener('click', () => {
    const cond = btn.dataset.blvlCond;
    if ($('blvl-filter-online')) $('blvl-filter-online').checked = false;
    if ($('blvl-filter-unplayed')) $('blvl-filter-unplayed').checked = cond === 'unplayed';
    if (cond === 'eq200') {
      if ($('blvl-filter-min-lv')) $('blvl-filter-min-lv').value = '200';
      if ($('blvl-filter-max-lv')) $('blvl-filter-max-lv').value = '200';
    } else if (cond === 'ge200') {
      if ($('blvl-filter-min-lv')) $('blvl-filter-min-lv').value = '200';
      if ($('blvl-filter-max-lv')) $('blvl-filter-max-lv').value = '';
    } else if (cond === 'max') {
      if ($('blvl-filter-min-lv')) $('blvl-filter-min-lv').value = String(state.maxLevel);
      if ($('blvl-filter-max-lv')) $('blvl-filter-max-lv').value = '';
    } else if (cond === 'unplayed') {
      if ($('blvl-filter-min-lv')) $('blvl-filter-min-lv').value = '';
      if ($('blvl-filter-max-lv')) $('blvl-filter-max-lv').value = '';
    }
    updateBatchLevelConditionPreview();
    applyBatchLevelCondition('replace');
  });
}

$('blvl-filter-replace')?.addEventListener('click', () => applyBatchLevelCondition('replace'));
$('blvl-filter-append')?.addEventListener('click', () => applyBatchLevelCondition('append'));

$('blvl-mode')?.addEventListener('change', () => {
  const mode = $('blvl-mode').value;
  const valInput = $('blvl-value');
  if (valInput) {
    if (mode === 'scale' && (Number(valInput.value) > 10 || Number(valInput.value) <= 0)) valInput.value = '0.5';
    else if (mode === 'delta' && Number(valInput.value) > 50) valInput.value = '-50';
    else if ((mode === 'cap' || mode === 'set') && Number(valInput.value) < 1) valInput.value = '100';
  }
  updateBatchLevelSummary();
});
for (const id of ['blvl-scope', 'blvl-exclude-banned', 'blvl-reset-talents']) {
  $(id)?.addEventListener('change', updateBatchLevelSummary);
}
for (const id of ['blvl-value', 'blvl-users']) {
  $(id)?.addEventListener('input', updateBatchLevelSummary);
}
for (const btn of document.querySelectorAll('[data-level-preset]')) {
  btn.addEventListener('click', () => {
    const [scope, mode, val, filterLv] = (btn.dataset.levelPreset || '').split(':');
    if (scope && $('blvl-scope')) $('blvl-scope').value = scope;
    if (mode && $('blvl-mode')) $('blvl-mode').value = mode;
    if (val && $('blvl-value')) $('blvl-value').value = val;
    if (filterLv) {
      if ($('blvl-filter-min-lv')) $('blvl-filter-min-lv').value = filterLv;
      if ($('blvl-filter-max-lv')) $('blvl-filter-max-lv').value = filterLv;
      if ($('blvl-filter-online')) $('blvl-filter-online').checked = false;
      if ($('blvl-filter-unplayed')) $('blvl-filter-unplayed').checked = false;
      if ($('blvl-note') && !$('blvl-note').value) $('blvl-note').value = `将误注册的 ${filterLv} 级账号回调至 ${val} 级`;
      updateBatchLevelSummary();
      applyBatchLevelCondition('replace');
      return;
    }
    updateBatchLevelSummary();
    if (scope === 'users') $('blvl-user-search')?.focus();
  });
}

$('broadcast-level-form')?.addEventListener('submit', async (event) => {
  event.preventDefault();
  if (state.blvlSending) return;
  const scope = $('blvl-scope').value;
  const mode = $('blvl-mode').value;
  const value = Number($('blvl-value').value);
  const excludeBanned = Boolean($('blvl-exclude-banned')?.checked);
  const resetTalents = Boolean($('blvl-reset-talents')?.checked);
  const note = ($('blvl-note')?.value || '').trim();
  const userIds = scope === 'users' ? parseTargetUserQueries() : undefined;
  const summaryText = $('blvl-summary').textContent;
  const chunks = scope === 'users' && userIds.length > 800
    ? Array.from({ length: Math.ceil(userIds.length / 800) }, (_, i) => userIds.slice(i * 800, (i + 1) * 800))
    : [userIds];
  const batchTip = chunks.length > 1 ? `\n\n（目标超过 800 人，将自动分 ${chunks.length} 批提交执行）` : '';
  if (!window.confirm(`${summaryText}${batchTip}\n\n确认立即执行吗？（完成后可一键撤销）`)) return;
  state.blvlSending = true;
  $('broadcast-level-fields').disabled = true;
  updateBatchLevelSummary();
  message('blvl-status', '');
  try {
    let totalAffected = 0;
    let totalTalentsReset = 0;
    let lastResult = null;
    for (let i = 0; i < chunks.length; ++i) {
      const body = { scope, mode, value, excludeBanned, resetTalents };
      if (chunks[i]) body.userIds = chunks[i];
      if (note) body.note = chunks.length > 1 ? `${note} (${i + 1}/${chunks.length})` : note;
      const result = await api('broadcast-level', {
        method: 'POST',
        body: JSON.stringify(body),
      });
      totalAffected += Number(result.affectedAccounts) || 0;
      totalTalentsReset += Number(result.talentsReset) || 0;
      lastResult = result;
    }
    const text = `批量调级完成：共调整 ${totalAffected} 位玩家${totalTalentsReset ? `（自动重置超预算天赋 ${totalTalentsReset} 人）` : ''}，在线玩家已即时同步。`;
    message('blvl-status', text);
    toast(text);
    state.lastBatchLevel = {
      auditId: Number(lastResult?.auditId) || 0,
      text: `${lastResult?.summary || summaryText} · 实际影响 ${totalAffected} 人`,
    };
    if ($('blvl-last-card') && state.lastBatchLevel.auditId) {
      $('blvl-last-id').textContent = `#${state.lastBatchLevel.auditId}`;
      $('blvl-last-text').textContent = state.lastBatchLevel.text;
      $('blvl-last-card').hidden = false;
      $('undo-last-blvl').disabled = false;
    }
    if (state.user) loadUser(state.user.id);
    if (state.view === 'audit') loadAudit();
    await refreshUsers();
  } catch (error) {
    message('blvl-status', error.message, true);
  } finally {
    state.blvlSending = false;
    $('broadcast-level-fields').disabled = false;
    updateBatchLevelSummary();
  }
});

$('undo-last-blvl')?.addEventListener('click', async () => {
  if (!state.lastBatchLevel?.auditId) return;
  const ok = await undoAuditEntry(state.lastBatchLevel.auditId);
  if (ok) {
    state.lastBatchLevel = null;
    if ($('blvl-last-card')) $('blvl-last-card').hidden = true;
  }
});
updateBatchLevelSummary();

/* ==================== AUDIT LOG & UNDO ==================== */
const auditActionLabels = {
  spawn: '控制台刷怪',
  spawn_mob: '聊天刷怪',
  spawn_sacrifice: '血祭召唤',
  broadcast_grant: '全服发放',
  broadcast_level: '批量调级',
  bulk_grant: '单人批量发放',
  user_edit: '存档修改',
  ban: '账号封禁',
  unban: '解除封禁',
  batch_ban: '批量封禁',
  batch_unban: '批量解封',
  hel_release: '解除地狱禁足',
  starter_grant: '初始花瓣',
  notice: '系统通知',
  settings: '全局设置',
  shop_refresh: '商店刷新',
  shop_edit: '商店编辑',
  shop_unlock: '解锁锁定商店',
  skin_reset: '重置皮肤',
  unique_cooldown: 'Unique 冷却',
  server_restart: '计划重启',
  server_shutdown: '计划关服',
  server_cancel: '取消启停',
  clear_mobs: '地图清怪',
  clear_drops: '地图清掉落',
  heal_map: '全图治疗',
  pyramid_shift: '金字塔换图',
  kick: '踢出玩家',
  kill_player: '击杀玩家',
  heal_player: '玩家治疗',
  teleport: '传送玩家',
  admin_role: '管理员权限',
  reset_talents: '重置天赋',
  reset_password: '强制改密',
  snapshot_restore: '快照回档',
  snapshot_bulk: '批量快照',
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
    const isSpawnUndo =
      result.action === 'spawn' ||
      result.action === 'spawn_mob' ||
      result.action === 'spawn_sacrifice';
    const doneText = isSpawnUndo
      ? `已撤销刷怪 #${id}，共清除 ${result.despawned} 只存活怪物（含衍生蛋与召唤物）。`
      : result.action === 'shop_unlock'
        ? `已撤销锁定商店解锁 #${id}，共恢复 ${result.restoredAccounts} 名玩家的个人锁定商店。`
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
    if (state.lastBatchLevel?.auditId === id) {
      state.lastBatchLevel = null;
      if ($('blvl-last-card')) $('blvl-last-card').hidden = true;
    }
    if (state.lastShopUnlock?.auditId === id) {
      state.lastShopUnlock = null;
      if ($('locked-shop-last-undo')) $('locked-shop-last-undo').hidden = true;
    }
    if (result.action === 'shop_unlock') await loadLockedShops();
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

/* ==================== OPS CONTROL ==================== */
function formatUptime(totalSeconds) {
  const sec = Math.max(0, Math.floor(Number(totalSeconds) || 0));
  const days = Math.floor(sec / 86400);
  const hours = Math.floor((sec % 86400) / 3600);
  const mins = Math.floor((sec % 3600) / 60);
  const rem = sec % 60;
  if (days > 0) return `${days}天 ${hours}时 ${mins}分`;
  if (hours > 0) return `${hours}时 ${mins}分 ${rem}秒`;
  if (mins > 0) return `${mins}分 ${rem}秒`;
  return `${rem} 秒`;
}

function opsMapLabel(mapId) {
  if (mapId === 'all') return '所有地图';
  if (mapId === 'mounds') return '全部白蚁丘';
  return mapName(mapId);
}

function renderOpsStatus() {
  const st = state.opsStatus;
  if (!st) return;
  $('ops-uptime').textContent = formatUptime(st.uptimeSeconds);
  $('ops-online').textContent = `${st.onlinePlayers} / ${st.activeConnections}`;
  $('ops-worlds').textContent = `${st.activeWorlds} / ${st.maps.length}`;
  $('ops-entities').textContent = `${st.totalMobs} / ${st.totalDrops}`;

  const banner = $('ops-scheduled-banner');
  if (st.scheduled) {
    banner.hidden = false;
    const action = st.scheduled.mode === 'restart' ? '重启' : '关闭';
    $('ops-scheduled-title').textContent = `已计划在 ${st.scheduled.remainingSeconds} 秒后${action}服务器`;
    const parts = [];
    if (st.scheduled.requestedBy) parts.push(`发起人：${st.scheduled.requestedBy}`);
    if (st.scheduled.reason) parts.push(`原因：${st.scheduled.reason}`);
    $('ops-scheduled-detail').textContent = parts.join(' · ') || '全服倒计时播报进行中';
  } else {
    banner.hidden = true;
  }

  const mounds = st.maps.filter((m) => m.id.startsWith('mound-'));
  const regularMaps = st.maps.filter((m) => !m.id.startsWith('mound-'));
  const mapIds = regularMaps.map((m) => m.id).filter((id) => !id.startsWith('crystal_room:'));
  if (mapIds.length) populateUserTeleportMaps(mapIds);

  const tbody = $('ops-maps-list');
  tbody.replaceChildren();

  const appendMapActions = (row, targetId, label, enabled, extraBtns = []) => {
    const actionsCell = cell(row, '', 'ops-map-actions-cell');
    const actionsWrap = document.createElement('div');
    actionsWrap.className = 'ops-map-actions';
    const makeBtn = (btnLabel, handler, cls = '') => {
      const btn = document.createElement('button');
      btn.type = 'button';
      btn.className = cls ? `chip-btn ${cls}` : 'chip-btn';
      btn.textContent = btnLabel;
      btn.disabled = !enabled;
      btn.addEventListener('click', handler);
      return btn;
    };
    actionsWrap.append(
      makeBtn('清普通怪', () => runMapOp(targetId, 'clear-mobs', { includeRare: false }, `确定清理 ${label} 的普通野生怪物吗？`)),
      makeBtn('清全部怪', () => runMapOp(targetId, 'clear-mobs', { includeRare: true }, `确定清理 ${label} 包括 Super/Eternal 在内的全部野生怪物吗？`), 'danger'),
      makeBtn('清掉落', () => runMapOp(targetId, 'clear-drops', {}, `确定清理 ${label} 的全部地面掉落物吗？`)),
      makeBtn('全体满血', () => runMapOp(targetId, 'heal-all', {}, '')),
    );
    for (const extra of extraBtns) {
      const btn = makeBtn(extra.label, extra.handler, extra.cls || '');
      if (extra.disabled) btn.disabled = true;
      actionsWrap.append(btn);
    }
    actionsCell.append(actionsWrap);
  };

  const sumStats = (list) => list.reduce((acc, m) => {
    if (m.loaded) {
      acc.loaded += 1;
      acc.players += Number(m.players) || 0;
      acc.mobs += Number(m.mobs) || 0;
      acc.rareMobs += Number(m.rareMobs) || 0;
      acc.drops += Number(m.drops) || 0;
    }
    return acc;
  }, { loaded: 0, players: 0, mobs: 0, rareMobs: 0, drops: 0 });

  const renderSingleMapRow = (map, rowClass = '') => {
    const row = document.createElement('tr');
    if (rowClass) row.className = rowClass;
    const nameCell = cell(row, '');
    const title = document.createElement('div');
    title.textContent = mapName(map.id);
    const idSub = document.createElement('span');
    idSub.className = 'user-id';
    idSub.textContent = map.id;
    nameCell.append(title, idSub);

    const statusCell = cell(row, '');
    const pill = document.createElement('span');
    pill.className = 'ops-status-pill ' + (map.loaded ? 'loaded' : 'dormant');
    pill.textContent = map.pyramidChanging ? '换图中' : map.loaded ? '运行中' : '休眠';
    statusCell.append(pill);

    cell(row, map.loaded ? map.tick.toLocaleString('zh-CN') : '—', 'number');
    cell(row, map.loaded ? String(map.players) : '—', 'number');
    cell(row, map.loaded ? `${map.mobs}${map.rareMobs ? ` (${map.rareMobs})` : ''}` : '—', 'number');
    cell(row, map.loaded ? String(map.drops) : '—', 'number');

    const extra = map.id === 'pyramid' ? [{
      label: '强制换图',
      handler: () => runMapOp('pyramid', 'shift', {}, '确定立即触发金字塔流沙换图吗？'),
      cls: 'accent',
      disabled: Boolean(map.pyramidChanging),
    }] : [];
    appendMapActions(row, map.id, mapName(map.id), map.loaded, extra);
    tbody.append(row);
  };

  // 1. Pinned summary row at the very top: 所有地图
  if (st.maps.length > 0) {
    const allStats = sumStats(st.maps);
    const allRow = document.createElement('tr');
    allRow.className = 'ops-map-row-all';
    const nameCell = cell(allRow, '');
    const title = document.createElement('div');
    title.className = 'ops-map-title-line';
    title.textContent = '所有地图';
    const idSub = document.createElement('span');
    idSub.className = 'user-id';
    idSub.textContent = mounds.length
      ? `all · ${allStats.loaded} / ${st.maps.length} 运行中（含 ${mounds.length} 个白蚁丘）`
      : `all · ${allStats.loaded} / ${st.maps.length} 运行中`;
    nameCell.append(title, idSub);

    const statusCell = cell(allRow, '');
    const pill = document.createElement('span');
    pill.className = 'ops-status-pill ' + (allStats.loaded > 0 ? 'loaded' : 'dormant');
    pill.textContent = allStats.loaded > 0 ? `运行中 (${allStats.loaded})` : '休眠';
    statusCell.append(pill);

    cell(allRow, '—', 'number');
    cell(allRow, String(allStats.players), 'number');
    cell(allRow, `${allStats.mobs}${allStats.rareMobs ? ` (${allStats.rareMobs})` : ''}`, 'number');
    cell(allRow, String(allStats.drops), 'number');
    appendMapActions(allRow, 'all', '所有地图', allStats.loaded > 0);
    tbody.append(allRow);
  }

  // 2. Merged Termite Mound group row (collapsed by default, expandable on demand)
  if (mounds.length > 0) {
    const moundStats = sumStats(mounds);
    const groupRow = document.createElement('tr');
    groupRow.className = 'ops-map-row-group';
    const nameCell = cell(groupRow, '');
    const titleLine = document.createElement('div');
    titleLine.className = 'ops-map-title-line';
    const titleText = document.createElement('span');
    titleText.textContent = `白蚁丘（${mounds.length}）`;
    const toggleBtn = document.createElement('button');
    toggleBtn.type = 'button';
    toggleBtn.className = 'ops-group-toggle';
    toggleBtn.textContent = state.opsMoundsExpanded ? '收起明细 ▴' : '展开明细 ▾';
    toggleBtn.addEventListener('click', () => {
      state.opsMoundsExpanded = !state.opsMoundsExpanded;
      renderOpsStatus();
    });
    titleLine.append(titleText, toggleBtn);
    const idSub = document.createElement('span');
    idSub.className = 'user-id';
    idSub.textContent = `mounds · 已合并 ${mounds.length} 个白蚁丘副本`;
    nameCell.append(titleLine, idSub);

    const statusCell = cell(groupRow, '');
    const pill = document.createElement('span');
    pill.className = 'ops-status-pill ' + (moundStats.loaded > 0 ? 'loaded' : 'dormant');
    pill.textContent = moundStats.loaded > 0 ? `运行中 (${moundStats.loaded})` : '休眠';
    statusCell.append(pill);

    cell(groupRow, '—', 'number');
    cell(groupRow, String(moundStats.players), 'number');
    cell(groupRow, `${moundStats.mobs}${moundStats.rareMobs ? ` (${moundStats.rareMobs})` : ''}`, 'number');
    cell(groupRow, String(moundStats.drops), 'number');
    appendMapActions(groupRow, 'mounds', `全部白蚁丘（${mounds.length} 个副本）`, moundStats.loaded > 0);
    tbody.append(groupRow);

    if (state.opsMoundsExpanded) {
      for (const mound of mounds) {
        renderSingleMapRow(mound, 'ops-map-row-child');
      }
    }
  }

  // 3. Regular maps cleanly listed underneath
  for (const map of regularMaps) {
    renderSingleMapRow(map);
  }
}

async function loadOpsStatus() {
  if (state.opsLoading || !state.authorized) return;
  state.opsLoading = true;
  updateRefresh();
  try {
    state.opsStatus = await api('server/status');
    state.syncedAt.ops = '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
    renderOpsStatus();
    message('ops-status', '');
  } catch (error) {
    message('ops-status', error.message, true);
  } finally {
    state.opsLoading = false;
    updateRefresh();
  }
}

async function runMapOp(mapId, op, body, confirmText) {
  if (confirmText && !window.confirm(confirmText)) return;
  message('ops-status', '');
  try {
    const result = await api(`maps/${mapId}/${op}`, { method: 'POST', body: JSON.stringify(body) });
    const label = opsMapLabel(mapId);
    const scopeSuffix = Number.isInteger(result.maps) ? `（覆盖 ${result.maps} 个实例）` : '';
    let text = '操作已完成';
    if (op === 'clear-mobs') text = `已清理 ${label} 共 ${result.cleared} 只怪物${scopeSuffix}（#${result.auditId}）。`;
    else if (op === 'clear-drops') text = `已清理 ${label} 共 ${result.cleared} 项掉落物${scopeSuffix}（#${result.auditId}）。`;
    else if (op === 'heal-all') text = `已为 ${label} 共 ${result.healed} 名玩家满血/复活${scopeSuffix}（#${result.auditId}）。`;
    else if (op === 'shift') text = `已强制触发金字塔流沙换图（#${result.auditId}）。`;
    message('ops-status', text);
    toast(text);
    await loadOpsStatus();
  } catch (error) {
    message('ops-status', error.message, true);
    toast(error.message, true);
  }
}

async function triggerServerLifecycle(mode) {
  const delay = Number($('ops-delay')?.value);
  const reason = ($('ops-reason')?.value || '').trim();
  if (!Number.isInteger(delay) || delay < 0 || delay > 300) {
    message('ops-status', errors['invalid-delay'], true);
    return;
  }
  const label = mode === 'restart' ? '重启' : '关闭';
  const promptText = delay === 0
    ? `确定立即${label}服务器吗？所有在线连接将断开。`
    : `确定计划在 ${delay} 秒后${label}服务器吗？将立即向全服玩家发送倒计时公告。`;
  if (!window.confirm(promptText)) return;
  message('ops-status', '');
  try {
    const result = await api(`server/${mode}`, {
      method: 'POST',
      body: JSON.stringify({ delaySeconds: delay, reason }),
    });
  const text = delay === 0
      ? `已发起立即${label}（#${result.auditId}）。`
      : `已计划在 ${delay} 秒后${label}服务器（#${result.auditId}），可随时取消。`;
    message('ops-status', text);
    toast(text);
    await loadOpsStatus();
  } catch (error) {
    message('ops-status', error.message, true);
    toast(error.message, true);
  }
}

const UPDATE_PHASE_LABELS = {
  idle: ['空闲', 'dormant'],
  checking: ['检查同步中', 'warn'],
  backup: ['备份数据库中', 'warn'],
  pulling: ['拉取代码中', 'warn'],
  building: ['编译服务端中', 'warn'],
  waiting_cdn: ['等待 CDN 同步', 'warn'],
  reloading: ['热重载前端中', 'warn'],
  restarting: ['发起重启倒计时', 'warn'],
  done: ['已完成', 'loaded'],
  error: ['更新失败', 'error'],
};

function renderOpsUpdate() {
  const st = state.opsUpdate;
  const pill = $('ops-update-phase-pill');
  const summaryEl = $('ops-update-summary');
  const logEl = $('ops-update-log');
  const checkBtn = $('ops-update-check-btn');
  const startBtn = $('ops-update-start-btn');
  if (!pill || !summaryEl || !checkBtn || !startBtn) return;

  if (!st) {
    pill.className = 'ops-status-pill dormant';
    pill.textContent = '空闲';
    checkBtn.disabled = Boolean(state.opsUpdateChecking);
    startBtn.disabled = Boolean(state.opsUpdateChecking);
    return;
  }

  const [phaseLabel, phaseCls] = UPDATE_PHASE_LABELS[st.phase] || ['空闲', 'dormant'];
  pill.className = `ops-status-pill ${phaseCls}`;
  pill.textContent = phaseLabel;

  const chk = st.check;
  if (chk) {
    $('ops-update-local').textContent = `${chk.branch}@${chk.local?.shortSha || '—'} ${chk.local?.subject || ''}`.trim();
    const countNote = chk.upToDate
      ? '（已是最新）'
      : `（落后 ${chk.behindCount}${chk.aheadCount ? ` / 本地领先 ${chk.aheadCount}` : ''}）`;
    $('ops-update-remote').textContent =
      `${chk.remoteCommit?.shortSha || '—'} ${countNote} ${chk.remoteCommit?.subject || ''}`.trim();

    const mirrorEl = $('ops-update-mirror');
    const m = chk.mirror || {};
    if (m.state === 'synced' || m.state === 'same-origin') {
      mirrorEl.textContent = `✓ ${m.message}`;
      mirrorEl.style.color = 'var(--accent-text)';
    } else if (m.state === 'lagging') {
      mirrorEl.textContent = `⚠ ${m.message}`;
      mirrorEl.style.color = 'var(--danger)';
    } else {
      mirrorEl.textContent = m.message || '—';
      mirrorEl.style.color = '';
    }

    const cdnEl = $('ops-update-cdn');
    if (chk.cdn?.configured) {
      cdnEl.textContent = chk.cdn.reachable
        ? `✓ 在线（${chk.cdn.fileCount} 文件，local.js=${chk.cdn.localJsHash || '—'}）`
        : `⚠ CDN 探测失败（${chk.cdn.error || '不可达'}）`;
    } else {
      cdnEl.textContent = '未启用外部 CDN（源站直出）';
    }

    const changesWrap = $('ops-update-changes');
    changesWrap.replaceChildren();
    const tags = [];
    if (chk.dirtyTrackedFiles?.length) tags.push([`工作区有 ${chk.dirtyTrackedFiles.length} 个未提交改动`, 'error']);
    if (chk.diverged) tags.push([`分支已分叉（需勾选强制对齐）`, 'warn']);
    if (chk.changes?.needsBuild) tags.push(['需低优先级编译 C++ (world_host)', 'warn']);
    if (chk.changes?.touchesCdn) tags.push(['含前端/CDN 静态资源（自动校验 CDN）', 'loaded']);
    if (!chk.upToDate && !chk.changes?.needsBuild && !chk.changes?.touchesNodeHost && chk.changes?.touchesClientAssets) {
      tags.push(['纯前端改动 · 零停机热更新', 'loaded']);
    }
    if (chk.changes?.touchesNodeHost) tags.push(['含 Node 外层脚本（更新后建议执行 systemctl restart）', 'warn']);
    for (const [label, cls] of tags) {
      const span = document.createElement('span');
      span.className = `ops-status-pill ${cls}`;
      span.textContent = label;
      changesWrap.append(span);
    }
    changesWrap.hidden = tags.length === 0;

    const commitsWrap = $('ops-update-commits');
    commitsWrap.replaceChildren();
    if (Array.isArray(chk.incomingCommits) && chk.incomingCommits.length > 0) {
      for (const item of chk.incomingCommits.slice(0, 8)) {
        const row = document.createElement('div');
        row.className = 'ops-update-commit-row';
        const sha = document.createElement('span');
        sha.className = 'ops-update-commit-sha';
        sha.textContent = item.shortSha;
        const subj = document.createElement('span');
        subj.textContent = item.subject;
        row.append(sha, subj);
        commitsWrap.append(row);
      }
      commitsWrap.hidden = false;
    } else {
      commitsWrap.hidden = true;
    }
  }

  if (st.summary) {
    summaryEl.textContent = st.summary;
    summaryEl.style.color = st.phase === 'error' ? 'var(--danger)' : st.needsServiceRestart ? '#b45309' : '';
  } else if (chk) {
    summaryEl.textContent = chk.upToDate
      ? '当前已是最新版本。'
      : `检测到 ${chk.behindCount} 个可拉取更新。`;
    summaryEl.style.color = '';
  }

  if (Array.isArray(st.logs) && st.logs.length > 0) {
    const atBottom = logEl.hidden || (logEl.scrollTop + logEl.clientHeight >= logEl.scrollHeight - 24);
    logEl.hidden = false;
    logEl.textContent = st.logs.join('\n');
    if (atBottom) logEl.scrollTop = logEl.scrollHeight;
  } else {
    logEl.hidden = true;
  }

  const busy = Boolean(st.running || state.opsUpdateChecking);
  checkBtn.disabled = busy;
  const ignoreMirror = Boolean($('ops-update-ignore-mirror')?.checked);
  const blockedByMirror = chk?.mirror?.state === 'lagging' && !ignoreMirror;
  startBtn.disabled = busy || blockedByMirror;
  startBtn.textContent = st.running ? '更新进行中…' : '一键更新';
}

async function loadOpsUpdateStatus() {
  if (!state.authorized) return;
  try {
    state.opsUpdate = await api('server/update/status');
    renderOpsUpdate();
  } catch {
    /* ignore transient restart or standalone world_host without serve.mjs */
  }
}

async function checkOpsUpdate() {
  if (!state.authorized || state.opsUpdateChecking || state.opsUpdate?.running) return;
  state.opsUpdateChecking = true;
  renderOpsUpdate();
  message('ops-status', '');
  try {
    const res = await api('server/update/check', { method: 'POST', body: '{}' });
    state.opsUpdate = res.state;
    renderOpsUpdate();
    const m = res.check?.mirror;
    if (m?.state === 'lagging') {
      toast(m.message, true);
    } else if (res.check?.upToDate) {
      toast('当前已是最新版本，Gitee 与上游一致。');
    } else {
      toast(`检测到 ${res.check?.behindCount ?? 0} 个新提交，可一键更新。`);
    }
  } catch (error) {
    message('ops-status', error.message, true);
    toast(error.message, true);
  } finally {
    state.opsUpdateChecking = false;
    renderOpsUpdate();
  }
}

async function startOpsUpdate() {
  if (!state.authorized || state.opsUpdate?.running) return;
  const delaySeconds = Number($('ops-update-delay')?.value);
  if (!Number.isInteger(delaySeconds) || delaySeconds < 0 || delaySeconds > 300) {
    message('ops-status', errors['invalid-delay'], true);
    return;
  }
  const backupDatabase = Boolean($('ops-update-backup')?.checked);
  const resetHard = Boolean($('ops-update-reset')?.checked);
  const ignoreMirrorLag = Boolean($('ops-update-ignore-mirror')?.checked);
  const forceRebuild = Boolean($('ops-update-force-build')?.checked);
  const reason = ($('ops-update-reason')?.value || '').trim().slice(0, 160);
  const promptText =
    `确定开始一键更新吗？\n` +
    `• 将核对 Gitee 同步${backupDatabase ? '、在线备份数据库' : ''}、拉取代码并按需编译\n` +
    `• 若含服务端改动，完成后将发起 ${delaySeconds} 秒优雅重启（自动保留玩家位置与小队）` +
    (reason ? `\n• 重启原因说明：${reason}` : '') +
    (resetHard ? '\n• 注意：已勾选强制对齐远程 (git reset --hard)' : '');
  if (!window.confirm(promptText)) return;
  message('ops-status', '');
  try {
    const res = await api('server/update/start', {
      method: 'POST',
      body: JSON.stringify({
        delaySeconds,
        backupDatabase,
        resetHard,
        ignoreMirrorLag,
        forceRebuild,
        reason,
      }),
    });
    state.opsUpdate = res.state;
    renderOpsUpdate();
    toast('已启动一键更新任务，正在后台执行…');
  } catch (error) {
    message('ops-status', error.message, true);
    toast(error.message, true);
  }
}

$('ops-update-check-btn')?.addEventListener('click', checkOpsUpdate);
$('ops-update-start-btn')?.addEventListener('click', startOpsUpdate);
$('ops-update-ignore-mirror')?.addEventListener('change', renderOpsUpdate);

for (const btn of document.querySelectorAll('[data-ops-delay]')) {
  btn.addEventListener('click', () => {
    $('ops-delay').value = btn.dataset.opsDelay;
  });
}
$('ops-restart-btn')?.addEventListener('click', () => triggerServerLifecycle('restart'));
$('ops-shutdown-btn')?.addEventListener('click', () => triggerServerLifecycle('shutdown'));
$('ops-cancel-lifecycle')?.addEventListener('click', async () => {
  message('ops-status', '');
  try {
    const result = await api('server/cancel-restart', { method: 'POST', body: '{}' });
    const text = `已取消计划中的服务器启停任务（#${result.auditId}）。`;
    message('ops-status', text);
    toast(text);
    await loadOpsStatus();
  } catch (error) {
    message('ops-status', error.message, true);
    toast(error.message, true);
  }
});

$('ops-reset-all-skins-btn')?.addEventListener('click', async () => {
  if (!window.confirm('确定一键重置全服所有玩家的自定义花朵皮肤吗？（包含已离线或切图残留的玩家，立即生效）')) {
    return;
  }
  const btn = $('ops-reset-all-skins-btn');
  btn.disabled = true;
  message('ops-skins-status', '');
  try {
    const res = await api('skins/reset', { method: 'POST', body: '{}' });
    const text = `已重置全服自定义皮肤，共清除 ${res.cleared} 条皮肤记录（覆盖 ${res.worlds} 张地图，#${res.auditId}）。`;
    message('ops-skins-status', text);
    toast(text);
  } catch (error) {
    message('ops-skins-status', error.message, true);
    toast(error.message, true);
  } finally {
    btn.disabled = false;
  }
});

async function triggerBulkSnapshots(scope, note, statusId, btnEl) {
  const scopeNames = { missing: '仅补缺无备份账号', online: '仅当前在线玩家', all: '全服全部账号' };
  const label = scopeNames[scope] || scope;
  if (!window.confirm(`确定执行一键批量快照（范围：${label}）吗？\n任务将在后台线程分批落库，不影响在线游戏帧率。`)) {
    return;
  }
  if (btnEl) btnEl.disabled = true;
  if (statusId) message(statusId, '正在后台分批创建快照，请稍候…');
  try {
    const res = await api('snapshots/bulk', {
      method: 'POST',
      body: JSON.stringify({ scope, note: (note || '').trim() }),
    });
    const text = `批量快照完成（${label}）：扫描 ${res.scanned} 人，新建 ${res.created} 份，跳过 ${res.skipped} 人（#${res.auditId}）。`;
    if (statusId) message(statusId, text);
    toast(text);
    if (state.user?.id) void loadUserSnapshots(state.user.id);
  } catch (error) {
    if (statusId) message(statusId, error.message, true);
    toast(error.message, true);
  } finally {
    if (btnEl) btnEl.disabled = false;
  }
}

$('ops-bulk-snapshot-btn')?.addEventListener('click', () => {
  const scope = $('ops-bulk-snapshot-scope')?.value || 'missing';
  const note = $('ops-bulk-snapshot-note')?.value || '';
  triggerBulkSnapshots(scope, note, 'ops-bulk-snapshot-status', $('ops-bulk-snapshot-btn'));
});

$('users-bulk-snapshot-btn')?.addEventListener('click', () => {
  triggerBulkSnapshots('missing', '用户页一键补建初始快照', 'users-batch-status', $('users-bulk-snapshot-btn'));
});

/* ==================== MULTI-IP ALT INSPECTION & BATCH BAN ==================== */
const multiIpDialog = $('multi-ip-dialog');
const multiIpState = {
  groups: [],
  meta: null,
  selected: new Set(),
  loading: false,
};

function visibleMultiIpGroups() {
  const hideBanned = Boolean($('mip-hide-banned')?.checked);
  return (multiIpState.groups || []).filter((g) => !hideBanned || g.unbannedCount > 0);
}

function updateMultiIpSubmitState() {
  const btn = $('mip-submit');
  if (!btn) return;
  const dur = $('mip-duration')?.value || 'permanent';
  const count = multiIpState.selected.size;
  btn.disabled = count === 0 || multiIpState.loading;
  btn.textContent =
    dur === '0'
      ? `确认批量解封 (${count} 人)`
      : `确认批量封禁 (${count} 人)`;
  btn.classList.toggle('danger', dur !== '0');
}

function renderMultiIp() {
  const container = $('mip-groups');
  const emptyEl = $('mip-empty');
  if (!container) return;
  const groups = visibleMultiIpGroups();
  const meta = multiIpState.meta;
  if ($('mip-summary')) {
    if (multiIpState.loading) {
      $('mip-summary').textContent = '正在扫描在线会话与近期活动日志…';
    } else if (meta) {
      const scanInfo =
        meta.hours > 0
          ? `扫描 ${meta.scannedFiles} 个日志文件 / ${Number(meta.scannedLines || 0).toLocaleString('zh-CN')} 行${meta.scanTruncated ? '（已截断）' : ''}`
          : '仅实时在线会话';
      $('mip-summary').textContent =
        `共命中 ${meta.totalGroups} 个 IP 簇（当前显示 ${groups.length} 个） · 已勾选 ${multiIpState.selected.size} 个账号 · ${scanInfo}`;
    }
  }
  container.replaceChildren();
  if (emptyEl) emptyEl.hidden = multiIpState.loading || groups.length > 0;
  for (const group of groups) {
    const card = document.createElement('div');
    card.className = 'mip-group';

    const head = document.createElement('div');
    head.className = 'mip-group-head';

    const info = document.createElement('div');
    info.className = 'mip-group-info';
    const ipEl = document.createElement('strong');
    ipEl.className = 'mono';
    ipEl.textContent = group.ip;
    const statsEl = document.createElement('span');
    statsEl.className = 'muted';
    statsEl.textContent =
      `${group.accountCount} 账号 · 在图 ${group.playingCount} · 在线 ${group.onlineCount} · 0击杀 ${group.zeroKillCount} · 合计 ${Number(group.totalStars || 0).toLocaleString('zh-CN')}★`;
    info.append(ipEl, statsEl);

    const actions = document.createElement('div');
    actions.className = 'shop-actions-row';
    const keepMainBtn = document.createElement('button');
    keepMainBtn.type = 'button';
    keepMainBtn.className = 'chip-btn accent';
    keepMainBtn.textContent = '保大号选小号';
    keepMainBtn.addEventListener('click', () => {
      const elig = (group.accounts || []).filter((a) => !a.isAdmin && !a.banned);
      if (elig.length > 1) {
        multiIpState.selected.delete(elig[0].id);
        for (let i = 1; i < elig.length; ++i) multiIpState.selected.add(elig[i].id);
      }
      renderMultiIp();
    });
    const selAllBtn = document.createElement('button');
    selAllBtn.type = 'button';
    selAllBtn.className = 'chip-btn';
    selAllBtn.textContent = '全选此 IP';
    selAllBtn.addEventListener('click', () => {
      for (const a of group.accounts || []) {
        if (!a.isAdmin) multiIpState.selected.add(a.id);
      }
      renderMultiIp();
    });
    actions.append(keepMainBtn, selAllBtn);
    head.append(info, actions);

    const list = document.createElement('div');
    list.className = 'mip-account-list';
    (group.accounts || []).forEach((acc, idx) => {
      const row = document.createElement('label');
      row.className = 'mip-account-row';
      if (acc.banned) row.classList.add('is-banned');
      if (multiIpState.selected.has(acc.id)) row.classList.add('is-selected');

      const cb = document.createElement('input');
      cb.type = 'checkbox';
      cb.disabled = Boolean(acc.isAdmin);
      cb.checked = !acc.isAdmin && multiIpState.selected.has(acc.id);
      cb.addEventListener('change', () => {
        if (cb.checked) multiIpState.selected.add(acc.id);
        else multiIpState.selected.delete(acc.id);
        row.classList.toggle('is-selected', cb.checked);
        updateMultiIpSubmitState();
        if ($('mip-summary') && multiIpState.meta) {
          renderMultiIpSummaryOnly();
        }
      });

      const nameWrap = document.createElement('span');
      nameWrap.className = 'mip-acc-name';
      nameWrap.textContent = acc.name || acc.id;
      nameWrap.title = `${acc.name || '(未命名)'} · ID: ${acc.id} · 创建: ${acc.createdAt || '—'}`;

      const lvlEl = document.createElement('span');
      lvlEl.className = 'mip-tag' + (idx === 0 && !acc.banned ? ' main' : '');
      lvlEl.textContent = `Lv.${acc.level}` + (idx === 0 && group.accounts.length > 1 ? ' 主号' : '');

      const starsEl = document.createElement('span');
      const suspiciousStars = !acc.hasGameplay && acc.stars >= 10000;
      starsEl.className = 'mip-tag' + (suspiciousStars ? ' warn' : '');
      starsEl.textContent = `${Number(acc.stars || 0).toLocaleString('zh-CN')}★`;

      row.append(cb, nameWrap, lvlEl, starsEl);

      if (acc.playing) {
        const t = document.createElement('span');
        t.className = 'mip-tag online';
        t.textContent = `在图·${mapName(acc.map)}`;
        row.append(t);
      } else if (acc.online) {
        const t = document.createElement('span');
        t.className = 'mip-tag';
        t.textContent = '大厅在线';
        row.append(t);
      }
      if (!acc.hasGameplay) {
        const t = document.createElement('span');
        t.className = 'mip-tag warn';
        t.textContent = '0击杀';
        row.append(t);
      }
      if (acc.banned) {
        const t = document.createElement('span');
        t.className = 'mip-tag danger';
        t.textContent = '已封禁';
        row.append(t);
      }
      if (acc.isAdmin) {
        const t = document.createElement('span');
        t.className = 'mip-tag accent';
        t.textContent = '管理员';
        row.append(t);
      }
      if (acc.device) {
        const dev = document.createElement('span');
        dev.className = 'mip-acc-meta muted';
        dev.textContent = acc.device;
        row.append(dev);
      }
      if (acc.lastSeenMs) {
        const ts = document.createElement('span');
        ts.className = 'mip-acc-meta muted';
        ts.textContent = new Date(acc.lastSeenMs).toLocaleString('zh-CN', {
          month: '2-digit',
          day: '2-digit',
          hour: '2-digit',
          minute: '2-digit',
          hour12: false,
        });
        row.append(ts);
      }
      list.append(row);
    });

    card.append(head, list);
    container.append(card);
  }
  updateMultiIpSubmitState();
}

function renderMultiIpSummaryOnly() {
  const meta = multiIpState.meta;
  if (!meta || !$('mip-summary')) return;
  const groups = visibleMultiIpGroups();
  const scanInfo =
    meta.hours > 0
      ? `扫描 ${meta.scannedFiles} 个日志文件 / ${Number(meta.scannedLines || 0).toLocaleString('zh-CN')} 行${meta.scanTruncated ? '（已截断）' : ''}`
      : '仅实时在线会话';
  $('mip-summary').textContent =
    `共命中 ${meta.totalGroups} 个 IP 簇（当前显示 ${groups.length} 个） · 已勾选 ${multiIpState.selected.size} 个账号 · ${scanInfo}`;
}

async function loadMultiIp() {
  if (!state.authorized) return;
  multiIpState.loading = true;
  message('mip-status', '');
  renderMultiIp();
  try {
    const hours = Number($('mip-hours')?.value ?? 24);
    const minAccounts = Number($('mip-min')?.value ?? 2);
    const query = ($('mip-query')?.value || '').trim();
    const qs = new URLSearchParams({
      hours: String(hours),
      minAccounts: String(minAccounts),
    });
    if (query) qs.set('query', query);
    const data = await api(`users/multi-accounts?${qs.toString()}`);
    multiIpState.groups = data.groups || [];
    multiIpState.meta = data;
    const valid = new Set();
    for (const g of multiIpState.groups) {
      for (const a of g.accounts || []) valid.add(a.id);
    }
    for (const id of [...multiIpState.selected]) {
      if (!valid.has(id)) multiIpState.selected.delete(id);
    }
  } catch (error) {
    message('mip-status', error.message, true);
  } finally {
    multiIpState.loading = false;
    renderMultiIp();
  }
}

function openMultiIpDialog(initialQuery = '') {
  if (!multiIpDialog) return;
  multiIpState.selected.clear();
  if ($('mip-query')) $('mip-query').value = initialQuery || '';
  if (initialQuery && $('mip-min')) {
    $('mip-min').value = '2';
  }
  multiIpDialog.showModal();
  loadMultiIp();
}

$('open-multi-ip')?.addEventListener('click', () => openMultiIpDialog(''));
$('mip-close')?.addEventListener('click', () => multiIpDialog?.close());
$('mip-cancel')?.addEventListener('click', () => multiIpDialog?.close());
$('mip-reload')?.addEventListener('click', loadMultiIp);
$('mip-hours')?.addEventListener('change', loadMultiIp);
$('mip-min')?.addEventListener('change', loadMultiIp);
$('mip-hide-banned')?.addEventListener('change', renderMultiIp);
$('mip-duration')?.addEventListener('change', updateMultiIpSubmitState);
$('mip-query')?.addEventListener('keydown', (e) => {
  if (e.key === 'Enter') {
    e.preventDefault();
    loadMultiIp();
  }
});
$('mip-keep-main-all')?.addEventListener('click', () => {
  for (const g of visibleMultiIpGroups()) {
    const elig = (g.accounts || []).filter((a) => !a.isAdmin && !a.banned);
    if (elig.length > 1) {
      multiIpState.selected.delete(elig[0].id);
      for (let i = 1; i < elig.length; ++i) multiIpState.selected.add(elig[i].id);
    }
  }
  renderMultiIp();
});
$('mip-select-zero-kill')?.addEventListener('click', () => {
  for (const g of visibleMultiIpGroups()) {
    for (const a of g.accounts || []) {
      if (!a.isAdmin && !a.banned && !a.hasGameplay) {
        multiIpState.selected.add(a.id);
      }
    }
  }
  renderMultiIp();
});
$('mip-clear-sel')?.addEventListener('click', () => {
  multiIpState.selected.clear();
  renderMultiIp();
});
$('mip-submit')?.addEventListener('click', async () => {
  const userIds = [...multiIpState.selected];
  if (!userIds.length || multiIpState.loading) return;
  const durRaw = $('mip-duration')?.value || 'permanent';
  const durationSeconds = durRaw === 'permanent' ? null : Number(durRaw);
  const note = ($('mip-note')?.value || '').trim();
  const actionLabel = durationSeconds === 0 ? '批量解除封禁' : '批量封禁并立即踢下线';
  if (!window.confirm(`确定对已勾选的 ${userIds.length} 个账号执行「${actionLabel}」吗？（自动跳过管理员，可在操作记录中一键撤销）`)) {
    return;
  }
  multiIpState.loading = true;
  updateMultiIpSubmitState();
  message('mip-status', '');
  try {
    const res = await api('batch-ban', {
      method: 'POST',
      body: JSON.stringify({ userIds, durationSeconds, note }),
    });
    const text = `已完成：影响 ${res.affectedAccounts} 个账号${res.skippedAdmins ? `（跳过 ${res.skippedAdmins} 名管理员）` : ''} · 记录 #${res.auditId}（可撤销）。`;
    message('mip-status', text);
    toast(text);
    multiIpState.selected.clear();
    await Promise.all([loadMultiIp(), refreshUsers()]);
  } catch (error) {
    message('mip-status', error.message, true);
  } finally {
    multiIpState.loading = false;
    updateMultiIpSubmitState();
  }
});

/* ==================== PROFILE SNAPSHOTS & ROLLBACK ==================== */
const snapshotReasonLabels = {
  pre_absorb: { label: '水晶融卡前', tone: 'warn' },
  pre_craft_high: { label: '高阶合卡前', tone: 'warn' },
  pre_shop_high: { label: '高阶商店前', tone: 'warn' },
  pre_forge: { label: 'Unique 锻造前', tone: 'accent' },
  pre_password_reset: { label: '改密前留底', tone: 'danger' },
  pre_admin_edit: { label: '管理修改前', tone: 'neutral' },
  pre_rollback: { label: '回档前留底', tone: 'accent' },
  periodic: { label: '在线定时', tone: 'neutral' },
  logout: { label: '离线快照', tone: 'neutral' },
  initial: { label: '首次基线', tone: 'accent' },
  bulk: { label: '批量备份', tone: 'accent' },
  manual: { label: '手动快照', tone: 'accent' },
};

const snapshotDialogState = {
  userId: '',
  snapshotId: 0,
  detail: null,
  filter: 'all',
  restoring: false,
};

function formatSnapshotTime(ms) {
  if (!Number.isFinite(Number(ms)) || Number(ms) <= 0) return '—';
  const d = new Date(Number(ms));
  if (Number.isNaN(d.getTime())) return '—';
  const pad = (n) => String(n).padStart(2, '0');
  return `${pad(d.getMonth() + 1)}-${pad(d.getDate())} ${pad(d.getHours())}:${pad(d.getMinutes())}:${pad(d.getSeconds())}`;
}

async function loadUserSnapshots(userId) {
  const listEl = $('user-snapshots-list');
  const emptyEl = $('user-snapshots-empty');
  const countEl = $('user-snapshots-count');
  if (!listEl || !userId) return;
  message('user-snapshots-status', '');
  listEl.replaceChildren();
  if (countEl) countEl.textContent = '…';
  try {
    const data = await api(`users/${userId}/snapshots`);
    if (state.user?.id !== userId) return;
    const snaps = data.snapshots || [];
    if (countEl) countEl.textContent = String(snaps.length);
    if (emptyEl) emptyEl.hidden = snaps.length > 0;
    for (const snap of snaps) {
      const row = document.createElement('div');
      row.className = 'snapshot-row';
      const meta = snapshotReasonLabels[snap.reason] || { label: snap.reason || '快照', tone: 'neutral' };

      const left = document.createElement('div');
      left.className = 'snapshot-row-main';

      const top = document.createElement('div');
      top.className = 'snapshot-row-top';
      const badge = document.createElement('span');
      badge.className = `snap-reason-badge tone-${meta.tone}`;
      badge.textContent = meta.label;
      const time = document.createElement('span');
      time.className = 'mono snapshot-row-time';
      time.textContent = `#${snap.id} · ${formatSnapshotTime(snap.createdAtMs)}`;
      const storage = document.createElement('span');
      storage.className = 'snap-storage-pill' + (snap.isDelta ? ' is-delta' : '');
      const bytes = Number(snap.storedBytes || 0);
      const sizeStr = bytes >= 1024 ? `${(bytes / 1024).toFixed(1)} KB` : `${bytes} B`;
      storage.textContent = `${snap.isDelta ? '增量' : '基线'} · ${sizeStr}`;
      storage.title = snap.isDelta ? '相对前一份快照的增量差分存储' : '完整基线快照（每 10 份或淘汰旧基线时自动生成）';
      top.append(badge, time, storage);

      const sub = document.createElement('div');
      sub.className = 'snapshot-row-sub muted';
      sub.textContent =
        `Lv.${snap.level} · ★ ${formatCompactStars(snap.stars)} · Super+ ×${snap.highRarityPetals} · 共 ${snap.uniqueStacks} 种` +
        (snap.summary ? ` · ${snap.summary}` : '');
      left.append(top, sub);

      const btn = document.createElement('button');
      btn.type = 'button';
      btn.className = 'chip-btn accent';
      btn.textContent = '对比 / 回档';
      btn.addEventListener('click', () => openSnapshotRestoreDialog(userId, snap.id));

      row.append(left, btn);
      listEl.append(row);
    }
  } catch (error) {
    if (state.user?.id !== userId) return;
    if (countEl) countEl.textContent = '!';
    message('user-snapshots-status', error.message, true);
  }
}

function renderSnapshotDiffGrid() {
  const grid = $('snap-diff-grid');
  const empty = $('snap-diff-empty');
  const countEl = $('snap-diff-count');
  if (!grid || !snapshotDialogState.detail) return;
  const allDiffs = snapshotDialogState.detail.diff?.inventory || [];
  const sorted = [...allDiffs].sort((a, b) => {
    if (b.rarity !== a.rarity) return b.rarity - a.rarity;
    return Math.abs(b.delta) - Math.abs(a.delta);
  });
  const filtered = sorted.filter((item) => {
    if (snapshotDialogState.filter === 'high') return item.rarity >= 7;
    if (snapshotDialogState.filter === 'gain') return item.delta > 0;
    if (snapshotDialogState.filter === 'loss') return item.delta < 0;
    return true;
  });
  const gainCount = allDiffs.filter((d) => d.delta > 0).length;
  const lossCount = allDiffs.filter((d) => d.delta < 0).length;
  if (countEl) {
    countEl.textContent = `共 ${allDiffs.length} 项花瓣变化（补回 +${gainCount} / 扣回 -${lossCount}），当前显示 ${filtered.length} 项`;
  }
  grid.replaceChildren();
  if (empty) empty.hidden = filtered.length > 0;
  for (const item of filtered) {
    const def = state.catalog.find((p) => p.type === item.type) || { type: item.type, name: `#${item.type}` };
    const card = document.createElement('div');
    card.className = 'snap-diff-item ' + (item.delta > 0 ? 'is-gain' : 'is-loss');
    const iconWrap = document.createElement('div');
    iconWrap.className = 'snap-diff-icon';
    iconWrap.append(
      gameIcon('petals', { type: item.type, rarity: item.rarity, count: 1 }, def, { interactive: false }),
    );
    const info = document.createElement('div');
    info.className = 'snap-diff-info';
    const title = document.createElement('div');
    title.className = 'snap-diff-name';
    title.textContent = `${rarities[item.rarity] || `R${item.rarity}`} ${def.name}`;
    const counts = document.createElement('div');
    counts.className = 'snap-diff-counts mono';
    counts.textContent = `${item.currentCount} → ${item.snapshotCount}`;
    const delta = document.createElement('span');
    delta.className = 'snap-diff-delta ' + (item.delta > 0 ? 'gain' : 'loss');
    delta.textContent = item.delta > 0 ? `+${item.delta}` : String(item.delta);
    info.append(title, counts);
    card.append(iconWrap, info, delta);
    grid.append(card);
  }
}

async function openSnapshotRestoreDialog(userId, snapshotId) {
  const dialog = $('snapshot-restore-dialog');
  if (!dialog) return;
  snapshotDialogState.userId = userId;
  snapshotDialogState.snapshotId = snapshotId;
  snapshotDialogState.detail = null;
  snapshotDialogState.filter = 'all';
  for (const b of document.querySelectorAll('[data-snap-filter]')) {
    b.classList.toggle('active', b.dataset.snapFilter === 'all');
  }
  if ($('snap-opt-inventory')) $('snap-opt-inventory').checked = true;
  if ($('snap-opt-stars')) $('snap-opt-stars').checked = true;
  if ($('snap-opt-exp')) $('snap-opt-exp').checked = false;
  if ($('snap-opt-talents')) $('snap-opt-talents').checked = false;
  if ($('snap-restore-note')) $('snap-restore-note').value = '';
  message('snap-dialog-status', '');
  if ($('snap-dialog-title')) $('snap-dialog-title').textContent = `快照对比与回档 (#${snapshotId})`;
  if ($('snap-dialog-meta')) $('snap-dialog-meta').textContent = '正在加载快照差异…';
  if ($('snap-diff-summary')) $('snap-diff-summary').replaceChildren();
  if ($('snap-diff-grid')) $('snap-diff-grid').replaceChildren();
  if ($('snap-restore-submit')) $('snap-restore-submit').disabled = true;
  if (!dialog.open) dialog.showModal();

  try {
    const detail = await api(`users/${userId}/snapshots/${snapshotId}`);
    snapshotDialogState.detail = detail;
    const snap = detail.snapshot;
    const cur = detail.current;
    const diff = detail.diff;
    const rMeta = snapshotReasonLabels[snap.reason] || { label: snap.reason };
    if ($('snap-dialog-meta')) {
      $('snap-dialog-meta').textContent =
        `玩家 ${detail.name || detail.id.slice(0, 12)} · ${formatSnapshotTime(snap.createdAtMs)} · ${rMeta.label}` +
        (snap.summary ? `（${snap.summary}）` : '');
    }
    const summaryEl = $('snap-diff-summary');
    if (summaryEl) {
      const mkBox = (label, value, deltaText, tone) => {
        const box = document.createElement('div');
        box.className = 'snap-summary-box';
        const l = document.createElement('span');
        l.className = 'muted';
        l.textContent = label;
        const v = document.createElement('strong');
        v.textContent = value;
        const d = document.createElement('span');
        d.className = `snap-summary-delta ${tone}`;
        d.textContent = deltaText;
        box.append(l, v, d);
        return box;
      };
      const starsTone = diff.starsDelta > 0 ? 'gain' : diff.starsDelta < 0 ? 'loss' : 'neutral';
      const starsDeltaTxt =
        diff.starsDelta === 0
          ? '无变化'
          : `${diff.starsDelta > 0 ? '+' : ''}${diff.starsDelta.toLocaleString('zh-CN')} ★`;
      const lvTone = diff.levelTo > diff.levelFrom ? 'gain' : diff.levelTo < diff.levelFrom ? 'loss' : 'neutral';
      summaryEl.replaceChildren(
        mkBox('Stars 变化', `${cur.stars.toLocaleString('zh-CN')} → ${snap.stars.toLocaleString('zh-CN')}`, starsDeltaTxt, starsTone),
        mkBox('等级变化', `Lv.${diff.levelFrom} → Lv.${diff.levelTo}`, diff.expDelta === 0 ? '无变化' : `${diff.expDelta > 0 ? '+' : ''}${diff.expDelta.toLocaleString('zh-CN')} XP`, lvTone),
        mkBox('高阶花瓣 (Super+)', `${cur.highRarityPetals} → ${snap.highRarityPetals}`, `${snap.highRarityPetals - cur.highRarityPetals >= 0 ? '+' : ''}${snap.highRarityPetals - cur.highRarityPetals}`, snap.highRarityPetals > cur.highRarityPetals ? 'gain' : snap.highRarityPetals < cur.highRarityPetals ? 'loss' : 'neutral'),
        mkBox('天赋差异', `${cur.talentCount} → ${snap.talentCount}`, `+${diff.talentsAdded} / -${diff.talentsRemoved}`, 'neutral'),
      );
    }
    renderSnapshotDiffGrid();
    if ($('snap-restore-submit')) $('snap-restore-submit').disabled = false;
  } catch (error) {
    message('snap-dialog-status', error.message, true);
  }
}

$('user-snapshot-refresh')?.addEventListener('click', () => {
  if (state.user) loadUserSnapshots(state.user.id);
});
$('user-snapshot-create')?.addEventListener('click', async () => {
  const user = state.user;
  if (!user || state.saving) return;
  const note = window.prompt(`为 ${user.name || user.id.slice(0, 12)} 创建手动快照的备注（可留空）：`, '手动备份');
  if (note === null) return;
  message('user-snapshots-status', '');
  try {
    const res = await api(`users/${user.id}/snapshots`, {
      method: 'POST',
      body: JSON.stringify({ note: note.trim() }),
    });
    toast(`已创建快照 #${res.snapshotId}`);
    await loadUserSnapshots(user.id);
  } catch (error) {
    message('user-snapshots-status', error.message, true);
  }
});
$('snap-dialog-close')?.addEventListener('click', () => $('snapshot-restore-dialog')?.close());
$('snap-dialog-cancel')?.addEventListener('click', () => $('snapshot-restore-dialog')?.close());
for (const btn of document.querySelectorAll('[data-snap-filter]')) {
  btn.addEventListener('click', () => {
    snapshotDialogState.filter = btn.dataset.snapFilter || 'all';
    for (const b of document.querySelectorAll('[data-snap-filter]')) {
      b.classList.toggle('active', b === btn);
    }
    renderSnapshotDiffGrid();
  });
}
$('snap-restore-submit')?.addEventListener('click', async () => {
  const { userId, snapshotId, detail, restoring } = snapshotDialogState;
  if (!userId || !snapshotId || !detail || restoring) return;
  const restoreInventory = Boolean($('snap-opt-inventory')?.checked);
  const restoreStars = Boolean($('snap-opt-stars')?.checked);
  const restoreExperience = Boolean($('snap-opt-exp')?.checked);
  const restoreTalents = Boolean($('snap-opt-talents')?.checked);
  if (!restoreInventory && !restoreStars && !restoreExperience && !restoreTalents) {
    message('snap-dialog-status', '请至少勾选一项要恢复的内容。', true);
    return;
  }
  const chosen = [
    restoreInventory ? '花瓣背包与装备栏' : '',
    restoreStars ? 'Stars' : '',
    restoreExperience ? '经验与等级' : '',
    restoreTalents ? '已点天赋' : '',
  ].filter(Boolean);
  if (
    !window.confirm(
      `确定将 ${detail.name || userId.slice(0, 12)} 的「${chosen.join('、')}」回档至快照 #${snapshotId} 吗？\n\n系统会先自动保存一份「回档前留底」快照，且本次回档可在「操作记录」中一键撤销。`,
    )
  ) {
    return;
  }
  snapshotDialogState.restoring = true;
  if ($('snap-restore-submit')) $('snap-restore-submit').disabled = true;
  message('snap-dialog-status', '');
  try {
    const note = ($('snap-restore-note')?.value || '').trim();
    const res = await api(`users/${userId}/snapshots/${snapshotId}/restore`, {
      method: 'POST',
      body: JSON.stringify({
        restoreInventory,
        restoreStars,
        restoreExperience,
        restoreTalents,
        note,
      }),
    });
    const text = `回档成功（记录 #${res.auditId}，已留底快照 #${res.preRollbackSnapshotId}，变更花瓣 ${res.changedStacks} 项，可在操作记录中一键撤销）。`;
    toast(text);
    $('snapshot-restore-dialog')?.close();
    await Promise.all([refreshUsers(), loadUser(userId)]);
    message('user-snapshots-status', text);
  } catch (error) {
    message('snap-dialog-status', error.message, true);
  } finally {
    snapshotDialogState.restoring = false;
    if ($('snap-restore-submit')) $('snap-restore-submit').disabled = false;
  }
});

/* ==================== PLAYER ACTIVITY LOGS & THEFT FORENSICS ==================== */
const activityEventMeta = {
  login: { label: '进入连接', tone: 'neutral' },
  resume: { label: '断线重连', tone: 'neutral' },
  disconnect: { label: '断开连接', tone: 'neutral' },
  logout: { label: '会话离线', tone: 'neutral' },
  register: { label: '注册账号', tone: 'accent' },
  account_login: { label: '密码登录', tone: 'accent' },
  account_login_failed: { label: '登录失败', tone: 'danger' },
  reset_password: { label: '重设密码', tone: 'danger' },
  chat: { label: '聊天', tone: 'chat' },
  npc: { label: '水晶 / NPC', tone: 'warn' },
  craft: { label: '高阶合卡', tone: 'warn' },
  craft_agg: { label: '合卡汇总', tone: 'neutral' },
  shop_buy: { label: '商店购买', tone: 'warn' },
  shop_lock: { label: '商店锁定', tone: 'neutral' },
  pickup: { label: '高阶拾取', tone: 'accent' },
  pickup_agg: { label: '拾取汇总', tone: 'neutral' },
  km: { label: '高阶击杀', tone: 'accent' },
  km_agg: { label: '击杀汇总', tone: 'neutral' },
  equipment: { label: '装备变更', tone: 'neutral' },
  equipment_agg: { label: '装备汇总', tone: 'neutral' },
  talents: { label: '天赋变更', tone: 'neutral' },
  talents_agg: { label: '天赋汇总', tone: 'neutral' },
  enter_map: { label: '进入地图', tone: 'neutral' },
  leave_run: { label: '退出地图', tone: 'neutral' },
  plinko: { label: 'Plinko', tone: 'neutral' },
  guild_merge: { label: '公会合并', tone: 'accent' },
  guild_unmerge: { label: '公会拆离', tone: 'accent' },
  guild_squad_policy: { label: '公会组队策略', tone: 'neutral' },
  admin_cmd: { label: '聊天管理命令', tone: 'danger' },
  admin_api: { label: '后台写接口', tone: 'danger' },
};

const activityState = {
  mode: 'timeline',
  loaded: false,
  loading: false,
  eventsFilter: '',
  entries: [],
  hasMore: false,
  lastTs: 0,
  resolvedUser: null,
  availableDates: [],
  scanRunId: 0,
  nextCursor: '',
  done: true,
  paused: false,
  scannedBytes: 0,
  totalBytes: 0,
  scannedLines: 0,
  scannedFiles: 0,
  forensicsRunId: 0,
  forensicsMerged: null,
  forensicsCursor: '',
  forensicsDone: true,
  suspectsRunId: 0,
  suspectsCursor: '',
  suspectsDone: true,
  suspectsPaused: false,
  suspectsMap: new Map(),
  suspectsScannedLines: 0,
  suspectsScannedFiles: 0,
  suspectsScannedBytes: 0,
  suspectsTotalBytes: 0,
};

function formatByteSize(bytes) {
  const b = Number(bytes) || 0;
  if (b >= 1073741824) return `${(b / 1073741824).toFixed(2)} GB`;
  if (b >= 1048576) return `${(b / 1048576).toFixed(1)} MB`;
  if (b >= 1024) return `${(b / 1024).toFixed(0)} KB`;
  return `${b} B`;
}

function activityPetalLabel(type, rarity) {
  const def = state.catalog.find((p) => p.type === Number(type));
  const rName = rarities[Number(rarity)] || (rarity !== undefined ? `R${rarity}` : '');
  const pName = def ? def.name : `#${type}`;
  return rName ? `${rName} ${pName}` : pName;
}

function activityMobLabel(type, rarity) {
  const def = state.mobs.find((m) => m.type === Number(type));
  const rName = rarities[Number(rarity)] || (rarity !== undefined ? `R${rarity}` : '');
  const mName = def ? def.name : `Mob #${type}`;
  return rName ? `${rName} ${mName}` : mName;
}

const chatChannelNames = { 0: '本地', 1: '小队', 2: '公会', 3: '全服', 4: '私聊' };

function formatActivityDetail(entry) {
  const ev = entry.event || '';
  const d = entry.detail && typeof entry.detail === 'object' ? entry.detail : {};
  if (ev === 'chat') {
    const rawCh = d.channel;
    const chLabel =
      rawCh !== undefined && rawCh !== null && rawCh !== ''
        ? (chatChannelNames[Number(rawCh)] ?? String(rawCh))
        : '';
    const target = d.target ? ` → ${d.target}` : '';
    const prefix = chLabel ? `[${chLabel}${target}] ` : '';
    const body = d.msg ?? d.text ?? '';
    return `${prefix}${body}`;
  }
  if (ev === 'shop_buy') {
    const item = activityPetalLabel(d.petalType, d.rarity);
    const payPct = discountCodeToPayPercent(d.discount);
    return `购买 ${item}（${payPct}% 价）`;
  }
  if (ev === 'shop_lock') {
    return d.locked ? '锁定当前商店货架' : '解除商店锁定';
  }
  if (ev === 'craft' || ev === 'craft_agg') {
    const item = activityPetalLabel(d.petalType, d.rarity);
    const nextR = rarities[Number(d.rarity) + 1] || '';
    return `${item}${nextR ? ` → ${nextR}` : ''} · 尝试 ${d.attempts ?? 1} 次，成功 ${d.successes ?? 0}，消耗 ${d.consumed ?? 0}，产出 ${d.produced ?? 0}`;
  }
  if (ev === 'npc') {
    const npcNames = { absorb: '水晶融卡', trade: 'NPC 交易', oracle: '预言机合成', forge: 'Unique 锻造', assemble: '组装台' };
    const npcKey = d.npc || d.action;
    const head = npcNames[npcKey] || `NPC(${npcKey || '?'})`;
    const item = d.petalType ? ` · ${activityPetalLabel(d.petalType, d.rarity)}` : d.recipe !== undefined ? ` · 配方 #${d.recipe}` : '';
    const extra = [];
    if (d.consumed) extra.push(`消耗 ${d.consumed}`);
    if (d.produced) extra.push(`产出 ${d.produced}`);
    if (d.xp) extra.push(`+${Number(d.xp).toLocaleString('zh-CN')} XP`);
    if (d.success === false) extra.push('失败');
    return `${head}${item}${extra.length ? '（' + extra.join('，') + '）' : ''}`;
  }
  if (ev === 'pickup') {
    return `拾取 ${activityPetalLabel(d.petalType, d.rarity)} ×${d.count ?? 1}`;
  }
  if (ev === 'pickup_agg') {
    return `拾取 ${d.stacks ?? 0} 堆（共 ${d.totalCount ?? 0} 个花瓣）`;
  }
  if (ev === 'km') {
    return `击杀 ${activityMobLabel(d.mobType, d.rarity)}（+${Number(d.xp || 0).toLocaleString('zh-CN')} XP）`;
  }
  if (ev === 'km_agg') {
    return `击杀 ${d.kills ?? 0} 只怪物（+${Number(d.xp || 0).toLocaleString('zh-CN')} XP）`;
  }
  if (ev === 'account_login_failed') {
    return `密码登录失败 HTTP ${d.status || 401}${Number(d.status) === 429 ? '（已触发防爆破限流）' : ''}`;
  }
  if (ev === 'reset_password') {
    return `通过旧 Token 重设密码并轮换登录凭证（HTTP ${d.status || 200}）`;
  }
  if (ev === 'account_login') {
    return `密码登录成功（HTTP ${d.status || 200}）`;
  }
  if (ev === 'register') {
    return `新注册账号（HTTP ${d.status || 201}）`;
  }
  if (ev === 'admin_cmd') {
    return d.cmd || '';
  }
  if (ev === 'admin_api') {
    return `${d.method || ''} ${d.path || ''} (${d.status || ''})`;
  }
  if (ev === 'login' || ev === 'resume') {
    return `${ev === 'resume' ? '断线恢复' : '新会话登录'}${d.admin ? '（管理员）' : ''}`;
  }
  if (ev === 'disconnect' || ev === 'logout') {
    return d.playing ? '游戏中断开/离线' : '大厅断开/离线';
  }
  const raw = JSON.stringify(d);
  return raw === '{}' ? '' : raw;
}

function populateActivityDateSelects(dates) {
  if (!Array.isArray(dates) || !dates.length) return;
  activityState.availableDates = dates;
  for (const [id, placeholder] of [
    ['act-date-from', '起始日期（默认近期）'],
    ['act-date-to', '结束日期（默认最新）'],
    ['act-suspects-from', '最近 3 天'],
  ]) {
    const sel = $(id);
    if (!sel) continue;
    const prev = sel.value;
    sel.replaceChildren();
    const defOpt = document.createElement('option');
    defOpt.value = '';
    defOpt.textContent = placeholder;
    sel.append(defOpt);
    for (const d of dates) {
      const opt = document.createElement('option');
      opt.value = d;
      opt.textContent = d;
      sel.append(opt);
    }
    if (prev && dates.includes(prev)) sel.value = prev;
  }
}

function renderActivityForensics(resolvedUser, forensics) {
  const card = $('act-forensics-card');
  if (!card) return;
  if (!resolvedUser || !forensics) {
    card.hidden = true;
    return;
  }
  card.hidden = false;
  if ($('act-forensics-title')) {
    $('act-forensics-title').textContent = `${resolvedUser.name || resolvedUser.id.slice(0, 12)} · 常驻 IP 与盗号溯源`;
  }
  const badgesEl = $('act-forensics-badges');
  if (badgesEl) {
    const items = [];
    const mk = (cls, text) => {
      const s = document.createElement('span');
      s.className = cls;
      s.textContent = text;
      return s;
    };
    items.push(mk('count-pill', `Lv.${resolvedUser.level} · ★ ${formatCompactStars(resolvedUser.stars)}`));
    if (resolvedUser.tokenRotated) items.push(mk('hel-mark', '曾改过密 (Token 已轮换)'));
    if (resolvedUser.passkeyCount > 0) items.push(mk('hel-mark', `Passkey ×${resolvedUser.passkeyCount}`));
    if (resolvedUser.banned) items.push(mk('ban-mark', '已封禁'));
    badgesEl.replaceChildren(...items);
  }
  const suspiciousIps = (forensics.ipDevices || []).filter((d) => d.isSuspicious);
  if ($('act-forensics-summary')) {
    $('act-forensics-summary').textContent =
      `常驻 IP：${forensics.residentIp || '未确定'} · 共发现 ${(forensics.ipDevices || []).length} 组 IP/设备记录` +
      (suspiciousIps.length > 0
        ? ` · 检测到 ${suspiciousIps.length} 组非主 IP 存在登录/改密/商店/融卡等敏感操作（请重点核对同 IP 关联账号）`
        : ' · 暂未发现明显异地敏感切号') +
      (!forensics.done ? '（正在后台分段继续深度扫描全量历史…）' : '');
  }
  const tbody = $('act-forensics-ips');
  if (tbody) {
    tbody.replaceChildren();
    for (const dev of forensics.ipDevices || []) {
      const tr = document.createElement('tr');
      if (dev.isSuspicious) tr.className = 'act-row-suspicious';
      else if (dev.isResident) tr.className = 'act-row-resident';

      const ipTd = document.createElement('td');
      const ipBtn = document.createElement('button');
      ipBtn.type = 'button';
      ipBtn.className = 'link-btn mono';
      ipBtn.textContent = dev.ip || '—';
      ipBtn.title = '点击仅筛选此 IP 的行为日志';
      if (dev.ip) {
        ipBtn.addEventListener('click', () => {
          if ($('act-ip')) $('act-ip').value = dev.ip;
          loadActivity(false);
        });
      }
      ipTd.append(ipBtn);
      if (dev.isResident) {
        const tag = document.createElement('span');
        tag.className = 'act-ip-tag resident';
        tag.textContent = '常驻 IP';
        ipTd.append(' ', tag);
      } else if (dev.isSuspicious) {
        const tag = document.createElement('span');
        tag.className = 'act-ip-tag suspicious';
        tag.textContent = '异地敏感';
        ipTd.append(' ', tag);
      }

      const devTd = document.createElement('td');
      devTd.textContent = `${dev.os || 'Unknown'} / ${dev.browser || 'Unknown'}`;

      const spanTd = document.createElement('td');
      spanTd.className = 'mono';
      spanTd.textContent = `${formatSnapshotTime(dev.firstTs)} ~ ${formatSnapshotTime(dev.lastTs)}`;

      const cntTd = document.createElement('td');
      cntTd.className = 'number mono';
      cntTd.textContent = String(dev.count || 0);

      const evTd = document.createElement('td');
      evTd.className = 'act-ev-summary';
      evTd.textContent = Object.entries(dev.events || {})
        .slice(0, 5)
        .map(([k, v]) => `${activityEventMeta[k]?.label || k}×${v}`)
        .join(' · ');

      const linkTd = document.createElement('td');
      linkTd.className = 'act-linked-cell';
      const linked = dev.linkedAccounts || [];
      if (!linked.length) {
        const none = document.createElement('span');
        none.className = 'muted';
        none.textContent = '无其他账号';
        linkTd.append(none);
      } else {
        for (const acc of linked.slice(0, 14)) {
          const chip = document.createElement('button');
          chip.type = 'button';
          chip.className = 'chip-btn act-linked-chip' + (acc.banned ? ' danger' : '');
          chip.textContent = `${acc.name || acc.id.slice(0, 8)} Lv.${acc.level}${acc.banned ? ' (封)' : ''}`;
          chip.title = `点击溯源查看 ${acc.name || acc.id} 的常驻 IP 与日志`;
          chip.addEventListener('click', () => openPlayerActivity(acc.name || acc.id));
          linkTd.append(chip);
        }
        if (linked.length > 14) {
          const more = document.createElement('span');
          more.className = 'muted';
          more.textContent = ` +${linked.length - 14}`;
          linkTd.append(more);
        }
      }

      tr.append(ipTd, devTd, spanTd, cntTd, evTd, linkTd);
      tbody.append(tr);
    }
  }

  const authWrap = $('act-forensics-auth-wrap');
  const authList = $('act-forensics-auth-list');
  const authEvents = forensics.authEvents || [];
  if (authWrap && authList) {
    authWrap.hidden = authEvents.length === 0;
    if ($('act-forensics-auth-count')) $('act-forensics-auth-count').textContent = String(authEvents.length);
    authList.replaceChildren();
    for (const item of authEvents) {
      const row = document.createElement('div');
      row.className = 'act-auth-row';
      const meta = activityEventMeta[item.event] || { label: item.event, tone: 'neutral' };
      const b = document.createElement('span');
      b.className = `act-ev-badge tone-${meta.tone}`;
      b.textContent = meta.label;
      const t = document.createElement('span');
      t.className = 'mono';
      t.textContent = formatSnapshotTime(item.ts);
      const who = document.createElement('strong');
      who.textContent = item.name || (item.account ? item.account.slice(0, 10) : '—');
      const info = document.createElement('span');
      info.className = 'muted';
      info.textContent = `IP ${item.ip || '—'} · ${item.os || '?'}/${item.browser || '?'} · ${formatActivityDetail(item)}`;
      row.append(t, b, who, info);
      authList.append(row);
    }
  }
}

function renderActivityEntries() {
  const tbody = $('act-list');
  const empty = $('act-empty');
  if (!tbody) return;
  tbody.replaceChildren();
  const entries = activityState.entries;
  if (empty) empty.hidden = entries.length > 0;
  for (const item of entries) {
    const tr = document.createElement('tr');
    const meta = activityEventMeta[item.event] || { label: item.event || '事件', tone: 'neutral' };

    const timeTd = document.createElement('td');
    timeTd.className = 'mono act-col-time';
    timeTd.textContent = formatSnapshotTime(item.ts);

    const userTd = document.createElement('td');
    if (item.account || item.name) {
      const btn = document.createElement('button');
      btn.type = 'button';
      btn.className = 'link-btn';
      btn.textContent = item.name || item.account.slice(0, 10);
      btn.title = `点击溯源 ${item.name || item.account}`;
      btn.addEventListener('click', () => openPlayerActivity(item.name || item.account));
      userTd.append(btn);
    } else {
      userTd.textContent = '—';
    }

    const evTd = document.createElement('td');
    const badge = document.createElement('span');
    badge.className = `act-ev-badge tone-${meta.tone}`;
    badge.textContent = meta.label;
    evTd.append(badge);

    const detailTd = document.createElement('td');
    detailTd.className = 'act-col-detail';
    detailTd.textContent = formatActivityDetail(item) || '—';

    const ipTd = document.createElement('td');
    ipTd.className = 'mono act-col-ip';
    const ipMain = document.createElement('div');
    ipMain.textContent = item.ip || '—';
    const ipSub = document.createElement('div');
    ipSub.className = 'muted act-device-sub';
    ipSub.textContent = `${item.os || '?'}/${item.browser || '?'}`;
    ipTd.append(ipMain, ipSub);

    const mapTd = document.createElement('td');
    mapTd.textContent = item.map ? mapName(item.map) : '—';

    tr.append(timeTd, userTd, evTd, detailTd, ipTd, mapTd);
    tbody.append(tr);
  }
  if ($('act-count')) {
    $('act-count').textContent = `已加载 ${entries.length} 条记录`;
  }
  if ($('act-load-more')) {
    $('act-load-more').hidden = !activityState.hasMore;
    $('act-load-more').disabled = activityState.loading;
  }
}

function updateActivityScanBar(barId, fillId, textId, toggleId, { visible, scannedBytes, totalBytes, paused, done, extraText }) {
  const bar = $(barId);
  if (!bar) return;
  bar.hidden = !visible;
  if (!visible) return;
  const pct = totalBytes > 0 ? Math.min(100, Math.round((scannedBytes / totalBytes) * 100)) : done ? 100 : 0;
  const fill = $(fillId);
  if (fill) fill.style.width = `${pct}%`;
  const txt = $(textId);
  if (txt) {
    const prog = totalBytes > 0 ? `${formatByteSize(scannedBytes)} / ${formatByteSize(totalBytes)} (${pct}%)` : `${pct}%`;
    const status = done ? '扫描完成' : paused ? '已暂停' : '正在分段扫描…';
    txt.textContent = `${status} · ${prog}${extraText ? ' · ' + extraText : ''}`;
  }
  const btn = $(toggleId);
  if (btn) {
    btn.hidden = done;
    btn.textContent = paused ? '继续扫描' : '暂停扫描';
  }
}

function createForensicsAccumulator(initial) {
  const acc = {
    devMap: new Map(),
    linkedMap: new Map(),
    authSeen: new Set(),
    authEvents: [],
    scannedBytes: 0,
    totalBytes: 0,
    scannedLines: 0,
    done: true,
    nextCursor: '',
  };
  if (initial) mergeForensicsSlice(acc, initial);
  return acc;
}

function mergeForensicsSlice(acc, slice) {
  acc.scannedBytes = Math.max(acc.scannedBytes, Number(slice.scannedBytes) || 0);
  acc.totalBytes = Math.max(acc.totalBytes, Number(slice.totalBytes) || 0);
  acc.scannedLines += Number(slice.scannedLines) || 0;
  acc.done = Boolean(slice.done);
  acc.nextCursor = slice.nextCursor || '';

  for (const d of slice.ipDevices || []) {
    const key = `${d.ip || ''}|${d.os || ''}|${d.browser || ''}`;
    const cur = acc.devMap.get(key);
    if (!cur) {
      acc.devMap.set(key, {
        ip: d.ip || '',
        browser: d.browser || '',
        os: d.os || '',
        firstTs: Number(d.firstTs) || 0,
        lastTs: Number(d.lastTs) || 0,
        count: Number(d.count) || 0,
        hasSensitive: Boolean(d.isSuspicious || Object.keys(d.events || {}).some((e) =>
          ['reset_password', 'account_login', 'account_login_failed', 'shop_buy', 'npc', 'register'].includes(e))),
        events: { ...(d.events || {}) },
      });
    } else {
      cur.count += Number(d.count) || 0;
      if (d.firstTs && (!cur.firstTs || d.firstTs < cur.firstTs)) cur.firstTs = Number(d.firstTs);
      if (d.lastTs && d.lastTs > cur.lastTs) cur.lastTs = Number(d.lastTs);
      if (d.isSuspicious) cur.hasSensitive = true;
      for (const [ev, cnt] of Object.entries(d.events || {})) {
        cur.events[ev] = (cur.events[ev] || 0) + Number(cnt || 0);
        if (['reset_password', 'account_login', 'account_login_failed', 'shop_buy', 'npc', 'register'].includes(ev)) {
          cur.hasSensitive = true;
        }
      }
    }
    if (d.ip && Array.isArray(d.linkedAccounts)) {
      let byId = acc.linkedMap.get(d.ip);
      if (!byId) {
        byId = new Map();
        acc.linkedMap.set(d.ip, byId);
      }
      for (const la of d.linkedAccounts) byId.set(la.id, la);
    }
  }
  for (const [ip, list] of Object.entries(slice.linkedByIp || {})) {
    let byId = acc.linkedMap.get(ip);
    if (!byId) {
      byId = new Map();
      acc.linkedMap.set(ip, byId);
    }
    for (const la of list || []) byId.set(la.id, la);
  }
  for (const ev of slice.authEvents || []) {
    const sig = `${ev.ts}|${ev.event}|${ev.ip}|${ev.account}`;
    if (!acc.authSeen.has(sig)) {
      acc.authSeen.add(sig);
      acc.authEvents.push(ev);
    }
  }
  acc.authEvents.sort((a, b) => (b.ts || 0) - (a.ts || 0));
  if (acc.authEvents.length > 60) acc.authEvents.length = 60;
}

function buildForensicsSnapshot(acc) {
  const ipTotals = new Map();
  for (const d of acc.devMap.values()) {
    if (!d.ip) continue;
    ipTotals.set(d.ip, (ipTotals.get(d.ip) || 0) + d.count);
  }
  let residentIp = '';
  let maxCnt = 0;
  for (const [ip, cnt] of ipTotals) {
    if (cnt > maxCnt) {
      maxCnt = cnt;
      residentIp = ip;
    }
  }
  const ipDevices = [...acc.devMap.values()]
    .sort((a, b) => b.count - a.count || b.lastTs - a.lastTs)
    .map((d) => {
      const isResident = Boolean(residentIp && d.ip === residentIp);
      const isSuspicious = Boolean(d.ip && !isResident && d.hasSensitive);
      const linked = acc.linkedMap.get(d.ip) ? [...acc.linkedMap.get(d.ip).values()] : [];
      const sortedEvents = Object.fromEntries(
        Object.entries(d.events).sort((a, b) => b[1] - a[1]).slice(0, 8),
      );
      return {
        ...d,
        isResident,
        isSuspicious,
        events: sortedEvents,
        linkedAccounts: linked,
      };
    });
  return {
    residentIp,
    ipDevices,
    authEvents: acc.authEvents,
    scannedBytes: acc.scannedBytes,
    totalBytes: acc.totalBytes,
    done: acc.done,
    nextCursor: acc.nextCursor,
    truncated: !acc.done,
  };
}

async function continueForensicsScan(runId, user, from, to) {
  const acc = activityState.forensicsMerged;
  if (!acc || acc.done || !acc.nextCursor) return;
  while (runId === activityState.forensicsRunId && !activityState.paused && !acc.done && acc.nextCursor) {
    const knownIps = [...new Set([...acc.devMap.values()].map((d) => d.ip).filter(Boolean))].slice(0, 128);
    const params = new URLSearchParams({ mode: 'forensics', user, cursor: acc.nextCursor });
    if (from) params.set('from', from);
    if (to) params.set('to', to);
    if (knownIps.length) params.set('knownIps', knownIps.join(','));
    try {
      const res = await api('activity?' + params.toString());
      if (runId !== activityState.forensicsRunId) return;
      if (res.forensics) {
        mergeForensicsSlice(acc, res.forensics);
        const snap = buildForensicsSnapshot(acc);
        renderActivityForensics(activityState.resolvedUser, snap);
        updateActivityScanBar('act-scan-bar', 'act-scan-fill', 'act-scan-text', 'act-scan-toggle', {
          visible: true,
          scannedBytes: snap.scannedBytes,
          totalBytes: snap.totalBytes,
          paused: activityState.paused,
          done: snap.done && activityState.done,
          extraText: `溯源扫描 ${acc.scannedLines.toLocaleString('zh-CN')} 行`,
        });
      } else {
        acc.done = true;
      }
    } catch (error) {
      if (runId === activityState.forensicsRunId) message('act-status', error.message, true);
      return;
    }
  }
}

async function loadActivity(append = false, resumePaused = false) {
  const runId = resumePaused ? activityState.scanRunId : ++activityState.scanRunId;
  activityState.loading = true;
  activityState.paused = false;
  if ($('act-search-btn')) $('act-search-btn').disabled = true;
  if ($('act-load-more')) $('act-load-more').disabled = true;
  message('act-status', '');

  const user = ($('act-user')?.value || '').trim();
  const ip = ($('act-ip')?.value || '').trim();
  const q = ($('act-q')?.value || '').trim();
  const from = $('act-date-from')?.value || '';
  const to = $('act-date-to')?.value || '';

  if (!append && !resumePaused) {
    activityState.entries = [];
    activityState.seenEntryKeys = new Set();
    activityState.nextCursor = '';
    activityState.done = false;
    activityState.hasMore = false;
    activityState.lastTs = 0;
    activityState.scannedBytes = 0;
    activityState.totalBytes = 0;
    activityState.scannedLines = 0;
    activityState.scannedFiles = 0;
    activityState.forensicsRunId = ++activityState.forensicsRunId;
    activityState.forensicsMerged = null;
  }

  const targetCount = append ? activityState.entries.length + 150 : Math.max(150, activityState.entries.length || 150);
  const useCursorAppend = append && Boolean(activityState.nextCursor) && !activityState.done;
  let beforeTs = append && !useCursorAppend ? activityState.lastTs : 0;
  let sliceIdx = 0;

  try {
    while (runId === activityState.scanRunId && !activityState.paused) {
      const remaining = Math.max(1, targetCount - activityState.entries.length);
      const params = new URLSearchParams();
      if (user) params.set('user', user);
      if (ip) params.set('ip', ip);
      if (q) params.set('q', q);
      if (from) params.set('from', from);
      if (to) params.set('to', to);
      if (activityState.eventsFilter) params.set('events', activityState.eventsFilter);
      params.set('limit', String(Math.min(150, remaining)));
      if (activityState.nextCursor) {
        params.set('cursor', activityState.nextCursor);
        params.set('forensics', '0');
      } else if (beforeTs > 0) {
        params.set('before', String(beforeTs));
        params.set('forensics', '0');
      } else if (sliceIdx > 0 || append || resumePaused) {
        params.set('forensics', '0');
      }

      const data = await api('activity?' + params.toString());
      if (runId !== activityState.scanRunId) return;
      activityState.loaded = true;
      populateActivityDateSelects(data.availableDates || []);
      const batch = data.entries || [];
      if (batch.length > 0) {
        if (!activityState.seenEntryKeys) activityState.seenEntryKeys = new Set();
        for (const item of batch) {
          const sig = `${item.ts}|${item.event}|${item.account}|${item.ip}|${JSON.stringify(item.detail || '')}`;
          if (!activityState.seenEntryKeys.has(sig)) {
            activityState.seenEntryKeys.add(sig);
            activityState.entries.push(item);
          }
        }
      }
      if (!append && !resumePaused && sliceIdx === 0) {
        activityState.resolvedUser = data.resolvedUser || null;
        if (data.forensics) {
          activityState.forensicsMerged = createForensicsAccumulator(data.forensics);
          renderActivityForensics(data.resolvedUser, buildForensicsSnapshot(activityState.forensicsMerged));
        } else {
          renderActivityForensics(null, null);
        }
      }
      activityState.scannedLines += Number(data.scannedLines) || 0;
      activityState.scannedFiles = Math.max(activityState.scannedFiles, Number(data.scannedFiles) || 0);
      activityState.scannedBytes = Math.max(activityState.scannedBytes, Number(data.scannedBytes) || 0);
      activityState.totalBytes = Math.max(activityState.totalBytes, Number(data.totalBytes) || 0);
      activityState.nextCursor = data.nextCursor || '';
      activityState.done = Boolean(data.done) || !activityState.nextCursor;
      activityState.hasMore = Boolean(data.hasMore) || !activityState.done;
      activityState.lastTs =
        activityState.entries.length > 0
          ? Number(activityState.entries[activityState.entries.length - 1].ts || 0)
          : 0;
      renderActivityEntries();

      const forensicsStillRunning =
        Boolean(activityState.forensicsMerged && !activityState.forensicsMerged.done);
      updateActivityScanBar('act-scan-bar', 'act-scan-fill', 'act-scan-text', 'act-scan-toggle', {
        visible: activityState.totalBytes > 0 && (!activityState.done || sliceIdx > 0 || forensicsStillRunning),
        scannedBytes: activityState.scannedBytes,
        totalBytes: activityState.totalBytes,
        paused: activityState.paused,
        done: activityState.done && !forensicsStillRunning,
        extraText: `已扫 ${activityState.scannedLines.toLocaleString('zh-CN')} 行 · 命中 ${activityState.entries.length} 条`,
      });
      if ($('act-meta-summary')) {
        $('act-meta-summary').textContent =
          `已扫描 ${activityState.scannedFiles} 个日志文件（${activityState.scannedLines.toLocaleString('zh-CN')} 行 / ${formatByteSize(activityState.scannedBytes)}），命中 ${activityState.entries.length} 条` +
          (!activityState.done ? '（点击「加载更早记录」可继续无上限向更早历史扫描）' : '（已完整扫完所选日期）') +
          '。';
      }
      ++sliceIdx;
      if (activityState.done || activityState.entries.length >= targetCount) break;
    }

    if (
      runId === activityState.scanRunId &&
      !activityState.paused &&
      user &&
      activityState.forensicsMerged &&
      !activityState.forensicsMerged.done
    ) {
      await continueForensicsScan(activityState.forensicsRunId, user, from, to);
    }
    state.syncedAt.activity = '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
  } catch (error) {
    if (runId === activityState.scanRunId) message('act-status', error.message, true);
  } finally {
    if (runId === activityState.scanRunId) {
      activityState.loading = false;
      if ($('act-search-btn')) $('act-search-btn').disabled = false;
      if ($('act-load-more')) $('act-load-more').disabled = false;
      updateRefresh();
    }
  }
}

function renderSuspectsTable() {
  const rows = [...activityState.suspectsMap.values()].sort((a, b) => {
    const sa = (a.failedLogins || 0) * 2 + (a.passwordResets || 0) * 5;
    const sb = (b.failedLogins || 0) * 2 + (b.passwordResets || 0) * 5;
    return sb - sa || (b.lastTs || 0) - (a.lastTs || 0);
  });
  const tbody = $('act-suspects-list');
  const empty = $('act-suspects-empty');
  if (tbody) tbody.replaceChildren();
  if (empty) empty.hidden = rows.length > 0;
  for (const row of rows) {
    const tr = document.createElement('tr');
    if (row.failedLogins >= 6 || row.passwordResets >= 1) tr.className = 'act-row-suspicious';

    const ipTd = document.createElement('td');
    const ipBtn = document.createElement('button');
    ipBtn.type = 'button';
    ipBtn.className = 'link-btn mono';
    ipBtn.textContent = row.ip;
    ipBtn.title = '点击查看该 IP 的全部行为日志';
    ipBtn.addEventListener('click', () => {
      setActivityMode('timeline');
      if ($('act-user')) $('act-user').value = '';
      if ($('act-ip')) $('act-ip').value = row.ip;
      loadActivity(false);
    });
    ipTd.append(ipBtn);

    const failTd = document.createElement('td');
    failTd.className = 'number mono';
    failTd.textContent = String(row.failedLogins || 0);

    const thTd = document.createElement('td');
    thTd.className = 'number mono';
    thTd.textContent = String(row.throttledLogins || 0);

    const resetTd = document.createElement('td');
    resetTd.className = 'number mono';
    resetTd.textContent = String(row.passwordResets || 0);

    const targetTd = document.createElement('td');
    targetTd.className = 'act-linked-cell';
    for (const nm of [...row.targetNames].slice(0, 10)) {
      const chip = document.createElement('button');
      chip.type = 'button';
      chip.className = 'chip-btn';
      chip.textContent = nm;
      chip.addEventListener('click', () => openPlayerActivity(nm));
      targetTd.append(chip);
    }

    const linkedTd = document.createElement('td');
    linkedTd.className = 'act-linked-cell';
    for (const acc of [...row.linkedAccounts.values()].slice(0, 12)) {
      const chip = document.createElement('button');
      chip.type = 'button';
      chip.className = 'chip-btn act-linked-chip' + (acc.banned ? ' danger' : '');
      chip.textContent = `${acc.name || acc.id.slice(0, 8)} Lv.${acc.level}${acc.banned ? ' (封)' : ''}`;
      chip.addEventListener('click', () => openPlayerActivity(acc.name || acc.id));
      linkedTd.append(chip);
    }

    const lastTd = document.createElement('td');
    lastTd.className = 'mono';
    lastTd.textContent = formatSnapshotTime(row.lastTs);

    tr.append(ipTd, failTd, thTd, resetTd, targetTd, linkedTd, lastTd);
    tbody?.append(tr);
  }
  return rows.length;
}

async function loadActivitySuspects(resumePaused = false) {
  const runId = resumePaused ? activityState.suspectsRunId : ++activityState.suspectsRunId;
  activityState.suspectsPaused = false;
  if ($('act-suspects-reload')) $('act-suspects-reload').disabled = true;
  message('act-suspects-status', '');
  const from = $('act-suspects-from')?.value || '';

  if (!resumePaused) {
    activityState.suspectsMap = new Map();
    activityState.suspectsCursor = '';
    activityState.suspectsDone = false;
    activityState.suspectsScannedLines = 0;
    activityState.suspectsScannedFiles = 0;
    activityState.suspectsScannedBytes = 0;
    activityState.suspectsTotalBytes = 0;
  }

  let sliceIdx = 0;
  try {
    while (runId === activityState.suspectsRunId && !activityState.suspectsPaused && !activityState.suspectsDone) {
      const params = new URLSearchParams({ mode: 'suspects' });
      if (from) params.set('from', from);
      if (activityState.suspectsCursor) {
        params.set('cursor', activityState.suspectsCursor);
        const hot = [...activityState.suspectsMap.keys()].slice(0, 128);
        if (hot.length) params.set('knownIps', hot.join(','));
      }
      const data = await api('activity?' + params.toString());
      if (runId !== activityState.suspectsRunId) return;
      populateActivityDateSelects(data.availableDates || []);
      for (const row of data.ips || []) {
        let cur = activityState.suspectsMap.get(row.ip);
        if (!cur) {
          cur = {
            ip: row.ip,
            failedLogins: 0,
            throttledLogins: 0,
            passwordResets: 0,
            lastTs: 0,
            targetNames: new Set(),
            linkedAccounts: new Map(),
          };
          activityState.suspectsMap.set(row.ip, cur);
        }
        cur.failedLogins += Number(row.failedLogins) || 0;
        cur.throttledLogins += Number(row.throttledLogins) || 0;
        cur.passwordResets += Number(row.passwordResets) || 0;
        cur.lastTs = Math.max(cur.lastTs, Number(row.lastTs) || 0);
        for (const nm of row.targetNames || []) cur.targetNames.add(nm);
        for (const acc of row.linkedAccounts || []) cur.linkedAccounts.set(acc.id, acc);
      }
      activityState.suspectsScannedLines += Number(data.scannedLines) || 0;
      activityState.suspectsScannedFiles = Math.max(
        activityState.suspectsScannedFiles,
        Number(data.scannedFiles) || 0,
      );
      activityState.suspectsScannedBytes = Math.max(
        activityState.suspectsScannedBytes,
        Number(data.scannedBytes) || 0,
      );
      activityState.suspectsTotalBytes = Math.max(
        activityState.suspectsTotalBytes,
        Number(data.totalBytes) || 0,
      );
      activityState.suspectsCursor = data.nextCursor || '';
      activityState.suspectsDone = Boolean(data.done) || !activityState.suspectsCursor;

      const count = renderSuspectsTable();
      updateActivityScanBar(
        'act-suspects-scan-bar',
        'act-suspects-scan-fill',
        'act-suspects-scan-text',
        'act-suspects-scan-toggle',
        {
          visible: activityState.suspectsTotalBytes > 0 && (!activityState.suspectsDone || sliceIdx > 0),
          scannedBytes: activityState.suspectsScannedBytes,
          totalBytes: activityState.suspectsTotalBytes,
          paused: activityState.suspectsPaused,
          done: activityState.suspectsDone,
          extraText: `已扫 ${activityState.suspectsScannedLines.toLocaleString('zh-CN')} 行 · 检出 ${count} 个 IP`,
        },
      );
      if ($('act-suspects-meta')) {
        $('act-suspects-meta').textContent =
          `已扫描 ${activityState.suspectsScannedFiles} 个日志文件（${activityState.suspectsScannedLines.toLocaleString('zh-CN')} 行 / ${formatByteSize(activityState.suspectsScannedBytes)}），检出 ${count} 个存在登录失败或改密行为的 IP` +
          (activityState.suspectsDone ? '（全量扫描完成）。' : '（后台分段扫描中…）');
      }
      ++sliceIdx;
    }
    state.syncedAt.activity = '更新于 ' + new Date().toLocaleTimeString('zh-CN', { hour12: false });
  } catch (error) {
    if (runId === activityState.suspectsRunId) message('act-suspects-status', error.message, true);
  } finally {
    if (runId === activityState.suspectsRunId) {
      if ($('act-suspects-reload')) $('act-suspects-reload').disabled = false;
      updateRefresh();
    }
  }
}

$('act-scan-toggle')?.addEventListener('click', () => {
  if (activityState.paused) {
    activityState.paused = false;
    const user = ($('act-user')?.value || '').trim();
    const from = $('act-date-from')?.value || '';
    const to = $('act-date-to')?.value || '';
    if (!activityState.done && activityState.nextCursor) {
      loadActivity(true, true);
    } else if (user && activityState.forensicsMerged && !activityState.forensicsMerged.done) {
      continueForensicsScan(activityState.forensicsRunId, user, from, to);
    }
  } else {
    activityState.paused = true;
    updateActivityScanBar('act-scan-bar', 'act-scan-fill', 'act-scan-text', 'act-scan-toggle', {
      visible: true,
      scannedBytes: activityState.scannedBytes,
      totalBytes: activityState.totalBytes,
      paused: true,
      done: false,
      extraText: `已扫 ${activityState.scannedLines.toLocaleString('zh-CN')} 行 · 命中 ${activityState.entries.length} 条`,
    });
  }
});

$('act-suspects-scan-toggle')?.addEventListener('click', () => {
  if (activityState.suspectsPaused) {
    loadActivitySuspects(true);
  } else {
    activityState.suspectsPaused = true;
    updateActivityScanBar(
      'act-suspects-scan-bar',
      'act-suspects-scan-fill',
      'act-suspects-scan-text',
      'act-suspects-scan-toggle',
      {
        visible: true,
        scannedBytes: activityState.suspectsScannedBytes,
        totalBytes: activityState.suspectsTotalBytes,
        paused: true,
        done: false,
        extraText: `已扫 ${activityState.suspectsScannedLines.toLocaleString('zh-CN')} 行`,
      },
    );
  }
});

function setActivityMode(mode) {
  activityState.mode = mode;
  $('act-timeline-panel').hidden = mode !== 'timeline';
  $('act-suspects-panel').hidden = mode !== 'suspects';
  $('act-mode-timeline')?.classList.toggle('active', mode === 'timeline');
  $('act-mode-timeline')?.setAttribute('aria-pressed', String(mode === 'timeline'));
  $('act-mode-suspects')?.classList.toggle('active', mode === 'suspects');
  $('act-mode-suspects')?.setAttribute('aria-pressed', String(mode === 'suspects'));
  if (mode === 'suspects') loadActivitySuspects();
}

function openPlayerActivity(query) {
  switchTab('activity');
  setActivityMode('timeline');
  if ($('act-user')) $('act-user').value = query || '';
  if ($('act-ip')) $('act-ip').value = '';
  if ($('act-q')) $('act-q').value = '';
  activityState.eventsFilter = '';
  for (const b of document.querySelectorAll('[data-act-events]')) {
    b.classList.toggle('active', b.dataset.actEvents === '');
  }
  loadActivity(false);
}

$('act-mode-timeline')?.addEventListener('click', () => setActivityMode('timeline'));
$('act-mode-suspects')?.addEventListener('click', () => setActivityMode('suspects'));
$('act-suspects-reload')?.addEventListener('click', () => loadActivitySuspects(false));
$('act-suspects-from')?.addEventListener('change', () => loadActivitySuspects(false));
$('act-filter-form')?.addEventListener('submit', (e) => {
  e.preventDefault();
  loadActivity(false);
});
$('act-load-more')?.addEventListener('click', () => loadActivity(true));
$('act-clear-filters')?.addEventListener('click', () => {
  if ($('act-user')) $('act-user').value = '';
  if ($('act-ip')) $('act-ip').value = '';
  if ($('act-q')) $('act-q').value = '';
  if ($('act-date-from')) $('act-date-from').value = '';
  if ($('act-date-to')) $('act-date-to').value = '';
  activityState.eventsFilter = '';
  for (const b of document.querySelectorAll('[data-act-events]')) {
    b.classList.toggle('active', b.dataset.actEvents === '');
  }
  loadActivity(false);
});
for (const btn of document.querySelectorAll('[data-act-events]')) {
  btn.addEventListener('click', () => {
    activityState.eventsFilter = btn.dataset.actEvents || '';
    for (const b of document.querySelectorAll('[data-act-events]')) {
      b.classList.toggle('active', b === btn);
    }
    loadActivity(false);
  });
}
$('act-forensics-open-user')?.addEventListener('click', () => {
  const id = activityState.resolvedUser?.id;
  if (!id) return;
  switchTab('users');
  selectUser(id);
});
$('user-op-activity')?.addEventListener('click', () => {
  if (!state.user) return;
  openPlayerActivity(state.user.name || state.user.id);
});
$('user-op-snapshots')?.addEventListener('click', () => {
  const panel = $('user-snapshots-panel');
  panel?.scrollIntoView({ behavior: 'smooth', block: 'center' });
  pulseHighlight(panel);
});

/* ==================== TABS & EVENTS ==================== */
function switchTab(view) {
  state.view = view;
  for (const name of ['users', 'shop', 'broadcast', 'spawn', 'notices', 'settings', 'ops', 'audit', 'activity', 'performance']) {
    $(`${name}-view`).hidden = name !== view;
    $(`${name}-tab`).setAttribute('aria-pressed', String(name === view));
  }
  if (view === 'shop') {
    loadShopLive();
    if (!state.settings) loadSettings();
  }
  if (view === 'broadcast') {
    paintInventory('broadcast');
    updateBroadcastSummary();
    updateBatchLevelSummary();
    if (!state.settings) loadSettings();
  }
  if (view === 'settings' && !state.starter) loadStarter();
  if (view === 'settings' && !state.settings) loadSettings();
  if (view === 'ops') {
    loadOpsStatus();
    loadOpsUpdateStatus();
  }
  if (view === 'audit') loadAudit();
  if (view === 'activity' && !activityState.loaded) {
    loadActivity(false);
  }
  if (view === 'performance') {
    refreshPerformance();
    requestAnimationFrame(() => {
      drawPerformanceChart();
      drawNetworkChart();
    });
  }
  if (view === 'spawn') spawnEditor.load();
  updateRefresh();
}
$('users-tab').addEventListener('click', () => switchTab('users'));
$('shop-tab').addEventListener('click', () => switchTab('shop'));
$('broadcast-tab').addEventListener('click', () => switchTab('broadcast'));
$('spawn-tab').addEventListener('click', () => switchTab('spawn'));
$('notices-tab').addEventListener('click', () => switchTab('notices'));
$('settings-tab').addEventListener('click', () => switchTab('settings'));
$('ops-tab').addEventListener('click', () => switchTab('ops'));
$('audit-tab').addEventListener('click', () => switchTab('audit'));
$('activity-tab').addEventListener('click', () => switchTab('activity'));
$('performance-tab').addEventListener('click', () => switchTab('performance'));

const debouncedUserSearch = debounce(() => {
  state.usersPage = 0;
  renderUsers(true);
}, 120);
$('search')?.addEventListener('input', debouncedUserSearch);
for (const [id, event] of [
  ['online-only', 'change'],
  ['users-role-filter', 'change'],
  ['users-sort', 'change'],
]) {
  $(id)?.addEventListener(event, () => {
    state.usersPage = 0;
    renderUsers(true);
  });
}
$('users-page-size').addEventListener('change', () => {
  state.usersPageSize = Number($('users-page-size').value);
  state.usersPage = 0;
  renderUsers(false);
});
$('users-previous-page').addEventListener('click', () => {
  --state.usersPage;
  renderUsers(false);
});
$('users-next-page').addEventListener('click', () => {
  ++state.usersPage;
  renderUsers(false);
});
$('refresh').addEventListener('click', () => {
  if (state.view === 'performance') refreshPerformance();
  else if (state.view === 'spawn') spawnEditor.load(true);
  else if (state.view === 'shop') loadShopLive();
  else if (state.view === 'ops') {
    loadOpsStatus();
    loadOpsUpdateStatus();
  }
  else if (state.view === 'audit') loadAudit();
  else if (state.view === 'activity') {
    if (activityState.mode === 'suspects') loadActivitySuspects();
    else loadActivity(false);
  }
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
$('open-spawn-zones')?.addEventListener('click', () => {
  switchTab('spawn');
  spawnEditor.setSidebarMode?.('zone');
  setTimeout(() => {
    const card = $('zone-inspector-card') || $('spawn-view');
    card?.scrollIntoView({ behavior: 'smooth', block: 'start' });
    pulseHighlight(card);
  }, 120);
});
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
  renderUsers(false);
});

async function start() {
  $('retry-access').hidden = true;
  try {
    const [result] = await Promise.all([api('catalog'), loadGameIcons()]);
    state.catalog = result.petals.map(normalizeCatalogPetal).sort(compareByDisplayName);
    state.mobs = result.mobs.map(normalizeCatalogMob).sort(compareByDisplayName);
    state.maxLevel = result.maxLevel;
    state.selfId = result.selfId || '';
    $('level').max = result.maxLevel;
    $('bulk-level').max = result.maxLevel;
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
  if (state.view === 'performance') {
    drawPerformanceChart();
    drawNetworkChart();
  }
});
setInterval(() => {
  if (!state.authorized || document.hidden || state.view !== 'users') return;
  if (document.activeElement === $('search') || batchBanDialog?.open) return;
  refreshUsers();
}, 20000);
setInterval(() => {
  if (state.authorized && !document.hidden && state.view === 'spawn') spawnEditor.refreshPlayers();
}, 3000);
setInterval(() => {
  if (state.view === 'performance') refreshPerformance();
  if (state.view === 'ops' && !document.hidden) {
    loadOpsStatus();
    if (state.opsUpdate?.running) loadOpsUpdateStatus();
  }
}, 2000);
document.addEventListener('visibilitychange', () => {
  if (state.view === 'performance' && !document.hidden) refreshPerformance();
  if (state.view === 'ops' && !document.hidden) {
    loadOpsStatus();
    loadOpsUpdateStatus();
  }
  if (state.view === 'spawn' && !document.hidden) spawnEditor.refreshPlayers();
});
start();
