import { execFileSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { existsSync, mkdirSync, readdirSync, readFileSync, renameSync, writeFileSync } from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseArgs } from 'node:util';
import vm from 'node:vm';
import { buildHash } from './protocol.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
const clientDir = path.join(root, 'client');
const wasmDir = path.join(clientDir, 'wasm');
const jsSourcePath = path.join(clientDir, 'js/client.readable.js');
const watAssemblerPath = path.join(root, 'tools/client/wat.py');
const thisScriptPath = path.join(root, 'tools/client/build-client.mjs');
const outDir = path.join(root, 'build/client');
const outJsPath = path.join(outDir, 'client.js');
const outWasmPath = path.join(outDir, 'client.wasm');
const manifestPath = path.join(outDir, 'manifest.json');

let memoryCache = null;

const sha256 = (value) => createHash('sha256').update(value).digest('hex');

function findPython() {
  for (const candidate of process.platform === 'win32' ? ['python', 'python3'] : ['python3', 'python']) {
    try {
      execFileSync(candidate, ['--version'], { stdio: 'ignore', windowsHide: true });
      return candidate;
    } catch {}
  }
  throw new Error('Python 3 is required to assemble client/wasm/*.wat');
}

function listWatFiles() {
  return readdirSync(wasmDir)
    .filter((name) => name.endsWith('.wat'))
    .sort((a, b) => (a < b ? -1 : a > b ? 1 : 0))
    .map((name) => path.join(wasmDir, name));
}

export function computeClientSourceHash() {
  const hash = createHash('sha256');
  hash.update('world-client-build/1\n');
  for (const file of [thisScriptPath, watAssemblerPath, jsSourcePath, ...listWatFiles()]) {
    const rel = path.relative(root, file).replace(/\\/g, '/');
    const data = readFileSync(file);
    hash.update(`${rel}:${data.length}:`);
    hash.update(data);
    hash.update('\n');
  }
  return hash.digest('hex');
}

export function compactReadableJs(raw) {
  // Strip pure full-line // comments and leading indentation without touching
  // string literals or regexes. Safe, deterministic, and cuts raw JS size ~45%.
  const lines = raw.split(/\r?\n/);
  const out = [];
  for (const line of lines) {
    const trimmed = line.trim();
    if (!trimmed || trimmed.startsWith('//')) continue;
    out.push(trimmed);
  }
  return out.join('\n') + '\n';
}

export function ensureBuiltClient({ force = false } = {}) {
  const sourceHash = computeClientSourceHash();
  if (!force && memoryCache && memoryCache.sourceHash === sourceHash) {
    return memoryCache;
  }
  if (!force && existsSync(manifestPath) && existsSync(outJsPath) && existsSync(outWasmPath)) {
    try {
      const saved = JSON.parse(readFileSync(manifestPath, 'utf8'));
      if (saved?.schemaVersion === 1 && saved.sourceHash === sourceHash) {
        const jsBuf = readFileSync(outJsPath);
        const wasmBuf = readFileSync(outWasmPath);
        if (
          saved.js?.bytes === jsBuf.length &&
          saved.js?.sha256 === sha256(jsBuf) &&
          saved.wasm?.bytes === wasmBuf.length &&
          saved.wasm?.sha256 === sha256(wasmBuf)
        ) {
          memoryCache = {
            sourceHash,
            source: jsBuf.toString('utf8'),
            wasm: wasmBuf,
            manifest: saved,
          };
          return memoryCache;
        }
      }
    } catch {}
  }

  mkdirSync(outDir, { recursive: true });
  const rawJs = readFileSync(jsSourcePath, 'utf8');
  const compiledJs = compactReadableJs(rawJs);
  // Syntax-verify before writing so broken edits fail fast.
  new vm.Script(compiledJs, { filename: 'client.js' });
  const jsBuf = Buffer.from(compiledJs, 'utf8');
  const tmpJs = `${outJsPath}.${process.pid}.tmp`;
  writeFileSync(tmpJs, jsBuf);
  renameSync(tmpJs, outJsPath);

  const python = findPython();
  const tmpWasm = `${outWasmPath}.${process.pid}.tmp`;
  execFileSync(python, [watAssemblerPath, wasmDir, tmpWasm], {
    cwd: root,
    stdio: ['ignore', 'pipe', 'pipe'],
    windowsHide: true,
  });
  renameSync(tmpWasm, outWasmPath);
  const wasmBuf = readFileSync(outWasmPath);

  const manifest = {
    schemaVersion: 1,
    buildHash,
    sourceHash,
    js: { bytes: jsBuf.length, sha256: sha256(jsBuf) },
    wasm: { bytes: wasmBuf.length, sha256: sha256(wasmBuf) },
  };
  const tmpManifest = `${manifestPath}.${process.pid}.tmp`;
  writeFileSync(tmpManifest, JSON.stringify(manifest, null, 2) + '\n');
  renameSync(tmpManifest, manifestPath);

  memoryCache = {
    sourceHash,
    source: compiledJs,
    wasm: wasmBuf,
    manifest,
  };
  return memoryCache;
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const { values } = parseArgs({
    options: { force: { type: 'boolean', default: false } },
  });
  const started = Date.now();
  const built = ensureBuiltClient({ force: values.force });
  const elapsed = Date.now() - started;
  console.log(
    `Built client (${elapsed}ms): client.js ${built.manifest.js.bytes} B (${built.manifest.js.sha256.slice(0, 12)}), ` +
      `client.wasm ${built.manifest.wasm.bytes} B (${built.manifest.wasm.sha256.slice(0, 12)})`,
  );
}
