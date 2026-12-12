import http from 'node:http';
import net from 'node:net';
import path from 'node:path';
import { readFile } from 'node:fs/promises';
import { spawn } from 'node:child_process';
import { fileURLToPath } from 'node:url';
import { parseArgs } from 'node:util';
import { root, verifyReference } from './verify.mjs';
import { adaptClient } from './adapt.mjs';
import { discoveryResponse } from './discovery.mjs';
import { createNetworkFixture } from '../../tests/browser/network-fixture.mjs';

export async function startWorldHost({
  host = '127.0.0.1',
  port = 0,
  staticOnly = false,
  nativeBinary = path.join(root, 'build/world/native/world_host'),
  database = path.join(root, 'data/local/guests.sqlite'),
  discovery = 'normal',
  transport,
  worldThreads = 0,
  tickMs,
  publishMs,
} = {}) {
  if (typeof host !== 'string' || (!net.isIP(host) && host !== 'localhost'))
    throw new Error('Invalid World host; expected an IP address or localhost');
  if (!Number.isInteger(port) || port < 0 || port > 65535) throw new Error('Invalid World port');
  if (!Number.isInteger(worldThreads) || worldThreads < 0 || worldThreads > 64)
    throw new Error('World threads must be in 0..64');
  for (const [option, value] of [
    ['tick-ms', tickMs],
    ['publish-ms', publishMs],
  ]) {
    if (value !== undefined && (!Number.isInteger(value) || value < 1 || value > 86_400_000)) {
      throw new Error(`--${option} must be a whole millisecond value in 1..86400000`);
    }
  }
  if (!['normal', 'offline', 'empty'].includes(discovery))
    throw new Error('Invalid discovery fixture');
  const manifest = await verifyReference();
  const resources = new Map(manifest.files.filter((f) => f.serveAt).map((f) => [f.serveAt, f]));
  resources.set('/', { path: 'web/index.html', contentType: 'text/html; charset=utf-8' });
  resources.set('/local.js', {
    path: 'web/local.js',
    contentType: 'text/javascript; charset=utf-8',
  });
  for (const [route, file, contentType] of [
    ['/register', 'register.html', 'text/html; charset=utf-8'],
    ['/register/', 'register.html', 'text/html; charset=utf-8'],
    ['/register.html', 'register.html', 'text/html; charset=utf-8'],
    ['/register.js', 'register.js', 'text/javascript; charset=utf-8'],
    ['/register.css', 'register.css', 'text/css; charset=utf-8'],
    ['/bootstrap.js', 'bootstrap.js', 'text/javascript; charset=utf-8'],
    ['/admin', 'admin.html', 'text/html; charset=utf-8'],
    ['/admin/', 'admin.html', 'text/html; charset=utf-8'],
    ['/admin.html', 'admin.html', 'text/html; charset=utf-8'],
    ['/admin.js', 'admin.js', 'text/javascript; charset=utf-8'],
    ['/admin.css', 'admin.css', 'text/css; charset=utf-8'],
    ['/report-bug', 'report-bug.html', 'text/html; charset=utf-8'],
    ['/report-bug/', 'report-bug.html', 'text/html; charset=utf-8'],
    ['/report-bug.html', 'report-bug.html', 'text/html; charset=utf-8'],
    ['/report-bug.js', 'report-bug.js', 'text/javascript; charset=utf-8'],
    ['/report-bug.css', 'report-bug.css', 'text/css; charset=utf-8'],
  ]) {
    resources.set(route, { path: 'web/' + file, contentType });
  }
  const adapted = staticOnly ? null : adaptClient();
  const networkFixture = transport === undefined ? null : createNetworkFixture(transport);
  const csp =
    "default-src 'self'; script-src 'self' 'unsafe-inline' 'wasm-unsafe-eval'; style-src 'self' 'unsafe-inline'; img-src 'self' data: blob:; font-src 'self'; connect-src 'self'; frame-src 'none'; object-src 'none'; base-uri 'self'";
  let backendPort, backendOrigin, child;
  const sockets = new Set();
  const upstreamSockets = new Set();
  const server = http.createServer(async (request, response) => {
    let route;
    try {
      route = new URL(request.url, 'http://localhost').pathname;
    } catch {
      response.writeHead(400).end();
      return;
    }
    const testPost =
      !staticOnly &&
      request.method === 'POST' &&
      [
        '/world/test/disconnect',
        '/world/test/notice',
        '/world/test/projection',
        '/world/test/transfer',
        '/world/test/fixture',
        '/world/test/kill',
        '/world/test/respawn',
        '/world/test/clock',
        '/world/test/saturate',
      ].includes(route);
    const accountPost =
      !staticOnly &&
      request.method === 'POST' &&
      ['/world/accounts/register', '/world/accounts/token', '/world/accounts/verify'].includes(
        route,
      );
    const adminWrite =
      !staticOnly &&
      ['PATCH', 'PUT', 'POST'].includes(request.method) &&
      route.startsWith('/world/admin/');
    const bugWrite =
      !staticOnly &&
      ((request.method === 'POST' &&
        (route === '/world/bugs' || /^\/world\/bugs\/[0-9]+\/(replies|reward)$/.test(route))) ||
        (['PATCH', 'DELETE'].includes(request.method) && route.startsWith('/world/bugs/')));
    if (
      !['GET', 'HEAD'].includes(request.method) &&
      !testPost &&
      !accountPost &&
      !adminWrite &&
      !bugWrite
    ) {
      response.writeHead(405).end();
      return;
    }
    const found = staticOnly ? null : discoveryResponse(route);
    if (found) {
      response.writeHead(discovery === 'offline' ? 503 : found.status, {
        'Content-Type': 'application/json',
        'Cache-Control': 'no-store',
      });
      response.end(
        request.method === 'HEAD'
          ? undefined
          : JSON.stringify(discovery === 'empty' ? { servers: {} } : found.body),
      );
      return;
    }
    if (!staticOnly && route.startsWith('/world/')) {
      if (!backendPort) {
        response.writeHead(503).end('Local backend unavailable');
        return;
      }
      const upstream = http.request(
        {
          hostname: '127.0.0.1',
          port: backendPort,
          path: request.url,
          method: request.method,
          headers: request.headers,
        },
        (incoming) => {
          response.writeHead(incoming.statusCode, incoming.headers);
          incoming.pipe(response);
        },
      );
      upstream.on('error', () => {
        if (!response.headersSent) response.writeHead(503);
        response.end();
      });
      upstream.setTimeout(45000, () => upstream.destroy(new Error('Local backend timeout')));
      request.on('aborted', () => upstream.destroy());
      response.on('close', () => {
        if (!response.writableFinished) upstream.destroy();
      });
      request.pipe(upstream);
      return;
    }
    const resource = resources.get(route);
    if (!resource) {
      response.writeHead(404).end('Unknown local resource');
      return;
    }
    try {
      const headers = {
        'Content-Type': resource.contentType,
        'Cache-Control': 'no-store',
        'Content-Security-Policy': csp,
        'X-Content-Type-Options': 'nosniff',
        'Referrer-Policy': 'no-referrer',
      };
      if (route === '/client.wasm') {
        const etag = `"${resource.sha256}"`;
        headers['Cache-Control'] = 'public, max-age=0, must-revalidate';
        headers.ETag = etag;
        const validators = (request.headers['if-none-match'] ?? '')
          .split(',')
          .map((value) => value.trim().replace(/^W\//, ''));
        if (validators.includes('*') || validators.includes(etag)) {
          response.writeHead(304, headers).end();
          return;
        }
      }
      let body =
        route === '/client.js' && adapted
          ? Buffer.from(adapted.source)
          : await readFile(path.join(root, resource.path));
      if (route === '/' && adapted)
        body = Buffer.from(
          body
            .toString()
            .replace(
              '<script src="/bootstrap.js">',
              '<script src="/local.js"></script>\n  <script src="/bootstrap.js">',
            ),
        );
      response.writeHead(200, {
        ...headers,
        'Content-Length': body.length,
      });
      response.end(request.method === 'HEAD' ? undefined : body);
    } catch {
      response.writeHead(500).end('Missing preview resource');
    }
  });
  server.on('connection', (socket) => {
    sockets.add(socket);
    socket.on('close', () => sockets.delete(socket));
  });
  server.on('upgrade', (request, socket, head) => {
    const fail = (status) =>
      socket.end(`HTTP/1.1 ${status}\r\nConnection: close\r\nContent-Length: 0\r\n\r\n`);
    if (!backendPort) {
      fail('503 Service Unavailable');
      return;
    }
    if (!['/world/socket/world-map-0', '/world/socket/world-latency'].includes(request.url)) {
      fail('404 Not Found');
      return;
    }
    // The browser's Origin must match the address it used to load this page.
    // In particular, a localhost page and an IP page are different origins.
    let origin;
    try {
      if (!request.headers.host) throw new Error('Missing Host');
      origin = new URL(`http://${request.headers.host}`).origin;
    } catch {
      fail('403 Forbidden');
      return;
    }
    socket.pause();
    const upstream = net.connect(backendPort, '127.0.0.1', () => {
      let handshake = `${request.method} ${request.url} HTTP/${request.httpVersion}\r\n`;
      for (let i = 0; i < request.rawHeaders.length; i += 2) {
        const name = request.rawHeaders[i];
        // External origins are checked above. Keep the private host's fixed
        // transport origin; signed Passkey clientData still verifies its real origin.
        const value =
          name.toLowerCase() === 'origin' && backendOrigin
            ? backendOrigin
            : request.rawHeaders[i + 1];
        handshake += `${name}: ${value}\r\n`;
      }
      upstream.write(handshake + '\r\n');
      if (networkFixture) networkFixture.pipe(socket, upstream, head);
      else {
        if (head.length) upstream.write(head);
        socket.pipe(upstream).pipe(socket);
      }
      socket.resume();
    });
    upstreamSockets.add(upstream);
    upstream.on('close', () => {
      upstreamSockets.delete(upstream);
      socket.destroy();
    });
    upstream.on('error', () => socket.destroy());
    socket.on('error', () => upstream.destroy());
    socket.on('close', () => upstream.destroy());
  });
  await new Promise((resolve, reject) => {
    server.once('error', reject);
    server.listen(port, host, resolve);
  });
  const hostname = ['127.0.0.1', '0.0.0.0', '::', 'localhost'].includes(host) ? 'localhost' : host;
  const authority = net.isIP(hostname) === 6 ? `[${hostname}]` : hostname;
  const url = `http://${authority}:${server.address().port}/`;
  backendOrigin = hostname === 'localhost' ? new URL(url).origin : '';
  let nativeLog = '';
  let closePromise;
  let childExit;
  function close() {
    return (closePromise ??= (async () => {
      backendPort = undefined;
      networkFixture?.close();
      for (const socket of sockets) socket.destroy();
      for (const socket of upstreamSockets) socket.destroy();
      server.closeAllConnections();
      await new Promise((resolve) => server.close(resolve));
      if (child && child.exitCode === null && child.signalCode === null && child.pid) {
        child.kill('SIGTERM');
        const killTimeout = setTimeout(() => child.kill('SIGKILL'), 2000);
        try {
          await childExit;
        } finally {
          clearTimeout(killTimeout);
        }
      }
    })());
  }
  try {
    if (!staticOnly) {
      child = spawn(
        nativeBinary,
        [
          '--port',
          '0',
          '--database',
          database,
          '--origin',
          backendOrigin,
          '--world-threads',
          String(worldThreads),
          ...(tickMs === undefined ? [] : ['--tick-ms', String(tickMs)]),
          ...(publishMs === undefined ? [] : ['--publish-ms', String(publishMs)]),
        ],
        { stdio: ['ignore', 'pipe', 'pipe'] },
      );
      childExit = new Promise((resolve) => {
        child.once('exit', resolve);
        child.once('error', resolve);
      });
      await new Promise((resolve, reject) => {
        const timeout = setTimeout(() => reject(new Error('Native host startup timeout')), 10000);
        const fail = (error) => {
          clearTimeout(timeout);
          reject(error);
        };
        child.once('error', fail);
        let started = false;
        child.once('exit', (code) => {
          backendPort = undefined;
          if (!started) fail(new Error(`Native host exited ${code}: ${nativeLog}`));
        });
        let pending = '';
        const log = (chunk) => {
          nativeLog = (nativeLog + chunk).slice(-1024 * 1024);
        };
        child.stdout.on('data', (chunk) => {
          log(chunk);
          pending += chunk;
          const lines = pending.split('\n');
          pending = lines.pop();
          if (pending.length > 1024 * 1024) {
            fail(new Error('Native host log line too long'));
            return;
          }
          for (const line of lines) {
            try {
              const item = JSON.parse(line);
              if (
                !started &&
                item.event === 'listening' &&
                Number.isInteger(item.port) &&
                item.port > 0 &&
                item.port <= 65535
              ) {
                backendPort = item.port;
                started = true;
                clearTimeout(timeout);
                resolve();
              }
            } catch {
              /* incomplete line */
            }
          }
        });
        child.stderr.on('data', log);
      });
    }
  } catch (error) {
    await close();
    throw error;
  }
  return {
    host,
    port: server.address().port,
    url,
    manifest,
    adaptation: adapted?.audit,
    transport: networkFixture,
    close,
    get nativeLog() {
      return nativeLog;
    },
  };
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const { values } = parseArgs({
    options: {
      host: { type: 'string', default: process.env.WORLD_PREVIEW_HOST || '127.0.0.1' },
      port: { type: 'string', default: process.env.WORLD_PREVIEW_PORT || '8490' },
      static: { type: 'boolean', default: false },
      'world-threads': { type: 'string', default: '0' },
      'tick-ms': { type: 'string' },
      'publish-ms': { type: 'string' },
    },
  });
  const host = await startWorldHost({
    host: values.host,
    port: Number(values.port),
    staticOnly: values.static,
    worldThreads: Number(values['world-threads']),
    tickMs: values['tick-ms'] === undefined ? undefined : Number(values['tick-ms']),
    publishMs: values['publish-ms'] === undefined ? undefined : Number(values['publish-ms']),
  });
  console.log(`World original client: ${host.url}`);
  const address = net.isIP(host.host) === 6 ? `[${host.host}]` : host.host;
  console.log(`World listening on ${address}:${host.port}`);
  console.log(
    host.adaptation
      ? `Local C++ backend; runtime JS ${host.adaptation.derived.sha256}`
      : 'Static original-client preview',
  );
  for (const signal of ['SIGINT', 'SIGTERM'])
    process.once(signal, async () => {
      await host.close();
      process.exit(0);
    });
}
