#!/usr/bin/env python3
"""Find a question, result heading or evidence bundle by name. Never extracts files."""
import argparse
import csv
import json
from pathlib import Path
import re
import sys
import tarfile
import unicodedata
import zipfile

ROOT = Path(__file__).resolve().parents[1]
BUNDLE = (".tar.gz", ".tgz", ".tar", ".tar.xz", ".tar.bz2", ".zip", ".gz")
HEADER = re.compile(r"^(#{1,6})\s+(.+?)\s*$")


def normalize(s):
    return unicodedata.normalize("NFKC", s).casefold().replace("–", "-").replace("‑", "-")


def score(fields, query):
    """Exact phrase before all-word matches; title/name before body."""
    title, body = (normalize(v) for v in fields)
    if query in title:
        return 0
    if query in body:
        return 1
    words = query.split()
    if all(w in title for w in words):
        return 2
    if all(w in title + "\n" + body for w in words):
        return 3
    return None


def sections(path):
    title, start, buf, fence = path.stem, 1, [], None
    with path.open(encoding="utf-8-sig", errors="replace") as f:
        for number, line in enumerate(f, 1):
            opening = re.match(r"^\s*(\x60{3,}|~{3,})", line)
            if opening:
                delim = opening.group(1)
                if fence is None:
                    fence = delim
                elif delim[0] == fence[0] and len(delim) >= len(fence):
                    fence = None
            m = HEADER.match(line) if fence is None and not opening else None
            if m:
                if buf or number > start:
                    yield start, title, "".join(buf)
                start, title, buf = number, m.group(2), []
            else:
                buf.append(line)
        yield start, title, "".join(buf)


def documents(evidence):
    topics = ROOT / "knowledge" / "topics.md"
    yield 0, topics
    for p in sorted((ROOT / "knowledge").glob("*.md")):
        if p != topics:
            yield 1, p
    for name in ("problem/MODEL.md", "solvers/README.md", "evidence/README.md",
                 "proofs/lean-cf2291a/README.md"):
        yield 1, ROOT / name
    if evidence:
        for p in sorted((ROOT / "evidence").rglob("*")):
            if p.suffix.lower() == ".md" and p != ROOT / "evidence" / "README.md":
                yield 2, p


def member_names(p):
    n = p.name.lower()
    if n.endswith(".zip"):
        with zipfile.ZipFile(p) as z:
            for entry in z.infolist():
                if not entry.is_dir():
                    yield entry.filename
    elif n.endswith((".tar.gz", ".tgz", ".tar", ".tar.xz", ".tar.bz2")):
        with tarfile.open(p, "r|*") as t:
            for entry in t:
                if entry.isfile():
                    yield entry.name
    else:
        # A plain gzip file has one payload; use its filename, not its bytes.
        yield p.stem


def main():
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("query", help="case-insensitive substring, or words in one section")
    ap.add_argument("--evidence", action="store_true", help="also read Markdown under evidence/")
    ap.add_argument("--archive-names", action="store_true",
                    help="also search the direct member names of top-level evidence bundles")
    ap.add_argument("--limit", type=int, default=12)
    ap.add_argument("--json", action="store_true", help="emit JSON result objects for agents")
    args = ap.parse_args()
    q = normalize(args.query.strip())
    if not q or args.limit < 1:
        ap.error("a nonempty query and positive limit are required")
    found, unread = [], []
    with (ROOT / "knowledge" / "subjects.tsv").open(encoding="utf-8", newline="") as f:
        terms = {row["topic"]: row["terms_en"] + " " + row["terms_zh"] for row in csv.DictReader(f, delimiter="\t")}
    for layer, p in documents(args.evidence):
        rel = p.relative_to(ROOT).as_posix()
        for line, title, body in sections(p):
            if layer == 0 and title.endswith("/ Local search"):
                continue  # queries in usage examples are not findings
            grade = score((title, body), q)
            if grade is not None:
                found.append((layer, grade, rel, line, title))
            elif layer == 1 and line == 1 and p.parent.name == "knowledge" and p.stem in terms:
                aliases = score((terms[p.stem], ""), q)
                if aliases is not None:
                    found.append((1, 4 + aliases, rel, line, title))
    if args.archive_names:
        for p in sorted((ROOT / "evidence").rglob("*")):
            if not p.name.lower().endswith(BUNDLE) or not p.is_file():
                continue
            rel = p.relative_to(ROOT).as_posix()
            try:
                for name in member_names(p):
                    grade = score((name, ""), q)
                    if grade is not None:
                        found.append((3, grade, rel, 0, name))
            except (OSError, ValueError, EOFError, RuntimeError, tarfile.TarError, zipfile.BadZipFile) as exc:
                unread.append((rel, type(exc).__name__))
    selected = sorted(found)[:args.limit]
    if args.json:
        print(json.dumps([{"file": rel, "line": line or None,
                           ("section" if line else "member"): value}
                          for _, _, rel, line, value in selected], ensure_ascii=False))
    else:
        for _, _, rel, line, value in selected:
            if line:
                print("{}:{}  {}".format(rel, line, value))
            else:
                print("{}!{}".format(rel, value))
    for rel, why in unread:
        print("Skipped {} ({})".format(rel, why), file=sys.stderr)
    if unread:
        return 2
    if not found:
        print("No matches. Try a shorter term or add --evidence/--archive-names.", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
