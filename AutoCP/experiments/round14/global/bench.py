from pathlib import Path
import subprocess,time,re,sys
b=Path("../..")
tag=sys.argv[1]
binary='../check29/solve.exe' if tag=='ref' else './'+tag+'.exe'
inputs=[]
for group in sys.argv[2:]:
    if group=='dev': inputs+=sorted((b/'core13/r14dev').glob('*.in'))
    elif group=='tiny': inputs+=sorted(b.glob('sample*.in'))+sorted(Path('../check29').glob('*.in'))
    elif group.startswith('d.'):inputs+=sorted((b/'core13/r14dev').glob(group[2:]+'*.in'))
    elif group.isdecimal():inputs+=sorted(b.glob('bench'+group+'-*.in'))
    else: inputs+=sorted(b.glob('bench'+group+'.in'))
assert inputs
d=Path(tag)
d.mkdir(exist_ok=True)
total=0
for f in inputs:
    st=time.perf_counter()
    out=d/(f.stem+'.out')
    p=subprocess.run([binary],input=f.read_bytes(),capture_output=True,timeout=7)
    elapsed=time.perf_counter()-st
    if p.returncode:
        print(p.stderr); raise RuntimeError(f)
    out.write_bytes(p.stdout)
    val=subprocess.check_output([b/'score.exe',f,out]).decode().strip()
    assert 'valid: yes' in val
    s=float(re.search('points: (\\S+)',val)[1])
    (d/(f.stem+'.score')).write_text(val)
    ref=Path('ref')/(f.stem+'.score')
    if ref.exists():diff=s-float(re.search('points: (\\S+)',ref.read_text())[1])
    else:diff=0
    total+=diff
    print(f'{f.stem:<23} {s:.6f} {diff:+.6f} {total:+.6f} {elapsed:.3f} {p.stderr.decode().strip()}',flush=True)
