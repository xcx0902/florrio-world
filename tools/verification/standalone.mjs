import { spawn, spawnSync } from 'node:child_process';
import { createHash } from 'node:crypto';
import { cpSync, existsSync, mkdirSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from 'node:fs';
import { tmpdir } from 'node:os';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

// Proves the repository builds, tests and starts from a copy that contains no
// sibling checkout, historical plans, existing build directory or node_modules.
// The production host must omit the development routes.

const repoRoot = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
const keep = process.argv.includes('--keep');
const reportPath = path.join(repoRoot, 'reports/local/standalone/standalone.json');

const COPY_ENTRIES = [
  'CMakeLists.txt',
  'cmake',
  'server',
  'protocol',
  'tests',
  'docs',
  'data',
  'tools',
  'web',
  'package.json',
  'README.md',
  '.clang-format',
  '.cmake-format.yaml',
  '.editorconfig',
  '.github',
  '.gitignore',
  '.prettierrc.json',
];
const SKIP_NAMES = new Set(['build', 'node_modules', '.git', 'reports', 'reference', '.codegraph']);
// Native tests use the current client's protocol readers and recharge export.
// Copy only those inputs, not the rest of the investigation archive.
const TEST_REFERENCE_FILES = ['client.wasm', 'exports/petals.jsonl'];
const SCAN_DIRECTORIES = ['server', 'cmake', 'data', 'tools', 'tests', 'web', 'protocol', '.github'];
// Path-like references only: a provenance comment may name the original
// repository, but the build must never resolve a path into a sibling checkout
// or the historical plan directory.
// The needles are assembled at runtime so this file does not match itself.
const planDir = 'go' + 'als';
const FORBIDDEN = [
  '../' + 'florrio-', 'florrio-' + 'wave/', 'florrio-' + 'legacy/',
  `${planDir}/`, `${planDir}\\`, `"${planDir}"`, `'${planDir}'`,
];
const SKIP_SCAN_FILES = new Set(['tools/verification/standalone.mjs', 'cmake/StandaloneCheck.cmake']);
const TEXT_EXTENSIONS = new Set(['.cpp', '.hpp', '.h', '.c', '.cc', '.cmake', '.json', '.mjs', '.js', '.py', '.md', '.txt', '.in', '.yaml', '.yml', '.html', '.css']);

function log(stage, message) {
  process.stdout.write(`[${stage}] ${message}\n`);
}

function shell(command, args, options = {}) {
  const started = Date.now();
  const result = spawnSync(command, args, {
    cwd: options.cwd,
    encoding: 'utf8',
    timeout: options.timeout ?? 1_800_000,
    maxBuffer: 32 * 1024 * 1024,
    env: { ...process.env, ...(options.env ?? {}) },
  });
  return {
    command: [command, ...args].join(' '),
    exitCode: result.status ?? (result.error ? 1 : 0),
    stdout: result.stdout ?? '',
    stderr: result.stderr ?? '',
    durationMs: Date.now() - started,
    error: result.error ? String(result.error.message) : undefined,
  };
}

function copyFilter(source) {
  const name = path.basename(source);
  if (SKIP_NAMES.has(name)) return false;
  if (name === '.DS_Store') return false;
  if (source.includes(`${path.sep}data${path.sep}local`)) return false;
  return true;
}

function sha256(file) {
  return createHash('sha256').update(readFileSync(file)).digest('hex');
}

function countOccurrences(buffer, needle) {
  const target = Buffer.from(needle);
  let count = 0;
  let index = buffer.indexOf(target);
  while (index !== -1) {
    count += 1;
    index = buffer.indexOf(target, index + target.length);
  }
  return count;
}

function scanTree(root) {
  const hardFailures = [];
  const documentedReferences = [];
  const walk = (relative) => {
    const absolute = path.join(root, relative);
    const entry = statSync(absolute);
    if (entry.isDirectory()) {
      if (SKIP_NAMES.has(path.basename(absolute))) return;
      for (const child of readdirSync(absolute)) walk(path.join(relative, child));
      return;
    }
    if (SKIP_SCAN_FILES.has(relative.replaceAll(path.sep, '/'))) return;
    if (!TEXT_EXTENSIONS.has(path.extname(absolute))) return;
    if (entry.size > 2 * 1024 * 1024) return;
    let text;
    try {
      text = readFileSync(absolute, 'utf8');
    } catch {
      return;
    }
    for (const token of FORBIDDEN) {
      if (!text.includes(token)) continue;
      const record = { file: relative.replaceAll(path.sep, '/'), token };
      if (relative.startsWith('docs/')) documentedReferences.push(record);
      else hardFailures.push(record);
    }
  };
  for (const directory of SCAN_DIRECTORIES) {
    if (existsSync(path.join(root, directory))) walk(directory);
  }
  for (const file of ['CMakeLists.txt', 'package.json']) {
    if (!existsSync(path.join(root, file))) continue;
    const text = readFileSync(path.join(root, file), 'utf8');
    for (const token of FORBIDDEN) {
      if (text.includes(token)) hardFailures.push({ file, token });
    }
  }
  return { hardFailures, documentedReferences };
}

function findBoostArchive() {
  const candidates = [
    process.env.WORLD_BOOST_ARCHIVE,
    path.join(
      repoRoot,
      'build/world/native/_deps/world_boost-subbuild/world_boost-populate-prefix/src/boost_1_86_0.tar.bz2',
    ),
    path.join(
      repoRoot,
      'build/native/_deps/world_boost-subbuild/world_boost-populate-prefix/src/boost_1_86_0.tar.bz2',
    ),
  ].filter(Boolean);
  return candidates.find((candidate) => existsSync(candidate)) ?? null;
}

function waitForStartup(child, timeoutMs) {
  return new Promise((resolve, reject) => {
    let pending = '';
    let startup = null;
    let listening = null;
    const timer = setTimeout(() => reject(new Error('host startup timeout')), timeoutMs);
    const finish = () => {
      clearTimeout(timer);
      resolve({ startup, listening });
    };
    child.stdout.on('data', (chunk) => {
      pending += chunk;
      const lines = pending.split('\n');
      pending = lines.pop() ?? '';
      for (const line of lines) {
        if (!line.trim()) continue;
        let item;
        try {
          item = JSON.parse(line);
        } catch {
          continue;
        }
        if (item.event === 'startup') startup = item;
        if (item.event === 'listening') listening = item;
        if (startup && listening) finish();
      }
    });
    child.stderr.on('data', (chunk) => {
      pending += '';
      process.stderr.write(`[host stderr] ${chunk}`);
    });
    child.once('exit', (code) => {
      if (!startup || !listening) {
        clearTimeout(timer);
        reject(new Error(`host exited early with code ${code}`));
      }
    });
  });
}

async function main() {
  const startedAt = new Date();
  const stageResults = {};
  const limitations = [];
  const copyRoot = path.join(
    tmpdir(),
    `world-standalone-${process.pid}-${Date.now()}`,
  );
  const worldRoot = path.join(copyRoot, 'world');
  let status = 'failed';
  let binaries = [];
  let sibling = { hardFailures: [], documentedReferences: [] };
  let startup = null;
  let listening = null;
  let tests = { passed: 0, failed: 0, total: 0 };
  let boostArchive = null;

  try {
    log('copy', `exporting the source tree to ${copyRoot}`);
    mkdirSync(worldRoot, { recursive: true });
    for (const entry of COPY_ENTRIES) {
      const source = path.join(repoRoot, entry);
      if (!existsSync(source)) continue;
      cpSync(source, path.join(worldRoot, entry), { recursive: true, filter: copyFilter });
    }
    const manifest = JSON.parse(readFileSync(path.join(repoRoot, 'reference/client-manifest.json'), 'utf8'));
    for (const fixture of TEST_REFERENCE_FILES) {
      const relative = path.join(manifest.snapshotDirectory, fixture);
      const target = path.join(worldRoot, relative);
      mkdirSync(path.dirname(target), { recursive: true });
      cpSync(path.join(repoRoot, relative), target);
    }
    const copiedFiles = shell('find', ['.', '-type', 'f'], { cwd: worldRoot });
    const hasPlan = existsSync(path.join(worldRoot, planDir));
    if (hasPlan) throw new Error('standalone copy contains the historical plan');
    stageResults.copy = {
      exitCode: copiedFiles.exitCode,
      files: copiedFiles.stdout.trim().split('\n').filter(Boolean).length,
      historicalPlanIncluded: hasPlan,
    };

    boostArchive = findBoostArchive();
    const configureArgs = ['-S', worldRoot, '-B', path.join(worldRoot, 'build/native'), '-DCMAKE_BUILD_TYPE=Release'];
    if (boostArchive) configureArgs.push(`-DWORLD_BOOST_ARCHIVE=${boostArchive}`);
    else limitations.push('no cached Boost archive: configure downloaded it from the locked URL');
    const configure = shell('cmake', configureArgs);
    stageResults.configure = { exitCode: configure.exitCode, command: configure.command, durationMs: configure.durationMs, error: configure.error };
    if (configure.exitCode !== 0) throw new Error(`configure failed:\n${configure.stderr.slice(-4000)}`);

    const build = shell('cmake', ['--build', path.join(worldRoot, 'build/native'), '--parallel', '4']);
    stageResults.build = { exitCode: build.exitCode, command: build.command, durationMs: build.durationMs, error: build.error };
    if (build.exitCode !== 0) throw new Error(`build failed:\n${build.stderr.slice(-4000)}`);

    const test = shell('ctest', ['--test-dir', path.join(worldRoot, 'build/native'), '--timeout', '600', '--no-tests=error', '--output-on-failure']);
    stageResults.test = { exitCode: test.exitCode, command: test.command, durationMs: test.durationMs, error: test.error };
    const passed = Number(/tests passed out of (\d+)/.exec(test.stdout)?.[1] ?? 0);
    const failedMatch = /(\d+) tests failed out of (\d+)/.exec(test.stdout);
    const total = Number(failedMatch?.[2] ?? passed);
    tests = { passed: failedMatch ? total - Number(failedMatch[1]) : passed, failed: Number(failedMatch?.[1] ?? 0), total };
    if (test.exitCode !== 0) throw new Error(`ctest failed:\n${test.stdout}`);

    binaries = ['world_host', 'world_host_dev'].map((name) => {
      const file = path.join(worldRoot, 'build/native', name);
      if (!existsSync(file)) throw new Error(`missing binary ${name}`);
      const bytes = readFileSync(file);
      return {
        name,
        sha256: createHash('sha256').update(bytes).digest('hex'),
        devRouteOccurrences: countOccurrences(bytes, '/world/test/'),
      };
    });
    const production = binaries.find((item) => item.name === 'world_host');
    const development = binaries.find((item) => item.name === 'world_host_dev');
    if (production.devRouteOccurrences !== 0) {
      throw new Error('production host contains development route strings');
    }
    if (development.devRouteOccurrences === 0) {
      throw new Error('development host is missing its development routes');
    }
    stageResults.binaries = { exitCode: 0 };

    sibling = scanTree(worldRoot);
    stageResults.siblingScan = { exitCode: sibling.hardFailures.length === 0, ...sibling };
    if (sibling.hardFailures.length !== 0) {
      throw new Error(`non-standalone source references found: ${JSON.stringify(sibling.hardFailures)}`);
    }

    const hostProcess = spawn(
      path.join(worldRoot, 'build/native/world_host'),
      [
        '--port',
        '0',
        '--data',
        path.join(worldRoot, 'data'),
        '--database',
        path.join(copyRoot, 'guests.sqlite'),
      ],
      { cwd: worldRoot, stdio: ['ignore', 'pipe', 'pipe'] },
    );
    try {
      ({ startup, listening } = await waitForStartup(hostProcess, 60_000));
    } finally {
      hostProcess.kill('SIGTERM');
      await new Promise((resolve) => {
        const timer = setTimeout(() => {
          hostProcess.kill('SIGKILL');
          resolve();
        }, 5_000);
        hostProcess.once('exit', () => {
          clearTimeout(timer);
          resolve();
        });
      });
    }
    for (const key of ['build', 'revision']) {
      if (!startup?.[key]) throw new Error(`startup record lacks ${key}`);
    }
    for (const key of ['id', 'version', 'sha256']) {
      if (!startup?.rules?.[key]) throw new Error(`startup record lacks rules.${key}`);
      if (!startup?.map?.[key]) throw new Error(`startup record lacks map.${key}`);
    }
    if (!Number.isInteger(listening?.port) || listening.port < 1 || listening.port > 65535) {
      throw new Error('listening record lacks a valid port');
    }
    stageResults.startup = { exitCode: 0, port: listening.port, revision: startup.revision };

    status = 'passed';
  } catch (error) {
    limitations.push(String(error.message ?? error));
    log('FAIL', String(error.message ?? error));
  } finally {
    const finishedAt = new Date();
    const report = {
      schema: 'world.standalone/1',
      status,
      startedAt: startedAt.toISOString(),
      finishedAt: finishedAt.toISOString(),
      durationsMs: finishedAt - startedAt,
      sourceRoot: repoRoot,
      copyRoot,
      boostArchive,
      cmakeVersion: shell('cmake', ['--version']).stdout.split('\n')[0] ?? null,
      cxxVersion: shell('c++', ['--version']).stdout.split('\n')[0] ?? null,
      stages: stageResults,
      tests,
      binaries,
      siblingReferences: sibling,
      startup,
      listening,
      limitations,
    };
    try {
      mkdirSync(path.dirname(reportPath), { recursive: true });
      writeFileSync(reportPath, `${JSON.stringify(report, null, 2)}\n`);
      log('report', reportPath);
    } catch (error) {
      log('warn', `could not write the report: ${error.message}`);
    }
    if (!keep) rmSync(copyRoot, { recursive: true, force: true });
    else log('keep', copyRoot);
  }

  log('result', status);
  log('tests', `${tests.passed}/${tests.total} passed`);
  if (status !== 'passed') process.exitCode = 1;
}

await main();
