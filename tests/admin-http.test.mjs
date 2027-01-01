import assert from 'node:assert/strict';
import { readFileSync } from 'node:fs';
import test from 'node:test';
import path from 'node:path';
import { createHash } from 'node:crypto';
import { execFileSync } from 'node:child_process';
import { mkdtemp, rm } from 'node:fs/promises';
import { tmpdir } from 'node:os';
import { setTimeout as delay } from 'node:timers/promises';
import { startWorldHost } from '../tools/client/serve.mjs';
import { accountFixture } from './account-fixture.mjs';

const defaultCatalog = JSON.parse(readFileSync(
  new URL('../data/catalog/catalog.json', import.meta.url), 'utf8',
));

function sql(database, query, values = []) {
  return JSON.parse(
    execFileSync(
      'python3',
      [
        '-c',
        'import sqlite3,json,sys\n' +
          'with sqlite3.connect(sys.argv[1]) as db:\n' +
          ' result=db.execute(sys.argv[2],json.loads(sys.argv[3]))\n' +
          ' print(json.dumps(result.fetchall()))\n',
        database,
        query,
        JSON.stringify(values),
      ],
      { encoding: 'utf8' },
    ),
  );
}

test(
  'admin HTTP authorization, profile edits, starter grants, guest policy and drop multiplier',
  { timeout: 60000 },
  async () => {
    const directory = await mkdtemp(path.join(tmpdir(), 'world-admin-http-'));
    const database = path.join(directory, 'accounts.sqlite');
    let host;
    let admin;
    const request = (route, { method = 'GET', body, token = admin?.token, headers = {} } = {}) =>
      fetch(host.url + 'world/admin/' + route, {
        method,
        headers: {
          'Content-Type': 'application/json',
          ...(token ? { Authorization: 'Bearer ' + token } : {}),
          ...headers,
        },
        body:
          body === undefined ? undefined : typeof body === 'string' ? body : JSON.stringify(body),
      });
    const register = (username) => accountFixture(database, username, 'test-password', 320);
    const profile = async (id) => {
      const response = await request('users/' + id);
      assert.equal(response.status, 200);
      return response.json();
    };
    try {
      host = await startWorldHost({ database, levelCap: 320 });
      const policy = async () => {
        const response = await fetch(host.url + 'world/accounts/policy');
        assert.equal(response.status, 200);
        assert.equal(response.headers.get('cache-control'), 'no-store');
        return response.json();
      };
      const progression = { levelCap: 320, tpMultiplier: 1 };
      assert.deepEqual(await policy(), { ...progression, allowGuests: true, cancelMarkConfinement: false, catalog: defaultCatalog });
      for (const route of [
        'admin', 'admin/', 'admin.html', 'admin.js', 'admin.css',
        'unique', 'unique/', 'unique.html', 'unique.js', 'unique.css',
        'mobs', 'mobs/', 'mobs.html', 'mobs.js', 'mobs.css', 'world-map.js',
      ]) {
        const response = await fetch(host.url + route);
        assert.equal(response.status, 200);
        if (response.headers.get('content-type')?.startsWith('text/html')) {
          assert.equal(response.headers.get('cache-control'), 'no-store, no-cache, must-revalidate');
        } else {
          assert.equal(response.headers.get('cache-control'), 'no-store');
        }
        assert.equal(response.headers.get('referrer-policy'), 'no-referrer');
      }
      admin = await register('AdminUser');
      const player = await register('PlayerUser');
      const id = createHash('sha256')
        .update('passkey-user/1:' + player.token)
        .digest('hex');
      const adminId = createHash('sha256')
        .update('passkey-user/1:' + admin.token)
        .digest('hex');
      for (const route of [
        'users',
        'catalog',
        'starter-grant',
        'settings',
        'maps',
        'maps/garden',
        'performance',
        'performance?fresh=1',
        'users/' + id,
      ]) {
        assert.equal((await request(route, { token: '' })).status, 401);
        assert.equal((await request(route, { token: 'a'.repeat(64) })).status, 401);
        assert.equal((await request(route)).status, 403);
      }
      assert.equal((await request('starter-grant', { method: 'PUT', body: {} })).status, 403);
      assert.equal((await request('spawn', { method: 'POST', body: {} })).status, 403);
      assert.equal((await request('shop', { method: 'GET' })).status, 403);
      assert.equal((await request('shop', { method: 'PUT', body: {} })).status, 403);
      assert.equal((await request('shop/pricing', { method: 'PUT', body: {} })).status, 403);
      assert.equal((await request('shop/refresh', { method: 'POST', body: {} })).status, 403);
      assert.equal((await request('shop/refresh', { method: 'POST', body: {}, token: '' })).status, 401);
      assert.equal(
        (await request('settings', { method: 'PUT', body: { version: '0', allowGuests: false } }))
          .status,
        403,
      );
      const notice = { message: '全局通知\nAdmin announcement', color: '#12AbEf' };
      for (const [token, status] of [
        ['', 401],
        ['a'.repeat(64), 401],
        [admin.token, 403],
      ]) {
        assert.equal(
          (await request('notices', { method: 'POST', body: notice, token })).status,
          status,
        );
      }
      sql(database, 'UPDATE guests SET is_admin=1 WHERE token=?', [admin.token]);
      for (const [body, expectedLines] of [
        [notice, 2],
        [{ ...notice, message: 'a'.repeat(512), color: '#000000' }, 12],
      ]) {
        const response = await request('notices', { method: 'POST', body });
        assert.equal(response.status, 200);
        assert.deepEqual(await response.json(), { recipients: 0, lines: expectedLines });
        assert.equal(response.headers.get('cache-control'), 'no-store');
      }
      for (const body of [
        '{',
        {},
        { message: 'missing color' },
        { color: '#ffffff' },
        { ...notice, message: '' },
        { ...notice, message: ' \n ' },
        { ...notice, message: 'a'.repeat(2049) },
        { ...notice, message: '中'.repeat(683) },
        { ...notice, message: 'before\0after' },
        { ...notice, message: 'before\u001bafter' },
        { ...notice, message: '\ud800' },
        { ...notice, message: 42 },
        { ...notice, color: '#12345g' },
        { ...notice, color: '#fff' },
        { ...notice, color: '123456' },
        { ...notice, color: '#1234567' },
        { ...notice, color: [18, 171, 239] },
      ]) {
        assert.equal((await request('notices', { method: 'POST', body })).status, 400);
      }
      assert.equal(
        (
          await request('notices', {
            method: 'POST',
            headers: { 'Content-Type': 'text/plain' },
            body: notice,
          })
        ).status,
        415,
      );
      assert.equal((await request('settings', { method: 'POST', body: {} })).status, 405);
      const initialSettings = await (await request('settings')).json();
      assert.deepEqual(initialSettings, {
        version: '0',
        allowGuests: true,
        cancelMarkConfinement: false,
        baseDropMultiplier: 1,
        superSpawnCooldownSeconds: 900,
        superSpawnCooldowns: [],
        areaPerMob: 1000000,
        areaPerMobOverrides: [
          { map: 'garden', areaPerMob: 1100000 },
          { map: 'jungle', areaPerMob: 1050000 },
          { map: 'pyramid', areaPerMob: 700000 },
        ],
        areaPerMobMaps: [
          'ant_hell', 'crystal_room', 'desert', 'factory', 'garden', 'hel', 'jungle',
          'ocean', 'pyramid', 'sewers', 'training_grounds',
        ],
        squadLevelLimit: 20,
        initialLevel: 0,
        dailyLoginStars: 0,
        shopRarityCounts: [2, 3, 3, 2],
        shopRefreshSeconds: 72000,
        forgeMinSeconds: 3600,
        forgeMaxSeconds: 1209600,
        uniqueFixedCooldowns: [],
        levelCap: 320,
        tpMultiplier: 1,
        maxLevelCap: 320,
        gameplayTuning: {
          crownSummonRarity: 6,
          playerRestitution: 0.2,
          playerBaseKick: 60,
          playerPlayerKick: 0,
          petalAttractionScale: 1,
          petalMaxAttractionFactor: 7.5,
          petalMassMultiplier: 3,
          moonMassMultiplier: 16,
          heavyMassMultiplier: 12,
          mobMassMultiplier: 1.5,
          moundChargeSeconds: 1,
          lootRecipientScale: 1,
          lootDamageThresholdScale: 1,
          uniqueCorruptionLocksSlot: true,
          uniqueCorruptionCancelsBandage: true,
          ultraCorruptionPvpEnabled: false,
          superCorruptionPvpEnabled: false,
          eternalCorruptionPvpEnabled: false,
          uniqueCorruptionPvpEnabled: true,
          corruptionPvpMinLevel: 20,
          corruptionAuraRadius: 1200,
          relicAuraRadius: 2000,
          summonSizeMultiplier: 1,
          crownSummonSizeMultiplier: 1.5,
          craftChances: [0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.001],
          shopRarityBasePrices: [1, 2, 5, 10, 20, 400, 12000, 600000, 30000000, 100000000],
          shopPetalMultipliers: {},
          shopPetalRarityPrices: {},
          customPricedPetalsInRandomShop: false,
          spawnExclusionRadius: 500,
          allowSplitSquads: true,
          splitSingleSquadSlot: true,
          dailyStarsMinLevel: 0,
          dailyStarsMaxPerIp: 0,
          maxPlayingPerIp: 0,
          spawnZoneOverrides: {},
        },
        bugRewardPool: [],
      });
      assert.equal(
        (
          await request('settings', {
            method: 'PUT',
            body: {
              version: initialSettings.version,
              allowGuests: false,
              cancelMarkConfinement: true,
              baseDropMultiplier: 5,
              superSpawnCooldownSeconds: 600,
              areaPerMob: 2000000,
              areaPerMobOverrides: [{ map: 'garden', areaPerMob: 1500000 }],
              superSpawnCooldowns: [{ type: 1, seconds: 0 }, { type: 2, seconds: 1200 }],
              squadLevelLimit: 7,
              initialLevel: 2,
              dailyLoginStars: 777,
              shopRarityCounts: [0, 0, 2, 8],
              shopRefreshSeconds: 600,
              forgeMinSeconds: 0,
              forgeMaxSeconds: 120,
              uniqueFixedCooldowns: [{ type: 94, seconds: 10800 }, { type: 5, seconds: 0 }],
            },
          })
        ).status,
        200,
      );
      const settings = await (await request('settings')).json();
      assert.deepEqual(settings, {
        ...initialSettings,
        version: '1', allowGuests: false, baseDropMultiplier: 5, squadLevelLimit: 7, initialLevel: 2,
        dailyLoginStars: 777,
        shopRarityCounts: [0, 0, 2, 8],
        shopRefreshSeconds: 600,
        cancelMarkConfinement: true,
        superSpawnCooldownSeconds: 600,
        areaPerMob: 2000000,
        areaPerMobOverrides: [{ map: 'garden', areaPerMob: 1500000 }],
        superSpawnCooldowns: [{ type: 1, seconds: 0 }, { type: 2, seconds: 1200 }],
        forgeMinSeconds: 0, forgeMaxSeconds: 120,
        uniqueFixedCooldowns: [{ type: 5, seconds: 0 }, { type: 94, seconds: 10800 }],
      });
      assert.deepEqual(await policy(), { ...progression, allowGuests: false, cancelMarkConfinement: true, catalog: defaultCatalog });
      assert.equal(
        (await request('settings', { method: 'PUT', body: initialSettings })).status,
        409,
      );
      for (const body of [
        '{',
        {},
        ...[null, {}, [], [0, 0, 10], [0, 0, 2, 8, 0], [0, 0, 2, 7],
          [-1, 0, 3, 8], [0, 0, 0, 11], [0, 0, 1.5, 8.5], ['0', 0, 2, 8],
        ].map((shopRarityCounts) => ({ ...settings, shopRarityCounts })),
        ...[null, 0, -1, 1.5, '60', 4294967296].map((shopRefreshSeconds) => ({
          ...settings, shopRefreshSeconds,
        })),
        { ...settings, shopRarityCounts: undefined },
        { ...settings, shopRefreshSeconds: undefined },
        ...[0, -1, 4294967296, 1.5, '1000000', null].map((areaPerMob) => ({ ...settings, areaPerMob })),
        ...[null, {}, [{ map: 'garden', areaPerMob: 0 }],
          [{ map: 'garden', areaPerMob: 4294967296 }], [{ map: 'garden', areaPerMob: 1.5 }],
          [{ map: 'unknown', areaPerMob: 1 }], [{ map: 'mound-1', areaPerMob: 1 }],
          [{ map: 'garden', areaPerMob: 1 }, { map: 'garden', areaPerMob: 2 }],
        ].map((areaPerMobOverrides) => ({ ...settings, areaPerMobOverrides })),
        ...[-1, 321, 1.5, '1', null].map((initialLevel) => ({ ...settings, initialLevel })),
        ...[0, 1, 'true', null, [], {}].map((cancelMarkConfinement) => ({
          ...settings, cancelMarkConfinement,
        })),
        ...[-1, 4294967296, 1.5, '1', null, false].map((dailyLoginStars) => ({
          ...settings, dailyLoginStars,
        })),
        ...[-1, 4294967296, 1.5, '900', null].map((superSpawnCooldownSeconds) => ({
          ...settings, superSpawnCooldownSeconds,
        })),
        ...[null, {}, [{ type: 1, seconds: -1 }], [{ type: 1, seconds: 4294967296 }],
          [{ type: 57, seconds: 1 }], [{ type: 75, seconds: 1 }], [{ type: 999, seconds: 1 }],
          [{ type: 1, seconds: 1 }, { type: 1, seconds: 2 }],
        ].map((superSpawnCooldowns) => ({ ...settings, superSpawnCooldowns })),
        ...[-1, 121, 1.5, '1', null, undefined].map((forgeMinSeconds) => ({ ...settings, forgeMinSeconds })),
        { ...settings, forgeMaxSeconds: 4294967296 },
        ...[null, {}, [{ type: 94, seconds: -1 }], [{ type: 94, seconds: 4294967296 }],
          [{ type: 94, seconds: 1.5 }], [{ type: 119, seconds: 1 }],
          [{ type: 0, seconds: 1 }], [{ type: 4294967390, seconds: 1 }],
          [{ type: 104, seconds: 1 }], [{ type: 118, seconds: 1 }],
          [{ type: 94, seconds: 1 }, { type: 94, seconds: 2 }],
        ].map((uniqueFixedCooldowns) => ({ ...settings, uniqueFixedCooldowns })),
        { version: settings.version },
        { version: settings.version, allowGuests: 'false' },
        { version: settings.version, allowGuests: 0 },
        { version: settings.version, allowGuests: null },
        { version: 1, allowGuests: true },
        { version: '-1', allowGuests: true },
        { version: '9223372036854775807', allowGuests: true },
        ...[undefined, null, false, '2', 0, -1, 1.5, 4294967296, 1e100, [], {}].map(
          (baseDropMultiplier) => ({ ...settings, allowGuests: true, baseDropMultiplier }),
        ),
        ...[null, false, '2', -1, 320, 1.5, 4294967296, 1e100, [], {}].map(
          (squadLevelLimit) => ({ ...settings, squadLevelLimit }),
        ),
      ]) {
        assert.equal((await request('settings', { method: 'PUT', body })).status, 400);
      }
      assert.equal(
        (
          await request('settings', {
            method: 'PUT',
            headers: { 'Content-Type': 'text/plain' },
            body: settings,
          })
        ).status,
        415,
      );
      assert.deepEqual(await (await request('settings')).json(), settings);
      assert.equal((await request('shop/refresh', { method: 'GET' })).status, 404);
      assert.equal((await request('shop/refresh', { method: 'POST', body: {} })).status, 200);
      assert.deepEqual(sql(database, 'SELECT rarity,count(*) FROM shop_offers GROUP BY rarity ORDER BY rarity'), [[6, 2], [7, 8]]);
      const firstShop = sql(database, 'SELECT rotation,refreshed_at FROM shop_rotation')[0];
      assert.equal((await request('shop/refresh', { method: 'POST', body: {} })).status, 200);
      const secondShop = sql(database, 'SELECT rotation,refreshed_at FROM shop_rotation')[0];
      assert.equal(secondShop[0], firstShop[0] + 1);
      assert.ok(secondShop[1] >= firstShop[1]);
      assert.equal(sql(database, "SELECT count(*) FROM admin_audit_logs WHERE action='shop_refresh'")[0][0], 2);
      const defaultPricingRes = await fetch(host.url + 'world/shop/pricing');
      assert.equal(defaultPricingRes.status, 200);
      const defaultPricing = await defaultPricingRes.json();
      assert.deepEqual(defaultPricing.rarityBasePrices, [20, 400, 12000, 600000]);
      assert.deepEqual(defaultPricing.craftChances, [0.64, 0.32, 0.16, 0.08, 0.04, 0.02, 0.01, 0.001]);
      assert.equal(defaultPricing.petalMultipliers['4'], 0);
      assert.equal(defaultPricing.petalMultipliers['74'], 0);
      assert.equal(defaultPricing.petalMultipliers['108'], 0);
      const settingsBeforeSplit = await (await request('settings')).json();
      assert.equal(settingsBeforeSplit.gameplayTuning.allowSplitSquads, true);
      assert.equal(settingsBeforeSplit.gameplayTuning.splitSingleSquadSlot, true);
      const splitSettingsSave = await request('settings', {
        method: 'PUT',
        body: {
          ...settingsBeforeSplit,
          gameplayTuning: {
            ...settingsBeforeSplit.gameplayTuning,
            allowSplitSquads: false,
            splitSingleSquadSlot: false,
          },
        },
      });
      assert.equal(splitSettingsSave.status, 200);
      const settingsAfterSplit = await (await request('settings')).json();
      assert.equal(settingsAfterSplit.gameplayTuning.allowSplitSquads, false);
      assert.equal(settingsAfterSplit.gameplayTuning.splitSingleSquadSlot, false);
      assert.equal(
        (
          await request('settings', {
            method: 'PUT',
            body: {
              ...settingsAfterSplit,
              gameplayTuning: {
                ...settingsAfterSplit.gameplayTuning,
                allowSplitSquads: true,
                splitSingleSquadSlot: true,
              },
            },
          })
        ).status,
        200,
      );
      const adminShopRes = await request('shop');
      assert.equal(adminShopRes.status, 200);
      const adminShop = await adminShopRes.json();
      assert.equal(adminShop.offers.length, 10);
      assert.equal(adminShop.petals.length, 118);
      assert.deepEqual(adminShop.petals.find((p) => p.type === 4).prices, [0, 0, 0, 0]);
      assert.equal(adminShop.petals.find((p) => p.type === 4).effectiveMultiplier, 0);
      assert.deepEqual(adminShop.petals.find((p) => p.type === 108).prices, [0, 0, 0, 0]);
      const unpricedOffers = [
        { type: 4, rarity: 4, discount: 0 },
        { type: 2, rarity: 4, discount: 0 },
        { type: 3, rarity: 5, discount: 0 },
        { type: 5, rarity: 5, discount: 0 },
        { type: 6, rarity: 6, discount: 0 },
        { type: 7, rarity: 6, discount: 0 },
        { type: 8, rarity: 6, discount: 0 },
        { type: 9, rarity: 7, discount: 0 },
        { type: 10, rarity: 7, discount: 0 },
        { type: 11, rarity: 7, discount: 0 },
      ];
      assert.equal(
        (await request('shop', { method: 'PUT', body: { offers: unpricedOffers } })).status,
        400,
      );
      const pricingSave = await request('shop/pricing', {
        method: 'PUT',
        body: {
          rarityBasePrices: [25, 500, 15000, 700000],
          petalMultipliers: { 1: 0, 4: 40, 74: 10, 80: 12 },
          customPricedPetalsInRandomShop: true,
        },
      });
      assert.equal(pricingSave.status, 200);
      const pricingData = await pricingSave.json();
      assert.equal(pricingData.saved, true);
      assert.deepEqual(pricingData.rarityBasePrices, [25, 500, 15000, 700000]);
      assert.equal(pricingData.petals.find((p) => p.type === 4).prices[0], 1000);
      assert.equal(pricingData.petals.find((p) => p.type === 74).prices[1], 5000);
      assert.equal(pricingData.petals.find((p) => p.type === 80).prices[2], 180000);
      assert.equal(pricingData.petals.find((p) => p.type === 1).prices[0], 0);
      const livePricing = await (await fetch(host.url + 'world/shop/pricing')).json();
      assert.deepEqual(livePricing.rarityBasePrices, [25, 500, 15000, 700000]);
      assert.equal(livePricing.petalMultipliers['4'], 40);
      assert.equal(livePricing.petalMultipliers['74'], 10);
      assert.equal(livePricing.petalMultipliers['1'], 0);
      const liveOffers = [
        { type: 4, rarity: 4, discount: 0 },
        { type: 74, rarity: 5, discount: 1 },
        { type: 80, rarity: 6, discount: 3 },
        { type: 2, rarity: 4, discount: 0 },
        { type: 3, rarity: 5, discount: 0 },
        { type: 5, rarity: 6, discount: 0 },
        { type: 6, rarity: 6, discount: 0 },
        { type: 7, rarity: 7, discount: 0 },
        { type: 8, rarity: 7, discount: 0 },
        { type: 9, rarity: 7, discount: 2 },
      ];
      assert.equal(
        (await request('shop', { method: 'PUT', body: { offers: liveOffers.slice(0, 9) } })).status,
        400,
      );
      assert.equal(
        (
          await request('shop', {
            method: 'PUT',
            body: { offers: [{ type: 1, rarity: 4, discount: 0 }, ...liveOffers.slice(1)] },
          })
        ).status,
        400,
      );
      const editShopRes = await request('shop', {
        method: 'PUT',
        body: { offers: liveOffers, resetTimer: false },
      });
      assert.equal(editShopRes.status, 200);
      const editShop = await editShopRes.json();
      assert.equal(editShop.saved, true);
      assert.equal(editShop.offers[0].type, 4);
      assert.equal(editShop.offers[0].price, 1000);
      assert.equal(editShop.offers[1].type, 74);
      assert.equal(editShop.offers[1].price, 4500);
      assert.equal(editShop.offers[2].type, 80);
      assert.equal(editShop.offers[2].price, 90000);
      assert.equal(sql(database, "SELECT count(*) FROM admin_audit_logs WHERE action='shop_edit'")[0][0], 1);
      // Sync expected settings snapshot so the post-restart assertion verifies shop pricing persistence too.
      settings.version = pricingData.settingsVersion;
      settings.gameplayTuning = {
        ...settings.gameplayTuning,
        shopRarityBasePrices: [1, 2, 5, 10, 25, 500, 15000, 700000, 30000000, 100000000],
        shopPetalMultipliers: { 1: 0, 4: 40, 74: 10, 80: 12 },
        customPricedPetalsInRandomShop: true,
      };
      sql(database, 'INSERT INTO guilds(id,name,tag,leader) VALUES(?,?,?,?)', [
        'test-guild',
        'Flowers',
        'FL',
        player.token,
      ]);
      sql(database, 'INSERT INTO guild_members(account,guild_id) VALUES(?,?)', [
        player.token,
        'test-guild',
      ]);
      const listResponse = await request('users');
      assert.equal(listResponse.status, 200);
      const listing = await listResponse.text();
      assert.ok(
        !listing.includes(player.token) && !listing.includes(admin.token),
        'Never expose login tokens',
      );
      const users = JSON.parse(listing).users;
      assert.equal(users.length, 2);
      assert.equal(users.find((user) => user.isAdmin).name, 'AdminUser');
      assert.equal(users.find((user) => user.id === id).online, false);
      assert.equal(users.find((user) => user.id === id).guild.name, 'Flowers');
      const banRoute = 'users/' + id + '/ban';
      const original = await profile(id);
      assert.equal(original.ban, null);
      for (const token of ['', player.token]) {
        assert.equal((await request(banRoute, {
          method: 'PATCH', token, body: { version: original.banVersion, durationSeconds: null },
        })).status, token ? 403 : 401);
      }
      for (const durationSeconds of [-1, 1.5, 4294967296, 'permanent', true]) {
        assert.equal((await request(banRoute, {
          method: 'PATCH', body: { version: original.banVersion, durationSeconds },
        })).status, 400);
      }
      const beforeBan = Math.floor(Date.now() / 1000);
      assert.equal((await request(banRoute, {
        method: 'PATCH', body: { version: original.banVersion, durationSeconds: 3600 },
      })).status, 200);
      const timed = await profile(id);
      assert.equal(timed.ban.permanent, false);
      assert.ok(timed.ban.expiresAt >= beforeBan + 3600 && timed.ban.expiresAt <= beforeBan + 3602);
      assert.equal((await request(banRoute, {
        method: 'PATCH', body: { version: original.banVersion, durationSeconds: 0 },
      })).status, 409);
      assert.equal((await request(banRoute, {
        method: 'PATCH', body: { version: timed.banVersion, durationSeconds: null },
      })).status, 200);
      const permanent = await profile(id);
      assert.deepEqual(permanent.ban, { permanent: true, expiresAt: null });
      await host.close();
      host = await startWorldHost({ database, levelCap: 320 });
      assert.deepEqual((await profile(id)).ban, permanent.ban, 'Ban survives host restart');
      assert.equal((await profile(id)).version, original.version, 'Bans preserve gameplay versions');
      assert.equal((await request(banRoute, {
        method: 'PATCH', body: { version: permanent.banVersion, durationSeconds: 0 },
      })).status, 200);
      assert.equal((await profile(id)).ban, null);

      // Batch ban + undo: skips admins, bans multiple users atomically, and undo restores prior state.
      const batchBanRes = await request('batch-ban', {
        method: 'POST',
        body: {
          userIds: [id, adminId],
          durationSeconds: null,
          note: 'spam-bot-cleanup',
        },
      });
      assert.equal(batchBanRes.status, 200);
      const batchBanData = await batchBanRes.json();
      assert.equal(batchBanData.saved, true);
      assert.equal(batchBanData.affectedAccounts, 1);
      assert.equal(batchBanData.skippedAdmins, 1);
      assert.ok(batchBanData.auditId > 0);
      assert.deepEqual((await profile(id)).ban, { permanent: true, expiresAt: null });
      assert.equal((await profile(adminId)).ban, null);
      const undoBatchBan = await request(`audit/${batchBanData.auditId}/undo`, { method: 'POST', body: {} });
      assert.equal(undoBatchBan.status, 200);
      assert.equal((await profile(id)).ban, null);
      const listedUsers = await (await request('users')).json();
      const listedPlayer = listedUsers.users.find((u) => u.id === id);
      assert.equal(typeof listedPlayer.playing, 'boolean');
      assert.equal(typeof listedPlayer.hasGameplay, 'boolean');
      assert.equal(typeof listedPlayer.chatMessages, 'number');
      assert.equal(typeof listedPlayer.chatSpamHits, 'number');
      assert.equal(typeof listedPlayer.peakSocialRate, 'number');
      const kickBannedRes = await request('server/kick-banned', { method: 'POST', body: {} });
      assert.equal(kickBannedRes.status, 200);
      assert.equal(typeof (await kickBannedRes.json()).kicked, 'number');
      const catalog = await (await request('catalog')).json();
      assert.equal(catalog.maxLevel, 320);
      assert.ok(catalog.petals.some((petal) => petal.type === 5 && petal.rarities.includes(0)));
      assert.ok(catalog.petals.find((petal) => petal.type === 94).forgeableUnique);
      assert.equal(catalog.petals.find((petal) => petal.type === 104).forgeableUnique, false);
      assert.equal(catalog.petals.find((petal) => petal.type === 118).forgeableUnique, false);
      assert.ok(catalog.mobs.some((mob) => mob.type === 7 && mob.rarities.includes(2)));
      const moundCatalog = catalog.mobs.find((mob) => mob.type === 49);
      assert.ok(moundCatalog && moundCatalog.rarities.includes(8) && moundCatalog.rarities.includes(9),
        'Admin catalog must allow spawning Eternal and Unique termite_mound');
      assert.ok(
        !catalog.mobs.some((mob) => [13, 15, 17, 35, 57, 60, 62, 64, 66, 69, 84].includes(mob.type)),
        'Segments and identities without exported rarity data are not independently spawnable',
      );
      const maps = await (await request('maps')).json();
      assert.equal(maps.maxSpawnCount, 100);
      assert.ok(maps.maps.every((map) => !/^(mound-|crystal_room)/.test(map.id)));
      const publicMaps = await (await fetch(host.url + 'world/mobs')).json();
      assert.ok(publicMaps.maps.some((map) => map.id === 'garden'));
      assert.ok(publicMaps.maps.every((map) => !/^(mound-|crystal_room)/.test(map.id)));
      for (const id of ['missing-map', 'crystal_room', 'crystal_room:1']) {
        assert.equal((await fetch(host.url + 'world/mobs/' + id)).status, 404);
      }
      const dormant = await (await fetch(host.url + 'world/mobs/desert/map')).json();
      assert.equal(dormant.instance, null);
      const desert = await (await fetch(host.url + 'world/mobs/desert')).json();
      assert.equal(desert.instance, null);
      assert.deepEqual(desert.mobs, []);
      assert.deepEqual(desert.cooldowns, []);
      const tiles = await (await fetch(new URL(dormant.resource, host.url))).json();
      assert.ok(tiles.layers.length && tiles.layers.every((layer) => layer.type === 'tilelayer'));
      const grass = await (await fetch(host.url + 'static/tiles/grass_c_0.svg')).text();
      assert.match(grass, /<svg xmlns="http:\/\/www.w3.org\/2000\/svg"/);
      for (const name of ['garden', 'desert', 'ocean', 'jungle', 'pyramid']) {
        assert.ok(maps.maps.some((map) => map.id === name), name);
      }
      const garden = await (await request('maps/garden')).json();
      assert.equal(garden.id, 'garden');
      assert.ok(garden.instance > 0 && typeof garden.revision === 'string');
      assert.ok(garden.walls.length > 0 && garden.tileSize > 0);
      assert.ok(garden.bounds.maxX > garden.bounds.minX);
      assert.ok(garden.checkpoints.length > 0 && garden.warps.length > 0);
      assert.equal((await request('maps/missing-map')).status, 404);
      const pyramid = await (await request('maps/pyramid')).json();
      assert.equal(pyramid.id, 'pyramid');
      assert.ok(pyramid.walls.length > 0 && Number.isInteger(pyramid.pyramidSeed));
      const publicPyramid = await (await fetch(host.url + 'world/mobs/pyramid/map')).json();
      assert.equal(publicPyramid.layers.length, 2);
      assert.deepEqual(publicPyramid.layers, pyramid.layers);
      assert.ok(publicPyramid.layers.every((layer) => layer.length === pyramid.width * pyramid.height));
      const spawn = {
        map: 'garden', revision: garden.revision, type: 7, rarity: 0,
        x: garden.spawn.x + 200, y: garden.spawn.y, count: 3,
      };
      assert.equal(
        (await request('spawn', { method: 'POST', body: { ...spawn, type: 49, rarity: 8, count: 1 } })).status,
        200,
      );
      assert.equal(
        (await request('spawn', { method: 'POST', body: { ...spawn, type: 49, rarity: 9, count: 1 } })).status,
        200,
      );
      for (const body of [
        {}, { ...spawn, type: 99999 }, { ...spawn, rarity: 99 },
        { ...spawn, count: 0 }, { ...spawn, count: 101 }, { ...spawn, count: 1.5 },
        { ...spawn, x: '100' }, { ...spawn, x: -1e6 },
      ]) {
        assert.equal((await request('spawn', { method: 'POST', body })).status, 400);
      }
      assert.equal(
        (await request('spawn', { method: 'POST', body: { ...spawn, map: 'missing-map' } })).status,
        404,
      );
      assert.equal(
        (await request('spawn', {
          method: 'POST', body: { ...spawn, revision: 'stale' },
        })).status,
        409,
      );
      assert.equal(
        (await request('spawn', {
          method: 'POST', body: spawn, headers: { 'Content-Type': 'text/plain' },
        })).status,
        415,
      );
      const spawnedResponse = await request('spawn', { method: 'POST', body: spawn });
      assert.equal(spawnedResponse.status, 200);
      const spawned = await spawnedResponse.json();
      assert.equal(spawned.spawned, 3);
      assert.equal(spawned.requested, 3);
      assert.equal(spawned.positions.length, 3);
      assert.equal(spawned.revision, garden.revision);
      const rareSpawns = [{ type: 7, rarity: 7 }, { type: 7, rarity: 8 }, { type: 54, rarity: 9 }];
      for (const mob of rareSpawns) {
        const response = await request('spawn', { method: 'POST', body: { ...spawn, ...mob, count: 1 } });
        assert.equal(response.status, 200, await response.text());
      }
      const sightings = await fetch(host.url + 'world/mobs/garden');
      assert.equal(sightings.headers.get('cache-control'), 'no-store');
      const report = await sightings.json();
      assert.equal(report.revision, garden.revision);
      assert.ok(report.mobs.every((mob) => mob.rarity >= 7 && Number.isFinite(mob.position.x) &&
        Number.isFinite(mob.position.y)));
      for (const { type, rarity } of rareSpawns) {
        assert.ok(report.mobs.some((mob) => mob.type === type && mob.rarity === rarity));
      }
      assert.deepEqual(report.cooldowns, []);
      let user = await profile(id);
      assert.equal(user.level, 1);
      assert.equal(user.stars, 0);
      const originalVersion = user.version;
      const update = {
        version: user.version,
        inventory: [{ type: 1, rarity: 0, count: 2 }],
        level: 20,
        stars: 12345,
      };
      assert.equal((await request('users/' + id, { method: 'PATCH', body: update })).status, 200);
      user = await profile(id);
      assert.equal(user.level, 20);
      assert.equal(user.stars, 12345);
      assert.equal(user.inventory.find((item) => item.type === 1).count, 2);
      assert.equal(
        sql(database, 'SELECT count(*) FROM equipment WHERE account=?', [player.token])[0][0],
        2,
      );
      assert.equal((await request('users/' + id, { method: 'PATCH', body: update })).status, 409);
      assert.notEqual(user.version, originalVersion);
      for (const body of [
        '{',
        { version: user.version, level: 321 },
        { version: user.version, level: 0 },
        { version: user.version, level: 2.5 },
        ...[-1, 4294967296, 1.5, '1', null, false].map((stars) => ({
          version: user.version, stars, inventory: [{ type: 1, rarity: 0, count: 99 }],
        })),
        { version: user.version, inventory: [{ type: 1, rarity: 0, count: -1 }] },
        { version: user.version, inventory: [{ type: 1, rarity: 0, count: 4294967296 }] },
        { version: user.version, inventory: [{ type: 119, rarity: 0, count: 1 }] },
        { version: user.version, inventory: [{ type: 1, rarity: 10, count: 1 }] },
        {
          version: user.version,
          inventory: [
            { type: 1, rarity: 0, count: 1 },
            { type: 1, rarity: 0, count: 3 },
          ],
        },
      ]) {
        assert.equal((await request('users/' + id, { method: 'PATCH', body })).status, 400);
      }
      assert.deepEqual(await profile(id), user, 'Invalid edits must be atomic');
      for (const stars of [0, 4294967295, 12345]) {
        const previous = user;
        const body = { version: previous.version, stars };
        assert.equal((await request('users/' + id, { method: 'PATCH', body })).status, 200);
        user = await profile(id);
        assert.equal(user.stars, stars);
        assert.equal(user.experience, previous.experience);
        assert.deepEqual(user.inventory, previous.inventory);
        assert.equal((await request('users/' + id, { method: 'PATCH', body })).status, 409);
      }
      // Verify levels past the old 200 cap (up to 320) can be set and persisted cleanly.
      for (const highLevel of [250, 320, 20]) {
        const res = await request('users/' + id, {
          method: 'PATCH',
          body: { version: user.version, level: highLevel },
        });
        assert.equal(res.status, 200);
        user = await profile(id);
        assert.equal(user.level, highLevel);
      }
      // Inventory-only edits preserve XP between level thresholds.
      sql(database, 'UPDATE profiles SET experience=experience+1 WHERE account=?', [player.token]);
      user = await profile(id);
      assert.equal(
        (
          await request('users/' + id, {
            method: 'PATCH',
            body: {
              version: user.version,
              inventory: [{ type: 5, rarity: 0, count: 0 }],
            },
          })
        ).status,
        200,
      );
      assert.equal((await profile(id)).experience, user.experience);
      sql(database, 'INSERT INTO talents(account,id) VALUES(?,7)', [player.token]);
      user = await profile(id);
      assert.equal(
        (
          await request('users/' + id, {
            method: 'PATCH',
            body: { version: user.version, level: 1 },
          })
        ).status,
        200,
      );
      assert.equal(
        sql(database, 'SELECT count(*) FROM talents WHERE account=?', [player.token])[0][0],
        0,
      );
      assert.equal((await profile(id)).level, 1);
      let grant = await (await request('starter-grant')).json();
      assert.deepEqual(grant.inventory, [
        { type: 1, rarity: 0, count: 5 },
        { type: 5, rarity: 0, count: 1 },
      ]);
      const updatedGrant = [{ type: 5, rarity: 0, count: 3 }];
      assert.equal(
        (
          await request('starter-grant', {
            method: 'PUT',
            body: { version: grant.version, inventory: updatedGrant },
          })
        ).status,
        200,
      );
      assert.equal((await request('starter-grant', { method: 'PUT', body: grant })).status, 409);
      assert.deepEqual(
        sql(database, 'SELECT type,rarity,count FROM inventory WHERE account=? AND count>0', [
          player.token,
        ]),
        [[1, 0, 2]],
      );
      const fresh = await register('FreshPlayer');
      assert.deepEqual(
        sql(database, 'SELECT type,rarity,count FROM inventory WHERE account=?', [fresh.token]),
        [[5, 0, 3]],
      );
      assert.equal(
        sql(database, 'SELECT count(*) FROM equipment WHERE account=? AND type=5', [
          fresh.token,
        ])[0][0],
        3,
      );
      await host.close();
      host = await startWorldHost({ database, levelCap: 320 });
      assert.deepEqual(await (await request('settings')).json(), settings);
      assert.deepEqual(await policy(), { ...progression, allowGuests: false, cancelMarkConfinement: true, catalog: defaultCatalog });
      assert.equal((await profile(id)).stars, 12345, 'Stars survive host restart');
      grant = await (await request('starter-grant')).json();
      assert.deepEqual(grant.inventory, updatedGrant);
      assert.equal((await profile(id)).level, 1);
      assert.equal(
        (
          await request('starter-grant', {
            method: 'PUT',
            body: { version: grant.version, inventory: [] },
          })
        ).status,
        200,
      );
      const empty = await register('EmptyPlayer');
      assert.deepEqual(
        sql(database, 'SELECT type FROM inventory WHERE account=?', [empty.token]),
        [],
      );
      assert.deepEqual(
        sql(database, 'SELECT type FROM equipment WHERE account=?', [empty.token]),
        [],
      );
      const afterRestart = await register('RestartPlayer');
      assert.deepEqual(
        sql(database, 'SELECT type FROM inventory WHERE account=?', [afterRestart.token]),
        [],
      );
      const uniques = async (token) => {
        const response = await fetch(host.url + 'world/unique', {
          headers: token ? { Authorization: 'Bearer ' + token } : {},
        });
        assert.equal(response.status, 200);
        assert.equal(response.headers.get('cache-control'), 'no-store');
        const text = await response.text();
        assert.ok(!text.includes(player.token) && !text.includes(admin.token));
        return JSON.parse(text);
      };
      assert.deepEqual((await uniques()).uniques, []);
      const forgedAtMs = Date.now() - 60000;
      sql(database, 'INSERT INTO forged_uniques VALUES(5,?,?,?,1)', [
        player.token, forgedAtMs / 1000, forgedAtMs / 1000 + 120,
      ]);
      const uniqueList = await uniques();
      assert.equal(uniqueList.isAdmin, false);
      assert.equal(uniqueList.uniques[0].ownerId, id);
      assert.equal(uniqueList.uniques[0].ownerName, 'PlayerUser');
      assert.equal(uniqueList.uniques[0].forgedAtMs, forgedAtMs);
      assert.equal(uniqueList.uniques[0].readyAtMs, forgedAtMs + 120000);
      assert.deepEqual((await uniques(player.token)).uniques, uniqueList.uniques);
      const managed = await uniques(admin.token);
      assert.equal(managed.isAdmin, true);
      const change = { ...managed.uniques[0], remainingSeconds: 0 };
      const patch = (body, token) => request('unique', { method: 'PATCH', body, token });
      assert.equal((await patch(change, '')).status, 401);
      assert.equal((await patch(change, player.token)).status, 403);
      for (const remainingSeconds of [-1, 0.5, 4294967296, null, '1']) {
        assert.equal((await patch({ ...change, remainingSeconds })).status, 400);
      }
      assert.equal((await patch(change)).status, 200);
      assert.equal((await patch(change)).status, 409);
      const cleared = await uniques();
      assert.ok(cleared.uniques[0].readyAtMs <= cleared.nowMs);
      assert.equal(cleared.uniques[0].ownerId, id);
      assert.equal(cleared.uniques[0].forgedAtMs, forgedAtMs);

      // Verify user detail exposes forgedUniques separately from permanent inventory,
      // and bulk-grant enforces auth, version locking, modes, overflow protection and clearing.
      const beforeBulk = await profile(id);
      assert.equal(beforeBulk.forgedUniques.length, 1);
      assert.equal(beforeBulk.forgedUniques[0].type, 5);
      const bulk = (body, token) => request('users/' + id + '/bulk-grant', { method: 'POST', body, token });
      assert.equal((await bulk({ version: beforeBulk.version, mode: 'min', rarityMin: 0, rarityMax: 0, count: 1 }, '')).status, 401);
      assert.equal((await bulk({ version: beforeBulk.version, mode: 'min', rarityMin: 0, rarityMax: 0, count: 1 }, player.token)).status, 403);
      for (const bad of [
        { version: beforeBulk.version, mode: 'unknown', rarityMin: 0, rarityMax: 0, count: 1 },
        { version: beforeBulk.version, mode: 'min', rarityMin: 5, rarityMax: 3, count: 1 },
        { version: beforeBulk.version, mode: 'min', rarityMin: 0, rarityMax: 10, count: 1 },
        { version: beforeBulk.version, mode: 'min', rarityMin: 0, rarityMax: 0, count: -1 },
        { version: beforeBulk.version, mode: 'min', rarityMin: 0, rarityMax: 0, count: 1, level: 999 },
        { version: beforeBulk.version, mode: 'min', rarityMin: 0, rarityMax: 0, count: 1, types: [] },
        { version: beforeBulk.version, mode: 'min', rarityMin: 9, rarityMax: 9, count: 4294967295, types: [5] },
      ]) {
        assert.equal((await bulk(bad)).status, 400);
      }
      assert.equal((await bulk({ version: '999999', mode: 'min', rarityMin: 0, rarityMax: 0, count: 5 })).status, 409);
      const grantSuper = await bulk({
        version: beforeBulk.version,
        mode: 'min',
        rarityMin: 6,
        rarityMax: 7,
        count: 99,
        level: 50,
        stars: 500,
      });
      assert.equal(grantSuper.status, 200);
      const grantSuperBody = await grantSuper.json();
      assert.equal(grantSuperBody.saved, true);
      assert.ok(grantSuperBody.updated >= 200);
      const afterSuper = await profile(id);
      assert.equal(afterSuper.level, 50);
      assert.equal(afterSuper.stars, 500);
      assert.equal(afterSuper.inventory.find((i) => i.type === 1 && i.rarity === 6)?.count, 99);
      assert.equal(afterSuper.inventory.find((i) => i.type === 1 && i.rarity === 7)?.count, 99);
      // Grant permanent Unique copy (independent of forged_uniques) and verify add mode.
      const grantUnique = await bulk({
        version: afterSuper.version,
        mode: 'add',
        rarityMin: 9,
        rarityMax: 9,
        count: 1,
        types: [1, 5],
      });
      assert.equal(grantUnique.status, 200);
      const afterUnique = await profile(id);
      assert.equal(afterUnique.inventory.find((i) => i.type === 5 && i.rarity === 9)?.count, 1);
      assert.equal(afterUnique.forgedUniques.length, 1);
      // Clear all petals via set 0.
      const clearAll = await bulk({
        version: afterUnique.version,
        mode: 'set',
        rarityMin: 0,
        rarityMax: 9,
        count: 0,
      });
      assert.equal(clearAll.status, 200);
      const afterClear = await profile(id);
      assert.deepEqual(afterClear.inventory.filter((i) => i.count > 0), []);
      assert.equal(afterClear.forgedUniques.length, 1, 'clearing inventory leaves global forged ownership intact');

      // Verify map players endpoint requires admin auth and returns player coordinates.
      assert.equal((await request('maps/garden/players', { token: '' })).status, 401);
      assert.equal((await request('maps/garden/players', { token: player.token })).status, 403);
      const gardenDetail = await (await request('maps/garden')).json();
      assert.ok(Array.isArray(gardenDetail.players));
      const gardenPlayers = await (await request('maps/garden/players')).json();
      assert.equal(gardenPlayers.map, 'garden');
      assert.ok(Array.isArray(gardenPlayers.players));

      // Verify server-wide broadcast-grant (all / online), audit log & one-click undo.
      const broadcast = (body, token) => request('broadcast-grant', { method: 'POST', body, token });
      assert.equal((await broadcast({ scope: 'all', items: [{ type: 1, rarity: 7, count: 2 }] }, '')).status, 401);
      assert.equal((await broadcast({ scope: 'all', items: [{ type: 1, rarity: 7, count: 2 }] }, player.token)).status, 403);
      assert.equal((await request('audit', { token: '' })).status, 401);
      assert.equal((await request('audit', { token: player.token })).status, 403);
      assert.equal((await broadcast({ scope: 'invalid', items: [{ type: 1, rarity: 0, count: 1 }] })).status, 400);
      assert.equal((await broadcast({ scope: 'all', items: [], stars: 0 })).status, 400);
      assert.equal((await broadcast({ scope: 'online', items: [{ type: 1, rarity: 0, count: 1 }] })).status, 400);

      const adminBeforeBc = await profile(adminId);
      const playerBeforeBc = await profile(id);
      const bcRes = await broadcast({
        scope: 'all',
        items: [
          { type: 1, rarity: 7, count: 3 },
          { type: 1, rarity: 9, count: 1 },
        ],
        stars: 250,
        note: '全服补偿测试',
      });
      assert.equal(bcRes.status, 200);
      const bcBody = await bcRes.json();
      assert.equal(bcBody.saved, true);
      assert.ok(bcBody.affectedAccounts >= 2);
      assert.ok(bcBody.auditId > 0);
      const adminAfterBc = await profile(adminId);
      const playerAfterBc = await profile(id);
      assert.equal(
        (adminAfterBc.inventory.find((i) => i.type === 1 && i.rarity === 7)?.count || 0) -
          (adminBeforeBc.inventory.find((i) => i.type === 1 && i.rarity === 7)?.count || 0),
        3,
      );
      assert.equal(
        (playerAfterBc.inventory.find((i) => i.type === 1 && i.rarity === 9)?.count || 0) -
          (playerBeforeBc.inventory.find((i) => i.type === 1 && i.rarity === 9)?.count || 0),
        1,
      );
      assert.equal(playerAfterBc.stars - playerBeforeBc.stars, 250);

      // Verify audit endpoint lists actions without leaking tokens or internal undo payloads.
      const auditRes = await request('audit?limit=50');
      assert.equal(auditRes.status, 200);
      const auditText = await auditRes.text();
      assert.ok(!auditText.includes(admin.token), 'audit log must never leak admin bearer token');
      assert.ok(!auditText.includes(player.token), 'audit log must never leak player bearer token');
      assert.ok(!auditText.includes('undoPayload') && !auditText.includes('fullChunks'), 'audit log must not expose internal undo payloads');
      const auditJson = JSON.parse(auditText);
      const bcAudit = auditJson.entries.find((e) => e.id === bcBody.auditId);
      assert.ok(bcAudit && bcAudit.action === 'broadcast_grant' && bcAudit.undoable === true && bcAudit.undoneAt === null);

      // Undo broadcast-grant: auth checks, rollback, and double-undo 409.
      assert.equal((await request(`audit/${bcBody.auditId}/undo`, { method: 'POST', body: {}, token: '' })).status, 401);
      assert.equal((await request(`audit/${bcBody.auditId}/undo`, { method: 'POST', body: {}, token: player.token })).status, 403);
      const undoBc = await request(`audit/${bcBody.auditId}/undo`, { method: 'POST', body: {} });
      assert.equal(undoBc.status, 200);
      const undoBcBody = await undoBc.json();
      assert.equal(undoBcBody.undone, true);
      assert.equal(undoBcBody.action, 'broadcast_grant');
      assert.equal(undoBcBody.restoredAccounts, bcBody.affectedAccounts);
      assert.equal((await request(`audit/${bcBody.auditId}/undo`, { method: 'POST', body: {} })).status, 409);
      const playerAfterUndo = await profile(id);
      assert.equal(playerAfterUndo.inventory.find((i) => i.type === 1 && i.rarity === 7)?.count || 0,
        playerBeforeBc.inventory.find((i) => i.type === 1 && i.rarity === 7)?.count || 0);
      assert.equal(playerAfterUndo.inventory.find((i) => i.type === 1 && i.rarity === 9)?.count || 0,
        playerBeforeBc.inventory.find((i) => i.type === 1 && i.rarity === 9)?.count || 0);
      assert.equal(playerAfterUndo.stars, playerBeforeBc.stars);

      // Verify tracked spawn returns auditId and undo despawns surviving live mobs.
      const spawnRes = await request('spawn', {
        method: 'POST',
        body: {
          map: 'garden',
          revision: gardenDetail.revision,
          type: 1,
          rarity: 7,
          count: 2,
          x: gardenDetail.spawn.x,
          y: gardenDetail.spawn.y,
        },
      });
      assert.equal(spawnRes.status, 200);
      const spawnBody = await spawnRes.json();
      assert.equal(spawnBody.spawned, 2);
      assert.ok(spawnBody.auditId > 0);
      const undoSpawn = await request(`audit/${spawnBody.auditId}/undo`, { method: 'POST', body: {} });
      assert.equal(undoSpawn.status, 200);
      const undoSpawnBody = await undoSpawn.json();
      assert.equal(undoSpawnBody.undone, true);
      assert.equal(undoSpawnBody.action, 'spawn');
      assert.equal(undoSpawnBody.despawned, 2);
      assert.equal((await request(`audit/${spawnBody.auditId}/undo`, { method: 'POST', body: {} })).status, 409);

      // Verify undo of bulk-grant (clearAll) restores player's pre-clear petals cleanly.
      const clearAuditId = (await (await request('audit?limit=50&action=bulk_grant')).json()).entries[0]?.id;
      assert.ok(clearAuditId > 0);
      const undoClear = await request(`audit/${clearAuditId}/undo`, { method: 'POST', body: {} });
      assert.equal(undoClear.status, 200);
      const restoredAfterClear = await profile(id);
      assert.equal(restoredAfterClear.inventory.find((i) => i.type === 1 && i.rarity === 7)?.count, 99);
      assert.equal(restoredAfterClear.inventory.find((i) => i.type === 5 && i.rarity === 9)?.count, 1);

      // Verify conflict-free live-player merge edits & ignoreVersion bulk-grant survive concurrent gameplay version bumps.
      const beforeMerge = await profile(id);
      assert.equal(
        (await request('users/' + id, { method: 'PATCH', body: { merge: true, stars: 777 }, token: '' })).status,
        401,
      );
      assert.equal(
        (await request('users/' + id, { method: 'PATCH', body: { merge: true, stars: 777 }, token: player.token })).status,
        403,
      );
      sql(database, 'UPDATE profiles SET version=version+5 WHERE account=?', [player.token]);
      sql(database, 'UPDATE inventory SET count=count+2 WHERE account=? AND type=1 AND rarity=7', [player.token]);
      const merged = await request('users/' + id, {
        method: 'PATCH',
        body: {
          merge: true,
          inventoryDeltas: [{ type: 1, rarity: 7, delta: 5 }],
          level: 60,
          stars: 888,
        },
      });
      assert.equal(merged.status, 200);
      const afterMerge = await profile(id);
      assert.equal(afterMerge.inventory.find((i) => i.type === 1 && i.rarity === 7)?.count, 106);
      assert.equal(afterMerge.level, 60);
      assert.equal(afterMerge.stars, 888);
      sql(database, 'UPDATE profiles SET version=version+3 WHERE account=?', [player.token]);
      const liveBulk = await bulk({
        ignoreVersion: true,
        mode: 'add',
        rarityMin: 7,
        rarityMax: 7,
        count: 4,
        types: [1],
      });
      assert.equal(liveBulk.status, 200);
      const afterLiveBulk = await profile(id);
      assert.equal(afterLiveBulk.inventory.find((i) => i.type === 1 && i.rarity === 7)?.count, 110);

      // Undo live grants by their applied delta; preserve concurrent pickup, XP and Stars.
      const mergeEntry = (await (await request('audit?limit=50&action=user_edit')).json()).entries
        .find((entry) => entry.summary.startsWith('实时合并存档'));
      assert.ok(mergeEntry?.id > 0);
      const liveBulkEntry = (await (await request('audit?limit=50&action=bulk_grant')).json()).entries
        .find((entry) => entry.summary.startsWith('单人批量累加'));
      assert.ok(liveBulkEntry?.id > 0);
      sql(database, 'UPDATE inventory SET count=count+3 WHERE account=? AND type=1 AND rarity=7', [player.token]);
      sql(database, 'UPDATE profiles SET experience=experience+5000,stars=stars+25,version=version+1 WHERE account=?', [player.token]);
      for (const [auditId, expected] of [[mergeEntry.id, 108], [liveBulkEntry.id, 104]]) {
        const undo = () => request(`audit/${auditId}/undo`, { method: 'POST', body: {} });
        assert.equal((await undo()).status, 200);
        const afterUndo = await profile(id);
        assert.equal(afterUndo.inventory.find((i) => i.type === 1 && i.rarity === 7)?.count, expected);
        if (auditId === mergeEntry.id) {
          assert.equal(afterUndo.experience, beforeMerge.experience + 5000);
          assert.equal(afterUndo.stars, beforeMerge.stars + 25);
        }
        assert.equal((await undo()).status, 409);
      }

      // Individual Hel confinement visibility, release, move-to-garden, auth, and undo.
      assert.equal(afterLiveBulk.helUntil, null);
      const releaseRoute = 'users/' + id + '/release-hel';
      for (const token of ['', player.token]) {
        assert.equal(
          (await request(releaseRoute, { method: 'POST', token, body: { moveToGarden: true } })).status,
          token ? 403 : 401,
        );
      }
      assert.equal((await request('users/missing-id/release-hel', { method: 'POST', body: {} })).status, 404);
      assert.equal(
        (await request(releaseRoute, { method: 'POST', body: { moveToGarden: 'yes' } })).status,
        400,
      );
      const notConfined = await request(releaseRoute, { method: 'POST', body: { moveToGarden: true } });
      assert.equal(notConfined.status, 400);
      assert.equal((await notConfined.json()).error, 'not-confined');

      const helUntil = Math.floor(Date.now() / 1000) + 300;
      sql(
        database,
        'INSERT INTO hel_confinement(account,until) VALUES(?,?) ON CONFLICT(account) DO UPDATE SET until=excluded.until',
        [player.token, helUntil],
      );
      sql(
        database,
        "INSERT INTO world_progress(account,map_id,checkpoint_map,checkpoint_id,tier,last_touched,death_count,eligible,selected_map) " +
          "VALUES(?,'hel','','',0,0,0,1,'hel') ON CONFLICT(account) DO UPDATE SET map_id='hel',selected_map='hel'",
        [player.token],
      );
      const confinedProfile = await profile(id);
      assert.equal(confinedProfile.helUntil, helUntil);
      assert.equal(confinedProfile.map, 'hel');
      const usersWhileConfined = (await (await request('users')).json()).users;
      assert.equal(usersWhileConfined.find((u) => u.id === id).helUntil, helUntil);

      const releaseStay = await request(releaseRoute, { method: 'POST', body: { moveToGarden: false } });
      assert.equal(releaseStay.status, 200);
      const releaseStayBody = await releaseStay.json();
      assert.equal(releaseStayBody.saved, true);
      assert.ok(releaseStayBody.auditId > 0);
      const afterStay = await profile(id);
      assert.equal(afterStay.helUntil, null);
      assert.equal(afterStay.map, 'hel');

      const undoHel = await request(`audit/${releaseStayBody.auditId}/undo`, { method: 'POST', body: {} });
      assert.equal(undoHel.status, 200);
      assert.equal((await undoHel.json()).action, 'hel_release');
      assert.equal((await profile(id)).helUntil, helUntil);

      const releaseGarden = await request(releaseRoute, { method: 'POST', body: { moveToGarden: true } });
      assert.equal(releaseGarden.status, 200);
      const afterGarden = await profile(id);
      assert.equal(afterGarden.helUntil, null);
      assert.equal(afterGarden.map, 'garden');
      assert.equal(
        sql(database, 'SELECT selected_map FROM world_progress WHERE account=?', [player.token])[0][0],
        'garden',
      );

      // Random N players grant + excludeBanned + Stars-only group grant + single-user addStars.
      for (const bad of [0, -1, 100001, '2', 1.5]) {
        assert.equal(
          (await broadcast({ scope: 'all', randomCount: bad, items: [{ type: 1, rarity: 0, count: 1 }] })).status,
          400,
        );
      }
      const allUsersBefore = (await (await request('users')).json()).users;
      const beforeRandCounts = new Map();
      for (const u of allUsersBefore) {
        const p = await profile(u.id);
        beforeRandCounts.set(u.id, p.inventory.find((i) => i.type === 5 && i.rarity === 7)?.count || 0);
      }
      const randRes = await broadcast({
        scope: 'all',
        randomCount: 1,
        items: [{ type: 5, rarity: 7, count: 2 }],
        note: 'raffle',
      });
      assert.equal(randRes.status, 200);
      const randText = await randRes.text();
      assert.ok(!randText.includes(player.token) && !randText.includes(admin.token));
      const randBody = JSON.parse(randText);
      assert.equal(randBody.affectedAccounts, 1);
      assert.equal(randBody.randomCount, 1);
      assert.equal(randBody.recipients.length, 1);
      const winnerId = randBody.recipients[0].id;
      let totalDelta = 0;
      for (const u of allUsersBefore) {
        const afterCount = (await profile(u.id)).inventory.find((i) => i.type === 5 && i.rarity === 7)?.count || 0;
        const delta = afterCount - beforeRandCounts.get(u.id);
        assert.equal(delta, u.id === winnerId ? 2 : 0);
        totalDelta += delta;
      }
      assert.equal(totalDelta, 2);
      assert.equal((await request(`audit/${randBody.auditId}/undo`, { method: 'POST', body: {} })).status, 200);
      assert.equal(
        (await profile(winnerId)).inventory.find((i) => i.type === 5 && i.rarity === 7)?.count || 0,
        beforeRandCounts.get(winnerId),
      );

      // excludeBanned skips banned accounts in random draw + Stars-only grant works cleanly.
      const beforeBanProfile = await profile(id);
      assert.equal(
        (await request(banRoute, {
          method: 'PATCH',
          body: { version: beforeBanProfile.banVersion, durationSeconds: 3600 },
        })).status,
        200,
      );
      const beforeStarsAdmin = (await profile(adminId)).stars;
      const beforeStarsPlayer = (await profile(id)).stars;
      const randExclRes = await broadcast({
        scope: 'all',
        randomCount: allUsersBefore.length + 5,
        excludeBanned: true,
        items: [],
        stars: 500,
      });
      assert.equal(randExclRes.status, 200);
      const randExclBody = await randExclRes.json();
      assert.equal(randExclBody.affectedAccounts, allUsersBefore.length - 1);
      assert.equal(randExclBody.recipients.length, allUsersBefore.length - 1);
      assert.ok(randExclBody.recipients.every((r) => r.id !== id));
      assert.equal((await profile(adminId)).stars, beforeStarsAdmin + 500);
      assert.equal((await profile(id)).stars, beforeStarsPlayer);
      assert.equal((await request(`audit/${randExclBody.auditId}/undo`, { method: 'POST', body: {} })).status, 200);
      assert.equal((await profile(adminId)).stars, beforeStarsAdmin);
      const afterBanProfile = await profile(id);
      assert.equal(
        (await request(banRoute, {
          method: 'PATCH',
          body: { version: afterBanProfile.banVersion, durationSeconds: 0 },
        })).status,
        200,
      );

      // Single-user live incremental addStars + validation + undo.
      for (const badBody of [
        { merge: true, addStars: 0 },
        { merge: true, stars: 10, addStars: 10 },
        { merge: true, addStars: '100' },
      ]) {
        assert.equal((await request('users/' + id, { method: 'PATCH', body: badBody })).status, 400);
      }
      sql(database, 'UPDATE profiles SET version=version+2 WHERE account=?', [player.token]);
      const addStarsRes = await request('users/' + id, {
        method: 'PATCH',
        body: { merge: true, addStars: 2500 },
      });
      assert.equal(addStarsRes.status, 200);
      const addStarsBody = await addStarsRes.json();
      assert.ok(addStarsBody.auditId > 0);
      assert.equal((await profile(id)).stars, beforeStarsPlayer + 2500);
      assert.equal((await request(`audit/${addStarsBody.auditId}/undo`, { method: 'POST', body: {} })).status, 200);
      assert.equal((await profile(id)).stars, beforeStarsPlayer);

      sql(database, 'UPDATE guests SET is_admin=0 WHERE token=?', [admin.token]);
      assert.equal((await patch(change)).status, 403);
      assert.equal((await request('users')).status, 403);
      assert.equal((await request('audit')).status, 403);
      assert.equal((await broadcast({ scope: 'all', items: [{ type: 1, rarity: 0, count: 1 }] })).status, 403);
      assert.equal((await request(`audit/${bcBody.auditId}/undo`, { method: 'POST', body: {} })).status, 403);
      assert.equal((await request(releaseRoute, { method: 'POST', body: { moveToGarden: true } })).status, 403);
      assert.equal((await bulk({ ignoreVersion: true, mode: 'add', rarityMin: 0, rarityMax: 0, count: 1 })).status, 403);
      assert.equal((await request('users/' + id, { method: 'PATCH', body: { merge: true, stars: 1 } })).status, 403);
      assert.equal((await bulk({ version: afterClear.version, mode: 'min', rarityMin: 0, rarityMax: 0, count: 1 })).status, 403);
      assert.equal((await request('maps/garden/players')).status, 403);
      assert.equal((await request('notices', { method: 'POST', body: notice })).status, 403);
      assert.equal((await request('settings', { method: 'PUT', body: settings })).status, 403);
      assert.deepEqual(await policy(), { ...progression, allowGuests: false, cancelMarkConfinement: true, catalog: defaultCatalog });
      assert.equal(
        (await request('users/' + id, { method: 'PATCH', body: { version: '0', level: 2 } }))
          .status,
        403,
      );
      assert.equal(sql(database, 'PRAGMA foreign_key_check').length, 0);
    } finally {
      await host?.close();
      await rm(directory, { recursive: true, force: true });
    }
  },
);

for (const tickPublishPipeline of ['on', 'off']) {
  test(`admin performance measures tick/publish cadences with pipeline ${tickPublishPipeline}`, async () => {
    const directory = await mkdtemp(path.join(tmpdir(), 'world-admin-performance-'));
    const database = path.join(directory, 'accounts.sqlite');
    let host;
    try {
      host = await startWorldHost({
        database,
        nativeBinary: path.resolve('build/world/native/world_host_dev'),
        worldThreads: 3,
        tickMs: 20,
        publishMs: 50,
        tickPublishPipeline,
      });
      const { token } = await accountFixture(database, 'PerfAdmin');
      sql(database, 'UPDATE guests SET is_admin=1 WHERE token=?', [token]);
      const headers = { Authorization: 'Bearer ' + token };
      const performance = async () => {
        const response = await fetch(host.url + 'world/admin/performance?fresh=1', { headers });
        assert.equal(response.status, 200);
        assert.equal(response.headers.get('cache-control'), 'no-store');
        return response.json();
      };
      const clock = async (query) => {
        const response = await fetch(host.url + 'world/test/clock?' + query, { method: 'POST' });
        assert.equal(response.status, 200);
        return response.json();
      };
      await clock('mode=manual');
      const before = await performance();
      await clock('mode=step&steps=10');
      let result = await performance();
      assert.equal(result.pipeline.enabled, false, 'manual development steps remain serial');
      assert.equal(result.tick.samples - before.tick.samples, 10);
      assert.equal(result.cycle.samples - before.cycle.samples, 10);
      assert.equal(result.publish.samples - before.publish.samples, 4);
      assert.equal(result.maps.garden.samples - (before.maps.garden?.samples ?? 0), 10);
      assert.ok(result.maps.garden.maxMs <= result.tick.maxMs);
      assert.equal(result.databaseCallbacks.samples - before.databaseCallbacks.samples, 10);
      for (const phase of ['aoi', 'snapshotEncoding', 'publishProfileRead', 'worldProjection', 'delivery',
        'publishControl', 'snapshotFreeze', 'snapshotRelease', 'socialFinish']) {
        assert.equal(result[phase].samples - before[phase].samples, 4);
        assert.ok(result[phase].maxMs <= result.publish.maxMs);
      }
      assert.ok(result.boundaryDrain && result.boundaryDrain.budgetMs === 20 &&
        Number.isInteger(result.boundaryDrain.samples));
      assert.equal(typeof result.pipeline.activeMounds, 'number');
      assert.ok(Array.isArray(result.mapDiagnostics));
      const gardenDiag = result.mapDiagnostics.find((m) => m.map === 'garden');
      assert.ok(gardenDiag && Number.isFinite(gardenDiag.mobsMs) && Number.isFinite(gardenDiag.totalMs));
      assert.ok(Number.isInteger(gardenDiag.entities) && Number.isInteger(gardenDiag.drops));
      assert.ok(Array.isArray(result.recentSpikes));
      assert.equal(result.tickInterval.samples, before.tickInterval.samples);
      assert.equal(result.scheduleDelay.samples, before.scheduleDelay.samples);
      assert.equal(result.tickInterval.budgetMs, 20);
      assert.equal(result.scheduleDelay.budgetMs, 20);
      assert.ok(result.cycle.maxMs >= result.tick.maxMs);
      assert.equal(result.windowMs, 60000);
      assert.equal(result.sampleLimit, 65536);
      assert.equal(result.worldThreads, 3);
      // Garden fills its zero-delay areas immediately, activating the worker pool.
      assert.equal(result.worldWorkerThreads, 3);
      for (const [name, budget] of [
        ['tick', 20],
        ['publish', 50],
        ['cycle', 20],
      ]) {
        const summary = result[name];
        assert.equal(summary.budgetMs, budget);
        assert.ok(summary.samples > 0 && summary.samples <= result.sampleLimit);
        for (const key of ['meanMs', 'maxMs', 'p50Ms', 'p95Ms', 'p99Ms']) {
          assert.ok(Number.isFinite(summary[key]) && summary[key] >= 0, `${name}.${key}`);
        }
        assert.ok(summary.p50Ms <= summary.p95Ms && summary.p95Ms <= summary.p99Ms);
        assert.ok(summary.p99Ms <= summary.maxMs && summary.meanMs <= summary.maxMs);
        assert.ok(summary.overBudgetSamples >= 0 && summary.overBudgetSamples <= summary.samples);
        assert.ok(
          Math.abs(summary.overBudgetPercent - (100 * summary.overBudgetSamples) / summary.samples) <
            1e-9,
        );
      }
      const deadline = Date.now() + 5000;
      while (result.cpu.usagePercent === null && Date.now() < deadline) {
        await delay(100);
        result = await performance();
      }
      const health = await (await fetch(host.url + 'world/health')).json();
      assert.equal(result.cpu.model, health.cpu.model);
      assert.equal(result.cpu.logicalCores, health.cpu.logicalCores);
      assert.equal(result.cpu.physicalCores, health.cpu.physicalCores);
      assert.deepEqual(
        result.cpu.cores.map((core) => core.id),
        health.cpu.cores.map((core) => core.id),
      );
      assert.ok(Number.isFinite(result.cpu.usagePercent));
      for (const core of result.cpu.cores) {
        assert.ok(core.usagePercent >= 0 && core.usagePercent <= 100);
      }
      assert.ok(result.cpu.sampleWindowMs > 0 && result.cpu.sampleAgeMs >= 0);
      await clock('mode=realtime');
      const dispatchDeadline = Date.now() + 5000;
      // Idle requests no longer enter the boundary queue. Keep sampling
      // until a request arrives during an actual simulation as well.
      while (
        (result.tickInterval.samples <= before.tickInterval.samples ||
          (tickPublishPipeline === 'on' && result.boundaryRequestWait.samples === 0)) &&
        Date.now() < dispatchDeadline
      ) {
        await delay(13);
        result = await performance();
      }
      assert.ok(result.tickInterval.samples > before.tickInterval.samples);
      assert.ok(result.tickInterval.meanMs > 0 && result.tickInterval.p99Ms > 0);
      assert.ok(result.scheduleDelay.samples > before.scheduleDelay.samples);
      assert.equal(result.pipeline.enabled, tickPublishPipeline === 'on');
      if (tickPublishPipeline === 'on') {
        assert.ok(result.simulationCallbackWait.samples > 0);
        assert.ok(result.boundaryRequestWait.samples > 0);
        assert.ok(result.pipeline.boundaryQueuePeak > 0);
        const cycle = result.slowestPipelineCycle;
        const total = cycle.simulationMs + cycle.handoffMs + cycle.routingMs +
          cycle.boundaryMs + cycle.publishMs;
        assert.ok(Math.abs(cycle.cycleMs - total) < 1e-6);
        assert.ok(cycle.callbackWaitWithinSimulationMs <= cycle.simulationMs);
      } else {
        assert.equal(result.slowestPipelineCycle, null);
      }
      for (const method of ['POST', 'PUT', 'PATCH']) {
        assert.equal(
          (await fetch(host.url + 'world/admin/performance', { method, headers })).status,
          405,
        );
      }
      sql(database, 'UPDATE guests SET is_admin=0 WHERE token=?', [token]);
      assert.equal((await fetch(host.url + 'world/admin/performance', { headers })).status, 403);
    } finally {
      await host?.close();
      await rm(directory, { recursive: true, force: true });
    }
  });
}

test('admin expanded ops: server lifecycle, map cleanup, player controls and auth', async () => {
  const directory = await mkdtemp(path.join(tmpdir(), 'world-admin-ops-'));
  const database = path.join(directory, 'accounts.sqlite');
  let host;
  try {
    host = await startWorldHost({ database });
    const register = (username) => accountFixture(database, username, 'ops-password');
    const admin = await register('OpsAdmin');
    const player = await register('OpsPlayer');
    sql(database, 'UPDATE guests SET is_admin=1 WHERE token=?', [admin.token]);

    const req = (route, { method = 'GET', token = admin.token, body } = {}) =>
      fetch(host.url + 'world/admin/' + route, {
        method,
        headers: {
          ...(token ? { Authorization: 'Bearer ' + token } : {}),
          ...(body === undefined ? {} : { 'Content-Type': 'application/json' }),
        },
        body: body === undefined ? undefined : JSON.stringify(body),
      });

    // Unauthenticated (401) and non-admin (403) must be rejected on all new routes.
    for (const [route, method, body] of [
      ['server/status', 'GET', undefined],
      ['activity?limit=20', 'GET', undefined],
      ['server/restart', 'POST', { delaySeconds: 30 }],
      ['server/shutdown', 'POST', { delaySeconds: 30 }],
      ['server/cancel-restart', 'POST', {}],
      ['maps/garden/clear-mobs', 'POST', {}],
      ['maps/garden/clear-drops', 'POST', {}],
      ['maps/garden/heal-all', 'POST', {}],
      ['maps/pyramid/shift', 'POST', {}],
    ]) {
      assert.equal((await req(route, { method, token: '', body })).status, 401);
      assert.equal((await req(route, { method, token: player.token, body })).status, 403);
    }

    // Catalog includes selfId matching admin's public account id.
    const catalog = await (await req('catalog')).json();
    assert.ok(typeof catalog.selfId === 'string' && catalog.selfId.length > 0);
    const users = (await (await req('users')).json()).users;
    const adminUser = users.find((u) => u.name === 'OpsAdmin');
    const playerUser = users.find((u) => u.name === 'OpsPlayer');
    assert.equal(catalog.selfId, adminUser.id);

    // Non-admin also blocked on user ops.
    for (const [route, method, body] of [
      [`users/${playerUser.id}/kick`, 'POST', {}],
      [`users/${playerUser.id}/kill`, 'POST', {}],
      [`users/${playerUser.id}/heal`, 'POST', {}],
      [`users/${playerUser.id}/teleport`, 'POST', { map: 'garden' }],
      [`users/${playerUser.id}/reset-talents`, 'POST', {}],
      [`users/${playerUser.id}/admin`, 'PATCH', { isAdmin: true }],
    ]) {
      assert.equal((await req(route, { method, token: player.token, body })).status, 403);
    }

    // Server status returns live map stats and null schedule.
    const status0 = await (await req('server/status')).json();
    assert.ok(status0.uptimeSeconds >= 0);
    assert.equal(status0.scheduled, null);
    assert.ok(status0.maps.some((m) => m.id === 'garden' && m.loaded));

    // Activity log endpoint is enabled, returns retention/window stats and never leaks bearer tokens.
    const activityRes = await req('activity?limit=50');
    assert.equal(activityRes.status, 200);
    const activityText = await activityRes.text();
    assert.ok(!activityText.includes(admin.token) && !activityText.includes(player.token),
      'activity log must never leak bearer tokens');
    const activityJson = JSON.parse(activityText);
    assert.equal(activityJson.enabled, true);
    assert.equal(activityJson.stats.retentionDays, 14);
    assert.equal(activityJson.stats.windowMs, 10000);
    assert.ok(Array.isArray(activityJson.entries));

    // Schedule restart, inspect status, cancel, and verify 409 on duplicate cancel.
    assert.equal((await req('server/restart', { method: 'POST', body: { delaySeconds: 999 } })).status, 400);
    const sched = await req('server/restart', {
      method: 'POST',
      body: { delaySeconds: 60, reason: 'planned-check' },
    });
    assert.equal(sched.status, 200);
    const schedBody = await sched.json();
    assert.equal(schedBody.scheduled, true);
    assert.equal(schedBody.mode, 'restart');
    assert.ok(schedBody.auditId > 0);
    const status1 = await (await req('server/status')).json();
    assert.equal(status1.scheduled?.mode, 'restart');
    assert.equal(status1.scheduled?.reason, 'planned-check');

    const cancel1 = await req('server/cancel-restart', { method: 'POST', body: {} });
    assert.equal(cancel1.status, 200);
    assert.equal((await (await req('server/status')).json()).scheduled, null);
    assert.equal((await req('server/cancel-restart', { method: 'POST', body: {} })).status, 409);

    // Map clear-mobs, clear-drops, heal-all, and pyramid shift.
    const clearMobs = await req('maps/garden/clear-mobs', { method: 'POST', body: { includeRare: false } });
    assert.equal(clearMobs.status, 200);
    assert.ok(typeof (await clearMobs.json()).cleared === 'number');
    assert.equal((await req('maps/garden/clear-drops', { method: 'POST', body: {} })).status, 200);
    assert.equal((await req('maps/garden/heal-all', { method: 'POST', body: {} })).status, 200);
    assert.equal((await req('maps/garden/shift', { method: 'POST', body: {} })).status, 400);
    assert.equal((await req('maps/pyramid/shift', { method: 'POST', body: {} })).status, 200);
    assert.equal((await req('maps/pyramid/shift', { method: 'POST', body: {} })).status, 409);

    // Self-demotion & self-kick strictly blocked.
    assert.equal(
      (await req(`users/${adminUser.id}/admin`, { method: 'PATCH', body: { isAdmin: false } })).status,
      400,
    );
    assert.equal((await req(`users/${adminUser.id}/kick`, { method: 'POST', body: {} })).status, 400);

    // Promote player to admin, verify access, then undo via audit log.
    const promote = await req(`users/${playerUser.id}/admin`, { method: 'PATCH', body: { isAdmin: true } });
    assert.equal(promote.status, 200);
    const promoteBody = await promote.json();
    assert.equal(promoteBody.isAdmin, true);
    assert.equal((await req('server/status', { token: player.token })).status, 200);
    assert.equal((await req(`audit/${promoteBody.auditId}/undo`, { method: 'POST', body: {} })).status, 200);
    assert.equal((await req('server/status', { token: player.token })).status, 403);

    // Reset talents with undo.
    assert.equal((await req(`users/${playerUser.id}/reset-talents`, { method: 'POST', body: {} })).status, 400);
    sql(database, 'UPDATE profiles SET experience=100000 WHERE account=?', [player.token]);
    sql(database, 'INSERT INTO talents(account,id) VALUES(?,7)', [player.token]);
    const resetTalents = await req(`users/${playerUser.id}/reset-talents`, { method: 'POST', body: {} });
    assert.equal(resetTalents.status, 200);
    const resetBody = await resetTalents.json();
    assert.equal(sql(database, 'SELECT count(*) FROM talents WHERE account=?', [player.token])[0][0], 0);
    const undoReset = await req(`audit/${resetBody.auditId}/undo`, { method: 'POST', body: {} });
    assert.equal(undoReset.status, 200, await undoReset.clone().text());
    assert.equal(sql(database, 'SELECT count(*) FROM talents WHERE account=?', [player.token])[0][0], 1);

    // Offline player live ops cleanly return 409.
    assert.equal((await req(`users/${playerUser.id}/kick`, { method: 'POST', body: {} })).status, 409);
    assert.equal((await req(`users/${playerUser.id}/kill`, { method: 'POST', body: {} })).status, 409);
    assert.equal((await req(`users/${playerUser.id}/heal`, { method: 'POST', body: {} })).status, 409);
    assert.equal(
      (await req(`users/${playerUser.id}/teleport`, { method: 'POST', body: { map: 'garden' } })).status,
      409,
    );

    // End-to-end live graceful restart (exit code 42 -> serve.mjs automatic respawn).
    const immediate = await req('server/restart', {
      method: 'POST',
      body: { delaySeconds: 0, reason: 'e2e-auto-respawn' },
    });
    assert.equal(immediate.status, 200);
    // Wait for world_host to exit 42 and serve.mjs to respawn a fresh healthy backend.
    let recovered = false;
    const deadline = Date.now() + 12000;
    await new Promise((r) => setTimeout(r, 350));
    while (Date.now() < deadline) {
      try {
        const res = await req('server/status');
        if (res.status === 200 && host.nativeLog.includes('"event":"server-restart"')) {
          const st = await res.json();
          if (st.scheduled === null) {
            recovered = true;
            break;
          }
        }
      } catch {
        /* backend restarting */
      }
      await new Promise((r) => setTimeout(r, 150));
    }
    assert.ok(recovered, 'Expected serve.mjs to respawn world_host after exit code 42');
  } finally {
    await host?.close();
    await rm(directory, { recursive: true, force: true });
  }
});
