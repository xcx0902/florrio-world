import assert from 'node:assert/strict';
import { test } from 'node:test';
import { runInNewContext } from 'node:vm';
import {
  createResources,
  renderPage,
  SERVER_GUIDE_AUTO_CLOSE_SECONDS,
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

test('homepage routes render the configured guide inline and other pages do not', async () => {
  const resources = await createResources({ files: [] });
  assert.equal(resources.get('/').path, 'web/index.html');
  assert.equal(resources.get('/index.html').path, 'web/index.html');

  for (const route of ['/', '/index.html']) {
    const html = page(route);
    assert.match(html, /<h1 id="server-guide-title">服务器指引<\/h1>/);
    assert.match(html, /id="server-guide-close"[^>]*>×<\/button>/);
    assert.match(html, /20 秒后自动关闭/);
    assert.match(html, /overflow-y:auto/);
    assert.match(html, /width:min\(560px,calc\(100vw - 32px\)\)/);
    for (const item of SERVER_GUIDE_ITEMS) {
      assert.ok(html.includes(item.label), `missing guide label ${item.label}`);
      if (item.href) {
        assert.ok(html.includes(`href="${item.href}"`), `missing link ${item.href}`);
        assert.ok(html.includes(`>${item.href}</a>`), `missing visible link text ${item.href}`);
      }
    }
    assert.ok(html.indexOf('server-guide-overlay') > html.indexOf('<canvas'));
    assert.ok(html.includes('window.__worldCdn'));
  }

  for (const route of ['/register', '/mobs', '/report-bug', '/unique']) {
    const html = page(route);
    assert.ok(!html.includes('server-guide-overlay'), `${route} must not receive the guide`);
    assert.ok(!html.includes(SERVER_GUIDE_TITLE));
  }
});

function runGuideTimer() {
  const html = page('/');
  const script = html.match(/<script data-server-guide>\s*([\s\S]*?)<\/script>/)?.[1];
  assert.ok(script, 'inline guide timer script exists');
  let interval;
  let cleared = 0;
  const overlay = { removed: false, remove() { this.removed = true; } };
  const countdown = { textContent: `${SERVER_GUIDE_AUTO_CLOSE_SECONDS} 秒后自动关闭` };
  let click;
  const closeButton = { addEventListener(name, handler) { assert.equal(name, 'click'); click = handler; } };
  runInNewContext(script, {
    document: {
      getElementById(id) {
        return {
          'server-guide-overlay': overlay,
          'server-guide-close': closeButton,
          'server-guide-countdown': countdown,
        }[id] ?? null;
      },
    },
    setInterval(callback, milliseconds) {
      assert.equal(milliseconds, 1000);
      interval = callback;
      return 17;
    },
    clearInterval(id) {
      assert.equal(id, 17);
      cleared += 1;
      interval = null;
    },
  });
  return { overlay, countdown, click: () => click(), tick: () => interval?.(), wasTimerCleared: () => cleared > 0 };
}

test('close button removes the overlay immediately and clears the countdown timer', () => {
  const guide = runGuideTimer();
  assert.equal(guide.overlay.removed, false);
  guide.tick();
  assert.equal(guide.countdown.textContent, '19 秒后自动关闭');
  guide.click();
  assert.equal(guide.overlay.removed, true);
  assert.equal(guide.wasTimerCleared(), true);
});

test('guide auto-closes at zero after twenty seconds', () => {
  const guide = runGuideTimer();
  for (let second = 0; second < SERVER_GUIDE_AUTO_CLOSE_SECONDS - 1; second += 1) {
    guide.tick();
  }
  assert.equal(guide.countdown.textContent, '1 秒后自动关闭');
  assert.equal(guide.overlay.removed, false);
  guide.tick();
  assert.equal(guide.countdown.textContent, '0 秒后自动关闭');
  assert.equal(guide.overlay.removed, true);
  assert.equal(guide.wasTimerCleared(), true);
});
