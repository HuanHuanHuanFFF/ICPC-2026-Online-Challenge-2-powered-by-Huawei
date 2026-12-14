import subprocess, pathlib,sys,time,hashlib
p=pathlib.Path(__file__).resolve().parent
base=p.parents[1]
name=sys.argv[1]
exe=(p/name).with_suffix('.exe')
def readtext(path):return path.read_text(encoding='utf8')
def run(name,which):
    ref=name=='ref'
    idx=0
    if which[0].isdigit():
        idx=int(which[0])
        which=which[1:]
    f=base/f'bench{idx}-{which}.in' if not which.startswith(('sample','small0')) else base/(which+'.in')
    out=p/f'{name}-{idx}{which}.out'
    ts=time.perf_counter()
    cmd=[exe if not ref else p.parent/'control'/'ref.exe']
    inp=f.read_bytes()
    if '--extra' in sys.argv:inp+=b'\n'+(p.parent/'control'/('ref-'+which+'.out')).read_bytes()
    res=subprocess.run(cmd,input=inp,capture_output=True,timeout=6)
    wall=time.perf_counter()-ts
    if res.returncode!=0:
        print('ERROR',name,which,res.returncode,res.stderr.decode(),flush=True)
        return
    out.write_bytes(res.stdout)
    points=subprocess.check_output([base/'score.exe',f,out]).split()[-1].decode()
    line=f'{name} {idx}-{which} {points} wall={wall:.3f} '+res.stderr.decode().strip()
    with open(name+'.log','a',encoding='utf8') as file: print(line,file=file)
    print(line,flush=True)
if name!='ref' and '--skip' not in sys.argv:
    src=exe.with_suffix('.cpp')
    print(len(src.read_bytes()),hashlib.sha256(src.read_bytes()).hexdigest(),flush=True)
    subprocess.run(['g++','-std=gnu++23','-O2','-DNDEBUG',*[x for x in sys.argv[2:] if x.startswith('-D')],str(src),'-o',str(exe)],check=True)
for which in sys.argv[2:]:
    if not which.startswith('-'): run(name,which)
