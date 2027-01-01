// Source-built client adaptation backed by editable client/js + client/wasm sources.
// The archived reference/52618cae files stay immutable for verify:reference.
import { createHash } from 'node:crypto';
import { mkdir, writeFile } from 'node:fs/promises';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { ensureBuiltClient } from './build-client.mjs';
export { buildHash } from './protocol.mjs';
import { buildHash } from './protocol.mjs';
import { ORIGINAL_WASM_SHA256 } from './wasm-shop-patch.mjs';

export const bridgeIds = Object.freeze({
  websocketConstruct: 4612512,
  websocketClose: 4613265,
  startupHostname: 4625081,
});

const originalJsSha256 = 'bb8c221a1c41953eb40351d2a4ee8b8eaffdba5e81a8b8c5528d0b80a40852ef';
const originalJsBytes = 133694;
const originalWasmSha256 = ORIGINAL_WASM_SHA256;
const sha256 = (value) => createHash('sha256').update(value).digest('hex');

const bakedChanges = Object.freeze([
  {
    id: 'http-discovery-url',
    purpose: 'Rewrite only recovered discovery URLs before the original XMLHttpRequest.open.',
  },
  {
    id: 'websocket-url-before-validation',
    purpose: 'Map the socket URL before construction and preserve the original hostname comparison.',
  },
  {
    id: 'startup-hostname',
    purpose: 'Use the supported startup hostname while retaining the real page origin and Passkey RP ID.',
  },
  {
    id: 'pooled-offscreen-canvases',
    purpose: 'Reuse short-lived exact-size 2D <canvas> surfaces across frames via window.__worldLocal.',
  },
  {
    id: 'pooled-layer-canvases',
    purpose: 'Pool 64px-bucketed temporary opacity layers via window.__worldLocal.',
  },
]);

export function adaptClient({ source, wasm, force = false } = {}) {
  if (source !== undefined || wasm !== undefined) {
    throw new Error(`Unsupported client build override; edit client/ sources instead (${buildHash})`);
  }
  const built = ensureBuiltClient({ force });
  return {
    source: built.source,
    wasm: built.wasm,
    audit: {
      schemaVersion: 2,
      buildHash,
      kind: 'source-built-v3',
      sourceHash: built.sourceHash,
      original: {
        path: 'reference/52618cae/client.js',
        bytes: originalJsBytes,
        sha256: originalJsSha256,
      },
      derived: {
        bytes: built.manifest.js.bytes,
        sha256: built.manifest.js.sha256,
      },
      wasm: {
        changed: true,
        originalSha256: originalWasmSha256,
        sha256: built.manifest.wasm.sha256,
        bytes: built.manifest.wasm.bytes,
        edits: [
          'shop-10-rarity-pricing',
          'skip-guest-chooser',
          'hide-login-reminder',
          'clean-account-modal',
          'native-200-guild',
        ],
      },
      changes: bakedChanges.map((item) => ({ ...item, bakedInSource: true })),
      requiredCompanion: 'web/local.js',
      limitations: ['Built directly from editable client/js and client/wasm sources.'],
    },
  };
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const output = path.resolve(process.argv[2] || 'build/runtime');
  const { source, wasm, audit } = adaptClient();
  await mkdir(output, { recursive: true });
  await writeFile(path.join(output, 'client.js'), source);
  await writeFile(path.join(output, 'client.wasm'), wasm);
  await writeFile(
    path.join(output, 'client-adaptations.json'),
    JSON.stringify(audit, null, 2) + '\n',
  );
  console.log(`Built ${buildHash}: ${audit.derived.sha256} (wasm: ${audit.wasm.sha256})`);
}
