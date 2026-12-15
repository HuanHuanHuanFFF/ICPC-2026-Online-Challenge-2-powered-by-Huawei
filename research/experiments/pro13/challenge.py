"""Set caps from independent extended V20.2 runs, without using the new algorithm.
The old search sees no feasible incumbent during mining. Each resulting witness is
checked on the original input and on the tightened input by the official scorer.
"""
from pathlib import Path
import json, re, subprocess, sys
from apply import HERE, AUTO, BUILD, read
B=BUILD.parent
def main():
    bank,label=sys.argv[1:]
    d=BUILD/label
    d.mkdir()
    raw=read(AUTO/'solvers'/'CF2291A-Fusion-Slots-Astra-V20.2.cpp')
    k='    bool fixed = true;'
    assert raw.count(k)==1
    # Keep softBudget for cost-only moves. Never use this diagnostic as a solver.
    path=d/'miner.cpp'
    path.write_text(raw.replace(k,'    budget=1; best=Route{}; timeLimit=6.0;\n'+k),encoding='utf-8')
    exe=d/'miner.exe'
    subprocess.run(['g++','-std=gnu++23','-O2',path,'-o',exe],check=True)
    rows=[]
    for key in ('ash','elm','spruce','beech','larch','maple','birch','oak'):
        f,=list((B/'core13'/bank).glob(key+'-*.in'))
        inp=f.read_bytes()
        w=d/(key+'.witness')
        w.write_bytes(subprocess.run([exe],input=inp,capture_output=True,check=True,timeout=10).stdout)
        def check(z):
            r=subprocess.run([B/'score.exe',z,w],capture_output=True,check=True,timeout=15)
            assert b'valid: yes' in r.stdout
            return int(re.search(rb'cost: (\d+)',r.stdout)[1])
        cap=check(f)
        head,rest=inp.split(b'\n',1)
        n,l,_=head.split()
        case=d/(key+'.in')
        case.write_bytes(b' '.join((n,l,str(cap).encode()))+b'\n'+rest)
        assert check(case)==cap
        rows.append((f.name,cap))
        print(*rows[-1],flush=True)
    (d/'caps.json').write_text(json.dumps(rows,indent=2))

if __name__=='__main__': main()
