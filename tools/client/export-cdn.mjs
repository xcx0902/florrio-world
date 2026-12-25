import { createHash } from 'node:crypto';
import { mkdir, writeFile } from 'node:fs/promises';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { parseArgs } from 'node:util';
import { adaptClient } from './adapt.mjs';
import { createResources, isCdnResource, resourceBody } from './resources.mjs';
import { root, verifyReference } from './verify.mjs';

export async function exportCdn({
  output = path.join(root, 'build/cdn'),
  staticOnly = false,
} = {}) {
  const manifest = await verifyReference();
  const resources = await createResources(manifest);
  const adapted = staticOnly ? null : adaptClient();
  output = path.resolve(output);
  const files = [];
  for (const [route, resource] of resources) {
    if (!isCdnResource(resource)) continue;
    let body = await resourceBody(route, resource, adapted);
    if (route === '/manifest.json') {
      const app = JSON.parse(body);
      for (const icon of app.icons) icon.src = icon.src.replace(/^\//, './');
      body = Buffer.from(JSON.stringify(app, null, 2) + '\n');
    }
    const relative = route.slice(1);
    const target = path.resolve(output, relative);
    if (!target.startsWith(output + path.sep)) throw new Error(`Invalid CDN resource: ${route}`);
    await mkdir(path.dirname(target), { recursive: true });
    await writeFile(target, body);
    files.push({
      path: relative,
      contentType: resource.contentType,
      bytes: body.length,
      sha256: createHash('sha256').update(body).digest('hex'),
    });
  }
  files.sort((a, b) => a.path.localeCompare(b.path, 'en'));
  const headers = {
    'Access-Control-Allow-Origin': '*',
    'Access-Control-Expose-Headers': 'Content-Length, Content-Encoding',
    'Cache-Control': 'public, max-age=0, must-revalidate',
    'X-Content-Type-Options': 'nosniff',
  };
  const index = {
    schema: 'world.cdn-export/1',
    buildHash: manifest.buildHash,
    client: adapted ? 'adapted' : 'original',
    headers,
    files,
  };
  await writeFile(path.join(output, 'cdn-manifest.json'), JSON.stringify(index, null, 2) + '\n');
  // Cloudflare Pages / Netlify understand this file. Object storage uses the
  // equivalent response headers and per-file Content-Type in cdn-manifest.json.
  const rules = ['/*', ...Object.entries(headers).map(([name, value]) => `  ${name}: ${value}`)];
  for (const extension of ['wasm', 'tmj', 'tsj']) {
    rules.push(
      `/*.${extension}`,
      `  Content-Type: ${extension === 'wasm' ? 'application/wasm' : 'application/json'}`,
    );
  }
  await writeFile(path.join(output, '_headers'), rules.join('\n') + '\n');
  return { output, ...index };
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const { values } = parseArgs({
    options: { out: { type: 'string' }, static: { type: 'boolean', default: false } },
  });
  const result = await exportCdn({ output: values.out, staticOnly: values.static });
  console.log(`Exported ${result.files.length} CDN files to ${result.output}`);
  console.log('Upload the directory contents to the prefix passed to npm start -- --cdn <URL>.');
}
