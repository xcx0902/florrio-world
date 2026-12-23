import { readFile } from 'node:fs/promises';
import path from 'node:path';
import { root } from './verify.mjs';
import { installCdnFallback } from './cdn-fallback.mjs';

// Keep the host and CDN export on the same public resource allowlist.
export async function createResources(manifest) {
  const resources = new Map(
    manifest.files.filter((file) => file.serveAt).map((file) => [file.serveAt, file]),
  );
  resources.set('/', { path: 'web/index.html', contentType: 'text/html; charset=utf-8' });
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
  if (route === '/' && adapted) {
    html = html.replace(
      '<script src="/bootstrap.js">',
      '<script src="/local.js"></script>\n  <script src="/bootstrap.js">',
    );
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
