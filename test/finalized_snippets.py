"""Contracts for confirmed, single-translation-unit contest snippets."""
import hashlib
import json
import re
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
CONTRACT = json.loads((ROOT / "test/finalized_snippets.json").read_text(encoding="utf8"))
SNIPPETS = {entry["file"]: entry for entry in CONTRACT["entries"]}
SELF_CONTAINED_TESTS = {name for entry in SNIPPETS.values() for name in entry["tests"]}


def preamble():
    return (ROOT / CONTRACT["preamble"]).read_text(encoding="utf8")


def is_standalone_test(path):
    return path.relative_to(ROOT / "test").as_posix() in SELF_CONTAINED_TESTS


def verify():
    section = (ROOT / CONTRACT["section"]).read_text(encoding="utf8")
    heading = r'(?m)^={1,4} .* <' + re.escape(CONTRACT["label"]) + r'>$'
    assert len(re.findall(heading, section)) == 1
    read = '#raw(read("../' + CONTRACT["preamble"] + '"), lang: "cpp", block: true)'
    assert section.count(read) == 1
    for name, entry in SNIPPETS.items():
        path = ROOT / "code" / name
        assert hashlib.sha256(path.read_bytes()).hexdigest() == entry["sha256"], name
        source = path.read_text(encoding="utf8")
        assert "#include" not in source and "#pragma once" not in source, name
        if entry.get("interface_table"):
            call = '#source_code(("' + name + '",))'
            before = section[:section.index(call)]
            block = before[before.rfind('\n== '):]
            assert '=== #text("接口速查")' in block, name
            assert '#figure(align(center)[#table(' in block, name
            for interface in entry["interface_table"]:
                cell = '#raw(' + json.dumps(interface, ensure_ascii=False) + ')'
                assert cell in block, (name, interface)
        for test in entry["tests"]:
            assert (ROOT / "test" / test).is_file(), test
    print(f"PASS {len(SNIPPETS)} confirmed snippets: exact SHA-256 and visible common prelude", flush=True)


if __name__ == "__main__":
    verify()
