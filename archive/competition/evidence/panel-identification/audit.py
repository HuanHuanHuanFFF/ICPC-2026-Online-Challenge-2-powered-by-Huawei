"""Reproduce results from the fixed ledgers. Use --full to verify all physical words."""
import argparse
import hashlib
import json
import sys
from pathlib import Path

import quartet
from aggregate import certify_total
from moments import SOURCE, mixtures, supplements, tables
from observability import measure
from pairing import pairings

HERE = Path(__file__).resolve().parent
MANIFEST = "0ee6f1625725f5be3d50e4fcb04830b8ed036c43f4fa6ebd01427317d57c1b40"


def verify_sources():
    contents = (SOURCE / "SHA256SUMS").read_bytes()
    if hashlib.sha256(contents).hexdigest() != MANIFEST:
        raise ValueError("changed given-routes manifest")
    for line in contents.decode().splitlines():
        digest, name = line.split("  ")
        if hashlib.sha256((SOURCE/name).read_bytes()).hexdigest() != digest:
            raise ValueError(f"source mismatch: {name}")


def observe(graphs, archive):
    sys.path.insert(0, str(SOURCE))
    from given_routes import panels, route_sha
    ranks = {}
    for dataset in ("dev","probes"):
        for case in panels(dataset,archive=archive):
            native,_ = case.native()
            ledger = graphs[case.name]
            if list(case.routes) != list(ledger):
                raise ValueError("order changed")
            for label, word in case.routes.items():
                w = ledger[label]
                result = native.graph.judge(word)
                if (not result.legal or w.sha != route_sha(word) or
                        (w.H,w.R,w.C,w.B) != (native.graph.Q+result.G,result.R,result.C,native.graph.B)):
                    raise ValueError((case.name,label))
            if case.name == quartet.CASE:
                witness = quartet.physical(case)
                witness["native_sha"] = native.sha256
            ranks[case.name] = measure(case)
    return dict(ranks=ranks, quartet=witness)


def verify(name, result, record):
    file = HERE / f"{name}.json"
    content = (json.dumps(result, indent=2, sort_keys=True)+"\n").encode()
    if record:
        file.write_bytes(content)
    elif file.read_bytes() != content:
        raise ValueError(f"changed result: {name}")
    print(name, hashlib.sha256(content).hexdigest())


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--full", action="store_true", help="read original graphs and permutations")
    parser.add_argument("--archive", type=Path, help="optional location of CF2291A-probes.zip")
    parser.add_argument("--record", action="store_true", help="produce initial JSON evidence")
    args = parser.parse_args()
    if args.record and not args.full:
        parser.error("recording requires full validation")
    verify_sources()
    dev = tables("dev")
    graphs = {**dev, **tables("probes")}
    if args.full:
        observed = observe(graphs,args.archive)
        verify("observations",observed,args.record)
    else:
        observed = json.loads((HERE / "observations.json").read_bytes())
        print("ledger only: taking the stored ranks and arc dependencies as input")
    dependencies = {name: r["arc_fee_dependencies"] for name,r in observed["ranks"].items()}
    extra = {}
    for name, words in graphs.items():
        sparse = dependencies[name]
        for v in sparse:
            if sum(v.values()) or any(sum(k*getattr(words[t], attr) for t,k in v.items())
                                      for attr in ("H","C","R")):
                raise ValueError("bad linear moment")
        if sparse:
            extra[name] = supplements(words,sparse)
    verify("supplements",extra,args.record)
    verify("aggregates",certify_total(graphs,dependencies),args.record)
    verify("mixtures",{n:mixtures(w) for n,w in graphs.items()},args.record)
    verify("quartet",quartet.algebra(graphs[quartet.CASE]),args.record)
    verify("pairings",{n:pairings(w) for n,w in dev.items()},args.record)


if __name__ == "__main__":
    main()
