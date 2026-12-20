"""Exact verification of weighted inequalities using Python integers only."""
import json
from pathlib import Path
import sys
from moment_rows import Four


def verify(path):
    data=json.loads(path.read_text(encoding="ascii"))
    t=Four(data["positive"])
    target=data["target"]
    rows=list(t.ordinary(target))
    coefficients=[0]*t.m
    def add(row,weight):
        assert isinstance(weight,int) and weight>0
        for j,a in row.items():coefficients[j]+=weight*a
    for k,w in data["base"].items():add(rows[int(k)],w)
    for pair,flags,w in data["moments"]:add(t.moment(pair,flags),w)
    assert min(coefficients)>=0
    assert min(coefficients[8*t.n:])>0 or min(coefficients[:4*t.n])>0
    print(path.name,"ordinary",len(data["base"]),"comparisons",len(data["moments"]),
          "min coefficients",min(coefficients[:4*t.n]),min(coefficients[4*t.n:8*t.n]),
          coefficients[8*t.n:],"upper",target-1)


if __name__=="__main__":
    files=sorted(Path(__file__).resolve().parent.glob("proof*.json"))
    assert files
    for file in files: verify(file)
