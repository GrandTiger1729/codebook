#!/usr/bin/env python3
"""Pick the stress tests a pull request needs (used by CI).

Usage: stress_select.py BASE [HEAD]

Prints the tests (paths relative to verify/stress/) whose file, any file it
#includes (followed recursively, resolved like run.sh's -I flags), or any
template its .pre.sh reads changed since BASE. A change to the runner picks
every test. Prints nothing when no test is affected.
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
STRESS = ROOT / "verify" / "stress"
SEARCH = [ROOT / "codebook", ROOT / "verify", STRESS]  # run.sh's -I order
EVERYTHING = {
    "verify/stress/run.sh",
    "verify/stress_select.py",
    ".github/workflows/stress-tests.yml",
}
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)
TEMPLATE = re.compile(r"\b\d+_[A-Za-z_]+/[\w.+-]+\.(?:cpp|h)\b")


def deps(path: Path, seen: set) -> set:
    path = path.resolve()
    if path in seen or not path.exists():
        return seen
    seen.add(path)
    text = path.read_text(errors="replace")
    if path.suffix == ".sh":
        for name in TEMPLATE.findall(text):
            deps(ROOT / "codebook" / name, seen)
        return seen
    for name in INCLUDE.findall(text):
        for d in [path.parent, *SEARCH]:
            if (d / name).exists():
                deps(d / name, seen)
                break
    return seen


def main():
    base = sys.argv[1]
    head = sys.argv[2] if len(sys.argv) > 2 else "HEAD"
    changed = set(subprocess.run(
        ["git", "diff", "--name-only", f"{base}...{head}"], cwd=ROOT,
        check=True, capture_output=True, text=True).stdout.split())
    tests = sorted(p for p in STRESS.glob("*/*.cpp") if p.parent.name != "build")
    for t in tests:
        files = deps(t, set())
        pre = t.with_suffix(".pre.sh")
        if pre.exists():
            deps(pre, files)
        rel = {f.relative_to(ROOT).as_posix() for f in files}
        if changed & EVERYTHING or changed & rel:
            print(t.relative_to(STRESS).as_posix())


if __name__ == "__main__":
    main()
