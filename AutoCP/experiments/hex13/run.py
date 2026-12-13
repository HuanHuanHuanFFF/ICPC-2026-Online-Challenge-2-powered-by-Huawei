"""Serial, local-only experiment runner. Execute from the repository root."""
import sys, subprocess, json, collections
from pathlib import Path

base = Path("build/cf2291")
out = base / "hex13"

def cases(groups):
    for g in groups:
        assert g in "bBrR"
        if g in "bB":
            pairs = (base.glob("bench0-*.in"), "scope9", ".0.2" if g=="b" else ".0.3")
        else:
            pairs = ((base/"core13"/"ridgeDev").glob("*.in"), "ridgeStage13b", ".1" if g=="r" else ".2")
        files, folder, suffix = pairs
        for path in sorted(files):
            route = base / "core13" / folder / (path.stem + suffix + ".out")
            yield g, path, route

def summarize(rows):
    bymode = collections.defaultdict(collections.Counter)
    for d in rows:
        mode = d["mode"]
        c = bymode[mode]
        c.update({k:v for k,v in d.items() if isinstance(v, (int,float))})
        c["improved"] += d["delta"] > 1.e-9
        c["instances"] += 1
    for mode,c in bymode.items():
        print(mode," ".join(f"{k}={v:.8g}" for k,v in sorted(c.items()) if v and k not in ["base","seed"]))

def run(label,groups,seed,work,count,span,*modes):
    resume=label.startswith("+")
    if resume:label=label[1:]
    assert label.isalnum()
    folder=out/label
    folder.mkdir(exist_ok=resume)
    rows=[]
    if resume:
        rows=[json.loads(x) for x in (folder/"rows.jsonl").read_text().splitlines()]
    completed={(r["group"],r["case"],r["mode"]) for r in rows}
    with (folder/"rows.jsonl").open("a" if resume else "x",encoding="utf8") as log:
        for i,(group,case,route) in enumerate(cases(groups)):
            order = modes[i%len(modes):] + modes[:i%len(modes)]
            if all((group,case.stem,m) in completed for m in order):continue
            with case.open("rb") as f:
                job = subprocess.run([out/"probe.exe",route,seed,work,count,span,*order],stdin=f,
                    capture_output=True,text=True,creationflags=getattr(subprocess,"BELOW_NORMAL_PRIORITY_CLASS",0))
            if job.returncode:
                raise RuntimeError((case,job.stderr,job.returncode))
            data=job.stderr.strip().splitlines()
            seq=job.stdout.strip().splitlines()
            assert len(data)==len(seq)==len(modes), (case,job.stderr,job.stdout[:60])
            for mode,row,line in zip(order,data,seq):
                if (group,case.stem,mode) in completed:continue
                tag,*pairs=row.split()
                assert mode==tag
                d=dict(mode=mode,case=case.stem,group=group,seed=int(seed))
                for item in pairs:
                    k,v=item.split("=")
                    d[k]=float(v)
                name=folder/(case.stem+"."+group+"."+mode+".out")
                name.write_text(line+"\n",encoding="ascii")
                check=subprocess.check_output([base/"score.exe",case,name],text=True)
                assert "valid: yes" in check and abs(float(check.split("points: ")[1])-d["base"]-d["delta"])<1.e-7
                rows.append(d)
                print(json.dumps(d,sort_keys=True),file=log,flush=True)
    summarize(rows)

if __name__=="__main__":
    if sys.argv[1]=="report":
        summarize(json.loads(x) for label in sys.argv[2:] for x in (out/label/"rows.jsonl").read_text().splitlines())
    else:
        run(*sys.argv[1:])
