"""Default: check frozen counts and reconstruct every selected pair. --recount: repeat the counting kernels."""
from pathlib import Path
import argparse
import gzip
import json

from panel import HERE, CHECK, sha
from structure import dataset, recount, realize
from four import prepare, replay, simulation
from summary import summaries, crossed


def encode(data):
    return (json.dumps(data, sort_keys=True, separators=(",", ":"))+"\n").encode()


def file(name, generated, write):
    path=HERE/name
    if write:
        assert generated
        path.write_bytes(gzip.compress(generated,mtime=0) if name.endswith(".gz") else generated)
    data = path.read_bytes()
    if name.endswith(".gz"):
        data = gzip.decompress(data)
    if generated is not None:
        assert data==generated, name
    return data


def check(archive, regenerate=False, write=False):
    if not __debug__:
        raise RuntimeError("Do not disable verification with -O")
    assert not write or regenerate
    metadata, rows, profiles, families = dataset(archive)
    raw = prepare(families,profiles)
    types = sorted({x["shape"] for x in profiles})
    body, sims, aux = None,None,None
    if regenerate:
        exact = recount(types)
        body=encode([[s, exact[s]] for s in types])
        sims,aux=simulation(raw)
    body=file("types.json.gz",body,write)
    table={tuple(k):v for k,v in json.loads(body)}
    assert sorted(table)==types
    # The first audit counted some of the same types using independently frozen inputs.
    previous={tuple(k):v for k,v in json.loads(gzip.decompress((CHECK/"types.json.gz").read_bytes()))}
    common=set(table) & set(previous)
    assert all(table[k][col]==previous[k][col] for k in common for col in ("e_one","e_two"))
    rows,profiles=realize(rows,profiles,table)
    sims=file("joint.txt",sims,write)
    aux=file("witnesses.txt.gz",aux,write)
    audit=replay(families,profiles,sims,aux)
    metadata.update(types=len(types), same_type_from_previous=len(common), profiles=len(profiles),
                    archive=sha(archive.read_bytes()), observed_relations_sha=sha(raw),
                    values_sha=sha(body), simulation_sha=sha(sims), witnesses_sha=sha(aux),
                    checker_sha=sha((CHECK/"condition.cpp").read_bytes()), verification=audit)
    subset=[row for row,_ in families]
    result=dict(metadata=metadata, two=summaries(rows,profiles), four=crossed(subset,profiles))
    for z in profiles:
        z["type_id"]=types.index(z.pop("shape"))
    file("comparisons.json.gz",encode(dict(two=rows, four=subset, profiles=profiles)),write)
    study=(json.dumps(result,sort_keys=True,indent=2)+"\n").encode()
    file("results.json",study,write)
    print(f"{len(profiles)} distinct pairs, {len(types)} types, {len(common)} shared exact checks")
    print(f"{len(families)} four-endpoint comparisons, {audit['lifts']} sampled and replayed")
    print("results.json",sha(study))


if __name__=="__main__":
    parser=argparse.ArgumentParser()
    parser.add_argument("archive",type=Path)
    parser.add_argument("--recount",action="store_true",help="rebuild the two finite statistical checks")
    parser.add_argument("--write",action="store_true",help="replace only the derived tables after --recount")
    args=parser.parse_args()
    check(args.archive,args.recount,args.write)
