import { buildHash } from './protocol.mjs';

// Read-only diagnostic layout for build 8446a53529c8f53465a40f7f69c48cf565c97db0.
// Field stores: original f1554/f2348; getters: f654/f745/f849/f999/f1102-f1104,
// f1264-f1269/f1547/f1550; rendering: f635/f876/f1582/f2360/f2168/f2049.
// Evidence: reference/2026-12-06/evidence/client-update/observer-runtime-layout.json.
export const codecLayout = Object.freeze({
  tableExport: 'yg', clientCodecSlot: 1288, serverCodecSlot: 1289,
});

export const runtimeLayout = Object.freeze({
  buildHash,
  source: 'reference/2026-12-06/client.wasm',
  wasmSha256: '939a7deaf140663c709800868710cceb4e168a6f8e602c131cbc440097a3fead',
  importFunctionCount: 362,
  exports: Object.freeze({ memory: 'Nf', constructors: 'Of', allocate: 'Qf', release: 'Pf' }),
  functions: Object.freeze({
    round: 379, pow: 484, updateExperience: 2593, bodyDamage: 1300, statistics: 3473,
    mobDefinition: 487, drawEntity: 1582, drawFly: 6856,
  }),
  globals: Object.freeze({
    world: 5034248, active: 5034240, connectingAlpha: 4691376,
    rechargeWidgetCount: 5421292, rechargeWidgets: 5421300,
    inventory: 4980224, nativeWebPathReady: 4929220,
    transition: 4690800, iris: 5647224,
    totalExperience: 4980208, displayedLevel: 4991788, experienceRemainder: 4991792,
    talents: 4984984, visitedMaps: 4990564,
    connected: 4991944, profileInitialized: 4991952, profileRequested: 4991953,
    profileReady: 4991954, hasPasskey: 4991763, passkeySkipped: 5442201,
    restricted: 4990696, restrictedUntil: 4990688,
    settingsInitialized: 5644692, autoSave: 5644674, selectedLoadout: 4584808,
    loadouts: 5643728, talentTreeX: 4932224, talentTreeY: 4932228, talentTreePan: 4939492,
    canvasCommandBytes: 4628772, canvasCommands: 4628780, mobRarityScale: 4421380,
  }),
  world: Object.freeze({
    entityChunks: 1512, viewCount: 956, views: 964, regionCount: 824, regions: 832,
    rechargeCount: 204, recharge: 212, componentOwner: 1388, rendererOwner: 1396, clockPresent: 10,
    maxTick: 1352, latestTick: 1356, requestAck: 1436,
  }),
  ecs: Object.freeze({ webCount: 464, webs: 472, portalCount: 1176, portals: 1184,
    animationControl: 992, animationEntries: 996, animationMask: 1004 }),
  entity: Object.freeze({
    bytes: 408, chunkCount: 64, chunkSize: 512, indexMask: 32767, chunkShift: 9,
    handle: 28, player: 84, radius: 72, transform: 76, petal: 80, health: 68,
    style: 64, projectile: 104, effects: 108, mob: 96, drop: 92, segment: 88,
    linkedFlags: 59, linkedMask: 64, petalOwner: 148, transformFollow: 136,
    animationFlags: 59, animationMask: 16,
  }),
  transform: Object.freeze({
    parent: 12, x: 40, y: 24, angle: 32,
    worldValid: 352, worldX: 360, worldY: 368, worldAngle: 376,
  }),
  player: Object.freeze({
    flags: 16, gaze: 12, equipment: 48, equipmentSlots: 20, descriptorBytes: 2, talents: 32,
    mouth: 304, expression: 308, rotation: 316, spin: 320,
    poison: 324, dandelion: 328, otherTint: 332,
  }),
  // f1276 normalizes bytes13/14 as health/shield; f2409 gates bars on byte12 mask0x02.
  health: Object.freeze({ amount: 13, shield: 14, flags: 12 }),
  radius: Object.freeze({ value: 16 }),
  effects: Object.freeze({ flags: 12 }),
  style: Object.freeze({ flags: 13, layer: 12, visible: 24 }),
  petal: Object.freeze({ type: 13, rarity: 14, renderer: 24 }),
  projectile: Object.freeze({
    flags: 12, type: 13, renderer: 24,
    // Original f1582 installs these tables for native projectile types 1, 2, 5, 6, 8.
    vtables: Object.freeze({ dandelion: 4532752, hornet: 4433740, bumble: 4532772,
      mantis: 4532792, shell: 4532812 }),
  }),
  mob: Object.freeze({ type: 13, rarity: 14, renderer: 32,
    vtables: Object.freeze({ leech: 4446752 }) }),
  wormRenderer: Object.freeze({ mouth: 24, trailPoints: 40, fade: 124 }),
  drop: Object.freeze({ type: 16, rarity: 17, variant: 18, collected: 19, count: 12, renderer: 32 }),
  web: Object.freeze({ flags: 12, opacity: 20 }),
  portal: Object.freeze({ rgb: 12, colorBytes: 3, phase: 24 }),
  region: Object.freeze({ type: 12, asset: 20, initialized: 56 }),
  view: Object.freeze({ flags: 160, followedEntity: 64, cameraX: 40, cameraY: 112, zoom: 76 }),
  recharge: Object.freeze({ index: 18, flags: 148, health: 19, progress: 16, counter: 12 }),
  rechargeWidget: Object.freeze({
    bytes: 384, index: 4, health: 300, progress: 304,
    type: 0, rarity: 1, visible: 24, counter: 20, state: 376,
  }),
  talents: Object.freeze({ count: 112, treeStride: 56 }),
  loadout: Object.freeze({ count: 20, slots: 20, bytes: 44, descriptorBytes: 2, zoom: 40 }),
  loadingUi: Object.freeze({
    alpha: Object.freeze([4691300, 4691376, 4691448, 4691520]),
    connectingAuxiliary: 4691380,
  }),
  debugger: Object.freeze({
    worldReaderQueue: 0x11b9c6, worldReaderInstall: 0x11c6b5,
    worldReaderDelta: 0x11c6c8, worldReaderPosition: 0x129cd4,
  }),
  inventory: Object.freeze({ types: 119, rarities: 10 }),
  renderer: Object.freeze({
    ownerOffset: 24864, entityCapacity: 156, lightningCount: 164, lightningEffects: 172,
    lightningBytes: 32, lightningCreated: 0,
    cameraX: 4, cameraY: 8, cameraZoom: 12, cameraWidth: 20, cameraHeight: 24,
    monotonicMilliseconds: 128, unixSeconds: 136,
  }),
});
