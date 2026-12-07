"""Index an immutable WASM snapshot; never instantiate it or fetch network data.

Only the current build's active i32.const data segment layout is supported.
Names in localization are symbolic content candidates, never numeric wire IDs.
"""
from pathlib import Path
import argparse
import hashlib
import json
import re
import struct

ROOT = Path(__file__).resolve().parents[2]
parser = argparse.ArgumentParser(description=__doc__)
parser.add_argument('--snapshot', type=Path, default=ROOT / 'reference/4b854d78')
args = parser.parse_args()
snapshot = args.snapshot.resolve()
wasm = (snapshot / 'client.wasm').read_bytes()
assert wasm[:8] == b'\0asm\x01\0\0\0', 'Expected a WebAssembly v1 binary'


def leb(pos, signed=False):
    value, shift = 0, 0
    while True:
        byte = wasm[pos]
        pos += 1
        value |= (byte & 127) << shift
        shift += 7
        assert shift <= 70, 'Invalid LEB128'
        if byte < 128:
            if signed and byte & 64:
                value -= 1 << shift
            return value, pos


sections, segments = [], []
pos = 8
while pos < len(wasm):
    section_id = wasm[pos]
    size, start = leb(pos + 1)
    end = start + size
    assert end <= len(wasm)
    count, cursor = leb(start)
    sections.append(dict(id=section_id, payloadOffset=start, bytes=size, count=count))
    if section_id == 11:
        for index in range(count):
            flags, cursor = leb(cursor)
            assert flags in (0, 1, 2), 'Unsupported data segment flags'
            memory = None
            address = None
            if flags == 2:
                memory, cursor = leb(cursor)
            if flags in (0, 2):
                memory = memory or 0
                assert wasm[cursor] == 0x41, 'Expected i32.const initializer'
                address, cursor = leb(cursor + 1, signed=True)
                assert wasm[cursor] == 0x0b
                cursor += 1
            length, cursor = leb(cursor)
            assert cursor + length <= end
            segments.append(dict(index=index, fileOffset=cursor, memory=memory,
                                 memoryOffset=address, bytes=length))
            cursor += length
        assert cursor == end
    pos = end

assert pos == len(wasm)
markers = {
    'maps-mobs-commands': b'Maps/garden/Name=Garden',
    'petals': b'Petals/basic/Name=Basic',
    'rarities': b'Rarities/common/Name=Common',
    'talents-tutorial': b'Talents/crafting/Name=Crafting',
}
out = snapshot / 'analysis'
out.mkdir(exist_ok=True)
catalog = {key: [] for key in ('maps', 'mobs', 'petals', 'rarities', 'talents')}
blocks = []
for label, marker in markers.items():
    matches = [seg for seg in segments if marker in wasm[seg['fileOffset']:seg['fileOffset']+seg['bytes']]]
    assert len(matches) == 1, f'Ambiguous English block: {label}'
    seg = matches[0]
    raw = wasm[seg['fileOffset']:seg['fileOffset']+seg['bytes']]
    text = raw.decode('utf-8', errors='strict')
    (out / f'en-{label}.txt').write_bytes(raw)
    blocks.append(dict(label=label, file=f'en-{label}.txt', **seg,
                       sha256=hashlib.sha256(raw).hexdigest()))
    # Localized display names; placeholders and aliases intentionally survive.
    for match in re.finditer(r'(?:^|(?<=[\n\x00]))(Maps|Mobs|Petals|Rarities|Talents)/([^\n\x00=]+)/Name=([^\n\x00]*)', text):
        key = match[1].lower()
        before = text[:match.start()].encode('utf-8')
        catalog[key].append(dict(key=match[2], name=match[3],
                                 evidenceFile=f'en-{label}.txt',
                                 line=text.count('\n', 0, match.start())+1,
                                 wasmFileOffset=seg['fileOffset']+len(before)))

js_bytes = (snapshot / 'client.js').read_bytes()
js = js_bytes.decode('utf-8')
socket_bridge = re.search(r'\d+:a=>\{a=[A-Za-z_$][A-Za-z0-9_$]*\(a\);var b=new WebSocket\(a\);', js)
assert socket_bridge, 'Original WebSocket construction bridge not found in selected snapshot'
bridges = []
for label, needle in {
    'wasm-location': 'client.wasm',
    'http-xhr-construction': 'new XMLHttpRequest',
    'websocket-construction': 'new WebSocket(',
}.items():
    offset = js.index(needle)
    bridges.append(dict(label=label, needle=needle, utf8Offset=len(js[:offset].encode()),
                        line=js.count('\n', 0, offset)+1,
                        excerpt=js[max(0, offset-40):offset+900]))


def save(name, data):
    (out / name).write_text(json.dumps(data, ensure_ascii=False, indent=2)+'\n')


save('wasm-layout.json', dict(schemaVersion=1, wasmSha256=hashlib.sha256(wasm).hexdigest(),
                             sections=sections, englishBlocks=blocks,
                             limitation='No code execution; data layout support is build specific.'))
save('catalog-candidates.json', dict(schemaVersion=1, status='client-static-candidate',
                                    numericWireIds='unresolved',
                                    limitation='A localized key does not prove live availability, spawn rules, or server values.',
                                    **catalog))
save('js-bridges.json', dict(jsSha256=hashlib.sha256(js_bytes).hexdigest(), bridges=bridges))

# This build embeds a resource table of four LE u32 values:
# {name_address, name_length, content_address, content_length}.
# Independently validate every candidate name/range and keep its origin.
memory = bytearray(max(seg['memoryOffset']+seg['bytes'] for seg in segments))
for seg in segments:
    memory[seg['memoryOffset']:seg['memoryOffset']+seg['bytes']] = wasm[seg['fileOffset']:seg['fileOffset']+seg['bytes']]
embedded = []
seen = set()
embedded_root = snapshot / 'embedded'
for address in range(0, len(memory)-15, 4):
    name_ptr, name_len, content_ptr, content_len = struct.unpack_from('<4I', memory, address)
    if not (1 <= name_len <= 200 and 0 < name_ptr < len(memory)-name_len and
            0 < content_ptr < len(memory) and 0 < content_len <= len(memory)-content_ptr):
        continue
    name = bytes(memory[name_ptr:name_ptr+name_len])
    if memory[name_ptr+name_len] != 0 or not re.fullmatch(rb'(?:m28n\.json|(?:i18n|maps|tiles)/[A-Za-z0-9_./-]+\.(?:txt|tmj|tsj|svg))', name):
        continue
    name = name.decode('ascii')
    assert name not in seen, f'Duplicate embedded resource: {name}'
    assert '..' not in Path(name).parts
    seen.add(name)
    content = bytes(memory[content_ptr:content_ptr+content_len])
    target = embedded_root / name
    target.parent.mkdir(parents=True, exist_ok=True)
    target.write_bytes(content)
    fragments = []
    for seg in segments:
        lo = max(content_ptr, seg['memoryOffset'])
        hi = min(content_ptr+content_len, seg['memoryOffset']+seg['bytes'])
        if lo < hi:
            fragments.append(dict(segment=seg['index'], fileOffset=seg['fileOffset']+lo-seg['memoryOffset'], bytes=hi-lo))
    row = dict(path=name, registryMemoryOffset=address, contentMemoryOffset=content_ptr,
               bytes=len(content), sha256=hashlib.sha256(content).hexdigest(), wasmFragments=fragments)
    if name.endswith(('.tmj', '.tsj', '.json')):
        document = json.loads(content)
        if name.endswith('.tmj'):
            row['map'] = dict(width=document.get('width'), height=document.get('height'),
                              tilewidth=document.get('tilewidth'), tileheight=document.get('tileheight'),
                              properties=document.get('properties', []),
                              layers=[dict(id=v.get('id'), name=v.get('name'), type=v.get('type')) for v in document.get('layers', [])],
                              tilesets=document.get('tilesets', []))
    embedded.append(row)
assert any(row['path'] == 'maps/garden.tmj' for row in embedded), 'Resource table not found for this build'
save('embedded-files.json', dict(schemaVersion=1, wasmSha256=hashlib.sha256(wasm).hexdigest(),
                                method='Validated static four-u32 table candidates; no execution',
                                limitation='Embedded files can include inactive/historical content; live enablement is unresolved.',
                                files=embedded))
print(json.dumps(dict(snapshot=str(snapshot), counts={k: len(v) for k,v in catalog.items()},
                     dataSegments=len(segments), embeddedFiles=len(embedded), output=str(out)), ensure_ascii=False))
