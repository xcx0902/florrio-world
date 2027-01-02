import { createHash } from 'node:crypto';
import { readFile } from 'node:fs/promises';
import path from 'node:path';
import { root } from './verify.mjs';
import { installCdnFallback } from './cdn-fallback.mjs';
import { installVersionWatcher } from './version-watcher.mjs';

export const SERVER_GUIDE_TITLE = '服务器指引';
export const SERVER_GUIDE_AUTO_CLOSE_SECONDS = 20;
export const SERVER_GUIDE_ITEMS = [
  { label: '游戏主页', href: 'https://florr.acombcom.cn/' },
  { label: '注册或登录', href: 'https://florr.acombcom.cn/register' },
  { label: 'Rift 模式（定时开启）', href: 'http://103.91.210.16:8490/' },
  { label: 'Wave 模式', href: 'http://103.91.210.16:8481/' },
  { label: '反馈 Bug', href: 'https://florr.acombcom.cn/report-bug' },
  { label: 'Unique 冷却', href: 'https://florr.acombcom.cn/unique' },
  { label: 'Super+ 怪物位置', href: 'https://florr.acombcom.cn/mobs' },
  { label: '建议板', href: 'https://florr.acombcom.cn/suggestions' },
  { label: '本游戏为 florr.io 复刻，完全开源于 https://github.com/xcx0902/florrio-world' },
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
      #server-guide-overlay { position:fixed; inset:0; z-index:2147483647; display:flex; align-items:center; justify-content:center; padding:clamp(12px,3vw,24px); background:radial-gradient(circle at 50% 8%,rgba(91,186,255,.16),transparent 38%),rgba(1,9,26,.72); backdrop-filter:blur(7px) saturate(125%); -webkit-backdrop-filter:blur(7px) saturate(125%); box-sizing:border-box; font-family:system-ui,-apple-system,BlinkMacSystemFont,"Segoe UI",sans-serif; }
      #server-guide-dialog { position:relative; isolation:isolate; width:min(560px,calc(100vw - 32px)); max-height:calc(100dvh - 32px); overflow:hidden; box-sizing:border-box; border:1px solid rgba(165,223,255,.64); border-radius:20px; background:linear-gradient(145deg,rgba(20,117,190,.98) 0%,rgba(11,72,139,.98) 46%,rgba(6,43,91,.99) 100%); color:#fff; box-shadow:0 24px 80px rgba(0,9,27,.64),inset 0 1px 0 rgba(255,255,255,.18); }
      #server-guide-dialog::before { content:""; position:absolute; inset:-30% -20% auto; height:60%; background:radial-gradient(circle,rgba(164,232,255,.34),transparent 68%); filter:blur(10px); opacity:.45; pointer-events:none; z-index:-1; }
      #server-guide-dialog::after { content:""; position:absolute; inset:0; border-radius:inherit; background:linear-gradient(115deg,rgba(255,255,255,.09),transparent 28%,transparent 72%,rgba(0,18,52,.16)); pointer-events:none; z-index:-1; }
      #server-guide-header { display:flex; align-items:center; justify-content:space-between; gap:12px; padding:22px 22px 10px; }
      #server-guide-title { margin:0; color:#fff; font-size:clamp(20px,5vw,26px); font-weight:750; letter-spacing:.02em; line-height:1.25; text-shadow:0 2px 16px rgba(0,17,45,.3); }
      #server-guide-title::before { content:""; display:inline-block; width:8px; height:8px; margin:0 10px 3px 0; border-radius:50%; background:#9be7ff; box-shadow:0 0 0 4px rgba(155,231,255,.16),0 0 16px rgba(155,231,255,.85); vertical-align:middle; }
      #server-guide-close { flex:none; width:40px; height:40px; padding:0; border:1px solid rgba(255,255,255,.68); border-radius:50%; background:linear-gradient(145deg,#f2555d,#cf2635); color:white; font-size:25px; font-weight:700; line-height:1; cursor:pointer; box-shadow:0 8px 18px rgba(68,0,12,.28),inset 0 1px 0 rgba(255,255,255,.25); transition:transform .18s ease,filter .18s ease,box-shadow .18s ease; }
      #server-guide-close:hover { background:linear-gradient(145deg,#ff6970,#d92a3a); transform:translateY(-1px); filter:brightness(1.04); box-shadow:0 10px 22px rgba(68,0,12,.34),inset 0 1px 0 rgba(255,255,255,.28); }
      #server-guide-close:active { transform:scale(.96); }
      #server-guide-close:focus-visible, #server-guide-items a:focus-visible { outline:3px solid #ffe27a; outline-offset:2px; }
      #server-guide-countdown { display:inline-flex; align-items:center; gap:7px; margin:0 22px 15px; padding:6px 10px; border:1px solid rgba(190,232,255,.28); border-radius:999px; background:rgba(2,30,69,.34); color:#dff3ff; font-size:12px; letter-spacing:.02em; box-shadow:inset 0 1px 0 rgba(255,255,255,.08); }
      #server-guide-countdown::before { content:""; width:6px; height:6px; flex:none; border-radius:50%; background:#9be7ff; box-shadow:0 0 10px rgba(155,231,255,.95); }
      #server-guide-items { display:grid; gap:10px; max-height:min(58vh,520px); overflow-y:auto; margin:0; padding:0 18px 20px; list-style:none; overscroll-behavior:contain; scrollbar-color:rgba(165,223,255,.65) rgba(3,25,58,.28); scrollbar-width:thin; }
      #server-guide-items::-webkit-scrollbar { width:8px; }
      #server-guide-items::-webkit-scrollbar-track { border-radius:999px; background:rgba(3,25,58,.28); }
      #server-guide-items::-webkit-scrollbar-thumb { border:2px solid transparent; border-radius:999px; background:rgba(165,223,255,.65); background-clip:padding-box; }
      .server-guide-item { position:relative; display:grid; gap:5px; min-width:0; padding:12px 14px 12px 16px; border:1px solid rgba(213,239,255,.22); border-radius:12px; background:linear-gradient(135deg,rgba(4,45,91,.46),rgba(2,28,66,.28)); color:#fff; font-size:14px; line-height:1.45; overflow-wrap:anywhere; box-shadow:0 5px 16px rgba(0,9,30,.14),inset 0 1px 0 rgba(255,255,255,.07); transition:transform .18s ease,border-color .18s ease,background .18s ease,box-shadow .18s ease; }
      .server-guide-item::before { content:""; position:absolute; top:12px; bottom:12px; left:0; width:3px; border-radius:3px; background:linear-gradient(180deg,#9be7ff,#69b8ff); box-shadow:0 0 10px rgba(125,207,255,.38); opacity:.9; }
      .server-guide-item:hover { transform:translateY(-1px); border-color:rgba(190,232,255,.48); background:linear-gradient(135deg,rgba(9,67,126,.58),rgba(3,38,82,.42)); box-shadow:0 8px 20px rgba(0,9,30,.22),inset 0 1px 0 rgba(255,255,255,.1); }
      .server-guide-item span { color:rgba(255,255,255,.98); font-weight:650; }
      #server-guide-items a { color:#c9f0ff; text-decoration:underline; text-decoration-thickness:1px; text-underline-offset:3px; transition:color .18s ease; }
      #server-guide-items a:hover { color:#fff; }
      @media (max-width:480px) { #server-guide-overlay { padding:10px; } #server-guide-dialog { width:calc(100vw - 20px); max-height:calc(100dvh - 20px); border-radius:16px; } #server-guide-header { padding:16px 13px 9px; } #server-guide-title::before { width:7px; height:7px; margin-right:8px; } #server-guide-close { width:38px; height:38px; } #server-guide-countdown { margin:0 13px 12px; } #server-guide-items { max-height:60vh; padding:0 10px 14px; } .server-guide-item { padding:10px 12px 10px 14px; font-size:13px; } }
      @media (prefers-reduced-motion:reduce) { #server-guide-close, .server-guide-item, #server-guide-items a { transition:none; } }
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
  for (const file of ['register', 'admin', 'mobs', 'unique', 'report-bug', 'suggestions', 'rift-redeem']) {
    const resource = { path: `web/${file}.html`, contentType: 'text/html; charset=utf-8' };
    for (const route of [`/${file}`, `/${file}/`, `/${file}.html`]) resources.set(route, resource);
  }
  for (const file of [
    'catalog.js',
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
    'suggestions.js',
    'suggestions.css',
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
  if (route === '/client.wasm' && adapted?.wasm) return adapted.wasm;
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

const MODULE_IMPORT_ROUTES = ['/game-icons.js', '/world-map.js', '/admin-map.js'];

export async function computeResourceVersions(resources, adapted) {
  const assetVersions = new Map();
  const dynamicVersions = {};
  const digestEntries = [];
  const seenHtml = new Map();
  for (const [route, resource] of resources) {
    if (isCdnResource(resource)) {
      let fullHash;
      if (
        route !== '/client.js' &&
        !(route === '/client.wasm' && adapted?.wasm) &&
        typeof resource.sha256 === 'string' &&
        resource.sha256
      ) {
        fullHash = resource.sha256;
      } else {
        const body = await resourceBody(route, resource, adapted);
        fullHash = createHash('sha256').update(body).digest('hex');
      }
      const shortHash = fullHash.slice(0, 12);
      assetVersions.set(route, shortHash);
      if (
        route === '/client.js' ||
        route === '/client.wasm' ||
        route === '/assets/catalog/manifest.json' ||
        route.startsWith('/static/')
      ) {
        dynamicVersions[route] = shortHash;
      }
      digestEntries.push(`${route}:${fullHash}`);
    } else if (!seenHtml.has(resource.path)) {
      const body = await resourceBody(route, resource, adapted);
      const fullHash = createHash('sha256').update(body).digest('hex');
      seenHtml.set(resource.path, fullHash);
      digestEntries.push(`html:${resource.path}:${fullHash}`);
    }
  }
  digestEntries.sort();
  const clientVersion = createHash('sha256')
    .update(digestEntries.join('\n'))
    .digest('hex')
    .slice(0, 16);
  return { assetVersions, dynamicVersions, clientVersion };
}

function escapeInlineJson(value) {
  return JSON.stringify(value).replace(/</g, '\\u003c').replace(/\u2028/g, '\\u2028').replace(/\u2029/g, '\\u2029');
}

export function renderPage(
  body,
  { route, adapted, cdn, resources, assetVersions, dynamicVersions, clientVersion },
) {
  let html = body.toString();
  const homeRoute = route === '/' || route === '/index.html';
  if (homeRoute && adapted) {
    html = html.replace(
      '<script src="/bootstrap.js">',
      '<script src="/catalog.js"></script>\n  <script src="/local.js"></script>\n  <script src="/bootstrap.js">',
    );
  }
  const resolveAssetUrl = (asset) => {
    const resource = resources.get(asset);
    if (!resource || !isCdnResource(resource)) return null;
    const base = cdn ? new URL(asset.slice(1), cdn).href : asset;
    const hash = assetVersions?.get(asset);
    return hash ? `${base}?v=${hash}` : base;
  };
  if (cdn || assetVersions?.size) {
    // Rewrite only public assets, leaving navigation and /world/ APIs on the page origin.
    html = html.replace(/(["'])(\/[^"'\s]*)\1/g, (match, quote, asset) => {
      const resolved = resolveAssetUrl(asset);
      return resolved ? quote + resolved + quote : match;
    });
  }
  const headInjections = [];
  if (assetVersions?.size && /type=["']module["']/.test(html)) {
    const imports = {};
    for (const modRoute of MODULE_IMPORT_ROUTES) {
      const resolved = resolveAssetUrl(modRoute);
      if (!resolved) continue;
      imports[modRoute] = resolved;
      if (cdn) imports[new URL(modRoute.slice(1), cdn).href] = resolved;
    }
    if (Object.keys(imports).length) {
      headInjections.push(
        `    <script type="importmap">${escapeInlineJson({ imports })}</script>`,
      );
    }
  }
  const bootstrapParts = [];
  if (dynamicVersions && Object.keys(dynamicVersions).length) {
    bootstrapParts.push(
      `window.__worldAssetVersions = ${escapeInlineJson(dynamicVersions)};`,
      `window.__worldAssetUrl = function(p){var n=p.charAt(0)==='/'?p:'/'+p;var b=window.__worldCdn?new URL(n.slice(1),window.__worldCdn).href:n;var v=window.__worldAssetVersions&&window.__worldAssetVersions[n];return v?b+(b.indexOf('?')===-1?'?v=':'&v=')+v:b;};`,
    );
  }
  if (cdn) {
    const config = escapeInlineJson(cdn);
    bootstrapParts.push(
      `window.__worldCdn = ${config};`,
      `(${installCdnFallback.toString()})(window.__worldCdn);`,
    );
  }
  if (bootstrapParts.length) {
    headInjections.push(`    <script>${bootstrapParts.join('\n')}</script>`);
  }
  if (clientVersion) {
    headInjections.push(
      `    <script data-version-watcher>(${installVersionWatcher.toString()})(${escapeInlineJson(clientVersion)});</script>`,
    );
  }
  if (headInjections.length) {
    html = html.replace('<head>', `<head>\n${headInjections.join('\n')}`);
  }
  return Buffer.from(html);
}

export function contentSecurityPolicy(cdn) {
  const source = cdn ? ' ' + new URL(cdn).origin : '';
  return (
    `default-src 'self'; script-src 'self' 'unsafe-inline' 'wasm-unsafe-eval' 'unsafe-eval'${source}; ` +
    `style-src 'self' 'unsafe-inline'${source}; img-src 'self' data: blob:${source}; ` +
    `font-src 'self'${source}; connect-src 'self'${source}; manifest-src 'self'${source}; ` +
    "frame-src 'none'; object-src 'none'; base-uri 'self'"
  );
}
