import assert from 'node:assert/strict';
import test from 'node:test';
import { classifyChangedFiles, createUpdater, parseRepoSlug } from '../tools/client/updater.mjs';

test('parseRepoSlug handles Gitee, GitHub, SSH, HTTPS and custom URLs', () => {
  assert.deepEqual(parseRepoSlug('https://gitee.com/xcx0902/florrio-world.git'), {
    host: 'gitee.com',
    owner: 'xcx0902',
    repo: 'florrio-world',
    slug: 'xcx0902/florrio-world',
    isGitee: true,
    isGithub: false,
  });
  assert.deepEqual(parseRepoSlug('git@github.com:xcx0902/florrio-world.git'), {
    host: 'github.com',
    owner: 'xcx0902',
    repo: 'florrio-world',
    slug: 'xcx0902/florrio-world',
    isGitee: false,
    isGithub: true,
  });
  assert.deepEqual(parseRepoSlug('/srv/repos/local-mirror.git'), {
    host: '',
    owner: '',
    repo: '',
    slug: '',
    isGitee: false,
    isGithub: false,
  });
});

test('classifyChangedFiles accurately distinguishes C++, pure frontend/CDN, and Node host edits', () => {
  const webOnly = classifyChangedFiles(['web/local.js', 'web/admin.css']);
  assert.equal(webOnly.needsBuild, false);
  assert.equal(webOnly.touchesClientAssets, true);
  assert.equal(webOnly.touchesCdn, true);
  assert.equal(webOnly.touchesNodeHost, false);
  assert.equal(webOnly.needsRestart, false);

  const serverAndWeb = classifyChangedFiles(['server/app/requests.cpp', 'web/local.js']);
  assert.equal(serverAndWeb.needsBuild, true);
  assert.equal(serverAndWeb.touchesCdn, true);
  assert.equal(serverAndWeb.touchesNodeHost, false);
  assert.equal(serverAndWeb.needsRestart, true);

  const nodeHost = classifyChangedFiles(['tools/client/serve.mjs']);
  assert.equal(nodeHost.needsBuild, false);
  assert.equal(nodeHost.touchesNodeHost, true);
  assert.equal(nodeHost.needsRestart, true);
});

function createMockGitEnv({
  remoteUrl = 'https://gitee.com/xcx0902/florrio-world',
  branch = 'online',
  localSha = '1111111111111111111111111111111111111111',
  remoteSha = '2222222222222222222222222222222222222222',
  aheadCount = 0,
  behindCount = 2,
  dirtyFiles = [],
  changedFiles = ['server/app/requests.cpp', 'web/local.js'],
  buildExitCode = 0,
}) {
  let headSha = localSha;
  const commands = [];
  const execCommand = async (cmd, args) => {
    commands.push([cmd, ...args]);
    if (cmd === 'git') {
      if (args[0] === 'rev-parse') return { code: 0, stdout: `${branch}\n`, stderr: '' };
      if (args[0] === 'remote' && args[1] === 'get-url') return { code: 0, stdout: `${remoteUrl}\n`, stderr: '' };
      if (args[0] === 'status') return { code: 0, stdout: dirtyFiles.join('\n'), stderr: '' };
      if (args[0] === 'fetch') return { code: 0, stdout: '', stderr: '' };
      if (args[0] === 'show') {
        const rev = args.at(-1);
        const sha = rev === 'HEAD' ? headSha : remoteSha;
        const subj = sha === remoteSha ? 'Merge PR #79' : 'Previous release';
        return { code: 0, stdout: `${sha}\x1f${sha.slice(0, 7)}\x1f2026-12-31T08:00:00Z\x1f${subj}\n`, stderr: '' };
      }
      if (args[0] === 'rev-list') {
        return { code: 0, stdout: headSha === remoteSha ? '0\t0\n' : `${aheadCount}\t${behindCount}\n`, stderr: '' };
      }
      if (args[0] === 'log') {
        return {
          code: 0,
          stdout: `${remoteSha}\x1f${remoteSha.slice(0, 7)}\x1f2026-12-31T08:00:00Z\x1fMerge PR #79\n`,
          stderr: '',
        };
      }
      if (args[0] === 'diff') {
        return { code: 0, stdout: changedFiles.join('\n') + '\n', stderr: '' };
      }
      if (args[0] === 'merge' || args[0] === 'reset') {
        headSha = remoteSha;
        return { code: 0, stdout: `HEAD is now at ${remoteSha.slice(0, 7)}\n`, stderr: '' };
      }
      if (args[0] === 'ls-remote') return { code: 1, stdout: '', stderr: 'offline' };
    }
    if (cmd === process.execPath && args[0] === 'tools/protocol/generate.mjs') {
      return { code: 0, stdout: 'Verified\n', stderr: '' };
    }
    if (cmd === 'nice' || cmd === 'cmake') {
      return { code: buildExitCode, stdout: buildExitCode === 0 ? '[100%] Built target world_host\n' : '', stderr: buildExitCode === 0 ? '' : 'compile error\n' };
    }
    return { code: 0, stdout: '', stderr: '' };
  };
  return { execCommand, commands, getHead: () => headSha };
}

test('updater blocks when Gitee lags behind GitHub unless ignoreMirrorLag is explicitly set', async () => {
  const giteeSha = '2222222222222222222222222222222222222222';
  const githubSha = '3333333333333333333333333333333333333333';
  const env = createMockGitEnv({ remoteSha: giteeSha });
  const updater = createUpdater({
    execCommand: env.execCommand,
    fetchImpl: async (url) => {
      if (url.includes('api.github.com')) {
        return {
          ok: true,
          status: 200,
          json: async () => ({ sha: githubSha, commit: { message: 'Latest on GitHub' } }),
        };
      }
      return { ok: false, status: 404, json: async () => ({}) };
    },
    backupDatabaseFn: async () => '/tmp/backup.sqlite',
    binaryExistsFn: () => true,
  });

  const chk = await updater.check();
  assert.equal(chk.mirror.state, 'lagging');
  assert.equal(chk.mirror.githubSha, githubSha);
  assert.equal(chk.mirror.giteeSha, giteeSha);

  const run1 = updater.start({ delaySeconds: 10 });
  const res1 = await run1.promise;
  assert.equal(res1.phase, 'error');
  assert.equal(res1.errorCode, 'gitee-not-synced');
  assert.equal(env.getHead(), '1111111111111111111111111111111111111111', 'Must not pull when Gitee lags');
});

test('updater runs full synced pipeline: backup -> pull -> build -> CDN poll -> scheduled restart', async () => {
  const targetSha = '2222222222222222222222222222222222222222';
  const newLocalHash = 'a'.repeat(64);
  let cdnPolls = 0;
  let restartedWith = null;
  let backupCalled = 0;
  const env = createMockGitEnv({
    remoteSha: targetSha,
    changedFiles: ['server/app/requests.cpp', 'web/local.js'],
  });

  const updater = createUpdater({
    cdn: 'https://florrio-cdn.pages.dev/',
    platform: 'linux',
    cdnWaitTimeoutMs: 5000,
    cdnPollIntervalMs: 10,
    sleep: async () => {},
    execCommand: env.execCommand,
    backupDatabaseFn: async () => {
      backupCalled += 1;
      return '/root/florrio/data/local/backups/guests-20261231-154000.sqlite';
    },
    binaryExistsFn: () => true,
    computeExpectedCdnHashesFn: async () => new Map([['local.js', newLocalHash]]),
    fetchImpl: async (url) => {
      if (url.includes('api.github.com')) {
        return {
          ok: true,
          status: 200,
          json: async () => ({ sha: targetSha, commit: { message: 'Merge PR #79' } }),
        };
      }
      if (url.includes('cdn-manifest.json')) {
        cdnPolls += 1;
        // Simulate CDN taking 2 polls after check() before publishing the new local.js hash.
        const hash = cdnPolls >= 3 ? newLocalHash : '0'.repeat(64);
        return {
          ok: true,
          status: 200,
          json: async () => ({ files: [{ path: 'local.js', sha256: hash }] }),
        };
      }
      return { ok: false, status: 404, json: async () => ({}) };
    },
    triggerScheduledRestart: async (opts) => {
      restartedWith = opts;
    },
  });

  const { promise } = updater.start({ delaySeconds: 15, backupDatabase: true, authHeader: 'Bearer tok' });
  const final = await promise;
  assert.equal(final.phase, 'done');
  assert.equal(final.restartScheduled, true);
  assert.equal(final.hotReloadedOnly, false);
  assert.equal(final.needsServiceRestart, false);
  assert.equal(backupCalled, 1);
  assert.ok(cdnPolls >= 3, `Expected CDN manifest polling until hash matched, got ${cdnPolls}`);
  assert.deepEqual(restartedWith, { delaySeconds: 15, reason: '版本更新 2222222', authHeader: 'Bearer tok' });
  assert.ok(
    env.commands.some((c) => c[0] === 'nice' && c.includes('--target') && c.includes('world_host')),
    'Expected low-priority nice/ionice cmake build on Linux',
  );
});

test('pure frontend update skips C++ compile and DB backup, waits CDN, and hot-reloads with zero server restart', async () => {
  const targetSha = '4444444444444444444444444444444444444444';
  const newHash = 'b'.repeat(64);
  let reloaded = 0;
  let restarted = 0;
  let backupCalled = 0;
  const env = createMockGitEnv({
    remoteSha: targetSha,
    changedFiles: ['web/local.js', 'web/admin.css'],
  });

  const updater = createUpdater({
    cdn: 'https://florrio-cdn.pages.dev/',
    cdnPollIntervalMs: 5,
    sleep: async () => {},
    execCommand: env.execCommand,
    backupDatabaseFn: async () => {
      backupCalled += 1;
      return '/tmp/should-not-run.sqlite';
    },
    binaryExistsFn: () => true,
    computeExpectedCdnHashesFn: async () => new Map([['local.js', newHash]]),
    fetchImpl: async (url) => {
      if (url.includes('api.github.com')) {
        return { ok: true, status: 200, json: async () => ({ sha: targetSha, commit: { message: 'Web fix' } }) };
      }
      return { ok: true, status: 200, json: async () => ({ files: [{ path: 'local.js', sha256: newHash }] }) };
    },
    reloadAssets: async () => {
      reloaded += 1;
      return 'newver1234567890';
    },
    triggerScheduledRestart: async () => {
      restarted += 1;
    },
  });

  const { promise } = updater.start({ delaySeconds: 10, backupDatabase: true });
  const final = await promise;
  assert.equal(final.phase, 'done');
  assert.equal(final.hotReloadedOnly, true);
  assert.equal(final.restartScheduled, false);
  assert.equal(backupCalled, 0, 'Pure frontend update must skip 900MB SQLite backup');
  assert.equal(reloaded, 1);
  assert.equal(restarted, 0);
  assert.equal(
    env.commands.some((c) => c.includes('cmake')),
    false,
    'Pure web update must skip cmake build',
  );
});

test('updater refuses diverged repo without resetHard, aborts cleanly on build error, and flags Node host edits', async () => {
  const targetSha = '5555555555555555555555555555555555555555';
  // 1. Diverged without resetHard -> blocked.
  const divergedEnv = createMockGitEnv({ remoteSha: targetSha, aheadCount: 1, behindCount: 2 });
  const u1 = createUpdater({
    execCommand: divergedEnv.execCommand,
    fetchImpl: async () => ({ ok: true, status: 200, json: async () => ({ sha: targetSha, commit: { message: 'ok' } }) }),
    binaryExistsFn: () => true,
  });
  const r1 = await u1.start({ resetHard: false }).promise;
  assert.equal(r1.phase, 'error');
  assert.equal(r1.errorCode, 'git-diverged-or-dirty');

  // 2. Build failure -> never calls triggerScheduledRestart.
  let restartCalled = false;
  const failBuildEnv = createMockGitEnv({
    remoteSha: targetSha,
    changedFiles: ['server/app/requests.cpp'],
    buildExitCode: 2,
  });
  const u2 = createUpdater({
    execCommand: failBuildEnv.execCommand,
    fetchImpl: async () => ({ ok: true, status: 200, json: async () => ({ sha: targetSha, commit: { message: 'ok' } }) }),
    backupDatabaseFn: async () => null,
    binaryExistsFn: () => true,
    triggerScheduledRestart: async () => {
      restartCalled = true;
    },
  });
  const r2 = await u2.start({ backupDatabase: false }).promise;
  assert.equal(r2.phase, 'error');
  assert.equal(restartCalled, false);

  // 3. tools/client/ edited -> flags needsServiceRestart while still scheduling graceful restart.
  const nodeEnv = createMockGitEnv({
    remoteSha: targetSha,
    aheadCount: 1,
    behindCount: 1,
    changedFiles: ['tools/client/serve.mjs'],
  });
  const u3 = createUpdater({
    execCommand: nodeEnv.execCommand,
    fetchImpl: async () => ({ ok: true, status: 200, json: async () => ({ sha: targetSha, commit: { message: 'ok' } }) }),
    backupDatabaseFn: async () => null,
    binaryExistsFn: () => true,
    triggerScheduledRestart: async () => {
      restartCalled = true;
    },
  });
  const r3 = await u3.start({ resetHard: true, backupDatabase: false }).promise;
  assert.equal(r3.phase, 'done');
  assert.equal(r3.needsServiceRestart, true);
  assert.equal(r3.restartScheduled, true);
  assert.equal(restartCalled, true);
});

test('updater dynamically reloads updated tools/client/adapt.mjs when computing expected CDN client.js hash', async () => {
  const { mkdtempSync, mkdirSync, writeFileSync, rmSync } = await import('node:fs');
  const { tmpdir } = await import('node:os');
  const { createHash } = await import('node:crypto');
  const path = await import('node:path');
  const tmpRoot = mkdtempSync(path.join(tmpdir(), 'florrio-updater-adapt-'));
  try {
    mkdirSync(path.join(tmpRoot, 'tools/client'), { recursive: true });
    mkdirSync(path.join(tmpRoot, 'reference'), { recursive: true });
    mkdirSync(path.join(tmpRoot, 'web'), { recursive: true });
    // Minimal manifest referencing nothing extra; resources.mjs adds /client.js & /local.js.
    const realManifest = await import('node:fs/promises').then((fs) =>
      fs.readFile(path.join(process.cwd(), 'reference/client-manifest.json'), 'utf8'),
    );
    writeFileSync(path.join(tmpRoot, 'reference/client-manifest.json'), realManifest);
    const updatedClientSource = '// freshly pulled adapted client.js v2\n';
    const updatedClientWasm = Buffer.from([0x00, 0x61, 0x73, 0x6d, 0x01, 0x00, 0x00, 0x00]);
    const expectedClientHash = createHash('sha256').update(updatedClientSource).digest('hex');
    const expectedWasmHash = createHash('sha256').update(updatedClientWasm).digest('hex');
    const adaptFile = path.join(tmpRoot, 'tools/client/adapt.mjs');
    writeFileSync(
      adaptFile,
      `export function adaptClient() { return { source: ${JSON.stringify(updatedClientSource)}, wasm: Buffer.from(${JSON.stringify([...updatedClientWasm])}) }; }\n`,
    );

    const targetSha = '6666666666666666666666666666666666666666';
    const env = createMockGitEnv({
      remoteSha: targetSha,
      changedFiles: ['tools/client/adapt.mjs'],
    });
    const updater = createUpdater({
      root: tmpRoot,
      cdn: 'https://florrio-cdn.pages.dev/',
      cdnWaitTimeoutMs: 2000,
      cdnPollIntervalMs: 5,
      sleep: async () => {},
      execCommand: env.execCommand,
      binaryExistsFn: () => true,
      fetchImpl: async (url) => {
        if (url.includes('api.github.com')) {
          return { ok: true, status: 200, json: async () => ({ sha: targetSha, commit: { message: 'Update adapt.mjs' } }) };
        }
        // Return the dynamically-reloaded client.js + client.wasm hashes + current real local.js hash.
        const localBody = await import('node:fs/promises').then((fs) =>
          fs.readFile(path.join(process.cwd(), 'web/local.js')),
        );
        const localHash = createHash('sha256').update(localBody).digest('hex');
        return {
          ok: true,
          status: 200,
          json: async () => ({
            files: [
              { path: 'client.js', sha256: expectedClientHash },
              { path: 'client.wasm', sha256: expectedWasmHash },
              { path: 'local.js', sha256: localHash },
            ],
          }),
        };
      },
      triggerScheduledRestart: async () => {},
    });

    const final = await updater.start({ delaySeconds: 5, backupDatabase: true }).promise;
    assert.equal(final.phase, 'done', `Expected done, got error: ${final.error}`);
    assert.equal(final.needsServiceRestart, true);
  } finally {
    rmSync(tmpRoot, { recursive: true, force: true });
  }
});

test('updater avoids sequential GitHub timeout stalls, caches unreachable status, and skips GitHub when ignoreMirrorLag is set', async () => {
  const targetSha = '7777777777777777777777777777777777777777';
  let githubCalls = 0;
  let lsRemoteCalls = 0;
  let fetchStartedBeforeGithubSettled = false;
  let githubPending = false;
  let fakeNow = 1_000_000;

  const baseEnv = createMockGitEnv({
    remoteSha: targetSha,
    changedFiles: ['web/local.js'],
  });
  const execCommand = async (cmd, args) => {
    if (cmd === 'git' && args[0] === 'ls-remote') {
      lsRemoteCalls += 1;
      return { code: 1, stdout: '', stderr: 'should-not-run' };
    }
    if (cmd === 'git' && args[0] === 'fetch') {
      await new Promise((r) => setTimeout(r, 15));
      if (githubPending) fetchStartedBeforeGithubSettled = true;
    }
    return baseEnv.execCommand(cmd, args);
  };

  const updater = createUpdater({
    execCommand,
    githubTimeoutMs: 80,
    githubUnreachableCacheMs: 60_000,
    now: () => fakeNow,
    binaryExistsFn: () => true,
    reloadAssets: async () => 'ver-fast',
    fetchImpl: async (url, init) => {
      if (url.includes('api.github.com')) {
        githubCalls += 1;
        githubPending = true;
        try {
          await new Promise((_, reject) => {
            init?.signal?.addEventListener('abort', () => reject(new Error('aborted')), { once: true });
          });
        } finally {
          githubPending = false;
        }
      }
      return { ok: false, status: 404, json: async () => ({}) };
    },
  });

  // 1. Cold check: GitHub times out quickly without falling back to a second sequential git ls-remote,
  //    and git fetch runs concurrently with the GitHub probe.
  const chk1 = await updater.check();
  assert.equal(chk1.mirror.state, 'unreachable');
  assert.equal(githubCalls, 1);
  assert.equal(lsRemoteCalls, 0, 'Timeout/network error must not trigger sequential git ls-remote');
  assert.equal(fetchStartedBeforeGithubSettled, true, 'git fetch must run in parallel with GitHub probe');

  // 2. Follow-up check/start within cache TTL reuses negative cache (0 extra GitHub probes).
  fakeNow += 5_000;
  const chk2 = await updater.check();
  assert.equal(chk2.mirror.state, 'unreachable');
  assert.equal(githubCalls, 1, 'Cached GitHub unreachability must skip duplicate network timeout');

  // 3. After cache expires, starting with ignoreMirrorLag skips GitHub completely.
  fakeNow += 120_000;
  const run = await updater.start({ ignoreMirrorLag: true, backupDatabase: false }).promise;
  assert.equal(run.phase, 'done');
  assert.equal(run.check.mirror.state, 'skipped');
  assert.equal(githubCalls, 1, 'ignoreMirrorLag must skip GitHub probe completely');
});
