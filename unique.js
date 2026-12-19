import { gameIcon, loadGameIcons } from './game-icons.js';

const $ = (id) => document.getElementById(id);
const editor = $('editor');
const localTime = new Intl.DateTimeFormat('zh-CN', {
  year: 'numeric', month: '2-digit', day: '2-digit',
  hour: '2-digit', minute: '2-digit', second: '2-digit', hour12: false,
});
let selected;
let requestId = 0;
let serverOffset = 0;
let timers = [];

function headers() {
  try {
    const token = localStorage.getItem('cp6_player_id');
    if (token) return { Authorization: 'Bearer ' + token };
  } catch {
    // Public access also works with browser storage disabled.
  }
  return {};
}

function remaining(item) {
  return Math.max(0, Math.ceil((item.readyAtMs - serverOffset - performance.now()) / 1000));
}

function tick() {
  if (document.hidden) return;
  for (const { item, node } of timers) {
    const seconds = remaining(item);
    if (!seconds && node.classList.contains('ready')) continue;
    const days = Math.floor(seconds / 86400);
    const time = [Math.floor(seconds / 3600) % 24, Math.floor(seconds / 60) % 60, seconds % 60]
      .map((part) => String(part).padStart(2, '0')).join(':');
    node.textContent = seconds ? (days ? `${days} 天 ` : '') + time : '冷却结束';
    node.classList.toggle('ready', !seconds);
  }
}

function edit(item) {
  selected = item;
  $('edit-title').textContent = `修改 ${item.name} 的冷却`;
  $('seconds').value = remaining(item);
  $('error').hidden = true;
  $('save').disabled = false;
  editor.showModal();
  $('seconds').select();
}

function render({ uniques, isAdmin, nowMs }) {
  serverOffset = nowMs - performance.now();
  $('admin-link').hidden = $('actions').hidden = !isAdmin;
  $('empty').hidden = uniques.length > 0;
  document.querySelector('table').hidden = !uniques.length;
  timers = [];
  const rows = uniques.map((item) => {
    const row = $('row').content.firstElementChild.cloneNode(true);
    const icon = gameIcon(
      'petals', { type: item.type, rarity: 9, count: 1 }, item, { interactive: false },
    );
    row.querySelector('.petal').append(icon, item.name || `#${item.type}`);
    row.querySelector('.owner').textContent = item.ownerName || '未命名玩家';
    const id = row.querySelector('small');
    id.textContent = '#' + item.ownerId.slice(0, 8);
    id.title = item.ownerId;
    const time = row.querySelector('time');
    time.dateTime = new Date(item.forgedAtMs).toISOString();
    time.textContent = localTime.format(item.forgedAtMs);
    timers.push({ item, node: row.querySelector('.remaining') });
    if (isAdmin) {
      row.lastElementChild.hidden = false;
      row.querySelector('button').addEventListener('click', () => edit(item));
    }
    return row;
  });
  $('uniques').replaceChildren(...rows);
  tick();
}

async function refresh() {
  if (editor.open || document.hidden) return;
  const request = ++requestId;
  $('refresh').disabled = true;
  try {
    const response = await fetch('/world/unique', {
      cache: 'no-store', credentials: 'omit', headers: headers(),
    });
    if (!response.ok) throw new Error();
    const data = await response.json();
    if (request !== requestId || editor.open) return;
    render(data);
    $('status').hidden = true;
  } catch {
    if (request !== requestId) return;
    $('status').hidden = false;
    $('status').textContent = '锻造记录更新失败，请刷新重试。';
  } finally {
    if (request === requestId) $('refresh').disabled = false;
  }
}

$('edit-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  $('save').disabled = $('cancel').disabled = true;
  try {
    const { type, version, readyAtMs } = selected;
    const response = await fetch('/world/admin/unique', {
      method: 'PATCH',
      credentials: 'omit',
      headers: { ...headers(), 'Content-Type': 'application/json' },
      body: JSON.stringify({
        type, version, readyAtMs, remainingSeconds: $('seconds').valueAsNumber,
      }),
    });
    if (response.ok) {
      editor.close();
      refresh();
      return;
    }
    if (response.status === 409) {
      $('error').textContent = '锻造记录已更新，请关闭后刷新列表再修改。';
    } else if ([401, 403].includes(response.status)) {
      $('error').textContent = '需要管理员权限，请重新登录。';
    } else {
      throw new Error();
    }
    $('error').hidden = false;
  } catch {
    $('save').disabled = false;
    $('error').textContent = '保存失败，请检查网络和剩余秒数后重试。';
    $('error').hidden = false;
  } finally {
    $('cancel').disabled = false;
  }
});

editor.addEventListener('cancel', (event) => {
  if ($('cancel').disabled) event.preventDefault();
});
$('cancel').addEventListener('click', () => editor.close());
$('refresh').addEventListener('click', refresh);
document.addEventListener('visibilitychange', refresh);
await loadGameIcons().catch(() => {});
refresh();
setInterval(tick, 1000);
setInterval(refresh, 30000);
