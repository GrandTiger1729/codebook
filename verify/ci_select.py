#!/usr/bin/env python3
"""Pick the Library Checker rows a pull request needs (used by CI).

Usage: ci_select.py BASE OUT_MAP NOTE_MD [HEAD]

A MAP row is picked when its driver, or any file the driver #includes
(followed recursively), changed since BASE, or when the row itself is new
or edited. A change to the runner itself picks every row. Writes the picked
rows to OUT_MAP (MAP.tsv format, for run.py --map) and a markdown note to
NOTE_MD, which also lists changed templates that no driver includes.
"""
import re
import subprocess
import sys
import tempfile
from pathlib import Path

sys.dont_write_bytecode = True  # no __pycache__ in verify/
from run import HERE, read_map

ROOT = HERE.parent
# changes here can affect every row
EVERYTHING = {
    "verify/run.py",
    "verify/ci_select.py",
    "verify/library-checker-problems",
    ".github/workflows/library-checker.yml",
}
INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)


def git(*args) -> str:
    return subprocess.run(["git", *args], cwd=ROOT, check=True,
                          capture_output=True, text=True).stdout


def includes(path: Path, seen: set) -> set:
    """repo-relative paths of path and everything it includes"""
    path = path.resolve()
    rel = path.relative_to(ROOT).as_posix()
    if rel in seen or not path.exists():
        return seen
    seen.add(rel)
    for name in INCLUDE.findall(path.read_text(errors="replace")):
        includes(path.parent / name, seen)
    return seen


def main():
    base, out_map, note_md = sys.argv[1:4]
    head = sys.argv[4] if len(sys.argv) > 4 else "HEAD"
    changed = set(git("diff", "--name-only", f"{base}...{head}").split())
    text = git("show", f"{head}:verify/MAP.tsv")
    lines = [l for l in text.splitlines()
             if l.strip() and not l.lstrip().startswith("#")]
    try:
        old = set(git("show", f"{base}:verify/MAP.tsv").splitlines())
    except subprocess.CalledProcessError:
        old = set()
    with tempfile.NamedTemporaryFile("w", suffix=".tsv") as tmp:
        tmp.write(text)
        tmp.flush()
        rows = read_map(Path(tmp.name))  # same order as lines

    deps = {}
    for row in rows:
        if row.driver != "-":
            deps[row.problem] = includes(
                HERE / "drivers" / row.driver.split()[0], set())
    covered = set().union(*deps.values())

    everything = sorted(changed & EVERYTHING)
    picked = []
    for line, row in zip(lines, rows):
        if row.problem not in deps:
            continue  # BLOCKED: no driver
        why = changed & deps[row.problem]
        if everything or why or line not in old:
            picked.append((line, row, sorted(why)))

    header = [l for l in text.splitlines() if l.lstrip().startswith("#")][:1]
    Path(out_map).write_text("\n".join(header + [l for l, _, _ in picked]) + "\n")

    note = ["## Library Checker: what this PR runs", ""]
    if everything:
        note.append(f"Every problem: changed {', '.join(f'`{f}`' for f in everything)}.")
    elif picked:
        note.append(f"{len(picked)} of {len(deps)} problems:")
        note.append("")
        for _, row, why in picked:
            note.append(f"- `{row.problem}` ← "
                        + (", ".join(f"`{f}`" for f in why) or "MAP.tsv row"))
    else:
        note.append("No problem depends on the changed files.")
    uncovered = sorted(f for f in changed - covered
                       if f.startswith("codebook/") and f.endswith((".cpp", ".h"))
                       and (ROOT / f).exists())
    if uncovered:
        note += ["", "**Changed templates with no Library Checker test** "
                 "(only the stress tests, if any, check them):", ""]
        note += [f"- `{f}`" for f in uncovered]
    Path(note_md).write_text("\n".join(note) + "\n")
    print("\n".join(note))


if __name__ == "__main__":
    main()
