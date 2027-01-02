import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import { mkdtemp, readFile, rm, writeFile } from 'node:fs/promises';
import os from 'node:os';
import path from 'node:path';
import test from 'node:test';
import { startWorldHost } from '../tools/client/serve.mjs';

test('preview client directory overrides both assets and the Wasm cache identity', async () => {
  const directory = await mkdtemp(path.join(os.tmpdir(), 'world-preview-client-'));
  let host;
  try {
    const javascript = Buffer.from('// local preview client\n');
    const wasm = Buffer.from([0, 97, 115, 109, 1, 0, 0, 0]);
    await writeFile(path.join(directory, 'client.js'), javascript);
    await writeFile(path.join(directory, 'client.wasm'), wasm);
    host = await startWorldHost({ staticOnly: true, clientDirectory: directory });
    const script = await fetch(host.url + 'client.js');
    assert.deepEqual(Buffer.from(await script.arrayBuffer()), javascript);
    const response = await fetch(host.url + 'client.wasm');
    assert.deepEqual(Buffer.from(await response.arrayBuffer()), wasm);
    const etag = `"${createHash('sha256').update(wasm).digest('hex')}"`;
    assert.equal(response.headers.get('etag'), etag);
    const cached = await fetch(host.url + 'client.wasm', { headers: { 'If-None-Match': etag } });
    assert.equal(cached.status, 304);
    const manifest = JSON.parse(await readFile(new URL('../reference/client-manifest.json', import.meta.url)));
    assert.equal(manifest.files.find(file => file.serveAt === '/client.wasm').path,
      'reference/52618cae/client.wasm');
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});
