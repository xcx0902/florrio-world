"""Match reviewed protocol roles to current instruction sequences.

The catalog stores semantic labels and normalized code fingerprints. Candidate
IDs, call targets and addresses always come from the module under inspection.
"""

from collections import Counter
from functools import lru_cache
from pathlib import Path
import gzip
import json


SEMANTIC_ROLES = {
    'client': {'activate_bonus': {'payload': [], 'examples': []}},
    'entities': {
        'mana': {'type': 'B', 'component': 'player', 'examples': []},
        'orbit_speed': {'type': 'f', 'component': 'player', 'examples': []},
    },
}


def semantic_catalog(catalog):
    """Declare consumer-derived roles without adding fingerprint examples."""
    return {**catalog, **{group: {**catalog[group], **roles}
                          for group, roles in SEMANTIC_ROLES.items()}}


@lru_cache(maxsize=8192)
def _tokens(instruction):
    opcode, _, operand = instruction.partition(' ')
    if opcode in ('br', 'br_if', 'br_table', 'call', 'return_call', 'call_indirect'):
        return opcode, opcode
    if opcode.startswith(('local.', 'global.')):
        return opcode, opcode
    if opcode in ('i32.const', 'i64.const'):
        constant = int(operand)
        if abs(constant) < 4096:
            return opcode, instruction
        return opcode, opcode
    return opcode + (' ' + operand if opcode in ('block', 'if', 'loop') else ''), instruction


def tokens(body):
    return tuple(zip(*map(_tokens, body))) if body else ((), ())


def _grams(parts, width):
    return Counter(zip(*(parts[start:] for start in range(width))))


def _overlap(left, right, left_count, right_count):
    return 2 * sum((left & right).values()) / max(left_count + right_count, 1)


def describe(body, witness=None):
    shape, detail = tokens(body)
    return {'shape': shape, 'detail': detail, 'witness': witness}


def _features(item):
    shape, detail = tuple(item['shape']), tuple(item['detail'])
    return shape, _grams(shape, 3), _grams(detail, 2)


def _comparison(source, target):
    a, a_shape, a_detail = source
    b, b_shape, b_detail = target
    if not a or not b or min(len(a), len(b)) * 1.8 < max(len(a), len(b)):
        return 0.0
    shape = _overlap(a_shape, b_shape, len(a)-2, len(b)-2)
    detail = _overlap(a_detail, b_detail, len(a)-1, len(b)-1)
    return 0.68 * shape + 0.32 * detail


def rank_roles(catalog, candidates, *, eligible=None, use_witness=True):
    """Require a separated best match, with a reciprocal ambiguity check.

    The three-instruction windows screen for changed control flow. Memory
    operands and small constants discriminate same-shaped handlers. An optional
    witness (for example a component getter) adds independent context.
    """
    indexed = {key: _features(value) for key, value in candidates.items() if value['shape']}
    ranks = {}
    for role, examples in catalog.items():
        ranks[role] = {}
        for example in examples:
            source = _features(example)
            for key, features in indexed.items():
                if eligible is not None and not eligible(role, key):
                    continue
                score = _comparison(source, features)
                if score == 0:
                    continue
                sample_witness, witness = example.get('witness'), candidates[key].get('witness')
                if use_witness and sample_witness is not None:
                    if witness is None:
                        continue
                    if sample_witness != witness:
                        score *= 0.86
                ranks[role][key] = max(score, ranks[role].get(key, 0))
    return ranks


def match_roles(catalog, candidates, *, cutoff, margin, eligible=None, use_witness=True):
    return separated_choices(rank_roles(catalog, candidates, eligible=eligible,
                                        use_witness=use_witness), cutoff, margin)


def separated_choices(ranks, cutoff, margin):
    choices = {}
    for role, scores in ranks.items():
        ranked = sorted(scores.items(), key=lambda item: -item[1])
        if not ranked:
            continue
        key, best = ranked[0]
        runner_up = ranked[1][1] if len(ranked) > 1 else 0
        contender = max((other.get(key, 0) for name, other in ranks.items() if name != role), default=0)
        if best >= cutoff and best - max(runner_up, contender) >= margin:
            choices[role] = key
    return choices


@lru_cache(maxsize=1)
def load_catalog():
    with gzip.open(Path(__file__).with_name('roles.json.gz'), 'rt', encoding='utf-8') as source:
        return semantic_catalog(json.load(source))
