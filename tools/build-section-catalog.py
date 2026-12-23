#!/usr/bin/env python3
"""Index what the archive says and cites, without assigning proof status."""
import argparse
import csv
import io
from pathlib import Path
import posixpath
import re
import sys
from urllib.parse import unquote, urlsplit

ROOT = Path(__file__).resolve().parents[1]
BASE = ROOT / "knowledge"
DEST = BASE / "sections.tsv"
LINK = re.compile(r"(?<!!)\[[^\]\n]*\]\(([^()\n\s]+)\)")
HEAD = re.compile(r"^(#{1,6})\s+(.+?)\s*$")
CUES = {
    "proof-mentioned": ("证明", "纸证", "推导", "定理"),
    "witness-mentioned": ("反例", "见证", "否证"),
    "bound-mentioned": ("上界", "下界", "锐界", "取等"),
    "experiment-mentioned": ("实测", "实验", "复算", "测量", "样本"),
    "implementation-mentioned": ("源码", "实现", "代码"),
    "receipt-mentioned": ("回执", "初测", "受理号"),
    "formalization-mentioned": ("Lean", "Mathlib", "形式化"),
}


def sections(p):
    heading, line, buf, stack, fence = None, 1, [], [], None
    for i, s in enumerate(p.read_text(encoding="utf-8-sig").splitlines(), 1):
        opening = re.match(r"^\s*(\x60{3,}|~{3,})", s)
        if opening:
            delim = opening.group(1)
            if fence is None:
                fence = delim
            elif delim[0] == fence[0] and len(delim) >= len(fence):
                fence = None
            continue
        if fence:
            continue
        m = HEAD.match(s)
        if m:
            if heading:
                yield line, heading, " › ".join(x[1] for x in stack), "\n".join(buf)
            level, heading = len(m.group(1)), m.group(2)
            stack = [e for e in stack if e[0] < level]
            stack.append((level, heading))
            line, buf = i, []
        elif heading:
            buf.append(s)
    if heading:
        yield line, heading, " › ".join(x[1] for x in stack), "\n".join(buf)


def build():
    with (BASE / "subjects.tsv").open(encoding="utf-8", newline="") as f:
        terms = {r["topic"]: r for r in csv.DictReader(f, delimiter="\t")}
    files = {p.stem: p for p in BASE.glob("*.md") if p.stem not in {"README", "topics"}}
    if set(terms) != set(files):
        raise ValueError("Subject metadata and topic files differ: " + repr(set(terms) ^ set(files)))
    out = io.StringIO()
    rows = csv.writer(out, delimiter="\t", lineterminator="\n")
    rows.writerow(("topic", "source", "line", "section", "terms_en", "terms_zh",
                   "evidence_cues", "linked_artifacts", "link_from_knowledge"))
    for key, p in sorted(files.items()):
        rel = "knowledge/" + p.name
        for line, h, ancestors, body in sections(p):
            words = h + "\n" + body
            cues = sorted(tag for tag, marks in CUES.items() if any(m in words for m in marks))
            refs = []
            for url in LINK.findall(body):
                u = urlsplit(url)
                if u.scheme or u.netloc or not u.path:
                    continue
                resolved = posixpath.normpath(posixpath.join("knowledge", unquote(u.path)))
                if resolved.startswith(("proofs/", "evidence/", "solvers/", "tools/")):
                    ref = resolved + ("#" + u.fragment if u.fragment else "")
                    if ref not in refs:
                        refs.append(ref)
            rows.writerow((key, rel, line, ancestors, terms[key]["terms_en"],
                           terms[key]["terms_zh"], ";".join(cues), " | ".join(refs),
                           p.name + "?plain=1#L" + str(line)))
    return out.getvalue().encode("utf-8")


if __name__ == "__main__":
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--check", action="store_true", help="verify the tracked catalog without editing")
    args = ap.parse_args()
    data = build()
    if args.check:
        if not DEST.exists() or DEST.read_bytes() != data:
            sys.exit("sections.tsv differs; rerun tools/build-section-catalog.py")
    else:
        DEST.write_bytes(data)
    print("{} indexed sections".format(len(data.decode("utf-8").splitlines()) - 1))
