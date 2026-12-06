#!/usr/bin/env node
// Compile the frozen Garden TMJ + tileset into the server's authoritative map
// asset. This is a pure, deterministic transformation of the original files:
// it never edits reference/. Collision comes from the tileset's per-tile
// objectgroup shapes for tiles that do not declare covers_everything, plus the
// map's explicit collisions objectgroup. Ground tiles (covers_everything) are
// walkable and carry no collision shape.
import { createHash } from 'node:crypto';
import { readFile, writeFile } from 'node:fs/promises';
import path from 'node:path';
import { gunzipSync } from 'node:zlib';
import { fileURLToPath } from 'node:url';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
const packagePath = path.join(root, 'data/maps/garden.package.json');
const outputPath = path.join(root, 'data/maps/garden.compiled.json');
const pkg = JSON.parse(await readFile(packagePath, 'utf8'));
const sourcePath = path.join(root, pkg.source.path);
const sourceBytes = await readFile(sourcePath);
const sourceSha = createHash('sha256').update(sourceBytes).digest('hex');
if (sourceSha !== pkg.source.sha256 || sourceBytes.length !== pkg.source.bytes) {
  throw new Error(`Garden TMJ identity mismatch: ${sourceSha} / ${sourceBytes.length}`);
}
const map = JSON.parse(sourceBytes.toString('utf8'));
const tilesetPath = path.join(path.dirname(sourcePath), '..', 'tiles', 'tileset.tsj');
const tilesetBytes = await readFile(tilesetPath);
const tilesetSha = createHash('sha256').update(tilesetBytes).digest('hex');
const tileset = JSON.parse(tilesetBytes.toString('utf8'));
const tilesById = new Map(tileset.tiles.map((tile) => [tile.id, tile]));
const propertiesOf = (entry) =>
  Object.fromEntries((entry.properties ?? []).map((property) => [property.name, property.value]));
const round = (value) => Math.round(value * 1000) / 1000;

function gidTiles(layer) {
  if (layer.type !== 'tilelayer') return [];
  const bytes = gunzipSync(Buffer.from(layer.data, 'base64'));
  if (bytes.length % 4 !== 0) throw new Error(`Tile layer ${layer.name} is not u32 aligned`);
  const gids = [];
  for (let offset = 0; offset < bytes.length; offset += 4) gids.push(bytes.readUInt32LE(offset));
  return gids;
}

function tilePoint(x, y, flags) {
  // Tiled stores flip flags in the high bits. Apply them in Tiled's documented
  // order: diagonal swap first, then horizontal/vertical. Coordinates are in
  // tileset pixels (256), then scaled to the map's 512-unit tile grid.
  if (flags & 0x20000000) [x, y] = [y, x];
  if (flags & 0x80000000) x = 256 - x;
  if (flags & 0x40000000) y = 256 - y;
  return [round(x * 2), round(y * 2)];
}

function objectPoints(object) {
  if (Array.isArray(object.polygon)) {
    return object.polygon.map((point) => [object.x + point.x, object.y + point.y]);
  }
  const width = Number(object.width ?? 0);
  const height = Number(object.height ?? 0);
  return [
    [object.x, object.y],
    [object.x + width, object.y],
    [object.x + width, object.y + height],
    [object.x, object.y + height],
  ];
}

const collision = [];
const collisionSources = {};
for (const layer of map.layers) {
  if (layer.type !== 'tilelayer') continue;
  if (propertiesOf(layer).collisions === false) continue;
  const gids = gidTiles(layer);
  if (gids.length !== map.width * map.height) {
    throw new Error(`Tile layer ${layer.name} has ${gids.length} cells`);
  }
  for (let index = 0; index < gids.length; ++index) {
    const gid = gids[index];
    if (!gid) continue;
    const flags = gid & 0xe0000000;
    const raw = gid & 0x1fffffff;
    if (!raw) continue;
    const tile = tilesById.get(raw - 1);
    if (!tile) throw new Error(`Unknown tile gid ${raw} in ${layer.name}`);
    if (propertiesOf(tile).covers_everything === true) continue;
    const objectgroup = tile.objectgroup;
    if (!objectgroup) continue;
    const tileX = index % map.width;
    const tileY = Math.floor(index / map.width);
    for (const object of objectgroup.objects) {
      const points = objectPoints(object).map(([x, y]) => {
        const [localX, localY] = tilePoint(x, y, flags);
        return [round(tileX * 512 + localX), round(tileY * 512 + localY)];
      });
      if (points.length < 3) continue;
      collision.push(points);
      collisionSources[tile.image] = (collisionSources[tile.image] ?? 0) + 1;
    }
  }
}
for (const layer of map.layers) {
  if (layer.type !== 'objectgroup' || !['collisions', 'collision'].includes(layer.name)) continue;
  for (const object of layer.objects) {
    const points = objectPoints(object).map(([x, y]) => [round(x), round(y)]);
    if (points.length >= 3) collision.push(points);
  }
}

const objectsOf = (name) => map.layers.filter((layer) => layer.name === name && layer.type === 'objectgroup').flatMap((layer) => layer.objects);
const respawnAreas = objectsOf('warps')
  .filter((object) => object.type === 'respawn_area')
  .map((object) => ({
    x: round(object.x),
    y: round(object.y),
    width: round(object.width),
    height: round(object.height),
    center: [round(object.x + object.width / 2), round(object.y + object.height / 2)],
  }));
const checkpoints = objectsOf('checkpoints')
  .filter((object) => object.type === 'checkpoint')
  .map((object) => {
    const properties = propertiesOf(object);
    return {
      x: round(object.x),
      y: round(object.y),
      width: round(object.width ?? 0),
      height: round(object.height ?? 0),
      level: Number(properties.level ?? 1),
      center: [round(object.x + (object.width ?? 0) / 2), round(object.y + (object.height ?? 0) / 2)],
    };
  });
const warps = objectsOf('warps')
  .filter((object) => object.type === 'warp' || object.type === 'warp_destination')
  .map((object) => {
    const properties = propertiesOf(object);
    return {
      name: object.name,
      kind: object.type,
      x: round(object.x),
      y: round(object.y),
      map: properties.map ?? null,
      warpPoint: properties.warp_point ?? null,
    };
  });
const spawnAreas = [...objectsOf('mobs'), ...objectsOf('mobs2')]
  .filter((object) => object.type === 'spawn_mobs')
  .map((object) => {
    const properties = propertiesOf(object);
    const points = Array.isArray(object.polygon)
      ? object.polygon.map((point) => [round(object.x + point.x), round(object.y + point.y)])
      : objectPoints(object).map(([x, y]) => [round(x), round(y)]);
    return {
      x: round(object.x),
      y: round(object.y),
      points,
      mobs: String(properties.mobs ?? ''),
      density: Number(properties.density ?? 1),
      difficulty: Number(properties.difficulty ?? 0),
      team: Number(properties.team ?? 0),
      extraSpawnDelay: Number(properties.extra_spawn_delay ?? 0),
    };
  });

const spawn = respawnAreas[0]?.center;
if (!spawn) throw new Error('Garden has no respawn_area');
const margin = 2048;
const playable = {
  minX: Math.max(0, spawn[0] - margin),
  minY: Math.max(0, spawn[1] - margin),
  maxX: Math.min(map.width * 512, spawn[0] + margin),
  maxY: Math.min(map.height * 512, spawn[1] + margin),
};
const layerCounts = {};
for (const layer of map.layers) {
  if (layer.type === 'tilelayer') {
    const gids = gidTiles(layer);
    layerCounts[layer.name] = gids.filter((gid) => gid !== 0).length;
  }
}
const compiled = {
  schema: 'world.compiled-map/1',
  mapId: 'garden',
  source: {
    path: pkg.source.path,
    sha256: sourceSha,
    bytes: sourceBytes.length,
    tileset: {
      path: path.relative(root, tilesetPath).split(path.sep).join('/'),
      sha256: tilesetSha,
      bytes: tilesetBytes.length,
    },
  },
  grid: { width: map.width, height: map.height, tileWidth: 512, tileHeight: 512 },
  bounds: { minX: 0, minY: 0, maxX: map.width * 512, maxY: map.height * 512 },
  playableRegion: playable,
  spawn,
  respawnAreas,
  checkpoints,
  warps,
  spawnAreas,
  collision,
  stats: {
    collisionPolygons: collision.length,
    collisionSources,
    layers: layerCounts,
    spawnAreas: spawnAreas.length,
    checkpoints: checkpoints.length,
    warps: warps.length,
  },
};
const text = JSON.stringify(compiled) + '\n';
const compiledSha = createHash('sha256').update(text).digest('hex');
await writeFile(outputPath, text);
pkg.status = 'compiled';
pkg.version = '2026.12.06-w2g2';
pkg.compiled = {
  path: 'garden.compiled.json',
  sha256: compiledSha,
  bytes: Buffer.byteLength(text),
  polygons: collision.length,
};
pkg.note = 'Garden TMJ and tileset compiled into collision/spawn/checkpoint/warp data. The host never reads reference/ at runtime.';
await writeFile(packagePath, JSON.stringify(pkg, null, 2) + '\n');
console.log(JSON.stringify({ output: path.relative(root, outputPath), sha256: compiledSha, bytes: Buffer.byteLength(text), polygons: collision.length, spawn }));
