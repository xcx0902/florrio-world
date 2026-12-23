(() => {
  'use strict';
  const form = document.getElementById('redeem-form');
  const receipt = document.getElementById('receipt');
  const token = document.getElementById('account-token');
  const submit = document.getElementById('submit');
  const error = document.getElementById('form-error');
  const result = document.getElementById('result');
  const url = new URL(window.location.href);
  const fragment = new URLSearchParams(url.hash.slice(1));
  const incoming = fragment.get('riftReward');
  if (incoming && incoming.length <= 320) receipt.value = incoming;
  let pending = false;
  let canRedeem = false;
  const messages = {
    'untrusted-rift-reward': '凭据无效，或主服尚未信任该 Rift 服务器。',
    'invalid-rift-reward': '奖励凭据无效。',
    'expired-rift-reward': '奖励凭据已过期，或签发时间尚未到达。凭据仅在签发后 10 分钟内有效。',
    'rift-reward-already-redeemed': '这份凭据已由其他账号兑换。',
    'integer-overflow': '库存已满，暂时无法兑换。',
  };
  function fail(message) {
    error.textContent = message;
    error.hidden = false;
  }
  function localToken() {
    try { return localStorage.getItem('cp6_player_id') || ''; } catch { return ''; }
  }
  function showResult(title, message) {
    document.getElementById('result-title').textContent = title;
    document.getElementById('result-message').textContent = message;
    result.hidden = false;
  }
  document.getElementById('copy-receipt').addEventListener('click', async () => {
    const status = document.getElementById('copy-status');
    try {
      await navigator.clipboard.writeText(receipt.value.trim());
      status.textContent = '已复制';
    } catch {
      receipt.focus();
      receipt.select();
      status.textContent = '未能复制';
    }
  });
  window.addEventListener('focus', () => {
    if (canRedeem && !token.value) token.value = localToken();
  });
  form.addEventListener('input', () => { error.hidden = true; });
  form.addEventListener('submit', async (event) => {
    event.preventDefault();
    if (!canRedeem || pending) return;
    error.hidden = result.hidden = true;
    const credential = receipt.value.trim();
    if (!/^R2\.[0-9a-f]{64}\.(?:1\.7|118\.9)\.[0-9]{1,19}\.[0-9a-f]{64}\.[0-9a-f]{128}$/.test(credential)) {
      fail('奖励凭据格式不正确。');
      return;
    }
    if (!/^[0-9a-f]{64}$/.test(token.value.trim())) {
      fail('请输入有效的主服账号 Token。');
      return;
    }
    pending = true;
    submit.disabled = receipt.disabled = token.disabled = true;
    submit.textContent = '正在兑换…';
    try {
      const response = await fetch('/world/rift/redeem', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json', Authorization: 'Bearer ' + token.value.trim() },
        body: JSON.stringify({ receipt: credential }),
        cache: 'no-store',
        credentials: 'omit',
        referrerPolicy: 'no-referrer',
      });
      const value = await response.json();
      if (!response.ok) throw new Error(response.status === 401
        ? '账号 Token 无效，请登录主服账号后重试。'
        : messages[value.error] || '兑换失败，请稍后重试。');
      if (value.redeemed !== true) throw new Error('奖励服务返回了无效响应。');
      const petal = credential.split('.')[2] === '1' ? 'Super Basic' : "Champion's Crown";
      showResult(value.replayed ? '已兑换' : '兑换成功', petal);
      receipt.value = '';
      fragment.delete('riftReward');
      url.hash = fragment.toString();
      window.history.replaceState(null, '', url.pathname + url.search + url.hash);
    } catch (failure) {
      fail(failure instanceof TypeError ? '连接失败，请检查网络后重试。' : failure.message);
    } finally {
      pending = false;
      submit.disabled = receipt.disabled = token.disabled = false;
      submit.textContent = '兑换花瓣';
    }
  });
  async function start() {
    const response = await fetch('/world/accounts/policy', { cache: 'no-store', credentials: 'omit' });
    if (!response.ok) throw new Error('服务器暂时不可用，请稍后重试。');
    const policy = await response.json();
    if (policy.rift) {
      token.required = false;
      submit.hidden = true;
      document.title = 'florr.io - Rift 奖励凭据';
      document.querySelector('h1').textContent = 'Rift 奖励凭据';
      showResult('奖励已领取', '凭据仅在签发后 10 分钟内有效，请及时到主服兑换。');
      const identity = sessionStorage.getItem('world_rift_player_id');
      if (incoming && identity) {
        await fetch('/world/rift/reward/ack', {
          method: 'POST', headers: { Authorization: 'Bearer ' + identity }, keepalive: true,
        });
      }
      return;
    }
    canRedeem = true;
    token.value = localToken();
    document.getElementById('account-fields').hidden = false;
    submit.disabled = false;
  }
  void start().catch(failure => fail(failure.message || '服务器暂时不可用，请稍后重试。'));
})();
