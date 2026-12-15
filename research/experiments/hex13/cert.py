"""Independent check of two specific, non-persistent shortest-word gains."""
from pathlib import Path
import subprocess
from run import cases,base,out

def trajectory(a,w,chosen):
    n=len(a)
    q=list(a)
    pairs=[]
    def prefixes(x):
        mask=0
        for k in x:
            v=mask
            mask|=1<<k
            yield (v,k,mask)
    # In a reduced word, each prefix set at a fixed boundary occurs
    # in just one epoch. Its sum of B-ranks strictly decreases at writes.
    # Therefore set incidence here is an independent cut membership test.
    required=set(prefixes(chosen))
    required.difference_update(prefixes(a))
    left=[0]
    for x in a:
        left.append(left[-1]|(1<<x))
    seen=[q==chosen]
    for j in w:
        x,y=q[j-1:j+1]
        q[j-1],q[j]=y,x
        pairs.append((x,y))
        left[j]=left[j-1]|(1<<y)
        required.discard((left[j-1],y,left[j]))
        required.discard((left[j],x,left[j+1]))
        seen.append(q==chosen)
    assert len(set(pairs))==len(pairs)==len({tuple(sorted(p)) for p in pairs})
    return q,sorted(pairs),not required,any(seen)

def main(label):
    assert label.isalnum()
    folder=out/label
    folder.mkdir()
    for g,case,root in cases("BR"):
        if case.stem not in {"bench0-wide","runway-35001"}:
            continue
        with case.open("rb") as f:
            res=subprocess.run([out/"probe.exe",root,"71","36","36","24000","oc"],
                             stdin=f,capture_output=True,text=True,check=True,
                             creationflags=getattr(subprocess,"BELOW_NORMAL_PRIORITY_CLASS",0))
        lines=res.stdout.strip().splitlines()[:-1]
        assert sum(x.startswith("round") for x in lines)==1
        directory=folder/case.stem
        directory.mkdir()
        (directory/"evidence.txt").write_text("\n".join(lines)+"\n")
        d={};scores={}
        for row in lines:
            tag,*data=row.split()
            if tag=="round":
                tick,previous=data
                continue
            d[tag]=list(map(int,data))
            if tag.startswith("h"):continue
            path=directory/(tag+".out")
            path.write_text(" ".join(data)+"\n",encoding="ascii")
            result=subprocess.check_output([base/"score.exe",case,path],text=True)
            assert "valid: yes" in result
            scores[tag]=float(result.split("points: ")[1])
        top=max(scores[k] for k in scores if k not in {"R","projected","chronnew"})
        assert abs(top-float(previous))<2e-9
        support=None
        for tag in ("h0","h1","h2","hnew"):
            b,pairs,has,seen=trajectory(d["A"],d[tag],d["R"])
            assert b==d["B"]
            if support is not None:assert support==pairs
            support=pairs
            assert has==(tag=="hnew") and not seen
        assert scores["R"]>top and scores["projected"]>top>=scores["chronnew"]
        def change(a,b):
            edges=lambda x:set(zip([0]+x,x+[0]))
            return len(edges(a)-edges(b))
        print(case.stem,"round",tick,"length",len(support),"changed",change(d["A"],d["R"]),
              "A",scores["A"],"B",scores["B"],"walk",scores["walk"],"previous",top,
              "explicitNew",scores["chronnew"],"R",scores["R"],"projected",scores["projected"])
if __name__=="__main__":
    import sys
    main(sys.argv[1])
