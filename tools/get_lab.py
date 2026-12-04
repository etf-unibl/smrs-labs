#!/usr/bin/env python3
"""get_lab.py - add a newly released lab to YOUR lab repository.

    python3 tools/get_lab.py 02            # fetch Lab 2 (course tag session-02)
    python3 tools/get_lab.py 02 --dry-run  # show what would change

How it works (no merge, no shared history needed):
  * fetches the course repository at tag session-NN (shallow)
  * adds the folder labNN-*/ and updates the shared files (README, dev container, CMake, CI, tools ...)
  * never touches other lab folders, so your solutions are safe
  * a shared file that YOU changed is not overwritten: the new version is saved next to it as
    <file>.upstream and you decide (the reference is .smrs/manifest.json, the list of files as
    they were published)
Then review with `git status` and commit:  git add -A && git commit -m "chore: add lab NN starter"
"""
import argparse
import hashlib
import json
import re
import subprocess
import sys
from pathlib import Path

# Course repository (public, starter code only). Set by the instructor once per year.
UPSTREAM = "https://github.com/etf-unibl/smrs-labs.git"
MANIFEST = Path(".smrs/manifest.json")
NEVER_TOUCH = ("ai-log/", "models/", "models.lock", "build/")


def git(*args, check=True, text=True):
    r = subprocess.run(["git", *args], capture_output=True, text=text)
    if check and r.returncode != 0:
        sys.exit(f"git {' '.join(args)} failed:\n{r.stderr}")
    return r.stdout


def sha(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[1])
    ap.add_argument("lab", help="lab number, e.g. 02")
    ap.add_argument("--ref", help="course tag or branch (default: session-NN)")
    ap.add_argument("--upstream", default=UPSTREAM)
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args()

    if not Path(".git").exists():
        sys.exit("run this in the root of your lab repository")
    if git("status", "--porcelain").strip() and not a.dry_run:
        sys.exit("you have uncommitted changes - commit or stash them first")
    nn = f"{int(a.lab):02d}"
    ref = a.ref or f"session-{nn}"

    print(f"fetching {a.upstream} {ref} ...")
    src = ref if ref.startswith("refs/") else (f"refs/tags/{ref}" if ref.startswith("session-") else f"refs/heads/{ref}")
    git("fetch", "--depth", "1", "--no-tags", a.upstream, f"+{src}:refs/smrs/upstream")
    files = git("ls-tree", "-r", "--name-only", "refs/smrs/upstream").splitlines()

    lab_dirs = {f.split("/")[0] for f in files if re.match(r"lab\d\d-", f)}
    wanted = [d for d in lab_dirs if d.startswith(f"lab{nn}-")]
    if not wanted:
        sys.exit(f"lab {nn} is not published at {ref} (available: {', '.join(sorted(lab_dirs))})")
    lab_dir = wanted[0]
    if Path(lab_dir).exists():
        print(f"note: {lab_dir}/ already exists - only shared files will be updated, your lab work is kept")

    up_manifest = json.loads(git("show", f"refs/smrs/upstream:{MANIFEST.as_posix()}", check=False) or "{}")
    local_manifest = json.loads(MANIFEST.read_text()) if MANIFEST.exists() else {"files": {}}
    published = local_manifest.get("files", {})

    added, updated, conflicts = [], [], []
    for f in files:
        top = f.split("/")[0]
        if re.match(r"lab\d\d-", top) and top != lab_dir:
            continue                      # other labs: never touched
        if f.startswith(NEVER_TOUCH) or f == MANIFEST.as_posix():
            continue
        new = subprocess.run(["git", "show", f"refs/smrs/upstream:{f}"], capture_output=True).stdout
        p = Path(f)
        if top == lab_dir and p.exists():
            continue                      # the lab itself: keep the student's version
        if not p.exists():
            added.append(f)
            if not a.dry_run:
                p.parent.mkdir(parents=True, exist_ok=True)
                p.write_bytes(new)
            continue
        cur = p.read_bytes()
        if cur == new:
            continue
        if published.get(f) and sha(cur) != published[f]:
            conflicts.append(f)           # changed by the student since it was published
            if not a.dry_run:
                Path(f + ".upstream").write_bytes(new)
            continue
        updated.append(f)
        if not a.dry_run:
            p.write_bytes(new)

    if not a.dry_run and up_manifest:
        MANIFEST.parent.mkdir(exist_ok=True)
        merged = dict(published)
        for f in added + updated:
            if f in up_manifest.get("files", {}):
                merged[f] = up_manifest["files"][f]
        MANIFEST.write_bytes((json.dumps({"session": up_manifest.get("session"), "files": merged}, indent=1) + "\n").encode("utf-8"))

    verb = "would " if a.dry_run else ""
    print(f"\n{verb}add {len(added)} file(s), {verb}update {len(updated)} shared file(s)")
    for f in updated:
        print("  updated:", f)
    if conflicts:
        print("\nYou changed these shared files; the new course version was saved as <file>.upstream:")
        for f in conflicts:
            print("  ", f)
    if not a.dry_run:
        print(f"\nNext:  git add -A && git commit -m \"chore: add lab {nn} starter ({ref})\"")


if __name__ == "__main__":
    main()
