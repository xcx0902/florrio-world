import { buildHash } from './protocol.mjs';

// Read-only diagnostic layout for build 4b854d78ea869acd61008ade02181ecdd4f72866.
// Field stores: original f1437/f1949; getters: f651/f735/f837/f969/f1061-f1063,
// f1209-f1214/f1416-f1419; rendering: f878/f1429/f1986/f2337/f2340.
// Evidence: reference/4b854d78/evidence/migration/runtime-layout.json.
export const codecLayout = Object.freeze({
  tableExport: 'yg', clientCodecSlot: 1530, serverCodecSlot: 1531,
});

export const runtimeLayout = Object.freeze({
  buildHash,
  source: 'reference/4b854d78/client.wasm',
  wasmSha256: '7d6966e957e9aab1ad1a084cac416002f1ec402a361933017fad4f2c6615203d',
  importFunctionCount: 362,
  exports: Object.freeze({ memory: 'Nf', constructors: 'Of', allocate: 'Pf', release: 'Qf' }),
  functions: Object.freeze({
    round: 379, pow: 484, updateExperience: 1713, bodyDamage: 1299, statistics: 2353,
    mobDefinition: 491, drawEntity: 1429, drawFly: 6635,
  }),
  globals: Object.freeze({
    world: 5203432, active: 5203428, connectingAlpha: 5250592,
    rechargeWidgetCount: 5083460, rechargeWidgets: 5083468,
    inventory: 5142448, nativeWebPathReady: 5452568,
    transition: 5250020, iris: 5632392,
    totalExperience: 5142432, displayedLevel: 5154012, experienceRemainder: 5154016,
    talents: 5147208, visitedMaps: 5152788,
    connected: 5154168, profileInitialized: 5154176, profileRequested: 5154177,
    profileReady: 5154178, hasPasskey: 5153987, passkeySkipped: 5440745,
    restricted: 5152920, restrictedUntil: 5152912,
    settingsInitialized: 5640236, autoSave: 5640218, selectedLoadout: 4571064,
    loadouts: 5639272, talentTreeX: 5460244, talentTreeY: 5460248, talentTreePan: 5162932,
    canvasCommandBytes: 5021692, canvasCommands: 5021700, mobRarityScale: 4428500,
  }),
  world: Object.freeze({
    entityChunks: 1512, viewCount: 516, views: 524, regionCount: 404, regions: 412,
    componentOwner: 1388, rendererOwner: 1396, clockPresent: 8,
    maxTick: 1352, latestTick: 1356, requestAck: 1436,
  }),
  ecs: Object.freeze({ rechargeCount: 284, recharge: 292,
    webCount: 732, webs: 740, portalCount: 1208, portals: 1216,
    // f1419's mob-state animation table (component 9), separate from component 21.
    animationControl: 440, animationEntries: 444, animationMask: 452 }),
  entity: Object.freeze({
    bytes: 408, chunkCount: 64, chunkSize: 512, indexMask: 32767, chunkShift: 9,
    handle: 28, player: 68, radius: 64, transform: 76, petal: 80, health: 72,
    style: 84, projectile: 100, effects: 96, mob: 92, drop: 104, segment: 108,
    linkedFlags: 60, linkedMask: 8, petalOwner: 148, transformFollow: 136,
    animationFlags: 58, animationMask: 1, // Component 9 / mob_state presence.
  }),
  transform: Object.freeze({
    parent: 12, x: 24, y: 28, angle: 32,
    worldValid: 352, worldX: 360, worldY: 368, worldAngle: 376,
  }),
  player: Object.freeze({
    flags: 16, gaze: 22, equipment: 40, equipmentSlots: 20, descriptorBytes: 2, talents: 24,
    // f1429 passes player+272 to f636, whose face-cache layout is unchanged.
    mouth: 296, expression: 300, rotation: 308, spin: 312,
    poison: 316, dandelion: 320, otherTint: 324,
  }),
  // f1234 normalizes bytes13/14 as health/shield; byte12 mask0x02 gates bars.
  health: Object.freeze({ amount: 13, shield: 14, flags: 12 }),
  radius: Object.freeze({ value: 16 }),
  effects: Object.freeze({ flags: 12 }),
  style: Object.freeze({ flags: 12, layer: 13, visible: 24 }),
  petal: Object.freeze({ type: 12, rarity: 13, renderer: 24 }),
  projectile: Object.freeze({
    flags: 13, type: 12, renderer: 24,
    // Original f1429 installs these tables for native projectile types 1, 2, 5, 6, 8.
    vtables: Object.freeze({ dandelion: 4515064, hornet: 4427948, bumble: 4515084,
      mantis: 4515104, shell: 4515124 }),
  }),
  mob: Object.freeze({ type: 12, rarity: 13, renderer: 32,
    vtables: Object.freeze({ leech: 4428716 }) }),
  wormRenderer: Object.freeze({ mouth: 24, trailPoints: 40, fade: 124 }),
  drop: Object.freeze({ type: 17, rarity: 18, variant: 19, collected: 16, count: 12, renderer: 32 }),
  web: Object.freeze({ flags: 12, opacity: 20 }),
  portal: Object.freeze({ rgb: 12, colorBytes: 3, phase: 24 }),
  region: Object.freeze({ type: 24, asset: 32, initialized: 56 }),
  view: Object.freeze({ flags: 44, followedEntity: 100, cameraX: 112, cameraY: 48, zoom: 160 }),
  recharge: Object.freeze({ index: 12, flags: 152, health: 16, progress: 14, counter: 148 }),
  rechargeWidget: Object.freeze({
    bytes: 384, index: 4, health: 300, progress: 304,
    type: 0, rarity: 1, visible: 24, counter: 20, state: 376,
  }),
  talents: Object.freeze({ count: 112, treeStride: 56 }),
  loadout: Object.freeze({ count: 20, slots: 20, bytes: 44, descriptorBytes: 2, zoom: 40 }),
  loadingUi: Object.freeze({
    alpha: Object.freeze([5250516, 5250592, 5250664, 5250736]),
    connectingAuxiliary: 5250596,
  }),
  debugger: Object.freeze({
    worldReaderQueue: 0x101c6d, worldReaderInstall: 0x10296e,
    worldReaderDelta: 0x102982, worldReaderPosition: 0x1101f7,
  }),
  inventory: Object.freeze({ types: 119, rarities: 10 }),
  renderer: Object.freeze({
    ownerOffset: 28288, entityCapacity: 156, lightningCount: 164, lightningEffects: 172,
    lightningBytes: 32, lightningCreated: 0,
    cameraX: 4, cameraY: 8, cameraZoom: 12, cameraWidth: 20, cameraHeight: 24,
    monotonicMilliseconds: 40, unixSeconds: 64,
  }),
});
