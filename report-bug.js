import { gameIcon, loadGameIcons, rarities } from './game-icons.js';

const $ = (id) => document.getElementById(id);
const statuses = {
  open: '待处理',
  'in-progress': '正在处理',
  resolved: '处理完毕',
  closed: '已关闭',
};
const errors = {
  'invalid-token': '登录信息已失效，请返回游戏重新登录。',
  'admin-required': '需要管理员权限。',
  'invalid-report': '请填写问题标题和详情，标题最多 300 字节，详情最多 12000 字节。',
  'invalid-reply': '请填写回复内容，最多 12000 个 UTF-8 字节。',
  'invalid-request': '报告内容或状态无效，请检查后重试。',
  'unknown-bug': '该报告已被删除，请刷新列表。',
  'version-conflict': '该报告已被其他管理员修改，请刷新后重试。',
  'request-too-large': '报告内容过长，请缩短后重试。',
  'bugs-unavailable': '报告服务暂时不可用，请稍后重试。',
  'already-rewarded': '该报告已发放奖励，请刷新查看。',
  'empty-reward-pool': '请先在管理页全局设置中配置奖励花瓣集合。',
  'integer-overflow': '账号库存或版本已达上限，奖励尚未发放。',
};
let identity = null;
let loading = false;
let listRequest = 0;
let submitting = false;
let nextBefore = null;
let pendingDelete = null;
let reports = [];
let pageIndex = 0;
let pageSize = 10;
let reportStatus = 'open';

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
    response = await fetch('/world/bugs' + route, {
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
  $('report-fields').disabled = !identity || submitting;
  $('account-message').hidden = !!identity;
  $('admin-link').hidden = !identity?.isAdmin;
  for (const node of document.querySelectorAll('.moderation')) {
    node.hidden = !identity?.isAdmin;
  }
  for (const node of document.querySelectorAll('.reply-form')) node.hidden = !identity;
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

function repliesNode(bug) {
  const details = element('details', '', 'replies');
  const summary = element('summary', `回复（${bug.replyCount}）`);
  const toolbar = element('div', '', 'reply-toolbar');
  const refresh = element('button', '\u21bb', 'icon');
  refresh.type = 'button';
  refresh.title = '刷新回复';
  refresh.setAttribute('aria-label', `刷新报告 #${bug.id} 的回复`);
  toolbar.append(refresh);
  const list = element('div', '', 'reply-list');
  const loadMessage = element('p', '', 'message');
  loadMessage.setAttribute('role', 'status');
  loadMessage.hidden = true;
  const more = element('button', '加载更多回复');
  more.type = 'button';
  more.hidden = true;
  details.append(summary, toolbar, list, loadMessage, more);
  let loaded = false;
  let loadingReplies = false;
  let sending = false;
  let before = null;
  let fields = null;

  function updateControls() {
    refresh.disabled = more.disabled = loadingReplies || sending;
    if (fields) fields.disabled = loadingReplies || sending;
  }
  async function load(append = false) {
    if (loadingReplies) return;
    loadingReplies = true;
    updateControls();
    message(loadMessage, '正在加载回复…');
    try {
      const page = await api(`/${bug.id}/replies` + (append && before ? '?before=' + before : ''));
      if (!append) list.replaceChildren();
      for (const reply of page.replies) {
        const item = element('div', '', 'reply');
        item.append(
          element('p', `${reply.username || '未命名玩家'} · ${date(reply.createdAt)}`, 'meta'),
          element('p', reply.content, 'description'),
        );
        list.append(item);
      }
      before = page.nextBefore;
      more.hidden = !before;
      bug.replyCount = page.total;
      summary.textContent = `回复（${page.total}）`;
      loaded = true;
      message(loadMessage, list.children.length ? '' : '暂无回复。');
    } catch (error) {
      message(loadMessage, error.message, true);
    } finally {
      loadingReplies = false;
      updateControls();
    }
  }
  details.addEventListener('toggle', () => {
    if (details.open && !loaded) void load();
  });
  refresh.addEventListener('click', () => load());
  more.addEventListener('click', () => load(true));
  if (identity) {
    const form = element('form', '', 'reply-form');
    fields = element('fieldset', '');
    const label = element('label', '回复内容');
    const input = document.createElement('textarea');
    input.id = `reply-${bug.id}`;
    input.name = 'content';
    input.className = 'reply-input';
    input.rows = 3;
    input.maxLength = 4000;
    input.required = true;
    label.htmlFor = input.id;
    const send = element('button', '发送回复');
    send.type = 'submit';
    const feedback = element('p', '', 'message');
    feedback.setAttribute('role', 'status');
    feedback.hidden = true;
    fields.append(label, input, send);
    form.append(fields, feedback);
    form.addEventListener('submit', async (event) => {
      event.preventDefault();
      if (!identity || sending || loadingReplies) return;
      const content = input.value.trim();
      if (!content) {
        message(feedback, errors['invalid-reply'], true);
        return;
      }
      sending = true;
      updateControls();
      message(feedback, '正在发送…');
      try {
        await api(`/${bug.id}/replies`, {
          method: 'POST',
          body: JSON.stringify({ content }),
        });
        form.reset();
        message(feedback, '回复已发送。');
        await load();
      } catch (error) {
        message(feedback, error.message, true);
      } finally {
        sending = false;
        updateControls();
      }
    });
    details.append(form);
  }
  return details;
}

function reportNode(bug) {
  const article = element('article', '', 'bug');
  article.dataset.id = bug.id;
  const heading = element('div', '', 'bug-heading');
  const status = element('span', statuses[bug.status], 'status');
  status.dataset.status = bug.status;
  heading.append(element('h3', bug.title), status);
  article.append(
    heading,
    element(
      'p',
      `#${bug.id} · ${bug.username || '未命名玩家'} · ${date(bug.createdAt)}` +
        (bug.version !== '0' ? ` · 更新于 ${date(bug.updatedAt)}` : ''),
      'meta',
    ),
    element('p', bug.description, 'description'),
  );
  if (bug.reward) {
    const reward = element('div', '', 'reward');
    reward.append(
      gameIcon('petals', bug.reward, bug.reward, { interactive: false }),
      element(
        'p',
        `已发放奖励：${rarities[bug.reward.rarity]} ${bug.reward.name} × ${bug.reward.count} · ${date(bug.reward.grantedAt)}`,
      ),
    );
    article.append(reward);
  }
  if (identity?.isAdmin) {
    const controls = element('fieldset', '', 'moderation');
    const select = document.createElement('select');
    select.setAttribute('aria-label', `报告 #${bug.id} 的状态`);
    for (const [value, label] of Object.entries(statuses)) {
      const option = element('option', label);
      option.value = value;
      select.append(option);
    }
    select.value = bug.status;
    const save = element('button', '保存状态');
    save.type = 'button';
    const remove = element('button', '删除', 'danger');
    remove.type = 'button';
    remove.setAttribute('aria-label', `删除报告 #${bug.id}`);
    const feedback = element('p', '', 'message');
    feedback.setAttribute('role', 'status');
    feedback.hidden = true;
    controls.append(select, save, remove, feedback);
    if (!bug.reward) {
      const reward = element('button', '发放奖励');
      reward.type = 'button';
      reward.addEventListener('click', async () => {
        controls.disabled = true;
        message(feedback, '正在发放…');
        try {
          await api(`/${bug.id}/reward`, { method: 'POST', body: '{}' });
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
    save.addEventListener('click', () => moderate(bug, select.value, controls, feedback));
    remove.addEventListener('click', () => {
      pendingDelete = { bug, controls, feedback };
      $('delete-title').textContent = `#${bug.id} ${bug.title}`;
      $('delete-dialog').showModal();
    });
    article.append(controls);
  }
  article.append(repliesNode(bug));
  return article;
}

async function moderate(bug, status, controls, feedback) {
  controls.disabled = true;
  message(feedback, '');
  try {
    await api('/' + bug.id, {
      method: status === null ? 'DELETE' : 'PATCH',
      body: JSON.stringify({ version: bug.version, ...(status === null ? {} : { status }) }),
    });
    if (status === null) {
      reports = reports.filter((report) => report.id !== bug.id);
      pageIndex = Math.min(pageIndex, Math.max(0, Math.ceil(reports.length / pageSize) - 1));
      renderReports();
    }
    if (await loadReports({ page: pageIndex })) {
      message($('list-message'), status === null ? '报告已删除。' : '状态已保存。');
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
    void moderate(pending.bug, null, pending.controls, pending.feedback);
  }
});

function updatePagination() {
  $('refresh').disabled = $('status-filter').disabled = $('page-size').disabled = loading;
  $('previous-page').disabled = loading || pageIndex === 0;
  $('next-page').disabled =
    loading || pageSize === Infinity || (!nextBefore && (pageIndex + 1) * pageSize >= reports.length);
}

function renderReports() {
  const start = pageSize === Infinity ? 0 : pageIndex * pageSize;
  const visible = reports.slice(start, start + pageSize);
  const fragment = document.createDocumentFragment();
  for (const bug of visible) fragment.append(reportNode(bug));
  $('bugs').replaceChildren(fragment);
  $('empty').hidden = visible.length > 0;
  $('empty').textContent = reportStatus ? '没有该状态的报告。' : '还没有 Bug 报告。';
  $('page-info').textContent =
    pageSize === Infinity || !reports.length
      ? `共 ${reports.length} 条`
      : `第 ${pageIndex + 1} 页` +
        (nextBefore ? '' : ` / 共 ${Math.ceil(reports.length / pageSize)} 页 · ${reports.length} 条`);
  updatePagination();
}

async function loadReports({ reset = true, page = 0 } = {}) {
  if (!reset && loading) return false;
  const request = ++listRequest;
  const status = $('status-filter').value;
  const size = $('page-size').value === 'all' ? Infinity : Number($('page-size').value);
  const items = reset ? [] : reports.slice();
  let before = reset ? null : nextBefore;
  let needsPage = reset || !items.length;
  loading = true;
  $('bugs').setAttribute('aria-busy', 'true');
  updatePagination();
  message($('list-message'), '正在加载…');
  try {
    while (needsPage || (before && (size === Infinity || items.length < (page + 1) * size))) {
      const params = new URLSearchParams();
      if (status) params.set('status', status);
      if (before) params.set('before', before);
      const result = await api(params.size ? '?' + params : '');
      if (request !== listRequest) return false;
      items.push(...result.bugs);
      before = result.nextBefore;
      needsPage = false;
    }
    if (request !== listRequest) return false;
    reports = items;
    nextBefore = before;
    pageSize = size;
    reportStatus = status;
    pageIndex = size === Infinity ? 0 : Math.min(page, Math.max(0, Math.ceil(items.length / size) - 1));
    renderReports();
    message($('list-message'), '');
    return true;
  } catch (error) {
    if (request === listRequest) {
      $('status-filter').value = reportStatus;
      $('page-size').value = pageSize === Infinity ? 'all' : String(pageSize);
      message($('list-message'), error.message, true);
    }
    return false;
  } finally {
    if (request === listRequest) {
      loading = false;
      $('bugs').setAttribute('aria-busy', 'false');
      updatePagination();
    }
  }
}

$('report-form').addEventListener('submit', async (event) => {
  event.preventDefault();
  if (!identity || submitting) return;
  const title = $('title').value.trim();
  const description = $('description').value.trim();
  if (!title || !description) {
    message($('form-message'), '请填写问题标题和详情。', true);
    return;
  }
  submitting = true;
  updateIdentity();
  message($('form-message'), '正在提交…');
  try {
    const result = await api('', {
      method: 'POST',
      body: JSON.stringify({ title, description }),
    });
    $('report-form').reset();
    message($('form-message'), `报告 #${result.id} 已提交。`);
    $('status-filter').value = 'open';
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
$('status-filter').addEventListener('change', () => loadReports());
window.addEventListener('storage', (event) => {
  if (event.key === 'cp6_player_id') void loadIdentity().then(() => loadReports());
});
await Promise.all([loadIdentity(), loadGameIcons()]);
await loadReports();
