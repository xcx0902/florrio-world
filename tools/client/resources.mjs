import { readFile } from 'node:fs/promises';
import path from 'node:path';
import { root } from './verify.mjs';
import { installCdnFallback } from './cdn-fallback.mjs';

export const SERVER_GUIDE_TITLE = '服务器指引';
export const SERVER_GUIDE_AUTO_CLOSE_SECONDS = 20;
export const SERVER_GUIDE_ITEMS = [
  { label: '游戏主页', href: 'http://103.40.14.108:8490/' },
  { label: '注册或登录', href: 'http://103.40.14.108:8490/register' },
  { label: 'rift 模式', href: 'http://103.91.210.16:8490/' },
  { label: '反馈 bug（会有 super 奖励）', href: 'http://103.40.14.108:8490/report-bug' },
  { label: '查 unique 冷却', href: 'http://103.40.14.108:8490/unique' },
  { label: '查看 Super+ 怪物位置信息', href: 'http://103.40.14.108:8490/mobs' },
  { label: 'wave 模式已上线', href: 'http://103.91.210.16:8481/' },
  { label: '声明：我们游戏非原创，原创为 florr.io，我们已经开源了我们的全部代码' },
];

const escapeHtml = (value) => String(value).replace(/[&<>"']/g, (character) => ({
  '&': '&amp;', '<': '&lt;', '>': '&gt;', '"': '&quot;', "'": '&#39;',
})[character]);

function renderServerGuideModal() {
  const entries = SERVER_GUIDE_ITEMS.map(({ label, href }) =>
    `<li class="server-guide-item"><span>${escapeHtml(label)}</span>${href
      ? `<a href="${escapeHtml(href)}">${escapeHtml(href)}</a>`
      : ''}</li>`,
  ).join('\n');
  return `
    <style data-server-guide>
      #server-guide-overlay { position:fixed; inset:0; z-index:2147483647; display:flex; align-items:center; justify-content:center; padding:16px; background:rgba(0,0,0,.58); box-sizing:border-box; font-family:system-ui,-apple-system,BlinkMacSystemFont,"Segoe UI",sans-serif; }
      #server-guide-dialog { position:relative; width:min(560px,calc(100vw - 32px)); max-height:calc(100dvh - 32px); overflow:hidden; box-sizing:border-box; border:1px solid #65b8ff; border-radius:16px; background:linear-gradient(160deg,#1269b1,#073d78); color:#fff; box-shadow:0 18px 64px rgba(0,0,0,.55); }
      #server-guide-header { display:flex; align-items:center; justify-content:space-between; gap:12px; padding:16px 18px 8px; }
      #server-guide-title { margin:0; color:#fff; font-size:clamp(20px,5vw,26px); line-height:1.25; }
      #server-guide-close { flex:none; width:38px; height:38px; padding:0; border:1px solid rgba(255,255,255,.7); border-radius:10px; background:#e23a42; color:white; font-size:25px; font-weight:700; line-height:1; cursor:pointer; }
      #server-guide-close:hover { background:#c72532; }
      #server-guide-close:focus-visible, #server-guide-items a:focus-visible { outline:3px solid #ffe27a; outline-offset:2px; }
      #server-guide-countdown { display:block; padding:0 18px 12px; color:#d8ecff; font-size:12px; }
      #server-guide-items { display:grid; gap:8px; max-height:min(58vh,520px); overflow-y:auto; margin:0; padding:0 14px 16px; list-style:none; overscroll-behavior:contain; }
      .server-guide-item { display:grid; gap:5px; min-width:0; padding:10px 12px; border:1px solid rgba(255,255,255,.28); border-radius:9px; background:rgba(4,34,70,.42); color:#fff; font-size:14px; line-height:1.4; overflow-wrap:anywhere; }
      #server-guide-items a { color:#bfe5ff; text-decoration:underline; text-underline-offset:2px; }
      @media (max-width:480px) { #server-guide-overlay { padding:10px; } #server-guide-dialog { width:calc(100vw - 20px); max-height:calc(100dvh - 20px); border-radius:13px; } #server-guide-header { padding:12px 13px 7px; } #server-guide-countdown { padding:0 13px 10px; } #server-guide-items { max-height:60vh; padding:0 10px 12px; } .server-guide-item { padding:9px 10px; font-size:13px; } }
      @media (prefers-reduced-motion:reduce) { #server-guide-dialog { scroll-behavior:auto; } }
    </style>
    <div id="server-guide-overlay">
      <section id="server-guide-dialog" role="dialog" aria-modal="true" aria-labelledby="server-guide-title">
        <header id="server-guide-header">
          <h1 id="server-guide-title">${escapeHtml(SERVER_GUIDE_TITLE)}</h1>
          <button id="server-guide-close" type="button" aria-label="关闭服务器指引">×</button>
        </header>
        <span id="server-guide-countdown" role="status">${SERVER_GUIDE_AUTO_CLOSE_SECONDS} 秒后自动关闭</span>
        <ul id="server-guide-items">${entries}</ul>
      </section>
    </div>
    <script data-server-guide>
      (() => {
        const overlay = document.getElementById('server-guide-overlay');
        const closeButton = document.getElementById('server-guide-close');
        const countdown = document.getElementById('server-guide-countdown');
        if (!overlay || !closeButton || !countdown) return;
        let remaining = ${SERVER_GUIDE_AUTO_CLOSE_SECONDS};
        let timer = setInterval(() => {
          remaining -= 1;
          countdown.textContent = remaining + ' 秒后自动关闭';
          if (remaining <= 0) close();
        }, 1000);
        function close() {
          if (timer !== null) { clearInterval(timer); timer = null; }
          overlay.remove();
        }
        closeButton.addEventListener('click', close);
      })();
    </script>`;
}

// Keep the host and CDN export on the same public resource allowlist.
export async function createResources(manifest) {
  const resources = new Map(
    manifest.files.filter((file) => file.serveAt).map((file) => [file.serveAt, file]),
  );
  const home = { path: 'web/index.html', contentType: 'text/html; charset=utf-8' };
  resources.set('/', home);
  resources.set('/index.html', home);
  for (const file of ['register', 'admin', 'mobs', 'unique', 'report-bug', 'rift-redeem']) {
    const resource = { path: `web/${file}.html`, contentType: 'text/html; charset=utf-8' };
    for (const route of [`/${file}`, `/${file}/`, `/${file}.html`]) resources.set(route, resource);
  }
  for (const file of [
    'local.js',
    'bootstrap.js',
    'register.js',
    'register.css',
    'rift-redeem.js',
    'rift-redeem.css',
    'admin.js',
    'admin.css',
    'admin-map.js',
    'world-map.js',
    'mobs.js',
    'mobs.css',
    'game-icons.js',
    'game-icons.css',
    'unique.js',
    'unique.css',
    'report-bug.js',
    'report-bug.css',
  ]) {
    resources.set('/' + file, {
      path: 'web/' + file,
      contentType: file.endsWith('.js')
        ? 'text/javascript; charset=utf-8'
        : 'text/css; charset=utf-8',
    });
  }
  for (const file of manifest.files) {
    const match = file.path.match(/\/embedded\/(maps\/\w+\.tmj|tiles\/(?:tileset\.tsj|\w+\.svg))$/);
    if (match) resources.set('/static/' + match[1], { ...file });
  }
  const icons = JSON.parse(
    await readFile(path.join(root, 'web/assets/catalog/manifest.json'), 'utf8'),
  );
  resources.set('/assets/catalog/manifest.json', {
    path: 'web/assets/catalog/manifest.json',
    contentType: 'application/json',
  });
  for (const file of icons.files) {
    resources.set('/assets/catalog/' + file.path, {
      path: 'web/assets/catalog/' + file.path,
      contentType: 'image/svg+xml',
      sha256: file.sha256,
    });
  }
  return resources;
}

export function isCdnResource(resource) {
  return !resource.contentType.startsWith('text/html');
}

export async function resourceBody(route, resource, adapted) {
  if (route === '/client.js' && adapted) return Buffer.from(adapted.source);
  if (resource.preview) return resource.preview;
  let body = await readFile(path.join(root, resource.path));
  if (route.startsWith('/static/maps/')) {
    const { layers, tilesets } = JSON.parse(body);
    const visible = layers.filter((layer) => layer.type === 'tilelayer' && layer.visible);
    body = Buffer.from(JSON.stringify({ layers: visible, tilesets }));
    resource.preview = body;
  }
  if (route.startsWith('/static/tiles/') && route.endsWith('.svg')) {
    // Embedded tiles are SVG fragments. Standalone images need the XML namespace.
    body = Buffer.from(
      body.toString().replace('<svg ', '<svg xmlns="http://www.w3.org/2000/svg" '),
    );
    resource.preview = body;
  }
  return body;
}

export function normalizeCdnPrefix(value) {
  if (value === undefined) return undefined;
  const invalid = () =>
    new Error('--cdn must be an absolute HTTP(S) URL without credentials, query or fragment');
  if (typeof value !== 'string' || !/^https?:\/\//i.test(value) || /[\s\\'"<>`?&#]/.test(value))
    throw invalid();
  let url;
  try {
    url = new URL(value);
  } catch {
    throw invalid();
  }
  if (!['http:', 'https:'].includes(url.protocol) || url.username || url.password) throw invalid();
  return url.href.endsWith('/') ? url.href : url.href + '/';
}

export function renderPage(body, { route, adapted, cdn, resources }) {
  let html = body.toString();
  const homeRoute = route === '/' || route === '/index.html';
  if (homeRoute && adapted) {
    html = html.replace(
      '<script src="/bootstrap.js">',
      '<script src="/local.js"></script>\n  <script src="/bootstrap.js">',
    );
  }
  if (homeRoute) {
    html = html.replace('</body>', `${renderServerGuideModal()}\n</body>`);
  }
  if (cdn) {
    // Rewrite only public assets, leaving navigation and /world/ APIs on the page origin.
    html = html.replace(/(["'])(\/[^"'\s]*)\1/g, (match, quote, asset) => {
      const resource = resources.get(asset);
      return resource && isCdnResource(resource)
        ? quote + new URL(asset.slice(1), cdn).href + quote
        : match;
    });
    const config = JSON.stringify(cdn).replace(/</g, '\\u003c');
    html = html.replace(
      '<head>',
      `<head>\n    <script>window.__worldCdn = ${config};\n(${installCdnFallback.toString()})(window.__worldCdn);</script>`,
    );
  }
  return Buffer.from(html);
}

export function contentSecurityPolicy(cdn) {
  const source = cdn ? ' ' + new URL(cdn).origin : '';
  return (
    `default-src 'self'; script-src 'self' 'unsafe-inline' 'wasm-unsafe-eval'${source}; ` +
    `style-src 'self' 'unsafe-inline'${source}; img-src 'self' data: blob:${source}; ` +
    `font-src 'self'${source}; connect-src 'self'${source}; manifest-src 'self'${source}; ` +
    "frame-src 'none'; object-src 'none'; base-uri 'self'"
  );
}
