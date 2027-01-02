// Recover the frozen client's level rules without running its startup or UI.
// Only added exports are executed; any unexpected import call fails closed.
import assert from 'node:assert/strict';
import { createHash } from 'node:crypto';
import fs from 'node:fs/promises';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { runtimeLayout } from './runtime-layout.mjs';

const root = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
const source = runtimeLayout.source;
const expectedSha = runtimeLayout.wasmSha256;
const functions = runtimeLayout.functions;
const globals = runtimeLayout.globals;
const headerPath = path.join(root, 'server/core/level_stats.hpp');
const wrapperPath = path.join(root, 'server/world/level_stats.hpp');
const evidencePath = path.join(root, path.dirname(source), 'evidence/runtime/player-level-stats.json');
const wasm = await fs.readFile(path.join(root, source));
const sha = bytes => createHash('sha256').update(bytes).digest('hex');
assert.equal(sha(wasm), expectedSha, 'Function indices and memory addresses belong to one frozen build');

function readLeb(bytes, cursor) {
  let value = 0, shift = 0;
  for (;;) {
    const byte = bytes[cursor++];
    value += (byte & 127) * 2 ** shift;
    if (!(byte & 128)) return [value, cursor];
    shift += 7;
    assert(shift <= 35, 'Invalid unsigned LEB128');
  }
}
function leb(value) {
  const bytes = [];
  do {
    let byte = value & 127;
    value = Math.floor(value / 128);
    if (value) byte |= 128;
    bytes.push(byte);
  } while (value);
  return Buffer.from(bytes);
}
const sections = [];
for (let cursor = 8; cursor < wasm.length;) {
  const start = cursor, id = wasm[cursor++];
  const [size, payload] = readLeb(wasm, cursor);
  sections.push({ id, start, payload, end: payload + size });
  cursor = payload + size;
}
const exportSection = sections.find(section => section.id === 7);
const [exportCount, exportEntries] = readLeb(wasm, exportSection.payload);
const addedExports = [
  ['level_pow', functions.pow], ['level_round', functions.round],
  ['level_update_xp', functions.updateExperience],
];
const addedBytes = addedExports.map(([name, index]) => {
  const nameBytes = Buffer.from(name);
  return Buffer.concat([leb(nameBytes.length), nameBytes, Buffer.from([0]), leb(index)]);
});
const exportPayload = Buffer.concat([
  leb(exportCount + addedExports.length), wasm.subarray(exportEntries, exportSection.end), ...addedBytes,
]);
const exportedWasm = Buffer.concat([
  wasm.subarray(0, exportSection.start), Buffer.from([7]), leb(exportPayload.length), exportPayload,
  wasm.subarray(exportSection.end),
]);
const module = await WebAssembly.compile(exportedWasm);
const imports = {};
for (const entry of WebAssembly.Module.imports(module)) {
  assert.equal(entry.kind, 'function');
  imports[entry.module] ??= {};
  imports[entry.module][entry.name] = () => { throw new Error(`Unexpected import ${entry.module}.${entry.name}`); };
}
const instance = await WebAssembly.instantiate(module, imports);
const pow = instance.exports.level_pow;
const round = instance.exports.level_round;
const memory = new DataView(instance.exports[runtimeLayout.exports.memory].buffer);
const levels = [];
const step = pow(243, 0.0136986301369863); // Literal f64 0x1.c0e070381c0ep-7, original f1299.
for (let level = 0; level <= 55; ++level) {
  const growth = pow(step, Math.max(0, Math.min(level, 55) - 1));
  levels.push({ level, growth, health: round(growth * 200), bodyDamage: growth * 25 });
}
const thresholds = [0];
const costs = [];
let cumulative = 0;
for (let level = 1; level < 200; ++level) {
  let cost = 15;
  if (level >= 2) {
    const integer = round(pow(1.05, 2 * level - 1) * (82 * level + 21));
    const scale = 10 ** (String(integer).length - 2);
    cost = Math.floor(integer / scale + 0.5) * scale;
  }
  costs.push(cost);
  cumulative += cost;
  assert(Number.isSafeInteger(cumulative));
  thresholds.push(cumulative);
}
function observedLevel(experience) {
  memory.setBigInt64(globals.totalExperience, -1n, true);
  memory.setUint32(globals.displayedLevel, 1, true);
  memory.setBigInt64(globals.experienceRemainder, 0n, true);
  // f2588 uses the delta between total XP and the previous total. Set the prior
  // total to -1 and the remainder to -1 so its addition yields the requested XP.
  memory.setBigInt64(globals.experienceRemainder, -1n, true);
  instance.exports.level_update_xp(BigInt(experience));
  return memory.getUint32(globals.displayedLevel, true);
}
assert.equal(observedLevel(0), 1);
for (let index = 1; index < thresholds.length; ++index) {
  assert.equal(observedLevel(thresholds[index] - 1), index);
  assert.equal(observedLevel(thresholds[index]), index + 1);
}
assert.equal(observedLevel(Number.MAX_SAFE_INTEGER), 200);

const codeSection = sections.find(section => section.id === 10);
const [bodyCount, firstBody] = readLeb(wasm, codeSection.payload);
let cursor = firstBody;
const bodies = new Map();
// This frozen build imports only functions; its count is tied to the runtime layout.
const firstFunction = runtimeLayout.importFunctionCount;
assert.equal(WebAssembly.Module.imports(module).length, firstFunction);
for (let index = firstFunction; index < firstFunction + bodyCount; ++index) {
  const [size, start] = readLeb(wasm, cursor);
  bodies.set(index, { function: index, fileOffset: start, bytes: size,
    sha256: sha(wasm.subarray(start, start + size)) });
  cursor = start + size;
}
const evidence = {
  schemaVersion: 1, source, buildHash: runtimeLayout.buildHash, wasmSha256: expectedSha,
  method: `Added exports in memory only; executed original f${functions.round}(round), f${functions.pow}(pow), f${functions.updateExperience}(XP decoder) with all imports throwing. No client startup, UI or network executed.`,
  functions: [functions.round, functions.pow, functions.bodyDamage, functions.updateExperience,
    functions.statistics].map(index => bodies.get(index)),
  observed: {
    maximumDisplayedLevel: 200, statCapLevel: 55,
    levelExponent: 'max(0,min(displayedLevel,55)-1)',
    growth: 'pow(pow(243,0x1.c0e070381c0ep-7),levelExponent)',
    normalModeHealth: 'round(200*growth)', normalModeBodyDamage: '25*growth',
    talentHealth: 'round(growth*(round(100*pow(1.3,healthRank))*2)); tooltip multiplier already equals round(100*pow(1.3,healthRank))/100',
    trainingModeGrowthBase: 3.6,
    xpCost: 'displayedLevel<2 ? 15 : roundToTwoSignificantDecimalDigits(round(pow(1.05,2*displayedLevel-1)*(82*displayedLevel+21)))',
    xpBoundaryChecks: 398,
  },
  limitations: [
    'The stats are formula constants in code, not a pre-existing level table. The generated table preserves execution of the original client math routines.',
    'Level 0 is treated like level 1 for base stats. Displayed level from XP starts at 1 and caps at 200 in this snapshot.',
    `Normal-world rules are emitted. Training mode selects growth base 3.6 instead of 243 in f${functions.bodyDamage}/f${functions.statistics}.`,
    'These are unmodified base stats; talents and petal passives must be applied separately.',
    'The cached wiki Level page differs: its level-1 body damage10 and XP table do not match this current client snapshot.',
  ],
  levels, experienceCosts: costs, cumulativeExperienceThresholds: thresholds,
};
const header = `// Generated by tools/client/extract-level-stats.mjs; do not edit.
// Frozen client SHA-256: ${expectedSha}
#pragma once
#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>

namespace florr::core {
struct LevelBaseStats {
  double health;
  double body_damage;
};
inline constexpr std::array<LevelBaseStats, 56> base_stats_by_level{{
${levels.map(value => `    {${value.health}.0, ${value.bodyDamage}},  // ${value.level}`).join('\n')}
}};
inline constexpr std::array<double, 56> level_growth{{
${levels.map(value => `    ${value.growth},  // ${value.level}`).join('\n')}
}};
inline constexpr std::array<std::int64_t, 200> level_experience_thresholds{{
${thresholds.map((value, index) => `    ${value}LL,  // level ${index + 1}`).join('\n')}
}};
inline constexpr LevelBaseStats level_base_stats(std::uint32_t level) {
  return base_stats_by_level[std::min<std::uint32_t>(level, 55)];
}
// f${functions.statistics} rounds the talent's 100-point coefficient before applying level growth.
// Applying a talent to the already-rounded base health can produce a wrong HP.
inline double level_health(std::uint32_t level, double health_multiplier = 1) {
  const auto coefficient = std::round(100 * health_multiplier);
  return std::round(level_growth[std::min<std::uint32_t>(level, 55)] * (coefficient + coefficient));
}
inline std::uint32_t level_from_experience(std::int64_t experience) {
  const auto next = std::upper_bound(level_experience_thresholds.begin(),
                                     level_experience_thresholds.end(), std::max<std::int64_t>(0, experience));
  return static_cast<std::uint32_t>(next - level_experience_thresholds.begin());
}
}  // namespace florr::core
`;
const wrapper = `// Generated by tools/client/extract-level-stats.mjs; do not edit.
#pragma once
#include "core/level_stats.hpp"

namespace florr::world {
using core::LevelBaseStats;
using core::base_stats_by_level;
using core::level_base_stats;
using core::level_experience_thresholds;
using core::level_from_experience;
using core::level_growth;
using core::level_health;
}  // namespace florr::world
`;
const evidenceJson = `${JSON.stringify(evidence, null, 2)}\n`;
if (process.argv.includes('--check')) {
  assert.equal(await fs.readFile(headerPath, 'utf8'), header, 'Generated level header is stale');
  assert.equal(await fs.readFile(wrapperPath, 'utf8'), wrapper, 'Generated world level wrapper is stale');
  // The evidence report is generated locally and omitted from a fresh checkout.
  try {
    assert.equal(await fs.readFile(evidencePath, 'utf8'), evidenceJson, 'Generated level evidence is stale');
  } catch (error) {
    if (error.code !== 'ENOENT') throw error;
  }
  console.log('Player level stats match the frozen WASM; all 398 XP boundaries passed.');
} else {
  await fs.writeFile(headerPath, header);
  await fs.writeFile(wrapperPath, wrapper);
  await fs.writeFile(evidencePath, evidenceJson);
  console.log(`Extracted ${levels.length} base stat entries and ${thresholds.length} XP thresholds.`);
}
