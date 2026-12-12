"""Check saved arm files after an interrupted run without rerunning solvers."""
import csv
from trial import OUT,sources
from measure import Instance

tables={}
for name,k in (("baseline",1),("post",6),("fork",7)):
    rows=list(csv.DictReader((OUT/f"{name}.csv").open()))
    table={(r["case"],r["tag"]):r for r in rows}
    assert len(rows)==len(table)==35*k
    tables[name]=table

seen=0
for src in sources():
    s=Instance(src)
    for name,table in tables.items():
        key=src.stem
        for (case,tag),row in table.items():
            if case!=key: continue
            label="fork."+tag if name=="fork" else tag
            ans=OUT/f"{key}.{label}.out"
            a=s.score(ans)
            assert all(row[k]==v for k,v in a.items()), (ans,row,a)
            seen+=1
print(f"{seen} saved permutations: legal, all C/G/E/points match the CSV")
