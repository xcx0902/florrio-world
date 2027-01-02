import assert from 'node:assert/strict';
import { readFile } from 'node:fs/promises';
import { test } from 'node:test';
import {
  createResources,
  renderPage,
  SERVER_GUIDE_ITEMS,
  SERVER_GUIDE_TITLE,
} from '../tools/client/resources.mjs';

const page = (route) => renderPage(
  Buffer.from('<!doctype html><html><head></head><body><canvas></canvas></body></html>'),
  {
    route,
    adapted: { source: 'window.__adapted = true;' },
    cdn: 'https://cdn.example.test/',
    resources: new Map([
      ['/bootstrap.js', { contentType: 'text/javascript; charset=utf-8' }],
      ['/local.js', { contentType: 'text/javascript; charset=utf-8' }],
    ]),
  },
).toString();

test('homepage and subpages do not inject DOM server guide overlay (guide lives in native WASM Credits)', async () => {
  const resources = await createResources({ files: [] });
  assert.equal(resources.get('/').path, 'web/index.html');
  assert.equal(resources.get('/index.html').path, 'web/index.html');

  for (const route of ['/', '/index.html', '/register', '/mobs', '/report-bug', '/suggestions', '/unique']) {
    const html = page(route);
    assert.ok(!html.includes('server-guide-overlay'), `${route} must not inject a DOM guide overlay`);
    assert.ok(!html.includes(SERVER_GUIDE_TITLE), `${route} must not embed DOM guide title`);
  }
  assert.ok(page('/').includes('window.__worldCdn'));
});

test('server guide links and title remain defined for native WASM Credits integration', async () => {
  assert.equal(SERVER_GUIDE_TITLE, '服务器指引');
  assert.ok(SERVER_GUIDE_ITEMS.length >= 8);
  assert.ok(SERVER_GUIDE_ITEMS.some((item) => item.href === 'https://florr.acombcom.cn/suggestions'), 'suggestions link must be present');
  const wat = await readFile('client/wasm/20_data.wat', 'utf8');
  for (const item of SERVER_GUIDE_ITEMS) {
    if (item.href) {
      assert.ok(wat.includes(item.href), `missing native Credits URL ${item.href} in 20_data.wat`);
    }
  }
});
