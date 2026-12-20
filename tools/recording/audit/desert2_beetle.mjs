import { createReadStream, writeFileSync } from 'node:fs';
import { createInterface } from 'node:readline';

const [input, output] = process.argv.slice(2);
if (!input || !output) {
  throw new Error('Usage: node tools/recording/audit/desert2_beetle.mjs entities.ndjson report.json');
}

const clocks = new Map();
const updates = [];
const fields = ['angle', 'health', 'mob_state', 'radius'];
const frameKey = row => `${row.group}:${row.epoch}:${row.tick}`;
for await (const line of createInterface({ input: createReadStream(input) })) {
  const row = JSON.parse(line);
  const named = row.namedFields ?? {};
  if (named.monotonic_milliseconds !== undefined) {
    clocks.set(frameKey(row), named.monotonic_milliseconds / 1000);
  }
  const values = {};
  for (const field of fields) {
    if (named[field] !== undefined) values[field] = named[field];
    else if (row[field] !== undefined) values[field] = row[field];
  }
  const x = named.position_x ?? row.x;
  const y = named.position_y ?? row.y;
  if (x !== undefined) values.x = x;
  if (y !== undefined) values.y = y;
  if (row.mob) values.mob = row.mob;
  if (Object.keys(values).length) updates.push({ row, values });
}
updates.sort((a, b) => a.row.epoch - b.row.epoch || a.row.tick - b.row.tick ||
  a.row.sequence - b.row.sequence || a.row.offset - b.row.offset);

const tracks = new Map();
for (const { row, values } of updates) {
  const key = `${row.group}:${row.epoch}:${row.handle}`;
  const track = tracks.get(key) ?? { state: { health: 255, mob_state: 0 }, rows: new Map() };
  if (row.componentMask !== undefined) {
    track.state.full = row.tick;
    track.state.health = row.healthBytes?.[0] ?? 255;
    track.state.mob_state = 0;
  }
  Object.assign(track.state, values);
  track.rows.set(row.tick, {
    ...track.state, tick: row.tick, sequence: row.sequence, offset: row.offset,
    relativeMs: row.relativeMs, nativeSeconds: clocks.get(frameKey(row)),
    explicit: values.x !== undefined || values.y !== undefined,
  });
  tracks.set(key, track);
}

const wrap = angle => Math.atan2(Math.sin(angle), Math.cos(angle));
const distance = (a, b) => Math.hypot(a.x - b.x, a.y - b.y);
const validInterval = (a, b) => a && b && b.tick === a.tick + 1 && a.explicit && b.explicit &&
  a.full === b.full && a.health === 255 && b.health === 255 &&
  b.nativeSeconds - a.nativeSeconds > .005 && b.nativeSeconds - a.nativeSeconds < .1;
const quantile = (values, p) => {
  const sorted = values.filter(Number.isFinite).sort((a, b) => a - b);
  return sorted.length ? sorted[Math.round((sorted.length - 1) * p)] : null;
};
const samples = [];
const acquisitions = [];
let identifiedBeetles = 0;
for (const [key, track] of tracks) {
  if (track.state.mob?.type !== 10) continue;
  ++identifiedBeetles;
  const flower = tracks.get(`${key.slice(0, key.lastIndexOf(':'))}:17894063`)?.rows;
  if (!flower) continue;
  const history = [...track.rows.values()].sort((a, b) => a.tick - b.tick);
  for (let index = 1; index < history.length; ++index) {
    const a = history[index - 1];
    const b = history[index];
    const target = flower.get(b.tick);
    if (!validInterval(a, b) || !target) continue;
    const dt = b.nativeSeconds - a.nativeSeconds;
    const angle = b.angle / 65536 * 2 * Math.PI;
    const error = wrap(Math.atan2(target.y - b.y, target.x - b.x) - angle);
    const vx = (b.x - a.x) / dt;
    const vy = (b.y - a.y) / dt;
    const sample = {
      handle: Number(key.slice(key.lastIndexOf(':') + 1)), rarity: b.mob.rarity,
      radius: b.radius, tick: b.tick, sequence: b.sequence, offset: b.offset,
      relativeMs: b.relativeMs, nativeSeconds: b.nativeSeconds, dt,
      position: [b.x, b.y], previousPosition: [a.x, a.y],
      targetPosition: [target.x, target.y], angle,
      targetError: error, speed: Math.hypot(vx, vy),
      angularVelocity: wrap((b.angle - a.angle) / 65536 * 2 * Math.PI) / dt,
      targetDistance: distance(b, target),
    };
    if (a.mob_state === 0 && b.mob_state === 1) {
      const previousTarget = flower.get(a.tick);
      acquisitions.push({
        ...sample, previousTargetDistance: previousTarget ? distance(a, previousTarget) : null,
      });
    }
    const before = history[index - 2];
    if (a.mob_state !== 1 || b.mob_state !== 1 || !validInterval(before, a)) continue;
    const priorDt = a.nativeSeconds - before.nativeSeconds;
    const retention = .992 ** (dt * 1000);
    const drive = [
      (vx - retention * (a.x - before.x) / priorDt) / (1 - retention),
      (vy - retention * (a.y - before.y) / priorDt) / (1 - retention),
    ];
    sample.inferredDrive = drive;
    sample.forwardDrive = drive[0] * Math.cos(angle) + drive[1] * Math.sin(angle);
    sample.driveHeadingError = Math.atan2(
      drive[1] * Math.cos(angle) - drive[0] * Math.sin(angle), sample.forwardDrive);
    samples.push(sample);
  }
}

const clean = samples.filter(row => row.relativeMs > 345000 && row.relativeMs < 365000 &&
  row.targetDistance < 450 && Math.abs(row.angularVelocity) > 1.1 &&
  Math.abs(row.angularVelocity) < 1.5 && Math.abs(row.forwardDrive) < 1500);
const aligned = clean.filter(row => row.forwardDrive > 80);
const acquisitionTicks = new Set([1103126, 1103612, 1103659, 1104468, 1107474]);
const report = {
  schema: 'world.desert2-beetle-audit/1',
  recording: 'data/local/recording/Desert-2/events.ndjson',
  recordingSha256: '9cd14f49b78e0ff2a7752403422a7f9fac0bb5b29b8fed93dcca0d3007e17eea',
  requestedBuildSpec: 'data/local/build-spec/212d14f1de18e2c7d78b5debf568416cfb14e2d0.json',
  scope: {
    identifiedBeetles, flowerHandle: 17894063,
    motionWindowRelativeMs: [345000, 365000], maximumMotionTargetDistance: 450,
    notes: [
      'Input is the existing factory_wire.py entity export with named plain component readers.',
      'The protocol export is partial; unrecognized records are not interpreted or negative evidence.',
      'Only healthy same-full adjacent explicit geometry intervals use the native world clock.',
      'Inverse drive uses successive interval-average velocities, so its magnitude is an approximation.',
      'Acquisition witnesses are state transitions, not a uniquely recovered exact sight boundary.',
    ],
  },
  motion: {
    cleanTurningSamples: clean.length, alignedDriveSamples: aligned.length,
    medianAbsoluteAngularVelocity: quantile(clean.map(row => Math.abs(row.angularVelocity)), .5),
    medianDriveHeadingErrorDegrees: quantile(aligned.map(row => row.driveHeadingError * 180 / Math.PI), .5),
    driveAlignmentByTurnSign: [-1, 1].map(sign => {
      const rows = aligned.filter(row => Math.sign(row.angularVelocity) === sign);
      return { sign, samples: rows.length, medianErrorDegrees:
        quantile(rows.map(row => row.driveHeadingError * 180 / Math.PI), .5) };
    }),
    errorBins: Array.from({ length: 9 }, (_, index) => {
      const rows = clean.filter(row => Math.floor(Math.abs(row.targetError) * 18 / Math.PI) === index);
      return { minimumDegrees: index * 10, samples: rows.length,
        medianSpeed: quantile(rows.map(row => row.speed), .5),
        medianForwardDrive: quantile(rows.map(row => row.forwardDrive), .5) };
    }),
    behindTargetWitnesses: samples.filter(row => row.handle === 21768378 &&
      row.tick >= 1103613 && row.tick <= 1103616),
  },
  acquisitionWitnesses: acquisitions.filter(row => acquisitionTicks.has(row.tick)),
  reconstructionChoices: { aggroRadiusPerBodyRadius: 16, impulseResponse: 8,
    turnSpeedEnvelope: '350 * abs(cos(heading-target error))' },
};
writeFileSync(output, JSON.stringify(report, null, 2) + '\n');
console.log(`Wrote ${output}: ${identifiedBeetles} Beetles, ${clean.length} clean turning samples.`);
