// The original runtime may read cp6_player_id as soon as its script executes.
(() => {
  'use strict';
  const assetUrl = (name) =>
    window.__worldAssetUrl
      ? window.__worldAssetUrl(name)
      : (window.__worldCdn ? new URL(name, window.__worldCdn).href : '/' + name);
  const loading = createLoadingProgress();

  function installRiftRewards(policy) {
    const storage = window.localStorage;
    // Remove receipts left by older versions without reading or redeeming them.
    try { storage.removeItem('world_rift_rewards'); } catch {}
    if (!policy.rift) return;
    const identity = window.sessionStorage;
    const key = 'world_rift_player_id';
    const get = (name) => name === 'cp6_player_id' ? identity.getItem(key) : storage.getItem(name);
    const set = (name, value) => name === 'cp6_player_id'
      ? identity.setItem(key, value) : storage.setItem(name, value);
    const remove = (name) => name === 'cp6_player_id'
      ? identity.removeItem(key) : storage.removeItem(name);
    Object.defineProperty(window, 'localStorage', {
      configurable: true,
      value: new Proxy(storage, {
        get(target, name) {
          if (name === 'getItem') return get;
          if (name === 'setItem') return set;
          if (name === 'removeItem') return remove;
          if (name === 'cp6_player_id') return get(name);
          const value = Reflect.get(target, name, target);
          return typeof value === 'function' ? value.bind(target) : value;
        },
        set(target, name, value) { set(name, String(value)); return true; },
        deleteProperty(target, name) { remove(name); return true; },
      }),
    });
    let busy = false;
    let finished = false;
    async function poll() {
      if (busy || finished) return;
      const token = window.localStorage.getItem('cp6_player_id');
      if (!token || !/^[0-9a-f]{64}$/.test(token)) return;
      busy = true;
      try {
        const headers = { Authorization: 'Bearer ' + token };
        const response = await window.fetch('/world/rift/reward', { headers, cache: 'no-store' });
        if (response.status !== 200) return;
        const { receipt } = await response.json();
        if (typeof receipt !== 'string' || !receipt.startsWith('R2.') || receipt.length > 320) return;
        const destination = new URL('/rift-redeem', policy.mainUrl || window.location.href);
        if (!['http:', 'https:'].includes(destination.protocol) || destination.username ||
            destination.password) return;
        destination.hash = new URLSearchParams({ riftReward: receipt }).toString();
        if (policy.mainUrl) {
          await window.fetch('/world/rift/reward/ack', { method: 'POST', headers });
        }
        finished = true;
        window.location.replace(destination.href);
      } catch { /* Retry while the receipt remains in the match's memory. */ }
      finally { busy = false; }
    }
    return () => {
      window.setInterval(poll, 250);
      void poll();
    };
  }

  function createLoadingProgress() {
    const element = (id) => window.document.getElementById(id);
    const progress = element('loading-progress');
    const steps = [
      'Checking account policy…',
      'Loading client.js…',
      'Downloading client.wasm…',
      'Finishing compilation…',
      'Initializing game…',
    ];
    let active = true;
    let timer;
    const originalFetch = window.fetch;
    const wasmUrl = new URL(
      window.Module.locateFile?.('client.wasm') ?? assetUrl('client.wasm'),
      window.location.href,
    ).href;

    function stage(index, label = steps[index], detail = '') {
      if (!active) return;
      element('loading-step').textContent = `${index + 1}/${steps.length} · ${label}`;
      progress.removeAttribute('value');
      element('loading-percent').textContent = '…';
      element('loading-detail').textContent = detail;
      element('loading-speed').textContent = '—';
    }

    function stop() {
      active = false;
      window.clearInterval(timer);
      if (window.fetch === trackedFetch) window.fetch = originalFetch;
    }

    function bytes(value) {
      const units = ['B', 'KiB', 'MiB', 'GiB'];
      let unit = 0;
      while (value >= 1024 && unit < units.length - 1) {
        value /= 1024;
        unit++;
      }
      return `${value.toFixed(unit ? 1 : 0)} ${units[unit]}`;
    }

    // Count the stream consumed by the original runtime. Do not clone or buffer
    // the Wasm response: instantiateStreaming must retain its normal backpressure.
    async function trackedFetch(input, options) {
      const url = new URL(input && typeof input === 'object' && 'url' in input ? input.url : input,
        window.location.href);
      if (!active || url.href !== wasmUrl) {
        return originalFetch.call(this, input, options);
      }
      window.clearInterval(timer);
      stage(2, undefined, 'Waiting for response…');
      try {
        const response = await originalFetch.call(this, input, options);
        if (!response.ok) throw new Error(`Resource request failed (${response.status})`);
        if (!response.body) return response;
        const encoding = response.headers.get('content-encoding');
        // Fetch decodes compressed bodies. Their Content-Length is the wire size
        // and cannot be compared with the decoded bytes read from this stream.
        const length = Number(response.headers.get('content-length'));
        const total = (!encoding || encoding === 'identity') && length > 0 ? length : 0;
        const reader = response.body.getReader();
        let received = 0;
        const samples = [{ time: window.performance.now(), received }];
        function render() {
          if (!active) return;
          const time = window.performance.now();
          samples.push({ time, received });
          while (samples.length > 2 && samples[1].time <= time - 1000) samples.shift();
          const elapsed = time - samples[0].time;
          const speed = elapsed > 0 ? (received - samples[0].received) * 1000 / elapsed : 0;
          if (total) {
            const percent = Math.min(99, Math.floor(received / total * 100));
            progress.value = percent;
            element('loading-percent').textContent = `${percent}%`;
          }
          element('loading-detail').textContent = total
            ? `${bytes(received)} / ${bytes(total)}` : bytes(received);
          element('loading-speed').textContent = `${bytes(speed)}/s`;
        }
        render();
        timer = window.setInterval(render, 200);
        const body = new ReadableStream({
          async pull(controller) {
            try {
              const { value, done } = await reader.read();
              if (done) {
                window.clearInterval(timer);
                stage(3, undefined, `Downloaded ${bytes(received)}`);
                controller.close();
              } else {
                received += value.byteLength;
                controller.enqueue(value);
              }
            } catch (error) {
              window.clearInterval(timer);
              stage(2, 'Download interrupted. Retrying…');
              controller.error(error);
            }
          },
          cancel(reason) {
            window.clearInterval(timer);
            return reader.cancel(reason);
          },
        });
        let cleanHeaders = response.headers;
        if (encoding && encoding !== 'identity' && typeof Headers === 'function') {
          cleanHeaders = new Headers(response.headers);
          cleanHeaders.delete('content-encoding');
          cleanHeaders.delete('content-length');
        }
        return new Response(body, {
          status: response.status,
          statusText: response.statusText,
          headers: cleanHeaders,
        });
      } catch (error) {
        fail(new Error('Game resources could not load. Please reload to retry.'));
        throw error;
      }
    }

    const runtime = window.Module;
    const initialized = runtime.onRuntimeInitialized;
    runtime.onRuntimeInitialized = function (...args) {
      stop();
      element('loading').style.display = 'none';
      return initialized?.apply(this, args);
    };
    const abort = runtime.onAbort;
    runtime.onAbort = function (...args) {
      const rawReason = args[0] === undefined || args[0] === null ? '' : String(args[0]).trim();
      const shortReason = rawReason.replace(/\s+/g, ' ').slice(0, 140);
      const msg = shortReason
        ? `Client initialization failed. Please reload to retry. (${shortReason})`
        : 'Client initialization failed. Please reload to retry.';
      fail(new Error(msg));
      return abort?.apply(this, args);
    };
    const dependencies = runtime.monitorRunDependencies;
    runtime.monitorRunDependencies = function (remaining) {
      if (remaining === 0) stage(4);
      return dependencies?.call(this, remaining);
    };
    // Emscripten yields before initialization when setStatus is provided, so the
    // last loading step can paint before synchronous Wasm constructors execute.
    const setStatus = runtime.setStatus;
    runtime.setStatus = function (status) {
      if (status === 'Running...') stage(4);
      return setStatus?.call(this, status);
    };
    window.fetch = trackedFetch;
    stage(0, undefined, 'Waiting for response…');
    return { stage, stop };
  }

  async function start() {
    const policyResponse = await window.fetch('/world/accounts/policy', {
      cache: 'no-store',
      credentials: 'omit',
      referrerPolicy: 'no-referrer',
    });
    if (!policyResponse.ok) {
      throw new Error('Account policy unavailable. Please reload to retry.');
    }
    const policy = await policyResponse.json();
    if (typeof policy.allowGuests !== 'boolean') {
      throw new Error('Account policy unavailable. Please reload to retry.');
    }
    window.__worldPolicy = Object.freeze({ ...policy });
    const startRewards = installRiftRewards(policy);
    const url = new URL(window.location.href);
    if (policy.rift && url.searchParams.has('token')) {
      url.searchParams.delete('token');
      window.history.replaceState(null, '', url.pathname + url.search + url.hash);
    }
    const linked = url.searchParams.has('token');
    let token;
    let valid;
    if (linked) {
      const tokens = url.searchParams.getAll('token');
      token = tokens[0];
      valid = tokens.length === 1 && /^[0-9a-f]{64}$/.test(token);
    } else if (!policy.allowGuests) {
      try {
        token = window.localStorage.getItem('cp6_player_id');
      } catch {}
      valid = typeof token === 'string' && /^[0-9a-f]{64}$/.test(token);
    }
    if (linked || !policy.allowGuests) {
      if (!valid) {
        if (!policy.allowGuests) {
          window.location.replace('/register');
          return;
        }
        throw new Error('Invalid account token.');
      }
      loading.stage(0, 'Verifying account…', 'Waiting for response…');
      const response = await window.fetch('/world/accounts/verify', {
        method: 'POST',
        headers: { 'Content-Type': 'application/json' },
        body: JSON.stringify({ token }),
        cache: 'no-store',
        credentials: 'omit',
        referrerPolicy: 'no-referrer',
      });
      if (!response.ok) {
        if (response.status === 401 && !policy.allowGuests) {
          window.location.replace('/register');
          return;
        }
        throw new Error(
          response.status === 401
            ? 'Account token not found. Log in at /register.'
            : 'Account verification unavailable. Please reload to retry.',
        );
      }
      if (linked) {
        try {
          window.localStorage.setItem('cp6_player_id', token);
          if (window.localStorage.getItem('cp6_player_id') !== token) {
            throw new Error('Storage write failed');
          }
        } catch {
          throw new Error('Unable to save your account token. Please allow local storage.');
        }
        url.searchParams.delete('token');
        window.history.replaceState(null, '', url.pathname + url.search + url.hash);
      }
    }
    loading.stage(1);
    const script = window.document.createElement('script');
    script.src = assetUrl('client.js');
    script.onerror = () => fail(new Error('Client could not load. Please reload to retry.'));
    window.document.body.appendChild(script);
    startRewards?.();
  }
  function fail(error) {
    loading.stop();
    window.document.getElementById('loading').style.display = 'none';
    window.document.getElementById('canvas').style.display = 'none';
    const message = window.document.getElementById('errorDialog');
    message.textContent = error.message;
    message.style.display = 'block';
  }
  return start().catch(fail);
})();
