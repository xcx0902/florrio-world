"""Infer offline recording layouts from transport facts and a matching CDP recording."""

import argparse
import json
from pathlib import Path
import sys

from . import infer
from .framing import frame_spec


def main(argv=None):
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('recording', type=Path)
    group = parser.add_mutually_exclusive_group(required=True)
    group.add_argument('--wasm', type=Path)
    group.add_argument('--spec', type=Path, help='existing transport JSON; business tables are ignored')
    parser.add_argument('--holdout', type=float, default=0, help='fraction of application frames reserved at the end')
    parser.add_argument('--output', type=Path, required=True, help='offline recording specification')
    parser.add_argument('--report', type=Path, help='aggregate JSON evidence (default: stdout)')
    args = parser.parse_args(argv)
    path = args.recording / 'events.ndjson' if args.recording.is_dir() else args.recording
    paths = [p.resolve() for p in (args.wasm or args.spec, path, args.output, args.report) if p]
    if len(set(paths)) != len(paths):
        parser.error('inputs and outputs must be distinct')
    try:
        source = frame_spec(args.wasm) if args.wasm else json.loads(args.spec.read_text())
        if not isinstance(source, dict):
            raise ValueError('expected a specification object')
        raw, report = infer(path, source, holdout=args.holdout)
        text = json.dumps(report, indent=2, sort_keys=True, allow_nan=False) + '\n'
        args.output.write_text(json.dumps(raw, indent=2, sort_keys=True, allow_nan=False) + '\n')
        if args.report:
            args.report.write_text(text)
        else:
            sys.stdout.write(text)
        return 0
    except (OSError, ValueError, KeyError) as error:
        print(f'recording inference: {error}', file=sys.stderr)
        return 1


if __name__ == '__main__':
    sys.exit(main())
