"""Cost-only diagnostics on archived, synthetic instances. Never read their witnesses."""
from pathlib import Path
import sys,subprocess,time
from diagnose import score,O,B
label,modes,duration=sys.argv[1:4]
folder=O/label
folder.mkdir()
exe=folder/'probe.exe'
exe.write_bytes((O/'probe.exe').read_bytes())
for key in ('cluster','mix'):
    case=B/'rescue13'/f'tight-bench0-{key}.in'
    with case.open("rb") as f:
        r=subprocess.run([exe,O/f'{key}.base.out',duration,modes,str(len(modes))],stdin=f,stdout=subprocess.PIPE,check=True,timeout=20)
    for line in r.stdout.splitlines():
        fields=line.decode().split()
        out=folder/f'{key}-{fields[0]}.out'
        out.write_text(" ".join(fields[10:])+"\n")
        result=score(case,out)
        assert (result is None)==(int(fields[6])>0)
        msg=f"{key} {' '.join(fields[:10])} score {result}"
        with (folder/'results.txt').open('a') as log: print(msg,file=log)
        print(msg,flush=True)
