import { createHash } from 'node:crypto';
import { readFile } from 'node:fs/promises';
import http from 'node:http';
import net from 'node:net';
import path from 'node:path';
import { spawn } from 'node:child_process';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { parseArgs } from 'node:util';
import { createGzip, gzipSync } from 'node:zlib';
import { root, verifyReference } from './verify.mjs';
import { adaptClient } from './adapt.mjs';
import { discoveryResponse } from './discovery.mjs';
import { createNetworkFixture } from '../../tests/browser/network-fixture.mjs';
import { useOriginAssets } from './cdn-fallback.mjs';
import { createUpdater } from './updater.mjs';
import {
  createResources,
  computeResourceVersions,
  resourceBody,
  renderPage,
  normalizeCdnPrefix,
  contentSecurityPolicy,
} from './resources.mjs';

export async function startWorldHost({
  host = '127.0.0.1',
  port = 0,
  staticOnly = false,
  rift = false,
  riftMainUrl,
  catalog,
  nativeBinary = path.join(root, 'build/world/native/world_host'),
  database = path.join(root, 'data/local/guests.sqlite'),
  discovery = 'normal',
  transport,
  worldThreads = 0,
  levelCap = 200,
  tpMultiplier = 1,
  tickMs,
  publishMs,
  tickPublishPipeline,
  cdn,
  loadAssets,
  updaterOptions,
  autoRespawn = false,
} = {}) {
  cdn = normalizeCdnPrefix(cdn);
  if (catalog !== undefined) {
    if (typeof catalog !== 'string' || !catalog.trim())
      throw new Error('--catalog requires a non-empty path');
    if (rift) throw new Error('--catalog cannot be used with --rift');
  }
  if (riftMainUrl !== undefined) {
    const main = new URL(riftMainUrl);
    if (!['http:', 'https:'].includes(main.protocol) || main.username || main.password ||
        main.search || main.hash) throw new Error('Invalid Rift main server URL');
    riftMainUrl = main.href;
  }
  if (typeof host !== 'string' || (!net.isIP(host) && host !== 'localhost'))
    throw new Error('Invalid World host; expected an IP address or localhost');
  if (!Number.isInteger(port) || port < 0 || port > 65535) throw new Error('Invalid World port');
  if (!Number.isInteger(worldThreads) || worldThreads < 0 || worldThreads > 64)
    throw new Error('World threads must be in 0..64');
  for (const [option, value, maximum] of [
    ['level-cap', levelCap, 320],
    ['tp-multiplier', tpMultiplier, Math.floor(0xffff_ffff / 639)],
  ]) {
    if (!Number.isInteger(value) || value < 1 || value > maximum)
      throw new Error(`--${option} must be an integer in 1..${maximum}`);
  }
  if (tickPublishPipeline !== undefined && !['on', 'off'].includes(tickPublishPipeline))
    throw new Error('Tick/publish pipeline must be on or off');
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
  let manifestRaw = null;
  let assetState = null;
  const defaultLoadAssets = async () => {
    const nextManifestRaw = await readFile(path.join(root, 'reference/client-manifest.json'), 'utf8');
    const nextManifest =
      assetState && manifestRaw === nextManifestRaw
        ? assetState.manifest
        : await verifyReference();
    const nextResources = await createResources(nextManifest);
    let activeAdaptClient = adaptClient;
    if (!staticOnly && assetState) {
      try {
        const freshUrl = `${pathToFileURL(path.join(root, 'tools/client/adapt.mjs')).href}?t=${Date.now()}`;
        const freshModule = await import(freshUrl);
        if (typeof freshModule.adaptClient === 'function') {
          activeAdaptClient = freshModule.adaptClient;
        }
      } catch {}
    }
    const nextAdapted = staticOnly ? null : activeAdaptClient();
    const { assetVersions, dynamicVersions, clientVersion } = await computeResourceVersions(
      nextResources,
      nextAdapted,
    );
    manifestRaw = nextManifestRaw;
    return {
      manifest: nextManifest,
      resources: nextResources,
      adapted: nextAdapted,
      assetVersions,
      dynamicVersions,
      clientVersion,
      gzipCache: new Map(),
    };
  };
  const activeAssetsLoader =
    typeof loadAssets === 'function' ? () => loadAssets(defaultLoadAssets) : defaultLoadAssets;
  assetState = await activeAssetsLoader();
  const networkFixture = transport === undefined ? null : createNetworkFixture(transport);
  const csp = contentSecurityPolicy(cdn);
  let backendPort, backendOrigin, child;
  let nativeLog = '';
  const reloadAssets = async () => {
    const previousVersion = assetState.clientVersion;
    const next = await activeAssetsLoader();
    assetState = next;
    if (next.clientVersion !== previousVersion) {
      const message = `Reloaded client assets (${previousVersion} -> ${next.clientVersion})\n`;
      nativeLog = `${nativeLog}${message}`.slice(-1024 * 1024);
      console.log(message.trimEnd());
    }
    return next.clientVersion;
  };
  const callBackendJson = (method, routePath, { authHeader, body } = {}) =>
    new Promise((resolve, reject) => {
      if (!backendPort) {
        const err = new Error('Local backend unavailable');
        err.statusCode = 503;
        reject(err);
        return;
      }
      const payload = body === undefined ? null : Buffer.from(JSON.stringify(body));
      const headers = {
        ...(authHeader ? { Authorization: authHeader } : {}),
        ...(payload ? { 'Content-Type': 'application/json', 'Content-Length': String(payload.length) } : {}),
      };
      const req = http.request(
        { hostname: '127.0.0.1', port: backendPort, path: routePath, method, headers },
        (res) => {
          const chunks = [];
          res.on('data', (chunk) => chunks.push(chunk));
          res.on('end', () => {
            const raw = Buffer.concat(chunks).toString('utf8');
            let parsed = null;
            try {
              parsed = raw ? JSON.parse(raw) : null;
            } catch {}
            resolve({ statusCode: res.statusCode || 500, body: parsed, raw });
          });
        },
      );
      req.on('error', reject);
      req.setTimeout(15000, () => req.destroy(new Error('Backend request timeout')));
      if (payload) req.write(payload);
      req.end();
    });
  const readJsonBody = (request, maxBytes = 16384) =>
    new Promise((resolve, reject) => {
      const chunks = [];
      let total = 0;
      let overflow = false;
      request.on('data', (chunk) => {
        total += chunk.length;
        if (total > maxBytes) {
          overflow = true;
          return;
        }
        chunks.push(chunk);
      });
      request.on('end', () => {
        if (overflow) {
          const err = new Error('Request body too large');
          err.statusCode = 413;
          reject(err);
          return;
        }
        const raw = Buffer.concat(chunks).toString('utf8').trim();
        if (!raw) {
          resolve({});
          return;
        }
        try {
          const parsed = JSON.parse(raw);
          if (!parsed || typeof parsed !== 'object' || Array.isArray(parsed)) {
            const err = new Error('Expected JSON object');
            err.statusCode = 400;
            reject(err);
            return;
          }
          resolve(parsed);
        } catch {
          const err = new Error('Invalid JSON');
          err.statusCode = 400;
          reject(err);
        }
      });
      request.on('error', reject);
    });
  const writeJson = (response, statusCode, body, headOnly = false) => {
    const payload = Buffer.from(JSON.stringify(body));
    response.writeHead(statusCode, {
      'Content-Type': 'application/json; charset=utf-8',
      'Cache-Control': 'no-store, no-cache, must-revalidate',
      Pragma: 'no-cache',
      'Content-Length': payload.length,
      'X-Content-Type-Options': 'nosniff',
      'Referrer-Policy': 'no-referrer',
    });
    response.end(headOnly ? undefined : payload);
  };
  const updater =
    staticOnly || rift
      ? null
      : createUpdater({
          root,
          database,
          cdn,
          nativeBinary,
          reloadAssets,
          triggerScheduledRestart: async ({ delaySeconds, reason, authHeader }) => {
            const res = await callBackendJson('POST', '/world/admin/server/restart', {
              authHeader,
              body: { delaySeconds, reason },
            });
            if (res.statusCode !== 200) {
              throw new Error(
                `Scheduled restart rejected (${res.statusCode}): ${res.body?.error || res.raw || 'unknown'}`,
              );
            }
            return res.body;
          },
          ...(updaterOptions || {}),
        });
  const sockets = new Set();
  const upstreamSockets = new Set();
  let policyCache = null;
  const POLICY_CACHE_TTL_MS = 5000;
  const acceptsGzip = (req) =>
    typeof req.headers['accept-encoding'] === 'string' &&
    /\bgzip\b/i.test(req.headers['accept-encoding']);
  const sendCachedPolicy = (req, res, entry) => {
    const baseHeaders = {
      ...entry.headers,
      etag: entry.etag,
      vary: 'Accept-Encoding',
    };
    delete baseHeaders['content-encoding'];
    delete baseHeaders['transfer-encoding'];
    const validators = (req.headers['if-none-match'] ?? '')
      .split(',')
      .map((value) => value.trim().replace(/^W\//, ''));
    if (validators.includes('*') || validators.includes(entry.etag)) {
      delete baseHeaders['content-length'];
      res.writeHead(304, baseHeaders).end();
      return;
    }
    const useGzip = acceptsGzip(req);
    const payload = useGzip ? entry.gzipped : entry.raw;
    if (useGzip) baseHeaders['content-encoding'] = 'gzip';
    baseHeaders['content-length'] = String(payload.length);
    res.writeHead(200, baseHeaders);
    res.end(req.method === 'HEAD' ? undefined : payload);
  };
  const server = http.createServer(async (request, response) => {
    request.on('error', () => response.destroy());
    response.on('error', () => response.destroy());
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
        '/world/test/expire-sessions',
        '/world/test/notice',
        '/world/test/transfer',
        '/world/test/fixture',
        '/world/test/kill',
        '/world/test/respawn',
        '/world/test/clock',
        '/world/test/saturate',
      ].includes(route);
    if (rift && route !== '/register.css' &&
        /^\/(?:admin|register|report-bug|suggestions|mobs|unique)(?:[\/.-]|$)/.test(route)) {
      response.writeHead(404).end();
      return;
    }
    const rewardPost = !staticOnly && request.method === 'POST' &&
      ['/world/rift/redeem', '/world/rift/reward/ack'].includes(route);
    const accountPost =
      !staticOnly &&
      request.method === 'POST' &&
      [
        '/world/accounts/register',
        '/world/accounts/token',
        '/world/accounts/verify',
        '/world/accounts/reset-password',
        '/world/accounts/chat-preferences',
        '/world/accounts/guild-ui',
        '/world/accounts/preferences',
        '/world/accounts/talent-presets',
      ].includes(route);
    const adminWrite =
      !staticOnly &&
      ['PATCH', 'PUT', 'POST'].includes(request.method) &&
      route.startsWith('/world/admin/');
    const bugWrite =
      !staticOnly &&
      ((request.method === 'POST' &&
        (route === '/world/bugs' || /^\/world\/bugs\/[0-9]+\/(replies|reward)$/.test(route))) ||
        (['PATCH', 'DELETE'].includes(request.method) && route.startsWith('/world/bugs/')));
    const suggestionWrite =
      !staticOnly &&
      ((request.method === 'POST' &&
        (route === '/world/suggestions' ||
          /^\/world\/suggestions\/[0-9]+\/(vote|reward)$/.test(route))) ||
        (request.method === 'DELETE' && /^\/world\/suggestions\/[0-9]+\/vote$/.test(route)) ||
        (['PATCH', 'DELETE'].includes(request.method) &&
          /^\/world\/suggestions\/[0-9]+$/.test(route)));
    if (
      !['GET', 'HEAD'].includes(request.method) &&
      !testPost &&
      !accountPost &&
      !adminWrite &&
      !bugWrite &&
      !suggestionWrite &&
      !rewardPost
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
    if (route === '/world/client-version') {
      writeJson(response, 200, { version: assetState.clientVersion }, request.method === 'HEAD');
      return;
    }
    if (
      updater &&
      (route === '/world/admin/server/update/status' ||
        route === '/world/admin/server/update/check' ||
        route === '/world/admin/server/update/start')
    ) {
      const isStatus = route === '/world/admin/server/update/status';
      if (isStatus && !['GET', 'HEAD'].includes(request.method)) {
        response.writeHead(405).end();
        return;
      }
      if (!isStatus && request.method !== 'POST') {
        response.writeHead(405).end();
        return;
      }
      const authHeader = typeof request.headers.authorization === 'string' ? request.headers.authorization : '';
      try {
        const auth = await callBackendJson('GET', '/world/admin/server/status', { authHeader });
        if (auth.statusCode !== 200) {
          writeJson(
            response,
            auth.statusCode,
            auth.body || { error: auth.statusCode === 401 ? 'unauthorized' : 'forbidden' },
            request.method === 'HEAD',
          );
          return;
        }
      } catch (error) {
        writeJson(
          response,
          error?.statusCode || 503,
          { error: 'admin-unavailable' },
          request.method === 'HEAD',
        );
        return;
      }
      if (isStatus) {
        writeJson(response, 200, updater.getState(), request.method === 'HEAD');
        return;
      }
      let body;
      try {
        body = await readJsonBody(request);
      } catch (error) {
        writeJson(response, error?.statusCode || 400, { error: 'invalid-request' });
        return;
      }
      if (route === '/world/admin/server/update/check') {
        try {
          const checkResult = await updater.check();
          writeJson(response, 200, { check: checkResult, state: updater.getState() });
        } catch (error) {
          writeJson(response, 502, {
            error: 'update-check-failed',
            detail: error instanceof Error ? error.message : String(error),
          });
        }
        return;
      }
      try {
        const delaySeconds = body.delaySeconds === undefined ? 10 : Number(body.delaySeconds);
        const reason = typeof body.reason === 'string' ? body.reason.trim().slice(0, 160) : '';
        const started = updater.start({
          delaySeconds,
          backupDatabase: body.backupDatabase !== false,
          resetHard: body.resetHard === true,
          ignoreMirrorLag: body.ignoreMirrorLag === true,
          skipCdnWait: body.skipCdnWait === true,
          forceRebuild: body.forceRebuild === true,
          reason,
          authHeader,
          actor: 'admin-ui',
        });
        writeJson(response, 202, { started: true, state: started.state });
      } catch (error) {
        const code = error?.errorCode;
        const statusCode = code === 'update-in-progress' ? 409 : code === 'invalid-delay' ? 400 : 400;
        writeJson(response, statusCode, {
          error: code || 'invalid-request',
          detail: error instanceof Error ? error.message : String(error),
        });
      }
      return;
    }
    if (!staticOnly && route.startsWith('/world/')) {
      if (!backendPort) {
        response.writeHead(503).end('Local backend unavailable');
        return;
      }
      if (adminWrite) {
        policyCache = null;
      }
      if (
        (request.method === 'GET' || request.method === 'HEAD') &&
        route === '/world/accounts/policy' &&
        policyCache &&
        Date.now() < policyCache.expiresAt
      ) {
        sendCachedPolicy(request, response, policyCache);
        return;
      }
      const isPolicyFetch =
        (request.method === 'GET' || request.method === 'HEAD') &&
        route === '/world/accounts/policy';
      const upstream = http.request(
        {
          hostname: '127.0.0.1',
          port: backendPort,
          path: request.url,
          method: isPolicyFetch ? 'GET' : request.method,
          headers: request.headers,
        },
        (incoming) => {
          incoming.on('error', () => response.destroy());
          if (response.destroyed) {
            incoming.destroy();
            return;
          }
          if (isPolicyFetch && incoming.statusCode === 200) {
            const chunks = [];
            incoming.on('data', (chunk) => chunks.push(chunk));
            incoming.on('end', () => {
              if (response.destroyed) return;
              const raw = Buffer.concat(chunks);
              const unchanged = policyCache && Buffer.compare(raw, policyCache.raw) === 0;
              policyCache = unchanged
                ? { ...policyCache, headers: incoming.headers, expiresAt: Date.now() + POLICY_CACHE_TTL_MS }
                : {
                    raw,
                    gzipped: gzipSync(raw, { level: 6 }),
                    etag: `"${createHash('sha256').update(raw).digest('hex').slice(0, 16)}"`,
                    headers: incoming.headers,
                    expiresAt: Date.now() + POLICY_CACHE_TTL_MS,
                  };
              sendCachedPolicy(request, response, policyCache);
            });
            return;
          }
          const contentType = String(incoming.headers['content-type'] ?? '');
          const contentLength = Number(incoming.headers['content-length'] ?? 0);
          const shouldStreamGzip =
            request.method === 'GET' &&
            incoming.statusCode === 200 &&
            !incoming.headers['content-encoding'] &&
            acceptsGzip(request) &&
            contentType.includes('application/json') &&
            (contentLength === 0 || contentLength >= 4096);
          if (shouldStreamGzip) {
            const outHeaders = { ...incoming.headers, 'content-encoding': 'gzip', vary: 'Accept-Encoding' };
            delete outHeaders['content-length'];
            response.writeHead(incoming.statusCode, outHeaders);
            const gzip = createGzip({ level: 1 });
            gzip.on('error', () => response.destroy());
            incoming.pipe(gzip).pipe(response);
            return;
          }
          response.writeHead(incoming.statusCode, incoming.headers);
          incoming.pipe(response);
        },
      );
      upstream.on('error', () => {
        if (response.destroyed || response.writableEnded) return;
        if (response.headersSent) response.destroy();
        else response.writeHead(503).end();
      });
      upstream.setTimeout(45000, () => upstream.destroy(new Error('Local backend timeout')));
      request.on('aborted', () => upstream.destroy());
      response.on('close', () => {
        if (!response.writableFinished) upstream.destroy();
      });
      request.pipe(upstream);
      return;
    }
    const currentAssets = assetState;
    const resource = currentAssets.resources.get(route);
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
      if ((route.startsWith('/assets/catalog/') || route.startsWith('/static/')) && resource.sha256) {
        headers['Cache-Control'] = 'public, max-age=86400';
        headers.ETag = `"${resource.sha256}"`;
      }
      if (route === '/client.wasm') {
        const etag = `"${currentAssets.adapted?.audit?.wasm?.sha256 ?? resource.sha256}"`;
        headers['Cache-Control'] = 'public, max-age=0, must-revalidate';
        headers.ETag = etag;
        headers.Vary = 'Accept-Encoding';
        const validators = (request.headers['if-none-match'] ?? '')
          .split(',')
          .map((value) => value.trim().replace(/^W\//, ''));
        if (validators.includes('*') || validators.includes(etag)) {
          response.writeHead(304, headers).end();
          return;
        }
      }
      let body = await resourceBody(route, resource, currentAssets.adapted);
      const isHtml = resource.contentType.startsWith('text/html');
      if (isHtml) {
        headers['Cache-Control'] = 'no-store, no-cache, must-revalidate';
        headers.Pragma = 'no-cache';
        body = renderPage(body, {
          route,
          adapted: currentAssets.adapted,
          cdn: useOriginAssets(request) ? undefined : cdn,
          resources: currentAssets.resources,
          assetVersions: currentAssets.assetVersions,
          dynamicVersions: currentAssets.dynamicVersions,
          clientVersion: staticOnly ? undefined : currentAssets.clientVersion,
        });
      }
      const compressible =
        !isHtml &&
        body.length >= 4096 &&
        (route === '/client.wasm' ||
          route.endsWith('.ttf') ||
          resource.contentType.startsWith('text/') ||
          resource.contentType.startsWith('application/javascript') ||
          resource.contentType.startsWith('application/json') ||
          resource.contentType.startsWith('image/svg+xml'));
      if (compressible) {
        headers.Vary = 'Accept-Encoding';
      }
      let payload = body;
      if (compressible && acceptsGzip(request)) {
        const cache = currentAssets.gzipCache ?? (currentAssets.gzipCache = new Map());
        let compressed = cache.get(route);
        if (!compressed) {
          compressed = gzipSync(body, { level: 6 });
          cache.set(route, compressed);
        }
        payload = compressed;
        headers['Content-Encoding'] = 'gzip';
      }
      response.writeHead(200, {
        ...headers,
        'Content-Length': payload.length,
      });
      response.end(request.method === 'HEAD' ? undefined : payload);
    } catch {
      response.writeHead(500).end('Missing preview resource');
    }
  });
  server.on('connection', (socket) => {
    // HTTP removes its own error handler on upgrade. Keep ours for the
    // entire socket lifetime, including rejected and half-closed handshakes.
    socket.on('error', () => socket.destroy());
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
    if (request.headers.origin !== origin) {
      fail('403 Forbidden');
      return;
    }
    socket.pause();
    const upstream = net.connect(backendPort, '127.0.0.1', () => {
      if (socket.destroyed) {
        upstream.destroy();
        return;
      }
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
    upstream.on('close', (hadError) => {
      upstreamSockets.delete(upstream);
      if (hadError) socket.destroy();
      else socket.end();
    });
    upstream.on('error', () => upstream.destroy());
    socket.on('close', (hadError) => {
      if (hadError) upstream.destroy();
      else upstream.end();
    });
  });
  await new Promise((resolve, reject) => {
    server.once('error', reject);
    server.listen(port, host, resolve);
  });
  const hostname = ['127.0.0.1', '0.0.0.0', '::', 'localhost'].includes(host) ? 'localhost' : host;
  const authority = net.isIP(hostname) === 6 ? `[${hostname}]` : hostname;
  const url = `http://${authority}:${server.address().port}/`;
  backendOrigin = hostname === 'localhost' ? new URL(url).origin : '';
  let riftPublicKey;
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
      const spawnArgs = [
        '--port',
        '0',
        ...(rift ? ['--rift'] : ['--database', database]),
        ...(catalog === undefined ? [] : ['--catalog', catalog]),
        '--origin',
        backendOrigin,
        '--world-threads',
        String(worldThreads),
        '--level-cap',
        String(levelCap),
        '--tp-multiplier',
        String(tpMultiplier),
        ...(tickMs === undefined ? [] : ['--tick-ms', String(tickMs)]),
        ...(publishMs === undefined ? [] : ['--publish-ms', String(publishMs)]),
        ...(tickPublishPipeline === undefined ? [] : ['--tick-publish-pipeline', tickPublishPipeline]),
      ];
      const spawnOptions = {
        stdio: ['ignore', 'pipe', 'pipe'],
        env: { ...process.env, ...(riftMainUrl === undefined ? {} : { WORLD_RIFT_MAIN_URL: riftMainUrl }) },
      };
      const recentCrashes = [];
      const scheduleUnexpectedRespawn = (reason) => {
        if (!autoRespawn || closePromise || rift) return;
        const now = Date.now();
        while (recentCrashes.length && now - recentCrashes[0] > 60_000) recentCrashes.shift();
        recentCrashes.push(now);
        if (recentCrashes.length >= 5) {
          console.error(`[serve] world_host crashed ${recentCrashes.length} times within 60s (${reason}); exiting so supervisor can intervene.`);
          process.exit(1);
        }
        const delayMs = Math.min(5000, recentCrashes.length * 1000);
        console.error(`[serve] Auto-respawning world_host in ${delayMs}ms (attempt ${recentCrashes.length}/5)...`);
        setTimeout(() => {
          if (closePromise) return;
          void launchNativeHost()
            .then(() => {
              console.log(`[serve] world_host respawned cleanly on 127.0.0.1:${backendPort}`);
            })
            .catch((error) => {
              console.error(`[serve] world_host respawn failed: ${error.message}`);
              scheduleUnexpectedRespawn(error.message);
            });
        }, delayMs);
      };
      const launchNativeHost = () => {
        policyCache = null;
        const proc = spawn(nativeBinary, spawnArgs, spawnOptions);
        child = proc;
        let shutdownRequested = false;
        let stderrTail = '';
        childExit = new Promise((resolve) => {
          proc.once('exit', resolve);
          proc.once('error', resolve);
        });
        return new Promise((resolve, reject) => {
          const timeout = setTimeout(() => {
            try { proc.kill('SIGKILL'); } catch {}
            reject(new Error('Native host startup timeout (30s)'));
          }, 30000);
          const fail = (error) => {
            clearTimeout(timeout);
            reject(error);
          };
          proc.once('error', fail);
          let started = false;
          proc.once('exit', (code, signal) => {
            if (child === proc) backendPort = undefined;
            if (!started) {
              fail(new Error(`Native host exited code=${code} signal=${signal}: ${nativeLog.slice(-4096)}`));
              return;
            }
            if (closePromise) return;
            if (code === 42 && !rift) {
              for (const socket of upstreamSockets) socket.destroy();
              void (async () => {
                try {
                  await reloadAssets();
                } catch (error) {
                  const message = `Client asset reload failed on scheduled restart: ${error.message}\n`;
                  nativeLog = `${nativeLog}${message}`.slice(-1024 * 1024);
                  console.error(message.trimEnd());
                }
                if (closePromise) return;
                await launchNativeHost();
                if (autoRespawn) {
                  console.log(`[serve] world_host restarted cleanly on 127.0.0.1:${backendPort}`);
                }
              })().catch((error) => {
                const msg = `Native host restart failed: ${error.message}`;
                nativeLog = `${nativeLog}${msg}\n`.slice(-1024 * 1024);
                console.error(`[serve] ${msg}`);
                scheduleUnexpectedRespawn(msg);
              });
              return;
            }
            if (rift || (shutdownRequested && code === 0)) {
              void close();
              return;
            }
            for (const socket of upstreamSockets) socket.destroy();
            const exitDesc = `code=${code ?? 'null'} signal=${signal ?? 'none'}`;
            const tail = (stderrTail || nativeLog.slice(-2048)).trim();
            console.error(`[serve] world_host exited unexpectedly (${exitDesc})${tail ? `\n--- world_host log tail ---\n${tail}\n---` : ''}`);
            scheduleUnexpectedRespawn(exitDesc);
          });
          let pending = '';
          const log = (chunk) => {
            nativeLog = (nativeLog + chunk).slice(-1024 * 1024);
          };
          for (const stream of [proc.stdout, proc.stderr]) {
            stream.on('error', (error) => {
              log(`Native host pipe error ${error.code}\n`);
              if (!started) fail(error);
            });
          }
          proc.stdout.on('data', (chunk) => {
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
                if (item.event === 'rift-rewards') riftPublicKey = item.publicKey;
                if (item.event === 'server-shutdown') shutdownRequested = true;
                if (autoRespawn && item.event === 'protocol-result') {
                  console.error(`[world_host] ${line}`);
                }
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
          proc.stderr.on('data', (chunk) => {
            log(chunk);
            stderrTail = (stderrTail + chunk).slice(-8192);
            if (autoRespawn) {
              process.stderr.write(`[world_host] ${chunk}`);
            }
          });
        });
      };
      await launchNativeHost();
    }
  } catch (error) {
    await close();
    throw error;
  }
  return {
    host,
    port: server.address().port,
    url,
    get manifest() {
      return assetState.manifest;
    },
    cdn,
    get clientVersion() {
      return assetState.clientVersion;
    },
    get adaptation() {
      return assetState.adapted?.audit;
    },
    transport: networkFixture,
    riftPublicKey,
    reloadAssets,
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
      rift: { type: 'boolean', default: false },
      catalog: { type: 'string' },
      'rift-main-url': { type: 'string' },
      cdn: { type: 'string' },
      'world-threads': { type: 'string', default: '0' },
      'level-cap': { type: 'string' },
      'tp-multiplier': { type: 'string' },
      'tick-ms': { type: 'string' },
      'publish-ms': { type: 'string' },
      'tick-publish-pipeline': { type: 'string' },
    },
  });
  const integerOption = (key) => {
    if (values[key] === undefined) return undefined;
    if (!/^\d+$/.test(values[key])) throw new Error(`--${key} must be a positive integer`);
    return Number(values[key]);
  };
  const host = await startWorldHost({
    host: values.host,
    port: Number(values.port),
    staticOnly: values.static,
    rift: values.rift,
    catalog: values.catalog,
    riftMainUrl: values['rift-main-url'],
    cdn: values.cdn,
    worldThreads: Number(values['world-threads']),
    levelCap: integerOption('level-cap'),
    tpMultiplier: integerOption('tp-multiplier'),
    tickMs: values['tick-ms'] === undefined ? undefined : Number(values['tick-ms']),
    publishMs: values['publish-ms'] === undefined ? undefined : Number(values['publish-ms']),
    tickPublishPipeline: values['tick-publish-pipeline'],
    autoRespawn: true,
  });
  console.log(`World original client: ${host.url}`);
  if (host.riftPublicKey) console.log(`Rift reward public key: ${host.riftPublicKey}`);
  if (host.cdn) console.log(`World CDN: ${host.cdn}`);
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
