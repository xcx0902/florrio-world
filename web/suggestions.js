import { gameIcon, loadGameIcons, rarities } from './game-icons.js';

const $ = (id) => document.getElementById(id);
const statuses = {
  pending: '待评估',
  accepted: '已采纳',
  planned: '开发中',
  shipped: '已上线',
  rejected: '已拒绝',
  merged: '已合并',
};
const categories = {
  gameplay: '玩法',
  economy: '经济',
  ui: '界面',
  events: '活动',
  other: '其他',
};
const errors = {
  'invalid-token': '登录信息已失效，请返回游戏重新登录。',
  'admin-required': '需要管理员权限。',
  'account-required': '请使用已注册的网站账号登录后再投票。',
  'account-banned': '该账号已被封禁，无法执行此操作。',
  'invalid-suggestion': '请填写建议标题、分类和详情，标题最多 300 字节，详情最多 12000 字节。',
  'invalid-request': '建议内容、状态或合并目标无效，请检查后重试。',
  'unknown-suggestion': '该建议已被删除，请刷新列表。',
  'version-conflict': '该建议已被其他管理员修改，请刷新后重试。',
  'request-too-large': '提交内容过长，请缩短后重试。',
  'suggestions-unavailable': '建议板服务暂时不可用，请稍后重试。',
  'too-many-requests': '提交过于频繁，请稍后再试。',
  'already-rewarded': '该建议已发放奖励，请刷新查看。',
  'empty-reward-pool': '请先在管理页全局设置中配置奖励花瓣集合。',
  'integer-overflow': '账号库存或版本已达上限，奖励尚未发放。',
};
let identity = null;
let loading = false;
let listRequest = 0;
let submitting = false;
let nextBefore = null;
let pendingDelete = null;
let items = [];
let pageIndex = 0;
let pageSize = 10;
let sortMode = 'new';
let statusFilter = 'pending';
let categoryFilter = '';
let mineOnly = false;

function message(node, text, error = false) {
  node.textContent = text;
  node.hidden = !text;
  node.classList.toggle('error', error);
}

function token() {
  try {
    return localStorage.getItem('cp6_player_id');
  } catch {
    return null;
  }
}

async function api(route = '', options = {}) {
  const credential = token();
  let response;
  try {
    response = await fetch('/world/suggestions' + route, {
      ...options,
      cache: 'no-store',
      credentials: 'omit',
      referrerPolicy: 'no-referrer',
      headers: {
        'Content-Type': 'application/json',
        ...(credential ? { Authorization: 'Bearer ' + credential } : {}),
      },
    });
  } catch {
    throw new Error('连接失败，请检查网络后重试。');
  }
  const result = await response.json().catch(() => ({}));
  if (!response.ok) {
    if (response.status === 401 || response.status === 403) {
      identity = response.status === 403 && identity ? { ...identity, isAdmin: false } : null;
      updateIdentity();
    }
    throw new Error(errors[result.error] || `请求失败（${response.status}），请稍后重试。`);
  }
  return result;
}

function updateIdentity() {
  $('identity').textContent = identity
    ? (identity.username || '未命名玩家') + (identity.isAdmin ? ' · 管理员' : '')
    : '访客';
  $('suggestion-fields').disabled = !identity || submitting;
  $('account-message').hidden = !!identity;
  $('admin-link').hidden = !identity?.isAdmin;
  $('mine-filter').disabled = !identity;
  if (!identity) $('mine-filter').checked = false;
  for (const node of document.querySelectorAll('.moderation')) {
    node.hidden = !identity?.isAdmin;
  }
  for (const button of document.querySelectorAll('.vote')) {
    button.disabled = !identity;
  }
}

async function loadIdentity() {
  try {
    identity = token() ? await api('/me') : null;
    message($('form-message'), '');
  } catch (error) {
    identity = null;
    message($('form-message'), error.message, true);
  }
  updateIdentity();
}

function element(tag, text, className = '') {
  const node = document.createElement(tag);
  node.textContent = text;
  node.className = className;
  return node;
}

function date(value) {
  return new Date(value.replace(' ', 'T')).toLocaleString('zh-CN', { hour12: false });
}

function voteButton(item) {
  const button = element('button', '', 'vote');
  button.type = 'button';
  button.dataset.id = item.id;
  const render = () => {
    button.textContent = (item.voted ? '▲ 已投票' : '▲ 投票') + ' · ' + item.votes;
    button.setAttribute('aria-pressed', item.voted ? 'true' : 'false');
    button.setAttribute('aria-label', `${item.voted ? '取消投票' : '投票'}：${item.title}，当前 ${item.votes} 票`);
    button.disabled = !identity;
  };
  render();
  button.addEventListener('click', async () => {
    if (!identity || button.dataset.busy === '1') return;
    button.dataset.busy = '1';
    button.disabled = true;
    try {
      const result = await api(`/${item.id}/vote`, { method: item.voted ? 'DELETE' : 'POST' });
      item.voted = result.voted;
      item.votes = result.votes;
      render();
    } catch (error) {
      message($('list-message'), error.message, true);
      render();
    } finally {
      button.dataset.busy = '';
      button.disabled = !identity;
    }
  });
  return button;
}

function suggestionNode(item) {
  const article = element('article', '', 'suggestion');
  article.dataset.id = item.id;
  const heading = element('div', '', 'suggestion-heading');
  const status = element('span', statuses[item.status] || item.status, 'status');
  status.dataset.status = item.status;
  const category = element('span', categories[item.category] || item.category, 'category');
  heading.append(element('h3', item.title), status, category);
  article.append(
    heading,
    element(
      'p',
      `#${item.id} · ${item.username || '未命名玩家'} · ${date(item.createdAt)}` +
        (item.version !== '0' ? ` · 更新于 ${date(item.updatedAt)}` : ''),
      'meta',
    ),
    element('p', item.description, 'description'),
  );
  if (item.adminNote) {
    article.append(element('p', `官方回复：${item.adminNote}`, 'admin-note'));
  }
  if (item.mergedInto) {
    article.append(element('p', `已合并至建议 #${item.mergedInto}`, 'merged-into'));
  }
  if (item.reward) {
    const reward = element('div', '', 'reward');
    reward.append(
      gameIcon('petals', item.reward, item.reward, { interactive: false }),
      element(
        'p',
        `已发放奖励：${rarities[item.reward.rarity]} ${item.reward.name} × ${item.reward.count} · ${date(item.reward.grantedAt)}`,
      ),
    );
    article.append(reward);
  }
  const actions = element('div', '', 'suggestion-actions');
  actions.append(voteButton(item));
  article.append(actions);
  if (identity?.isAdmin) {
    const controls = element('fieldset', '', 'moderation');
    const select = document.createElement('select');
    select.setAttribute('aria-label', `建议 #${item.id} 的状态`);
    for (const [value, label] of Object.entries(statuses)) {
      const option = element('option', label);
      option.value = value;
      select.append(option);
    }
    select.value = item.status;
    const note = document.createElement('input');
    note.type = 'text';
    note.maxLength = 2000;
    note.placeholder = '官方回复（可留空）';
    note.setAttribute('aria-label', `建议 #${item.id} 的官方回复`);
    note.value = item.adminNote || '';
    const merged = document.createElement('input');
    merged.type = 'text';
    merged.inputMode = 'numeric';
    merged.placeholder = '合并至建议编号';
    merged.setAttribute('aria-label', `建议 #${item.id} 的合并目标编号`);
    merged.value = item.mergedInto || '';
    merged.hidden = select.value !== 'merged';
    select.addEventListener('change', () => {
      merged.hidden = select.value !== 'merged';
    });
    const save = element('button', '保存');
    save.type = 'button';
    const remove = element('button', '删除', 'danger');
    remove.type = 'button';
    remove.setAttribute('aria-label', `删除建议 #${item.id}`);
    const feedback = element('p', '', 'message');
    feedback.setAttribute('role', 'status');
    feedback.hidden = true;
    controls.append(select, note, merged, save, remove, feedback);
    if (!item.reward) {
      const reward = element('button', '发放奖励');
      reward.type = 'button';
      reward.addEventListener('click', async () => {
        controls.disabled = true;
        message(feedback, '正在发放…');
        try {
          await api(`/${item.id}/reward`, { method: 'POST', body: '{}' });
          reward.remove();
          if (await loadReports({ page: pageIndex })) message($('list-message'), '奖励已发放。');
          else message(feedback, '奖励已发放，请刷新查看。');
        } catch (error) {
          message(feedback, error.message, true);
        } finally {
          controls.disabled = false;
        }
      });
      controls.insertBefore(reward, remove);
    }
    save.addEventListener('click', () => moderate(item, select, note, merged, controls, feedback));
    remove.addEventListener('click', () => {
      pendingDelete = { item, controls, feedback };
      $('delete-title').textContent = `#${item.id} ${item.title}`;
      $('delete-dialog').showModal();
    });
    article.append(controls);
  }
  return article;
}

async function moderate(item, select, note, merged, controls, feedback) {
  const status = select.value;
  const adminNote = note.value.trim();
  const target = merged.value.trim();
  if (status === 'merged') {
    if (!/^[0-9]+$/.test(target) || Number(target) === Number(item.id)) {
      message(feedback, '状态为已合并时，请填写其他建议的编号。', true);
      return;
    }
  }
  controls.disabled = true;
  message(feedback, '');
  try {
    await api('/' + item.id, {
      method: 'PATCH',
      body: JSON.stringify({
        version: item.version,
        status,
        adminNote,
        ...(status === 'merged' ? { mergedInto: target } : {}),
      }),
    });
    if (await loadReports({ page: pageIndex })) {
      message($('list-message'), '状态已保存。');
    }
  } catch (error) {
    message(feedback, error.message, true);
  } finally {
    controls.disabled = false;
  }
}

async function remove(item, controls, feedback) {
  controls.disabled = true;
  message(feedback, '');
  try {
    await api('/' + item.id, {
      method: 'DELETE',
      body: JSON.stringify({ version: item.version }),
    });
    items = items.filter((entry) => entry.id !== item.id);
    pageIndex = Math.min(pageIndex, Math.max(0, Math.ceil(items.length / pageSize) - 1));
    renderSuggestions();
    if (await loadReports({ page: pageIndex })) {
      message($('list-message'), '建议已删除。');
    }
  } catch (error) {
    message(feedback, error.message, true);
  } finally {
    controls.disabled = false;
  }
}

$('delete-dialog').addEventListener('close', () => {
  const pending = pendingDelete;
  pendingDelete = null;
  if ($('delete-dialog').returnValue === 'delete' && pending) {
    void remove(pending.item, pending.controls, pending.feedback);
  }
});

function updatePagination() {
  $('refresh').disabled =
    $('sort-filter').disabled =
    $('status-filter').disabled =
    $('category-filter').disabled =
    $('page-size').disabled =
      loading;
  $('previous-page').disabled = loading || pageIndex === 0;
  $('next-page').disabled =
    loading || pageSize === Infinity || (!nextBefore && (pageIndex + 1) * pageSize >= items.length);
}

function renderSuggestions() {
  const start = pageSize === Infinity ? 0 : pageIndex * pageSize;
  const visible = items.slice(start, start + pageSize);
  const fragment = document.createDocumentFragment();
  for (const item of visible) fragment.append(suggestionNode(item));
  $('suggestions').replaceChildren(fragment);
  $('empty').hidden = visible.length > 0;
  $('empty').textContent = mineOnly
    ? '你还没有提交过建议。'
    : statusFilter || categoryFilter
      ? '没有符合条件的建议。'
      : '还没有建议。';
  $('page-info').textContent =
    pageSize === Infinity || !items.length
      ? `共 ${items.length} 条`
      : `第 ${pageIndex + 1} 页` +
        (nextBefore ? '' : ` / 共 ${Math.ceil(items.length / pageSize)} 页 · ${items.length} 条`);
  updatePagination();
}

async function loadReports({ reset = true, page = 0 } = {}) {
  if (!reset && loading) return false;
  const request = ++listRequest;
  const sort = $('sort-filter').value;
  const status = $('status-filter').value;
  const category = $('category-filter').value;
  const mine = $('mine-filter').checked && !!identity;
  const size = $('page-size').value === 'all' ? Infinity : Number($('page-size').value);
  const list = reset ? [] : items.slice();
  let before = reset ? null : nextBefore;
  let needsPage = reset || !list.length;
  loading = true;
  $('suggestions').setAttribute('aria-busy', 'true');
  updatePagination();
  message($('list-message'), '正在加载…');
  try {
    while (needsPage || (before && (size === Infinity || list.length < (page + 1) * size))) {
      const params = new URLSearchParams();
      params.set('sort', sort);
      if (status) params.set('status', status);
      if (category) params.set('category', category);
      if (mine) params.set('mine', '1');
      if (before) params.set('before', before);
      const result = await api('?' + params);
      if (request !== listRequest) return false;
      list.push(...result.suggestions);
      before = result.nextBefore;
      needsPage = false;
    }
    if (request !== listRequest) return false;
    items = list;
    nextBefore = before;
    pageSize = size;
    sortMode = sort;
    statusFilter = status;
    categoryFilter = category;
    mineOnly = mine;
    pageIndex = size === Infinity ? 0 : Math.min(page, Math.max(0, Math.ceil(list.length / size) - 1));
    renderSuggestions();
    message($('list-message'), '');
    return true;
  } catch (error) {
    if (request === listRequest) {
      $('sort-filter').value = sortMode;
      $('status-filter').value = statusFilter;
      $('category-filter').value = categoryFilter;
      $('mine-filter').checked = mineOnly;
      $('page-size').value = pageSize === Infinity ? 'all' : String(pageSize);
      message($('list-message'), error.message, true);
    }
    return false;
  } finally {
    if (request === listRequest) {
      loading = false;
      $('suggestions').setAttribute('aria-busy', 'false');
      updatePagination();
    }
  }
}

$('suggestion-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  if (!identity || submitting) return;
  const title = $('title').value.trim();
  const category = $('category').value;
  const description = $('description').value.trim();
  if (!title || !description) {
    message($('form-message'), '请填写建议标题和详情。', true);
    return;
  }
  submitting = true;
  updateIdentity();
  message($('form-message'), '正在提交…');
  try {
    const result = await api('', {
      method: 'POST',
      body: JSON.stringify({ title, category, description }),
    });
    $('suggestion-form').reset();
    message($('form-message'), `建议 #${result.id} 已提交。`);
    $('sort-filter').value = 'new';
    $('status-filter').value = 'pending';
    $('category-filter').value = '';
    $('mine-filter').checked = false;
    await loadReports();
  } catch (error) {
    message($('form-message'), error.message, true);
  } finally {
    submitting = false;
    updateIdentity();
  }
});
$('refresh').addEventListener('click', async () => {
  await loadIdentity();
  await loadReports();
});
$('previous-page').addEventListener('click', () => loadReports({ reset: false, page: pageIndex - 1 }));
$('next-page').addEventListener('click', () => loadReports({ reset: false, page: pageIndex + 1 }));
$('page-size').addEventListener('change', () => loadReports({ reset: false }));
$('sort-filter').addEventListener('change', () => loadReports());
$('status-filter').addEventListener('change', () => loadReports());
$('category-filter').addEventListener('change', () => loadReports());
$('mine-filter').addEventListener('change', () => loadReports());
window.addEventListener('storage', (event) => {
  if (event.key === 'cp6_player_id') void loadIdentity().then(() => loadReports());
});
await Promise.all([loadIdentity(), loadGameIcons()]);
await loadReports();
