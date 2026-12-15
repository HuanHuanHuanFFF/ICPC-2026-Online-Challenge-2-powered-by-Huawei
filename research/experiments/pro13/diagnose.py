"""Rerun probes on frozen public-scorer outputs. This is added time, not a duel."""
import csv, hashlib, json, re, subprocess, sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
B = HERE.parents[2] / "build/cf2291"
O = B / "pro13apply"

def score(case, solution):
    p = subprocess.run([B/'score.exe',case,solution],capture_output=True,text=True,timeout=10)
    if p.returncode==1 and 'valid: no' in p.stdout:
        return None
    assert p.returncode == 0 and 'valid: yes' in p.stdout, p.stdout
    return float(re.search(r'(?m)^points: ([\d.]+)',p.stdout)[1])

def samples():
    for key in ["mix","cluster"]:
        yield B/'rescue13'/f'tight-bench0-{key}.in', O/f'{key}.base.out', "tight"
    for r,g in [('hold21vsv17_1','hold21'),('forestDuel21','forestHold21')]:
        d=B/'core13'/r
        names=json.loads((d/'run.json').read_text())['cases']
        hashes=json.loads((d/'hashes.json').read_text())['cases']
        for i,name in enumerate(names):
            case=B/'core13'/g/name
            assert hashlib.sha256(case.read_bytes()).hexdigest()==hashes[i]
            yield case,d/f'{i}-0.trial.out',g

def main():
    tag,modes,duration=sys.argv[1:]
    out=O/tag
    out.mkdir()
    exe=O/'probe.exe'
    (out/'probe.exe').write_bytes(exe.read_bytes())
    total={int(t):[0,0,0.] for t in modes}
    with (out/'out.csv').open('w',newline='') as f:
        writer=csv.writer(f)
        writer.writerow('group case arm calls live changes sec oldgap newgap dg dr altered oldscore newscore delta'.split())
        for case,old,group in samples():
            base=score(case,old)
            use=modes if group!='tight' else ''.join(t for t in modes if t in '01245')
            if not use:continue
            with case.open('rb') as inp:
                r=subprocess.run([out/'probe.exe',old,duration,use,str(len(use))],stdin=inp,stdout=subprocess.PIPE,timeout=20,check=True)
            assert len(r.stdout.splitlines())==len(use)
            for line in r.stdout.splitlines():
                info=line.decode().split()
                arm,calls,live,steps=map(int,info[:4])
                dest=out/f'{case.stem}.{arm}.out'
                dest.write_text(" ".join(info[10:])+"\n")
                new=score(case,dest) if dest.read_bytes().split()!=old.read_bytes().split() else base
                gap=int(info[6])
                assert (gap>0)==(new is None)
                diff=(new or 0.)-(base or 0.)
                writer.writerow([group,case.name,*info[:10],base,new,diff])
                f.flush()
                if group!='tight':
                    t=total[arm]
                    t[0]+=calls;t[1]+=diff>1e-9;t[2]+=diff
                if group=='tight' or diff>1e-9:
                    print(case.name,info[:7],round(diff,7),flush=True)
    print('ordinary only (calls, wins, score gain)',total)
if __name__=='__main__':main()
