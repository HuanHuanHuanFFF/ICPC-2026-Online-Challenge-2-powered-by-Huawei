"""Reconstruct synthetic inputs and score frozen outputs. No solver calls."""
from argparse import ArgumentParser
from decimal import localcontext
from records import HERE, checked, freeze, timing_report, sha, gzip, json
from quota import analyze
from independent import examine


def compact(x):
    return (json.dumps(x,sort_keys=True,separators=(",",":"),default=str)+"\n").encode()


def compare(name,b,write):
    file=HERE/name
    if write:
        file.write_bytes(gzip.compress(b,mtime=0) if name.endswith(".gz") else b)
    data=file.read_bytes()
    value=gzip.decompress(data) if name.endswith(".gz") else data
    assert value==b, name
    print(name,sha(data))


def main():
    if not __debug__:
        raise RuntimeError("Checks require assertions enabled")
    parser=ArgumentParser()
    parser.add_argument("--local",action="store_true",help="also match the original files and captured clocks")
    parser.add_argument("--write",action="store_true",help="refresh the derived package using --local")
    args=parser.parse_args()
    source=HERE/"frozen.json.gz"
    if args.write:
        assert args.local
        compare("frozen.json.gz",compact(freeze()),True)
    obj=json.loads(gzip.decompress(source.read_bytes()))
    if args.local:
        assert obj==freeze()
    rows=checked(obj)
    print(len(rows),"inputs,",len(obj["outputs"]),"distinct stdout files, policy arms checked")
    with localcontext() as context:
        context.prec=60
        data=analyze(rows)
        timing=timing_report(rows,obj)
    compare("outputs.json.gz",compact(rows),args.write)
    compare("study.json.gz",compact(data),args.write)
    primary={k:{i:v for i,v in z["primary"].items() if i not in ("changed_pairs","quotas")}
             for k,z in data.items()}
    summary=dict(timing=timing,primary=primary,independent=examine(rows))
    compare("summary.json",(json.dumps(summary,sort_keys=True,indent=2)+"\n").encode(),args.write)


if __name__=="__main__":
    main()
