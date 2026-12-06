"""Build guards shared by historical audit entry points.

A historical audit may select its documented build for a capture without a hello.
A hello identifying any other build is a hard error, never a partial empty report.
The generic recording CLI remains auto-selecting and supports all frozen builds.
"""

from tools.recording.analyze import decoded_frames as _decoded_frames
from tools.recording.protocol import DecodeError
from tools.recording.versions import NOV30, DEC04, get_version


def require_build(frame, build):
    spec = get_version(build)
    actual = frame.get('buildHash')
    if actual != spec.build_hash:
        raise DecodeError(f'audit requires frozen {spec.snapshot_date} build {spec.build_hash}; '
                          f'frame identifies {actual!r}')
    return spec


def checked_frames(events, source='cdp', build=None, supported=None):
    selected = get_version(build) if build is not None else None
    allowed = tuple(get_version(item) for item in supported) if supported else None
    if selected is not None and allowed and selected not in allowed:
        raise DecodeError(f'audit does not support build {selected.build_hash}')
    for frame in _decoded_frames(events, source=source, build=selected):
        recorded = frame.get('recordedBuildHash')
        resource = frame.get('recordedResourceBuildHash')
        if recorded is not None:
            if recorded != resource or (selected and recorded != selected.build_hash):
                raise DecodeError(f'audit client build mismatch: recorded {recorded!r}, '
                                  f'resource {resource!r}, selected '
                                  f'{selected.build_hash if selected else None!r}')
            if allowed and recorded not in {item.build_hash for item in allowed}:
                raise DecodeError(f'audit does not support recorded client build {recorded!r}')
        if 'world' in frame and allowed:
            if frame.get('buildHash') not in {item.build_hash for item in allowed}:
                raise DecodeError(f'audit does not support frame build {frame.get("buildHash")!r}')
        yield frame


def nov30_frames(events, source='cdp', build=None):
    return checked_frames(events, source, NOV30 if build is None else build, (NOV30,))


def dec04_frames(events, source='cdp', build=None):
    return checked_frames(events, source, DEC04 if build is None else build, (DEC04,))
