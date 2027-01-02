#!/usr/bin/env python3
"""Recompile Akuah sources and restore their frozen browser ABI, not old code."""

import argparse
import concurrent.futures
import csv
import hashlib
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys

from wasm import Module, leb, require, string, vector


ROOT = Path(__file__).resolve().parents[1]
REPOSITORY = ROOT.parents[1]
REFERENCE_SHA = "049ab99c570f9209b7b4ebfdd3f772c05751bebf1ab0fb78618e40c376262f42"
JS_SHA = "bb8c221a1c41953eb40351d2a4ee8b8eaffdba5e81a8b8c5528d0b80a40852ef"
FLAGS = [
    "--target=wasm32-unknown-unknown", "-std=c++20", "-O2",
    "-fno-exceptions", "-fno-rtti", "-fno-builtin", "-fno-strict-aliasing",
    "-fno-delete-null-pointer-checks", "-fwrapv", "-ffp-contract=off",
    "-fno-jump-tables", "-fno-vectorize", "-fno-slp-vectorize",
]


def digest(data):
    return hashlib.sha256(data).hexdigest()


def run(command):
    result = subprocess.run([str(x) for x in command], capture_output=True, text=True)
    if result.returncode:
        raise RuntimeError(f"Command failed: {' '.join(map(str, command))}\n"
                           f"{result.stdout}{result.stderr}")
    return result.stdout.strip()


def llvm_directory(explicit):
    candidates = [explicit, os.environ.get("WASM_LLVM_BIN")]
    if os.environ.get("EMSDK"):
        candidates.append(str(Path(os.environ["EMSDK"]) / "upstream/bin"))
    emcc = shutil.which("emcc")
    if emcc:
        candidates.append(str(Path(emcc).resolve().parent / "llvm/bin"))
    candidates += ["/opt/homebrew/opt/emscripten/libexec/llvm/bin",
                   "/usr/local/opt/emscripten/libexec/llvm/bin"]
    suffix = ".exe" if os.name == "nt" else ""
    for candidate in candidates:
        if candidate and all((Path(candidate) / (name + suffix)).is_file()
                             for name in ("clang++", "wasm-ld")):
            return Path(candidate), suffix
    raise ValueError("Set WASM_LLVM_BIN or --llvm-bin to the Emscripten LLVM bin directory")


def compile_sources(compiler, work, jobs, flags):
    sources = sorted(p for p in (ROOT / "src").rglob("*.cpp")
                     if p != ROOT / "src/runtime/stack.cpp")
    headers = sorted((ROOT / "include").rglob("*.hpp"))
    common = digest(b"\0".join([run([compiler, "--version"]).encode(),
                               Path(__file__).read_bytes(), json.dumps(flags).encode()] +
                              [p.read_bytes() for p in headers]))

    def compile_one(source):
        relative = source.relative_to(ROOT)
        assembly = work / relative.with_suffix(".s")
        obj = work / relative.with_suffix(".o")
        stamp = obj.with_suffix(".sha256")
        key = digest((common + digest(source.read_bytes())).encode())
        if obj.is_file() and stamp.is_file() and stamp.read_text() == key:
            return obj, False
        assembly.parent.mkdir(parents=True, exist_ok=True)
        run([compiler, *flags, "-I", ROOT / "include", "-S", source, "-o", assembly])
        # The source's address-space(1) stack is LLVM's native Wasm stack global.
        text = assembly.read_text()
        text = re.sub(r"\bclient_sp\b", "__stack_pointer", text)
        text = re.sub(r"^\s*\.globaltype\s+__stack_pointer,\s*i32\s*$",
                      "", text, flags=re.MULTILINE)
        text = "\t.globaltype\t__stack_pointer, i32\n" + text
        assembly.write_text(text)
        run([compiler, "--target=wasm32-unknown-unknown", "-c", assembly, "-o", obj])
        stamp.write_text(key)
        return obj, True

    objects = []
    rebuilt = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=jobs) as pool:
        for number, (obj, changed) in enumerate(pool.map(compile_one, sources), 1):
            objects.append(obj)
            rebuilt += changed
            if number % 20 == 0 or number == len(sources):
                print(f"Compiled {number}/{len(sources)} ({rebuilt} rebuilt)", flush=True)
    return objects, rebuilt


def restore_abi(compiled, reference):
    signatures = compiled.signatures()
    original_signatures = reference.signatures()
    imports = compiled.imports()
    original_imports = reference.imports()
    imported = {(module, name): index for index, (module, name, _) in enumerate(imports)}
    require(len(imported) == len(imports), "Duplicate compiled import")
    require(set(imported) == {(module, name) for module, name, _ in original_imports},
            f"Unexpected import inventory: {set(imported) ^ set((m, n) for m, n, _ in original_imports)}")
    mapped = {}
    for old, (module, name, _) in enumerate(original_imports):
        mapped[old] = imported[module, name]

    exported = {name: (kind, index) for name, kind, index in compiled.exports()}
    with (ROOT / "docs/functions.tsv").open(newline="") as source:
        rows = list(csv.DictReader(source, delimiter="\t"))
    require(len(rows) == len(original_signatures) - len(original_imports),
            "Incomplete original function manifest")
    for row in rows:
        old = int(row["id"])
        kind, new = exported[f"f{old}"]
        require(kind == 0, f"Not a compiled function: f{old}")
        mapped[old] = new
    require(set(mapped) == set(range(len(original_signatures))), "Incomplete function mapping")
    for old, new in mapped.items():
        require(original_signatures[old] == signatures[new],
                f"Signature mismatch at original function {old}")

    require(compiled.stack() >= 0, "Unexpected compiler global layout")
    require(not any(section.id == 9 for section in compiled.sections),
            "Compiler emitted its own function-pointer slots")
    if any(section.id == 11 for section in compiled.sections):
        require(not compiled.data_segments(), "Compiler emitted unexpected static data")
    require(not any(section.id in (8, 12) for section in compiled.sections),
            "Unexpected start or data-count section")
    offset, functions = reference.elements()
    elements = (leb(1) + leb(0) + b"\x41" + leb(offset, True) + b"\x0b" +
                vector(leb(mapped[index]) for index in functions))
    exports = vector(string(name) + bytes([kind]) +
                     leb(mapped[index] if kind == 0 else index)
                     for name, kind, index in reference.exports())
    replacements = {
        4: reference.section(4),
        5: reference.section(5),
        6: reference.section(6),
        7: exports,
        9: elements,
        11: reference.section(11),
    }
    data = compiled.encode(replacements)
    result = Module(data)
    require(result.section(10) == compiled.section(10), "Compiled code was changed")
    require(result.section(11) == reference.section(11), "Frozen data was changed")
    return data, mapped, len(functions)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--reference", type=Path,
                        default=REPOSITORY / "reference/52618cae/client.wasm")
    parser.add_argument("--output", type=Path, default=ROOT / "build/rebuilt")
    parser.add_argument("--work-dir", type=Path, default=ROOT / "build/objects")
    parser.add_argument("--llvm-bin")
    parser.add_argument("--jobs", type=int, default=min(8, os.cpu_count() or 1))
    parser.add_argument("--optimization", choices=("0", "1", "2", "3"), default="2")
    args = parser.parse_args()
    require(args.jobs > 0, "--jobs must be positive")
    output, work = args.output.resolve(), args.work_dir.resolve()
    require(output != ROOT / "dist", "Use a separate output directory; dist is evidence")
    for directory in (output, work):
        directory.mkdir(parents=True, exist_ok=True)
    reference_data = args.reference.read_bytes()
    require(digest(reference_data) == REFERENCE_SHA, "Unexpected frozen reference SHA-256")
    js = (ROOT / "web/client.js").read_bytes()
    require(digest(js) == JS_SHA, "Unexpected frozen JavaScript SHA-256")
    reference = Module(reference_data)
    toolchain, suffix = llvm_directory(args.llvm_bin)
    compiler, linker = toolchain / ("clang++" + suffix), toolchain / ("wasm-ld" + suffix)
    flags = [f"-O{args.optimization}" if flag == "-O2" else flag for flag in FLAGS]
    objects, rebuilt = compile_sources(compiler, work, args.jobs, flags)
    minimum, maximum = reference.memory()
    linked_path = work / "linked.wasm"
    command = [linker, "--no-entry", "--allow-undefined", "--export-table",
               "--export-memory", "--stack-first", "-z", "stack-size=0",
               f"--initial-memory={minimum * 65536}", f"--max-memory={maximum * 65536}",
               "-o", linked_path, *objects]
    response = work / "link.rsp"
    response.write_text("\n".join('"' + str(arg).replace("\\", "/") + '"'
                                  for arg in command[1:]) + "\n")
    run([linker, "@" + str(response)])
    compiled = Module(linked_path.read_bytes())
    wasm, mapped, slots = restore_abi(compiled, reference)
    (output / "client.wasm").write_bytes(wasm)
    (output / "client.js").write_bytes(js)
    report = {
        "format": 1,
        "compiler": run([compiler, "--version"]),
        "flags": flags,
        "translation_units": len(objects),
        "rebuilt_translation_units": rebuilt,
        "reference": {"path": str(args.reference.resolve()), "sha256": REFERENCE_SHA},
        "javascript": {"source": "web/client.js", "sha256": digest(js), "bytes": len(js)},
        "wasm": {"sha256": digest(wasm), "bytes": len(wasm),
                 "imports": len(compiled.imports()), "exports": len(reference.exports()),
                 "original_functions_mapped": len(mapped), "table_entries": slots,
                 "compiled_functions": len(compiled.bodies()),
                 "data_section_sha256": digest(reference.section(11))},
        "function_mapping": {str(old): new for old, new in mapped.items()},
        "limitations": [
            "Requires the frozen reference for ABI, table layout, global initializer and static data.",
            "JavaScript is copied unchanged, not regenerated from C++.",
            "Original dist is not a compiler input; runtime equivalence needs separate verification.",
        ],
    }
    (output / "build-report.json").write_text(json.dumps(report, indent=2) + "\n")
    print(f"Built {output / 'client.js'}", flush=True)
    print(f"Built {output / 'client.wasm'} ({len(wasm)} bytes; {digest(wasm)})", flush=True)


if __name__ == "__main__":
    try:
        main()
    except (ValueError, RuntimeError, KeyError, OSError) as error:
        print(f"Build failed: {error}", file=sys.stderr)
        sys.exit(1)
