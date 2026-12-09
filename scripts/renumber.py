"""Rename problem folders to match each topic's learning order, then fix links.

The source of truth is the "## Problems" table in topics/<topic>/README.md:
its row order is the study order. The folder of the k-th row becomes
`<kk>-<NNNN>-<slug>` (e.g. `03-0167-two-sum-ii-input-array-is-sorted`), so any
file explorer lists problems in study order.

Every relative link / path in the repo's Markdown files that points at a
problem folder (old or new name) is rewritten to the new name.

To add a problem: create its folder (any prefix, or none), insert its row
where it belongs in the topic table, then run this script.

Usage: python3 scripts/renumber.py [--dry-run]
"""

import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DRY = "--dry-run" in sys.argv
FOLDER = re.compile(r"^(?:\d{2}-)?(\d{4}-[a-z0-9-]+)$")       # optional position prefix + core name
ROW_LINK = re.compile(r"\]\(([^)/]+)/\)")                       # [Title](folder/) inside a table row
PATH_REF = re.compile(r"(?<=[/(])(?:\d{2}-)?(\d{4}-[a-z0-9-]+)(?=/)")


def table_rows(readme: Path) -> list[str]:
    """Folder names linked from the Problems table, in row order."""
    lines = readme.read_text().split("\n")
    start = lines.index("## Problems")
    out = []
    for line in lines[start:]:
        if line.startswith("## ") and line != "## Problems":
            break
        if line.startswith("| ") and not line.startswith("| Step") and not line.startswith("| #"):
            m = ROW_LINK.search(line)
            if m:
                out.append(m.group(1))
    return out


def tracked(path: Path) -> bool:
    r = subprocess.run(["git", "ls-files", "--error-unmatch", str(path)], cwd=ROOT, capture_output=True)
    return r.returncode == 0


mapping: dict[str, str] = {}   # core name (NNNN-slug) -> new folder name
renames = []
for topic in sorted((ROOT / "topics").iterdir()):
    readme = topic / "README.md"
    if not topic.is_dir() or not readme.is_file():
        continue
    on_disk = {FOLDER.match(d.name).group(1): d.name for d in topic.iterdir() if d.is_dir() and FOLDER.match(d.name)}
    rows = table_rows(readme)
    cores = [FOLDER.match(r).group(1) for r in rows]
    missing = set(on_disk) - set(cores)
    unknown = set(cores) - set(on_disk)
    if missing or unknown or len(cores) != len(set(cores)):
        sys.exit(f"{topic.name}: table and folders disagree. not in table: {sorted(missing)}, no folder: {sorted(unknown)}")
    width = max(2, len(str(len(cores))))
    for k, core in enumerate(cores, 1):
        new = f"{k:0{width}d}-{core}"
        mapping[core] = new
        if on_disk[core] != new:
            renames.append((topic / on_disk[core], topic / new))

for old, new in renames:
    print(f"rename {old.relative_to(ROOT)} -> {new.name}")
    if not DRY:
        if tracked(old):
            subprocess.run(["git", "mv", str(old), str(new)], cwd=ROOT, check=True)
        else:
            old.rename(new)

changed = 0
for md in ROOT.rglob("*.md"):
    if ".git" in md.parts:
        continue
    s = md.read_text()
    t = PATH_REF.sub(lambda m: mapping.get(m.group(1), m.group(0)), s)
    if t != s:
        changed += 1
        if not DRY:
            md.write_text(t)

print(f"{len(renames)} folders renamed, {changed} Markdown files updated{' (dry run)' if DRY else ''}")
