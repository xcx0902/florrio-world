import { createHash } from 'node:crypto';
import { existsSync } from 'node:fs';
import { mkdir, readdir, readFile, stat, unlink } from 'node:fs/promises';
import { spawn } from 'node:child_process';
import path from 'node:path';
import { fileURLToPath, pathToFileURL } from 'node:url';
import { parseArgs } from 'node:util';
import { adaptClient } from './adapt.mjs';
import { createResources, isCdnResource, normalizeCdnPrefix, resourceBody } from './resources.mjs';
import { root as defaultRoot, verifyReference } from './verify.mjs';

const MAX_LOG_LINES = 300;
const MAX_BACKUPS_TO_KEEP = 5;
const DEFAULT_CDN_WAIT_TIMEOUT_MS = 90_000;
const DEFAULT_CDN_POLL_INTERVAL_MS = 4_000;
const DEFAULT_FETCH_TIMEOUT_MS = 6_000;
const DEFAULT_GITHUB_TIMEOUT_MS = 2_500;
const DEFAULT_GITHUB_UNREACHABLE_CACHE_MS = 60_000;
const DEFAULT_GIT_TIMEOUT_MS = 25_000;

export function parseRepoSlug(remoteUrl) {
  if (typeof remoteUrl !== 'string' || !remoteUrl.trim()) {
    return { host: '', owner: '', repo: '', slug: '', isGitee: false, isGithub: false };
  }
  const trimmed = remoteUrl.trim();
  let host = '';
  let repoPath = '';
  const sshMatch = /^(?:[^@]+@)?([^:/]+):(.+)$/.exec(trimmed);
  if (/^https?:\/\//i.test(trimmed)) {
    try {
      const parsed = new URL(trimmed);
      host = parsed.hostname.toLowerCase();
      repoPath = parsed.pathname.replace(/^\/+/, '');
    } catch {
      return { host: '', owner: '', repo: '', slug: '', isGitee: false, isGithub: false };
    }
  } else if (sshMatch && !trimmed.includes('://')) {
    host = sshMatch[1].toLowerCase();
    repoPath = sshMatch[2].replace(/^\/+/, '');
  } else {
    return { host: '', owner: '', repo: '', slug: '', isGitee: false, isGithub: false };
  }
  repoPath = repoPath.replace(/\.git$/i, '').replace(/\/+$/, '');
  const parts = repoPath.split('/').filter(Boolean);
  if (parts.length < 2) {
    return {
      host,
      owner: '',
      repo: '',
      slug: '',
      isGitee: host === 'gitee.com' || host.endsWith('.gitee.com'),
      isGithub: host === 'github.com' || host.endsWith('.github.com'),
    };
  }
  const owner = parts[0];
  const repo = parts[1];
  return {
    host,
    owner,
    repo,
    slug: `${owner}/${repo}`,
    isGitee: host === 'gitee.com' || host.endsWith('.gitee.com'),
    isGithub: host === 'github.com' || host.endsWith('.github.com'),
  };
}

export function classifyChangedFiles(files) {
  const normalized = (Array.isArray(files) ? files : [])
    .map((f) => String(f || '').replace(/\\/g, '/').trim())
    .filter(Boolean);
  let needsBuild = false;
  let touchesClientAssets = false;
  let touchesCdn = false;
  let touchesNodeHost = false;
  const cdnFiles = [];

  for (const file of normalized) {
    if (
      file.startsWith('server/') ||
      file.startsWith('cmake/') ||
      file === 'CMakeLists.txt' ||
      file.startsWith('protocol/') ||
      file.startsWith('tools/protocol/') ||
      file.startsWith('data/catalog/') ||
      file.startsWith('data/maps/') ||
      file.startsWith('data/behaviors/')
    ) {
      needsBuild = true;
    }
    if (
      file.startsWith('web/') ||
      file.startsWith('client/') ||
      file.startsWith('reference/') ||
      file === 'data/client.json' ||
      /^tools\/client\/(?:adapt|build-client|wasm-shop-patch|resources|cdn-fallback|export-cdn|verify|protocol)\.(?:mjs|py)$/.test(file) ||
      file === 'tools/client/wat.py'
    ) {
      touchesClientAssets = true;
    }
    if (
      /^web\/.*\.(?:js|css)$/.test(file) ||
      file.startsWith('web/assets/') ||
      file.startsWith('client/') ||
      file.startsWith('reference/') ||
      file === 'data/client.json' ||
      /^tools\/client\/(?:adapt|build-client|wasm-shop-patch|resources|cdn-fallback|export-cdn|verify|protocol)\.(?:mjs|py)$/.test(file) ||
      file === 'tools/client/wat.py'
    ) {
      touchesCdn = true;
      if (file.startsWith('web/')) cdnFiles.push(file.slice('web/'.length));
    }
    if (
      file.startsWith('tools/client/') ||
      file.startsWith('tools/protocol/') ||
      file === 'package.json'
    ) {
      touchesNodeHost = true;
    }
  }

  return {
    files: normalized,
    needsBuild,
    touchesClientAssets,
    touchesCdn,
    touchesNodeHost,
    cdnFiles: [...new Set(cdnFiles)],
    needsRestart: needsBuild || touchesNodeHost,
  };
}

function defaultExecCommand(command, args, { cwd, timeoutMs = 0, env, onLine } = {}) {
  return new Promise((resolve, reject) => {
    const child = spawn(command, args, {
      cwd,
      env: env ?? process.env,
      stdio: ['ignore', 'pipe', 'pipe'],
      windowsHide: true,
    });
    let stdout = '';
    let stderr = '';
    let timedOut = false;
    let timer = null;
    if (timeoutMs > 0) {
      timer = setTimeout(() => {
        timedOut = true;
        try {
          child.kill('SIGTERM');
        } catch {}
        setTimeout(() => {
          try {
            child.kill('SIGKILL');
          } catch {}
        }, 2000).unref?.();
      }, timeoutMs);
    }
    let outPending = '';
    let errPending = '';
    const flushLines = (pending, chunk) => {
      const combined = pending + chunk;
      const lines = combined.split(/\r?\n/);
      const tail = lines.pop();
      if (onLine) {
        for (const line of lines) {
          if (line.trim()) onLine(line);
        }
      }
      return tail;
    };
    child.stdout?.on('data', (buf) => {
      const text = buf.toString('utf8');
      stdout += text;
      outPending = flushLines(outPending, text);
    });
    child.stderr?.on('data', (buf) => {
      const text = buf.toString('utf8');
      stderr += text;
      errPending = flushLines(errPending, text);
    });
    child.once('error', (error) => {
      if (timer) clearTimeout(timer);
      reject(error);
    });
    child.once('close', (code, signal) => {
      if (timer) clearTimeout(timer);
      if (onLine) {
        if (outPending.trim()) onLine(outPending);
        if (errPending.trim()) onLine(errPending);
      }
      if (timedOut) {
        const err = new Error(`Command timed out after ${timeoutMs}ms: ${command} ${args.join(' ')}`);
        err.code = 'ETIMEDOUT';
        err.stdout = stdout;
        err.stderr = stderr;
        reject(err);
        return;
      }
      resolve({ code: code ?? 1, signal: signal ?? null, stdout, stderr });
    });
  });
}

async function fetchJsonWithTimeout(fetchImpl, url, { timeoutMs = DEFAULT_FETCH_TIMEOUT_MS, headers = {} } = {}) {
  const controller = new AbortController();
  const timer = setTimeout(() => controller.abort(), timeoutMs);
  try {
    const response = await fetchImpl(url, {
      headers,
      cache: 'no-store',
      signal: controller.signal,
    });
    if (!response.ok) {
      const err = new Error(`HTTP ${response.status}`);
      err.status = response.status;
      throw err;
    }
    return await response.json();
  } finally {
    clearTimeout(timer);
  }
}

function formatStamp(date) {
  const pad = (n) => String(n).padStart(2, '0');
  return (
    `${date.getFullYear()}${pad(date.getMonth() + 1)}${pad(date.getDate())}-` +
    `${pad(date.getHours())}${pad(date.getMinutes())}${pad(date.getSeconds())}`
  );
}

function formatLogTime(date) {
  const pad = (n) => String(n).padStart(2, '0');
  return `${pad(date.getHours())}:${pad(date.getMinutes())}:${pad(date.getSeconds())}`;
}

export function createUpdater({
  root = defaultRoot,
  database = path.join(defaultRoot, 'data/local/guests.sqlite'),
  cdn,
  nativeBinary = path.join(defaultRoot, 'build/world/native/world_host'),
  remote = 'origin',
  defaultBranch,
  githubRepo = process.env.WORLD_UPSTREAM_GITHUB_REPO,
  parallelJobs = 4,
  platform = process.platform,
  cdnWaitTimeoutMs = DEFAULT_CDN_WAIT_TIMEOUT_MS,
  cdnPollIntervalMs = DEFAULT_CDN_POLL_INTERVAL_MS,
  githubTimeoutMs = DEFAULT_GITHUB_TIMEOUT_MS,
  githubUnreachableCacheMs = DEFAULT_GITHUB_UNREACHABLE_CACHE_MS,
  allowHotReloadWithoutRestart = true,
  reloadAssets,
  triggerScheduledRestart,
  execCommand = defaultExecCommand,
  fetchImpl = globalThis.fetch,
  sleep = (ms) => new Promise((resolve) => setTimeout(resolve, ms)),
  now = () => Date.now(),
  backupDatabaseFn,
  computeExpectedCdnHashesFn,
  binaryExistsFn,
} = {}) {
  cdn = normalizeCdnPrefix(cdn);

  const state = {
    running: false,
    phase: 'idle',
    startedAt: null,
    finishedAt: null,
    previousSha: null,
    targetSha: null,
    backupPath: null,
    needsServiceRestart: false,
    restartScheduled: false,
    hotReloadedOnly: false,
    summary: '',
    error: null,
    errorCode: null,
    logs: [],
    check: null,
  };

  const appendLog = (line) => {
    const text = String(line ?? '').trimEnd();
    if (!text) return;
    const entry = `[${formatLogTime(new Date(now()))}] ${text}`;
    state.logs.push(entry);
    if (state.logs.length > MAX_LOG_LINES) {
      state.logs.splice(0, state.logs.length - MAX_LOG_LINES);
    }
  };

  const runGit = async (args, { timeoutMs = DEFAULT_GIT_TIMEOUT_MS, allowFailure = false, stream = false } = {}) => {
    const res = await execCommand('git', args, {
      cwd: root,
      timeoutMs,
      env: { ...process.env, GIT_TERMINAL_PROMPT: '0' },
      onLine: stream ? appendLog : undefined,
    });
    if (res.code !== 0 && !allowFailure) {
      const detail = (res.stderr || res.stdout || '').trim();
      throw new Error(`git ${args.join(' ')} failed (${res.code})${detail ? `: ${detail}` : ''}`);
    }
    return res;
  };

  const readCommitMeta = async (rev) => {
    const res = await runGit(['show', '-s', '--format=%H%x1f%h%x1f%cI%x1f%s', rev]);
    const [sha = '', shortSha = '', committedAt = '', subject = ''] = res.stdout.trim().split('\x1f');
    return { sha, shortSha, committedAt, subject };
  };

  let lastGithubFailure = null;

  const queryGithubHead = async (slug, branch, { bypassCache = false } = {}) => {
    const cacheKey = `${slug}@${branch}`;
    if (
      !bypassCache &&
      lastGithubFailure &&
      lastGithubFailure.key === cacheKey &&
      now() - lastGithubFailure.at < githubUnreachableCacheMs
    ) {
      return {
        ok: false,
        error: lastGithubFailure.error,
        cached: true,
      };
    }

    let apiError = '';
    let shouldFallbackLsRemote = typeof fetchImpl !== 'function';
    if (typeof fetchImpl === 'function') {
      try {
        const data = await fetchJsonWithTimeout(
          fetchImpl,
          `https://api.github.com/repos/${slug}/commits/${encodeURIComponent(branch)}`,
          {
            timeoutMs: githubTimeoutMs,
            headers: {
              Accept: 'application/vnd.github+json',
              'User-Agent': 'florrio-world-updater',
            },
          },
        );
        if (typeof data?.sha === 'string' && /^[0-9a-f]{40}$/i.test(data.sha)) {
          lastGithubFailure = null;
          return {
            ok: true,
            source: 'github-api',
            sha: data.sha.toLowerCase(),
            shortSha: data.sha.slice(0, 7).toLowerCase(),
            subject: String(data.commit?.message || '').split('\n')[0] || '',
            committedAt: String(data.commit?.committer?.date || data.commit?.author?.date || ''),
          };
        }
        apiError = 'invalid-github-response';
      } catch (error) {
        apiError = error instanceof Error ? error.message : String(error);
        // Only fall back to `git ls-remote` when GitHub API is reachable but rate-limited
        // (HTTP 403/429). Network errors/timeouts mean github.com is blocked or slow, where
        // a sequential `git ls-remote` would double the wait time.
        if (error?.status === 403 || error?.status === 429) {
          shouldFallbackLsRemote = true;
        }
      }
    }

    if (shouldFallbackLsRemote) {
      try {
        const ls = await runGit(
          ['ls-remote', `https://github.com/${slug}.git`, `refs/heads/${branch}`],
          { timeoutMs: githubTimeoutMs, allowFailure: true },
        );
        if (ls.code === 0) {
          const first = ls.stdout.trim().split(/\s+/)[0] || '';
          if (/^[0-9a-f]{40}$/i.test(first)) {
            lastGithubFailure = null;
            return {
              ok: true,
              source: 'github-ls-remote',
              sha: first.toLowerCase(),
              shortSha: first.slice(0, 7).toLowerCase(),
              subject: '',
              committedAt: '',
            };
          }
        }
        const errDetail = (ls.stderr || '').trim();
        apiError = apiError || errDetail || 'github-unreachable';
      } catch (error) {
        apiError = apiError || (error instanceof Error ? error.message : String(error));
      }
    }

    const finalError = apiError || 'github-unreachable';
    lastGithubFailure = { key: cacheKey, at: now(), error: finalError };
    return { ok: false, error: finalError };
  };

  const queryCdnManifest = async () => {
    if (!cdn) {
      return { configured: false, url: null, reachable: false, files: null, localJsHash: null };
    }
    if (typeof fetchImpl !== 'function') {
      return { configured: true, url: cdn, reachable: false, error: 'fetch-unavailable', files: null, localJsHash: null };
    }
    try {
      const manifestUrl = new URL(`cdn-manifest.json?_=${now()}`, cdn).href;
      const data = await fetchJsonWithTimeout(fetchImpl, manifestUrl, {
        timeoutMs: DEFAULT_FETCH_TIMEOUT_MS,
      });
      const files = new Map();
      if (Array.isArray(data?.files)) {
        for (const item of data.files) {
          if (typeof item?.path === 'string' && typeof item?.sha256 === 'string') {
            files.set(item.path, item.sha256.toLowerCase());
          }
        }
      }
      const localJs = files.get('local.js') || null;
      return {
        configured: true,
        url: cdn,
        reachable: true,
        fileCount: files.size,
        localJsHash: localJs ? localJs.slice(0, 12) : null,
        files,
      };
    } catch (error) {
      return {
        configured: true,
        url: cdn,
        reachable: false,
        error: error instanceof Error ? error.message : String(error),
        files: null,
        localJsHash: null,
      };
    }
  };

  const loadFreshAdaptClient = async () => {
    const adaptPath = path.join(root, 'tools/client/adapt.mjs');
    if (existsSync(adaptPath)) {
      const mod = await import(`${pathToFileURL(adaptPath).href}?t=${now()}`);
      if (typeof mod?.adaptClient === 'function') return mod.adaptClient;
    }
    return adaptClient;
  };

  const defaultComputeExpectedCdnHashes = async (changedFiles) => {
    const expected = new Map();
    const manifest = JSON.parse(await readFile(path.join(root, 'reference/client-manifest.json'), 'utf8'));
    const resources = await createResources(manifest);
    const freshAdaptClient = await loadFreshAdaptClient();
    const adapted = freshAdaptClient();
    const wanted = new Set();
    for (const file of changedFiles) {
      if (file.startsWith('web/')) wanted.add(file.slice('web/'.length));
      if (file.startsWith('client/')) {
        wanted.add('client.js');
        wanted.add('client.wasm');
      }
      if (file.startsWith('tools/client/') || file.startsWith('reference/') || file === 'data/client.json') {
        wanted.add('client.js');
        wanted.add('client.wasm');
        wanted.add('local.js');
      }
    }
    for (const [route, resource] of resources) {
      if (!isCdnResource(resource)) continue;
      const rel = route.slice(1);
      if (wanted.size > 0 && !wanted.has(rel)) continue;
      let body = await resourceBody(route, resource, adapted);
      if (route === '/manifest.json') {
        const app = JSON.parse(body);
        for (const icon of app.icons) icon.src = icon.src.replace(/^\//, './');
        body = Buffer.from(JSON.stringify(app, null, 2) + '\n');
      }
      expected.set(rel, createHash('sha256').update(body).digest('hex').toLowerCase());
    }
    return expected;
  };

  const defaultBackupDatabase = async () => {
    if (!database || !existsSync(database)) return null;
    const backupDir = path.join(path.dirname(database), 'backups');
    await mkdir(backupDir, { recursive: true });
    const filename = `guests-${formatStamp(new Date(now()))}.sqlite`;
    const targetPath = path.join(backupDir, filename);
    const pyScript = [
      'import sqlite3, sys',
      'src = sqlite3.connect(sys.argv[1])',
      'dst = sqlite3.connect(sys.argv[2])',
      'src.backup(dst)',
      'dst.close()',
      'src.close()',
    ].join('\n');
    const res = await execCommand('python3', ['-c', pyScript, database, targetPath], {
      cwd: root,
      timeoutMs: 120_000,
    });
    if (res.code !== 0) {
      throw new Error(`SQLite backup failed: ${(res.stderr || res.stdout || '').trim()}`);
    }
    // Prune older automatic backups, retaining the newest MAX_BACKUPS_TO_KEEP files.
    try {
      const entries = await readdir(backupDir);
      const candidates = [];
      for (const name of entries) {
        if (!/^guests-\d{8}-\d{6}\.sqlite$/.test(name)) continue;
        const full = path.join(backupDir, name);
        const st = await stat(full);
        candidates.push({ full, mtimeMs: st.mtimeMs, name });
      }
      candidates.sort((a, b) => b.name.localeCompare(a.name));
      for (const stale of candidates.slice(MAX_BACKUPS_TO_KEEP)) {
        await unlink(stale.full).catch(() => {});
      }
    } catch {}
    return targetPath;
  };

  const runBuild = async () => {
    const runLowPrio = async (cmd, args) => {
      if (platform === 'linux') {
        const probe = await execCommand('nice', ['-n', '10', 'ionice', '-c', '3', cmd, ...args], {
          cwd: root,
          timeoutMs: 600_000,
          onLine: appendLog,
        }).catch((err) => {
          if (err && err.code === 'ENOENT') return null;
          throw err;
        });
        if (probe !== null) return probe;
      }
      return execCommand(cmd, args, {
        cwd: root,
        timeoutMs: 600_000,
        onLine: appendLog,
      });
    };

    appendLog('校验协议规格 (protocol:check)...');
    const protoRes = await execCommand(process.execPath, ['tools/protocol/generate.mjs', '--check'], {
      cwd: root,
      timeoutMs: 60_000,
      onLine: appendLog,
    });
    if (protoRes.code !== 0) {
      throw new Error(`protocol:check failed (${protoRes.code}): ${(protoRes.stderr || protoRes.stdout || '').trim()}`);
    }

    appendLog('配置 CMake (Release, BUILD_TESTING=OFF)...');
    const cfgRes = await runLowPrio('cmake', [
      '-S',
      '.',
      '-B',
      'build/world/native',
      '-DCMAKE_BUILD_TYPE=Release',
      '-DBUILD_TESTING=OFF',
    ]);
    if (cfgRes.code !== 0) {
      throw new Error(`CMake configure failed (${cfgRes.code})`);
    }

    appendLog(`低优先级编译 world_host (--parallel ${parallelJobs})...`);
    const buildRes = await runLowPrio('cmake', [
      '--build',
      'build/world/native',
      '--target',
      'world_host',
      '--parallel',
      String(parallelJobs),
    ]);
    if (buildRes.code !== 0) {
      throw new Error(`world_host build failed (${buildRes.code})`);
    }
    appendLog('world_host 编译完成 ✓');
  };

  const waitForCdnSync = async (changedFiles) => {
    const computeFn = computeExpectedCdnHashesFn ?? defaultComputeExpectedCdnHashes;
    const expected = await computeFn(changedFiles);
    if (!expected || expected.size === 0) {
      appendLog('无需要核对的 CDN 静态资源。');
      return { synced: true, checked: 0 };
    }
    const deadline = now() + cdnWaitTimeoutMs;
    const started = now();
    let lastMissing = [...expected.keys()];
    appendLog(`开始核对 CDN 同步状态（共 ${expected.size} 个变更文件，最长等待 ${Math.round(cdnWaitTimeoutMs / 1000)}s）...`);
    while (true) {
      const live = await queryCdnManifest();
      if (live.reachable && live.files) {
        const mismatched = [];
        for (const [rel, wantHash] of expected) {
          const gotHash = live.files.get(rel);
          if (gotHash !== wantHash) mismatched.push(rel);
        }
        lastMissing = mismatched;
        if (mismatched.length === 0) {
          appendLog(`CDN 已同步全部 ${expected.size} 个最新资源 ✓`);
          return { synced: true, checked: expected.size };
        }
      }
      const elapsedSec = Math.round((now() - started) / 1000);
      if (now() >= deadline) {
        const preview = lastMissing.slice(0, 5).join(', ');
        const err = new Error(
          `CDN 同步等待超时 (${Math.round(cdnWaitTimeoutMs / 1000)}s)，尚未就绪: ${preview || 'cdn-manifest.json 不可达'}`,
        );
        err.errorCode = 'cdn-sync-timeout';
        throw err;
      }
      appendLog(
        `等待 Cloudflare Pages CDN 同步中... (${elapsedSec}s/${Math.round(cdnWaitTimeoutMs / 1000)}s, 未就绪: ${lastMissing.slice(0, 3).join(', ') || 'manifest 不可达'})`,
      );
      await sleep(cdnPollIntervalMs);
    }
  };

  const check = async ({ branch: requestedBranch, skipGithubCheck = false } = {}) => {
    let branch = requestedBranch || defaultBranch;
    if (!branch) {
      const br = await runGit(['rev-parse', '--abbrev-ref', 'HEAD']);
      branch = br.stdout.trim();
      if (!branch || branch === 'HEAD') branch = 'online';
    }
    const [remoteUrlRes, local, statusRes] = await Promise.all([
      runGit(['remote', 'get-url', remote], { allowFailure: true }),
      readCommitMeta('HEAD'),
      runGit(['status', '--porcelain', '--untracked-files=no']),
    ]);
    const remoteUrl = remoteUrlRes.code === 0 ? remoteUrlRes.stdout.trim() : '';
    const parsedRemote = parseRepoSlug(remoteUrl);
    const dirtyTrackedFiles = statusRes.stdout
      .split(/\r?\n/)
      .map((line) => line.trim())
      .filter(Boolean);

    // Run git fetch, GitHub mirror check, and CDN manifest probe in parallel so
    // network stalls never serialize behind each other.
    const upstreamSlug = githubRepo || parsedRemote.slug;
    const shouldQueryGithub =
      !skipGithubCheck &&
      !parsedRemote.isGithub &&
      Boolean((parsedRemote.isGitee || githubRepo) && upstreamSlug);
    const [, gh, cdnRaw] = await Promise.all([
      runGit(['fetch', '--no-tags', remote, branch], { timeoutMs: DEFAULT_GIT_TIMEOUT_MS }),
      shouldQueryGithub ? queryGithubHead(upstreamSlug, branch) : Promise.resolve(null),
      queryCdnManifest(),
    ]);

    const remoteRef = `${remote}/${branch}`;
    const [remoteCommit, countsRes] = await Promise.all([
      readCommitMeta(remoteRef),
      runGit(['rev-list', '--left-right', '--count', `HEAD...${remoteRef}`]),
    ]);
    const [aheadRaw = '0', behindRaw = '0'] = countsRes.stdout.trim().split(/\s+/);
    const aheadCount = Number.parseInt(aheadRaw, 10) || 0;
    const behindCount = Number.parseInt(behindRaw, 10) || 0;

    let incomingCommits = [];
    if (behindCount > 0) {
      const logRes = await runGit([
        'log',
        '--format=%H%x1f%h%x1f%cI%x1f%s',
        '-n',
        '20',
        `HEAD..${remoteRef}`,
      ]);
      incomingCommits = logRes.stdout
        .split(/\r?\n/)
        .filter(Boolean)
        .map((line) => {
          const [sha = '', shortSha = '', committedAt = '', subject = ''] = line.split('\x1f');
          return { sha, shortSha, committedAt, subject };
        });
    }

    let changedFiles = [];
    if (local.sha !== remoteCommit.sha) {
      const diffRes = await runGit(['diff', '--name-only', 'HEAD', remoteRef]);
      changedFiles = diffRes.stdout.split(/\r?\n/).map((s) => s.trim()).filter(Boolean);
    }
    const changes = classifyChangedFiles(changedFiles);

    let mirror;
    if (parsedRemote.isGithub) {
      mirror = {
        state: 'same-origin',
        remoteHost: parsedRemote.host,
        upstreamSlug,
        giteeSha: remoteCommit.sha,
        giteeShortSha: remoteCommit.shortSha,
        githubSha: remoteCommit.sha,
        githubShortSha: remoteCommit.shortSha,
        githubSubject: remoteCommit.subject,
        githubCommittedAt: remoteCommit.committedAt,
        message: '当前远程已是 GitHub，无需检查镜像同步',
      };
    } else if (skipGithubCheck && Boolean((parsedRemote.isGitee || githubRepo) && upstreamSlug)) {
      mirror = {
        state: 'skipped',
        remoteHost: parsedRemote.host || 'gitee.com',
        upstreamSlug,
        giteeSha: remoteCommit.sha,
        giteeShortSha: remoteCommit.shortSha,
        githubSha: null,
        githubShortSha: null,
        message: '已按选项跳过 GitHub 镜像核对（直接以 Gitee 为准）',
      };
    } else if (shouldQueryGithub && gh) {
      if (gh.ok) {
        const synced = gh.sha === remoteCommit.sha.toLowerCase();
        mirror = {
          state: synced ? 'synced' : 'lagging',
          remoteHost: parsedRemote.host || 'gitee.com',
          upstreamSlug,
          giteeSha: remoteCommit.sha,
          giteeShortSha: remoteCommit.shortSha,
          githubSha: gh.sha,
          githubShortSha: gh.shortSha,
          githubSubject: gh.subject,
          githubCommittedAt: gh.committedAt,
          message: synced
            ? `Gitee 已与 GitHub (${gh.shortSha}) 同步`
            : `Gitee (${remoteCommit.shortSha}) 落后于 GitHub (${gh.shortSha})，请等待镜像同步或在 Gitee 手动同步后再更新`,
        };
      } else {
        mirror = {
          state: 'unreachable',
          remoteHost: parsedRemote.host || 'gitee.com',
          upstreamSlug,
          giteeSha: remoteCommit.sha,
          giteeShortSha: remoteCommit.shortSha,
          githubSha: null,
          githubShortSha: null,
          error: gh.error,
          message: `暂时无法连接 GitHub 核对同步状态（${gh.error}），请确认 Gitee 最新提交 ${remoteCommit.shortSha} 是否为目标版本`,
        };
      }
    } else {
      mirror = {
        state: 'custom-remote',
        remoteHost: parsedRemote.host || 'local',
        upstreamSlug: '',
        giteeSha: remoteCommit.sha,
        giteeShortSha: remoteCommit.shortSha,
        githubSha: null,
        githubShortSha: null,
        message: '非 Gitee/GitHub 远程仓库，已跳过镜像同步对比',
      };
    }

    const cdnStatus = {
      configured: cdnRaw.configured,
      url: cdnRaw.url,
      reachable: cdnRaw.reachable,
      fileCount: cdnRaw.fileCount ?? 0,
      localJsHash: cdnRaw.localJsHash,
      error: cdnRaw.error ?? null,
    };

    const result = {
      checkedAt: new Date(now()).toISOString(),
      remote,
      remoteUrl,
      branch,
      local,
      remoteCommit,
      aheadCount,
      behindCount,
      diverged: aheadCount > 0,
      hasUpdate: behindCount > 0 || (aheadCount > 0 && local.sha !== remoteCommit.sha),
      upToDate: behindCount === 0 && aheadCount === 0,
      dirtyTrackedFiles,
      canFastForward: aheadCount === 0 && dirtyTrackedFiles.length === 0,
      incomingCommits,
      changes,
      mirror,
      cdn: cdnStatus,
    };
    state.check = result;
    return result;
  };

  const getState = () => ({
    ...state,
    logs: [...state.logs],
  });

  const executePipeline = async ({
    delaySeconds = 10,
    backupDatabase = true,
    resetHard = false,
    ignoreMirrorLag = false,
    skipCdnWait = false,
    forceRebuild = false,
    reason = '',
    branch,
    authHeader,
    actor = '',
  } = {}) => {
    try {
      state.phase = 'checking';
      appendLog(
        `正在从远程拉取最新提交并核对状态${actor ? `（操作人：${actor}）` : ''}...`,
      );
      const info = await check({ branch, skipGithubCheck: Boolean(ignoreMirrorLag) });
      appendLog(
        `本地 ${info.branch}@${info.local.shortSha} | 远程(${info.remote}) ${info.remoteCommit.shortSha} | 落后 ${info.behindCount} / 领先 ${info.aheadCount}`,
      );
      appendLog(`镜像同步检查：${info.mirror.message}`);

      if (info.mirror.state === 'lagging' && !ignoreMirrorLag) {
        const err = new Error(info.mirror.message);
        err.errorCode = 'gitee-not-synced';
        throw err;
      }

      if (info.upToDate && !forceRebuild) {
        state.phase = 'done';
        state.finishedAt = new Date(now()).toISOString();
        state.targetSha = info.local.sha;
        state.summary = `当前已是最新版本 (${info.local.shortSha})，无需更新。`;
        appendLog(state.summary);
        return getState();
      }

      if (!info.upToDate && !info.canFastForward && !resetHard) {
        const err = new Error(
          info.dirtyTrackedFiles.length > 0
            ? `工作区存在未提交修改（${info.dirtyTrackedFiles.length} 个文件），请清理或勾选「强制对齐远程」。`
            : `本地分支领先远程 ${info.aheadCount} 个提交（已分叉），请勾选「强制对齐远程」后再更新。`,
        );
        err.errorCode = 'git-diverged-or-dirty';
        throw err;
      }

      state.previousSha = info.local.sha;
      state.targetSha = info.remoteCommit.sha;

      const binExistsBeforePull = binaryExistsFn ? binaryExistsFn(nativeBinary) : existsSync(nativeBinary);
      const needsDatabaseBackup =
        info.changes.needsBuild ||
        forceRebuild ||
        !binExistsBeforePull ||
        info.changes.files.some((f) => f.startsWith('server/store/') || f.startsWith('data/'));
      if (backupDatabase && needsDatabaseBackup) {
        state.phase = 'backup';
        appendLog('正在执行 SQLite 在线备份...');
        const backupFn = backupDatabaseFn ?? defaultBackupDatabase;
        const backupPath = await backupFn();
        state.backupPath = backupPath;
        if (backupPath) appendLog(`数据库备份完成：${backupPath}`);
        else appendLog('未找到本地数据库文件，跳过备份。');
      } else if (backupDatabase) {
        appendLog('本次更新不涉及服务端 C++ 或数据库变更，跳过 SQLite 全量备份以加速更新。');
      }

      let effectiveChanges = info.changes;
      if (!info.upToDate) {
        state.phase = 'pulling';
        const remoteRef = `${info.remote}/${info.branch}`;
        if (resetHard) {
          appendLog(`执行 git reset --hard ${remoteRef}（回滚基准：${info.local.shortSha}）...`);
          await runGit(['reset', '--hard', remoteRef], { stream: true });
        } else {
          appendLog(`执行 git merge --ff-only ${remoteRef}...`);
          await runGit(['merge', '--ff-only', remoteRef], { stream: true });
        }
        const postHead = await readCommitMeta('HEAD');
        state.targetSha = postHead.sha;
        const diffRes = await runGit(['diff', '--name-only', info.local.sha, postHead.sha]);
        const actualFiles = diffRes.stdout.split(/\r?\n/).map((s) => s.trim()).filter(Boolean);
        effectiveChanges = classifyChangedFiles(actualFiles);
        appendLog(`代码已更新至 ${postHead.shortSha}（${postHead.subject}），共变动 ${actualFiles.length} 个文件。`);
      }

      const binExists = binaryExistsFn ? binaryExistsFn(nativeBinary) : existsSync(nativeBinary);
      const shouldBuild = effectiveChanges.needsBuild || forceRebuild || !binExists;
      if (shouldBuild) {
        state.phase = 'building';
        await runBuild();
      } else {
        appendLog('本次更新未改动服务端 C++ 代码，跳过 world_host 编译。');
      }

      if (cdn && (effectiveChanges.touchesCdn || forceRebuild) && !skipCdnWait) {
        state.phase = 'waiting_cdn';
        await waitForCdnSync(effectiveChanges.files);
      } else if (cdn && effectiveChanges.touchesCdn && skipCdnWait) {
        appendLog('已按选项跳过 Cloudflare Pages CDN 同步等待。');
      }

      const shortTarget = (state.targetSha || info.remoteCommit.sha).slice(0, 7);
      state.needsServiceRestart = effectiveChanges.touchesNodeHost;

      if (allowHotReloadWithoutRestart && !shouldBuild && !effectiveChanges.touchesNodeHost) {
        state.phase = 'reloading';
        appendLog('仅前端资源变更，正在热重载客户端资源与版本哈希（无需重启游戏服）...');
        const nextVersion = reloadAssets ? await reloadAssets() : '';
        state.hotReloadedOnly = true;
        state.phase = 'done';
        state.finishedAt = new Date(now()).toISOString();
        state.summary =
          `前端资源热更新完成（${shortTarget}` +
          `${nextVersion ? `，clientVersion=${nextVersion}` : ''}），在线玩家将自动刷新页面，无需重启游戏服。`;
        appendLog(state.summary);
        return getState();
      }

      state.phase = 'restarting';
      const customReason = typeof reason === 'string' ? reason.trim().slice(0, 160) : '';
      const restartReason = customReason || `版本更新 ${shortTarget}`;
      if (typeof triggerScheduledRestart === 'function') {
        appendLog(`正在向游戏服发起 ${delaySeconds} 秒优雅重启倒计时（${restartReason}）...`);
        await triggerScheduledRestart({ delaySeconds, reason: restartReason, authHeader });
        state.restartScheduled = true;
      }
      state.phase = 'done';
      state.finishedAt = new Date(now()).toISOString();
      state.summary = effectiveChanges.touchesNodeHost
        ? `更新编译已完成（${shortTarget}），已发起 ${delaySeconds} 秒优雅重启倒计时。注意：本次改动了 Node 外层脚本 (tools/client/)，如需使外层代码生效请在空闲时执行一次 systemctl restart florrio.service。`
        : `更新已完成（${shortTarget}），已发起 ${delaySeconds} 秒优雅重启倒计时，重启后新版服务端与前端将自动生效。`;
      appendLog(state.summary);
      return getState();
    } catch (error) {
      state.phase = 'error';
      state.error = error instanceof Error ? error.message : String(error);
      state.errorCode = error?.errorCode || 'update-failed';
      state.finishedAt = new Date(now()).toISOString();
      state.summary = `更新中止：${state.error}`;
      appendLog(`ERROR: ${state.error}`);
      return getState();
    } finally {
      state.running = false;
    }
  };

  let activePromise = null;

  const start = (options = {}) => {
    if (state.running) {
      const err = new Error('已有更新任务正在进行中');
      err.errorCode = 'update-in-progress';
      throw err;
    }
    const delaySeconds = options.delaySeconds ?? 10;
    if (!Number.isInteger(delaySeconds) || delaySeconds < 0 || delaySeconds > 300) {
      const err = new Error('倒计时须为 0 至 300 之间的整数秒');
      err.errorCode = 'invalid-delay';
      throw err;
    }
    state.running = true;
    state.phase = 'checking';
    state.startedAt = new Date(now()).toISOString();
    state.finishedAt = null;
    state.previousSha = null;
    state.targetSha = null;
    state.backupPath = null;
    state.needsServiceRestart = false;
    state.restartScheduled = false;
    state.hotReloadedOnly = false;
    state.summary = '正在准备更新...';
    state.error = null;
    state.errorCode = null;
    state.logs = [];

    activePromise = executePipeline({ ...options, delaySeconds });
    return { started: true, state: getState(), promise: activePromise };
  };

  return {
    check,
    start,
    getState,
    waitForCompletion: () => activePromise,
  };
}

if (process.argv[1] && path.resolve(process.argv[1]) === fileURLToPath(import.meta.url)) {
  const { values } = parseArgs({
    options: {
      check: { type: 'boolean', default: false },
      reset: { type: 'boolean', default: false },
      'ignore-mirror-lag': { type: 'boolean', default: false },
      'skip-cdn-wait': { type: 'boolean', default: false },
      'no-backup': { type: 'boolean', default: false },
      'force-rebuild': { type: 'boolean', default: false },
      'no-restart': { type: 'boolean', default: false },
      branch: { type: 'string' },
      cdn: { type: 'string' },
      service: { type: 'string', default: 'florrio.service' },
      parallel: { type: 'string', default: '4' },
    },
  });
  const parallel = Number.parseInt(values.parallel, 10);
  const updater = createUpdater({
    cdn: values.cdn ?? process.env.WORLD_CDN,
    parallelJobs: Number.isInteger(parallel) && parallel >= 1 && parallel <= 16 ? parallel : 4,
    allowHotReloadWithoutRestart: false,
    reloadAssets: async () => '',
    triggerScheduledRestart: values['no-restart']
      ? undefined
      : async () => {
          if (process.platform !== 'linux') {
            console.log('Non-Linux platform: skipping systemctl restart.');
            return;
          }
          console.log(`Restarting systemd service ${values.service}...`);
          const res = await defaultExecCommand('systemctl', ['restart', values.service], {
            cwd: defaultRoot,
            timeoutMs: 30_000,
            onLine: (line) => console.log(line),
          });
          if (res.code !== 0) {
            throw new Error(`systemctl restart ${values.service} failed (${res.code})`);
          }
        },
  });

  if (values.check) {
    const info = await updater.check({ branch: values.branch });
    console.log(JSON.stringify(info, null, 2));
    if (info.mirror.state === 'lagging') process.exitCode = 2;
  } else {
    let printed = 0;
    const drainLogs = () => {
      const logs = updater.getState().logs;
      while (printed < logs.length) {
        console.log(logs[printed]);
        printed += 1;
      }
    };
    const timer = setInterval(drainLogs, 250);
    try {
      const { promise } = updater.start({
        delaySeconds: 0,
        backupDatabase: !values['no-backup'],
        resetHard: values.reset,
        ignoreMirrorLag: values['ignore-mirror-lag'],
        skipCdnWait: values['skip-cdn-wait'],
        forceRebuild: values['force-rebuild'],
        branch: values.branch,
        actor: 'cli',
      });
      const finalState = await promise;
      drainLogs();
      if (finalState.phase === 'error') {
        process.exitCode = 1;
      }
    } finally {
      clearInterval(timer);
    }
  }
}
