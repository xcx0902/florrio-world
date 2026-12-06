#!/usr/bin/env python3
"""Calibrate body recoil against recorded Sewers endpoints, not legacy rules.

The regressions estimate counterfactual steering/velocity; they are not a full
official-world replay. --verify-raw independently re-decodes every cited record.
"""

import argparse
from collections import defaultdict
import json
import math
from pathlib import Path
import pickle
import statistics
import sys

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT))
from tools.recording.analyze import read_events
from tools.recording.audit.sewers_collision import (
    BASE, contacts, digest, dot, evaluate, fit, length, point, subtract, witness)
from tools.recording.audit.sewers_physics import OWNER, SOCKETS, extract
from tools.recording.audit.support import dec04_frames
from tools.recording.audit.sewers_wire import sparse_with_extra
from tools.recording.entities import full_record, _following_header
from tools.recording.versions import DEC04


def statistics_for(errors):
    return dict(count=len(errors), meanAbsolute=statistics.mean(map(abs, errors)),
                rms=math.sqrt(statistics.mean(x*x for x in errors)),
                maximumAbsolute=max(map(abs, errors)))


def native_velocity(model, ratio):
    return [ratio*u + k for u, k in zip(model['steadyVelocity'],
                                       model['modelKnockbackAtReference'])]


def equipment_history(history):
    """field22 is a sparse map of changed slots, not a complete loadout."""
    slots, references, result, previous = {}, {}, {}, None
    for tick, row in sorted(history[OWNER].items()):
        update = row.get('field22', {})
        if update != previous:
            for slot, item in update.items():
                slots[slot] = item
                references[slot] = {key: row[key] for key in
                    ('tick', 'sequence', 'connection', 'relativeMs', 'offset', 'endOffset')} | dict(
                        handle=OWNER, slot=slot, descriptor=item)
            previous = update
        rubbers = [(slot, item) for slot, item in slots.items()
                   if 1 <= int(slot) <= 10 and item.get('type') == 62]
        result[tick] = dict(bonus=round(sum(.3*(item.get('rarity', 0)+1)
                                          for _, item in rubbers), 6),
                            evidence=[references[slot] for slot, _ in rubbers])
    return result


def case(history, clocks, geometry, equipment):
    tick, mob = geometry['tick'], geometry['mobHandle']
    pre = fit(history, clocks, OWNER, tick-5, tick-1, reference=tick, free_intercept=True)
    other = fit(history, clocks, mob, tick-5, tick-1, reference=tick, free_intercept=True)
    post = fit(history, clocks, OWNER, tick, tick+5, reference=tick, free_intercept=True)
    dt = clocks[tick] - clocks[tick-1]
    q = BASE**dt
    ratio = dt*q / (125*(1-q))
    before, after = native_velocity(pre, ratio), native_velocity(post, ratio)
    mob_velocity = native_velocity(other, ratio)
    normal = geometry['normal']
    delta = subtract(after, before)
    mass_ratio = geometry['areaMassRatio']
    elastic = 2*mass_ratio/(1+mass_ratio)*dot(subtract(before, mob_velocity), normal)
    old_elastic = 2*mass_ratio/(1+mass_ratio)*dot(subtract(
        evaluate(pre, clocks[tick])[1], evaluate(other, clocks[tick])[1]), normal)
    # The early all-ten-slot video shows no Rubber; its initial full field22
    # is not decoded. Later sparse active-slot3 explicitly identifies +1.5.
    rubber = 0 if tick == 3680035 else equipment[tick]['bonus']
    observed = -dot(delta, normal)
    return dict(tick=tick, mobHandle=mob, mobRadius=geometry['mobRadius'], normal=normal,
        dtMs=dt, retainedControlRatio=ratio, rubberBonus=round(rubber, 6),
        equipmentEvidence=equipment[tick]['evidence'],
        before=pre, otherBefore=other, after=post,
        incomingFlowerVelocity=before, incomingMobVelocity=mob_velocity,
        measuredAwayImpulse=observed, elasticAwayImpulse=elastic,
        inferredBaseKick=observed-elastic-1000*rubber,
        tangentImpulse=abs(delta[0]*normal[1]-delta[1]*normal[0]),
        steeringChange=length(subtract(post['steadyVelocity'], pre['steadyVelocity'])),
        predictions=dict(oldMultiplicative=(old_elastic+200)*(1+rubber),
            additiveAverageVelocity=old_elastic+200+1000*rubber,
            additiveRetainedVelocity=max(0, elastic)+200+1000*rubber),
        observedOtherOverlaps=geometry['otherObservedOverlaps'],
        endpoints=dict(flower=[witness(history[OWNER][t], clocks, OWNER)
                              for t in range(tick-5, tick+6)],
                       mob=[witness(history[mob][t], clocks, mob)
                            for t in range(tick-5, tick)]))


def audit(history, clocks, counts):
    geometry, _ = contacts(history, clocks, OWNER)
    equipment = equipment_history(history)
    accepted, rejected = [], []
    for sample in geometry['samples']:
        tick = sample['tick']
        if tick != 3680035 and tick <= 3681000:
            rejected.append(dict(tick=tick, reason='outside confirmed Rubber loadout interval'))
            continue
        try:
            row = case(history, clocks, sample, equipment)
        except (KeyError, ValueError) as error:
            rejected.append(dict(tick=tick, reason=f'incomplete fit window: {error}'))
            continue
        reasons = []
        if row['after']['coordinateRmse'] > .03:
            reasons.append('post-contact coordinate RMSE > .03')
        if row['tangentImpulse'] > 5:
            reasons.append('tangent impulse > 5 units/s')
        if row['steeringChange'] > 15:
            reasons.append('fitted flower steering change > 15 units/s')
        if row['elasticAwayImpulse'] <= 0:
            reasons.append('forecast does not establish an approaching contact')
        if row['rubberBonus'] not in (0, 1.5):
            reasons.append('Rubber loadout outside calibrated 0/+1.5 cases')
        if reasons:
            rejected.append(dict(tick=tick, reasons=reasons,
                postRmse=row['after']['coordinateRmse'], tangentImpulse=row['tangentImpulse'],
                steeringChange=row['steeringChange']))
        else:
            accepted.append(row)
    rubber = [r for r in accepted if r['rubberBonus'] == 1.5]
    training, validation = rubber[:10], rubber[10:]
    scale = statistics.mean((r['measuredAwayImpulse']-r['elasticAwayImpulse']-200)/1.5
                            for r in training)
    comparisons = {name: statistics_for([r['predictions'][name]-r['measuredAwayImpulse']
                    for r in accepted]) for name in accepted[0]['predictions']}
    return dict(schema='recording.sewers-knockback/1', buildHash=DEC04.build_hash,
        owner=OWNER, extractorCounts=counts, geometryCounts=geometry['counts'],
        retentionPerMillisecond=BASE, travelScaleSeconds=.125,
        selection='Existing geometric forecasts: surface abs gap<=.03, six live adjacent '
            'endpoints, pre-fit RMSE<=.2 and tangent position residual<=1. Additional filters '
            'are post-six-point RMSE<=.03, tangent velocity change<=5, steering change<=15, '
            'and approaching forecast. No filter uses an impulse-formula residual.',
        cases=accepted, rejectedCandidates=rejected, comparisons=comparisons,
        calibration=dict(baseKickFromNoRubber=next(r['inferredBaseKick'] for r in accepted
                                                 if r['rubberBonus'] == 0),
            adoptedBaseKick=200, tooltipBonusUnitScale=1000,
            unitScaleFitOnFirstTenRubberContacts=scale,
            trainingTicks=[r['tick'] for r in training], validationTicks=[r['tick'] for r in validation],
            validationRoundedModelErrors=statistics_for([
                r['predictions']['additiveRetainedVelocity']-r['measuredAwayImpulse']
                for r in validation])),
        limitations=[
            'The chronological training/validation split is post hoc; the model structure '
            'was considered after inspecting all candidates. This is not a blind validation.',
            'Counterfactual fits estimate control and unobserved pre-impact state. Their error is not just float32 noise.',
            'The extractor does not reconstruct all players, stationary records or unknown full layouts; '
            'overlap lists are retained, not treated as proof of isolated collisions.',
            'Petal contacts with the mob can perturb its motion. The sample selection and all rejected candidates remain visible.',
            'No-Rubber is corroborated by the all-ten-slot video at about23.1s in '
            'canvas/358d207c-021e-4425-962a-ae14ce3859d9.webm, not by absence of parsed field22 entries.',
            'The +1.5 active slot and same-rarity owned petal are observed later; no controlled '
            'two-Rubber collision is recorded. Additive stacking/Undead/PvP exceptions use tooltip/wiki rules.',
            'The retained-control conversion fits these ordinary contacts; attachment angular '
            'motion and all official simulation stages have not been uniquely recovered.'])


def verify_raw(result, recording):
    expected = defaultdict(dict)
    for row in result['cases']:
        for rows in row['endpoints'].values():
            for ref in rows:
                expected[ref['sequence']][ref['offset']] = ref
        for ref in row['equipmentEvidence']:
            expected[ref['sequence']][ref['offset']] = ref
    packets = records = coordinates = 0
    for frame in dec04_frames(read_events(recording)):
        checks = expected.pop(frame['sequence'], None)
        if checks is None:
            continue
        packets += 1
        for offset, ref in checks.items():
            if (frame['connection'] != ref['connection'] or
                    frame['world']['tick'] != ref['tick']):
                raise ValueError(f'wrong packet provenance: {ref}')
            data = frame['logical'][:frame['world']['entityEndOffset']]
            full = bool((data[offset+4] ^ DEC04.header_xor) & DEC04.full_flag)
            record = (full_record(data, offset, DEC04) if full else
                      sparse_with_extra(data, offset, build=DEC04))
            if (record.get('error') or record['handle'] != ref['handle'] or
                    record['endOffset'] != ref['endOffset']):
                raise ValueError(f'wrong entity record: {ref}')
            _following_header(data, record['endOffset'], DEC04)
            fields = record if full else {
                name: record['fields'][tag] for tag, name in (('29', 'x'), ('31', 'y'))
                if tag in record['fields']}
            if 'slot' in ref and record.get('fields', {}).get('22', {}).get(ref['slot']) != ref['descriptor']:
                raise ValueError(f'wrong active equipment update: {ref}')
            for axis, name in enumerate(('x', 'y')):
                if name in fields:
                    if 'position' in ref and fields[name] != ref['position'][axis]:
                        raise ValueError(f'wrong coordinate: {ref}')
                    if 'position' in ref:
                        coordinates += 1
            records += 1
        if not expected:
            break
    if expected:
        raise ValueError('missing recorded witness packets')
    return dict(worldPackets=packets, entityRecords=records, explicitCoordinates=coordinates)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--recording', type=Path, default=ROOT/'data/local/recording/Sewers')
    parser.add_argument('--history-cache', type=Path)
    parser.add_argument('--decoded-cache', type=Path)
    parser.add_argument('--verify-raw', action='store_true')
    parser.add_argument('--output', type=Path,
                        default=ROOT/'docs/recording/evidence/sewers-knockback.json')
    args = parser.parse_args()
    if args.history_cache:
        history, clocks, counts = pickle.load(args.history_cache.open('rb'))
    else:
        frames = (pickle.load(args.decoded_cache.open('rb')) if args.decoded_cache else
                  dec04_frames(read_events(args.recording)))
        frames = [f for f in frames if f.get('connection') in SOCKETS and
                  3679411 <= f.get('world', {}).get('tick', -1) < 3691610]
        history, clocks, counts = extract(frames)
    result = audit(history, clocks, counts)
    result.update(source='data/local/recording/Sewers',
                  eventsSha256=digest(args.recording/'events.ndjson'))
    if args.verify_raw:
        result['rawVerification'] = verify_raw(result, args.recording)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(json.dumps(result, indent=2)+'\n')
    print(json.dumps(dict(output=str(args.output), cases=len(result['cases']),
                         comparisons=result['comparisons'], calibration=result['calibration'],
                         rawVerification=result.get('rawVerification')), indent=2))


if __name__ == '__main__':
    main()
