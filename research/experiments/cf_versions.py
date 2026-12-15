"""CF2291A source names. Resolve historical IDs from one canonical file per version."""
from functools import lru_cache
from pathlib import Path
import argparse
import csv
import hashlib
import re

ROOT = Path(__file__).resolve().parents[1]
NAME = re.compile(r"CF2291A-([A-Za-z0-9]+)-([A-Za-z0-9]+)-([A-Za-z0-9]+)-V(\d+(?:\.\d+)*(?:-[A-Za-z0-9]+)?)\.(cpp|rs)")
FLAGS = {"o2": "O2", "nounroll": "O3Only", "perf20": "Perf20", "perfcore": "PerfCore",
         "perfcpu": "PerfCPU", "perfcost": "PerfCost", "perfisa": "PerfISA",
         "perftune": "PerfTune", "perfrs": "PerfRS"}


def key_of(label):
    """Accept V44.3, v44_3, 44_3, new file names, and pre-migration run manifests."""
    value = str(label)
    m = NAME.fullmatch(value)
    if m:
        value = m[4]
    if value == "CF2291A.cpp":
        return "1"
    value = value.removeprefix("CF2291A_").removesuffix(".cpp").removesuffix(".rs")
    key = value.lower().removeprefix("v").replace(".", "_").replace("-", "_")
    return key.replace("_o3only", "_nounroll")


def version(label):
    base, *tail = key_of(label).split("_")
    if not base.isdigit():
        raise ValueError(label)
    return "V" + base + "".join("." + t if t.isdigit() else "-" + FLAGS[t] for t in tail)


def filename(label, tag, ext="cpp"):
    name = f"CF2291A-{tag}-{version(label)}.{ext}"
    if not NAME.fullmatch(name):
        raise ValueError(name)
    return name


@lru_cache(maxsize=1)
def inventory():
    result = {}
    for file in (ROOT / "solvers").glob("CF2291A-*"):
        if file.suffix not in (".cpp", ".rs"):
            continue
        match = NAME.fullmatch(file.name)
        if not match:
            raise ValueError(file.name)
        key = key_of(file.name)
        if key in result:
            raise ValueError(f"Duplicate version {key}: {result[key]} and {file.name}")
        result[key] = file.name
    return result


def source_name(label):
    key = key_of(label)
    if key in inventory():
        return inventory()[key]
    # Offline generators may produce an unused numeric version.
    return filename(key, "Direct-Experiment-Codex")


def indexed():
    def order(key):
        return [int(v) if v.isdigit() else 100000 for v in key.split("_")], key
    for key in sorted(inventory(), key=order):
        name = inventory()[key]
        frame, scene, author, tag, ext = NAME.fullmatch(name).groups()
        src = ROOT / "solvers" / name
        assert filename(key, "-".join((frame,scene,author)), ext) == name
        old = "CF2291A.cpp" if key == "1" else f"CF2291A_v{key}.{ext}"
        yield ["V" + tag, frame, scene, author, name, old, hashlib.sha256(src.read_bytes()).hexdigest()]


def confirmed_scores():
    """Index only submissions with recorded source hashes, including repeat runs."""
    reports = {}
    for table, score in [
        ("CF2291A_online.csv", "total"),
        ("experiments/silicon13/online.csv", "total"),
        ("experiments/round14/submissions.csv", "total"),
        ("experiments/follow14/queue.csv", "points"),
        ("experiments/evo15/online.csv", "official"),
        ("experiments/r16/online.csv", "official"),
        ("experiments/r17/online.csv", "official"),
    ]:
        with (ROOT / table).open(encoding="utf-8-sig") as f:
            for row in csv.DictReader(f):
                sid = row["submission"]
                if not sid:
                    continue
                sha = row.get("sha256") or row["local_sha256"]
                value = f"{float(row[score]):.3f}" if row[score] else row["verdict"]
                if reports.setdefault(sid, (sha, value)) != (sha, value):
                    raise ValueError(f"Conflicting submission {sid}")
    scores = {}
    for sid, (sha, value) in reports.items():
        if value == "COMPILATION_ERROR":
            value = "编译失败"
        scores.setdefault(sha, []).append(f"[{value}](https://codeforces.com/contest/2291/submission/{sid})")
    return scores


def render(rows):
    scores = confirmed_scores()
    missing = set(scores) - {row[-1] for row in rows}
    if missing:
        raise ValueError(f"Missing source for official submission(s): {missing}")
    headings = ("当前实验 · V62 起", "四路研究 · V23 至 V61", "早期版本 · V1 至 V22")
    groups = [[] for _ in headings]
    for v, frame, scene, author, name, _, sha in rows:
        number = int(key_of(v).split("_")[0])
        group = 0 if number >= 62 else 1 if number >= 23 else 2
        score = " / ".join(scores.get(sha, ["—"]))
        groups[group].append(f"|[{v}](solvers/{name})|{frame}|{scene}|{author}|{score}|")
    output = ["", "点击版本号查看源码，点击分数查看对应的 CF 提交。只按源码指纹匹配，横线表示没有可匹配的回执。"]
    for heading, lines in zip(headings, groups, strict=True):
        output += ["", "## " + heading, "", "|版本与源码|框架|场景|实现者|CF 初测|", "|---|---|---|---|---:|", *lines]
    return "\n".join(output) + "\n"


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("labels", nargs="*")
    parser.add_argument("--write", action="store_true", help="Regenerate the index after adding a version")
    opts = parser.parse_args()
    for label in opts.labels:
        print(inventory()[key_of(label)])
    if opts.labels and not opts.write:
        return
    rows = [["version","framework","scene","author","source","legacy","sha256"], *indexed()]
    md = ROOT / "CF2291A_VERSIONS.md"
    prefix = md.read_text(encoding="utf8").split("<!-- versions -->")[0]
    content = prefix + "<!-- versions -->\n" + render(rows[1:])
    path = ROOT / "CF2291A_versions.csv"
    if opts.write:
        with path.open(encoding="utf8") as f:
            current = {row[0]:row[-1] for row in rows[1:]}
            for old in csv.DictReader(f):
                if current.get(old["version"]) != old["sha256"]:
                    raise ValueError(f"Archived source changed: {old['version']}")
        with path.open("w", encoding="utf8", newline="") as f:
            csv.writer(f, lineterminator="\n").writerows(rows)
        md.write_text(content, encoding="utf8", newline="\n")
    with path.open(encoding="utf8") as f:
        if list(csv.reader(f)) != rows or md.read_text(encoding="utf8") != content:
            raise ValueError("Source, digest or index changed. Inspect the difference before reindexing.")
    print(f"{len(rows)-1} unique versions checked")


if __name__ == "__main__":
    main()
