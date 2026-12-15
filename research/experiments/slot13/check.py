from trial import HERE, OUT, sources, compile_cpp, sp, csv

compile_cpp(HERE / "check.cpp","check","-Wno-return-type")
data={(d["case"],d["tag"]):d for d in csv.DictReader((OUT / "fork.csv").open())}
with (OUT / "gate.csv").open("w", newline="") as f:
    w=csv.writer(f)
    w.writerow(["case","movable","distant","span","fired","fixed","points","delta","ms"])
    for src in sources():
        prefix=OUT / (src.stem+".fork")
        with src.open("rb") as fin:
            line=sp.check_output([OUT / "check.exe",prefix],stdin=fin,text=True)
        values=list(map(int,line.split()))
        name="structure" if values[3] else "v5"
        entry=data[src.stem,name]
        delta=float(entry["points"])-float(data[src.stem,"v5"]["points"])
        ms=float(entry["diag"].split()[0][2:])
        w.writerow([src.stem,*values,entry["points"],delta,ms])
        print(src.stem,*values,f"{delta:+.6f}",ms)
