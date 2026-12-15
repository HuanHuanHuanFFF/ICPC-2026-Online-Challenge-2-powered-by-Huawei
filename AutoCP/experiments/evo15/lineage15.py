"""Read isolated run logs. Export only version labels, hashes, profiles and measured results."""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import re

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]


def rows(file):
    if not file.exists():
        return []
    with file.open(encoding="utf-8-sig") as f:
        if file.suffix == ".csv":
            return list(csv.DictReader(f))
        return [json.loads(line) for line in f if line.endswith("\n")]


def lineage(base, lane, names, official):
    run = base / lane / "run"
    manifest = json.loads((run / "run.json").read_bytes())
    parents = {row["iteration"]: row for row in rows(run.parent / "parents.jsonl")}
    events = rows(base / (lane + ".audit"))
    requests = {}
    for event in events:
        if "done" not in event:
            continue
        reply = base / (lane + "-raw") / f"{event['done']:04d}.txt"
        if not reply.is_file():
            continue
        for block in re.findall(r"```(?:cpp|c\+\+)\s*\n(.*?)```", reply.read_text(encoding="utf8"), re.S):
            key = hashlib.sha256(block.strip().encode()).hexdigest()
            requests.setdefault(key, event)
    feedback = {item["sha256"]: item for item in rows(run / "official.jsonl")}
    log = (base / (lane + ".err")).read_text(encoding="utf8", errors="replace")
    times = re.findall(r"Iteration (\d+): Program [\w-]+ \(parent: ([\w-]+)\) completed .*?llm: ([\d.]+)s", log)
    scores = rows(run / "scores.jsonl")
    seen = set()
    # The controller can skip iterations following generation retries.
    # Match the actual parent UUID and the raw request duration before attributing a child.
    for item in scores:
        sha = item["sha256"]
        source = run / item["job"] / "candidate.cpp"
        raw = source.read_bytes()
        if hashlib.sha256(raw).hexdigest() != sha:
            raise ValueError((lane, item["job"], "source mismatch"))
        key = hashlib.sha256(raw.decode("utf8").replace("\r\n", "\n").strip().encode()).hexdigest()
        request = requests.get(key, {}) if key not in seen else {}
        seen.add(key)
        usage = request.get("usage") or {}
        iteration = parent = ""
        if request:
            matches = [(int(i), pid) for i, pid, t in times if abs(float(t)-request["seconds"]) < 0.15]
            if len(matches)==1:
                i,pid = matches[0]
                if pid == "None":
                    iteration = i
                elif parents.get(i, {}).get("parent") == pid:
                    iteration = i
                    parent = parents[i]["sha256"]
        cf = official.get(sha, {})
        if sha in feedback and float(cf["official"]) != feedback[sha]["combined_score"]:
            raise ValueError((lane, sha, "official result mismatch"))
        yield dict(lane=lane, profile=manifest["profile"], effort=manifest["effort"],
                   job=item["job"], source=names.get(sha, ""), parent=names.get(parent, ""),
                   iteration=iteration, request=request.get("done",""), input_tokens=usage.get("input_tokens",""),
                   output_tokens=usage.get("output_tokens",""), local_full=item.get("full",""),
                   local_short=item.get("short",""), failures=item.get("failures",""),
                   submission=cf.get("submission",""), official=cf.get("official",""),
                   returned=sha in feedback, sha256=sha, parent_sha256=parent)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("runtime", type=Path)
    opts = parser.parse_args()
    names = {x["sha256"]:x["source"] for x in rows(ROOT / "CF2291A_versions.csv")}
    official = {x["sha256"]:x for x in rows(HERE / "online.csv")}
    items = []
    for lane in ("A","A1","X1","P1","A2","B1","C1","D1","E1"):
        if (opts.runtime / lane / "run/run.json").is_file():
            items.extend(lineage(opts.runtime,lane,names,official))
    with (HERE / "lineage.csv").open("w", encoding="utf8", newline="") as f:
        writer = csv.DictWriter(f,fieldnames=list(items[0]),lineterminator="\n")
        writer.writeheader()
        writer.writerows(items)
    print(len(items), "evaluations,", sum(bool(r["source"]) for r in items), "named sources")


if __name__ == "__main__":
    main()
