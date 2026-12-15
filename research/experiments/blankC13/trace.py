"""Summarize phase yields recorded by a LOCAL build."""
import re,sys,statistics as st
from pathlib import Path
for name in sys.argv[1:]:
    assert name.replace("-","").replace("_","").isalnum()
    print(f"{name:<17} {'start':>8} {'sweep':>8} {'rings':>8} {'BB':>8} {'final':>8}")
    data=[]
    for p in sorted((Path("build/cf2291/blankC13")/name).glob("bench*-*.log")):
        v=p.read_text()
        start=max(map(float,re.findall(r" score=(\d+\.\d+)",v)))
        t=[float(x) for x in re.findall(r" T=.*? best=(\d+\.\d+)",v)]
        u=[float(x) for x in re.findall(r"cycles .*?best=(\d+\.\d+)",v)]
        z=[float(x) for x in re.findall(r"BB .*?best=(\d+\.\d+)",v)]
        a=t[-1] if t else start
        b=u[-1] if u else a
        c=z[-1] if z else b
        data.append([start,a,b-a,c-b,c])
        print(f"{p.stem:<17}",*(f"{x:8.4f}" for x in data[-1]))
    print(f"{'mean':<17}",*(f"{st.mean(x):8.4f}" for x in zip(*data)))
