"""Serial two-baseline holdout evaluation using official scorer via duel.py."""
from pathlib import Path
import sys
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
import argparse, subprocess as sp, json, hashlib, time

here=Path(__file__).resolve().parent
auto=here.parents[1]
build=auto.parent/'build'/'cf2291'
root=build/'core13'
def candidate(version):return auto/'solvers'/(source_name(version))

def main():
    p=argparse.ArgumentParser()
    p.add_argument('version')
    p.add_argument('reference')
    p.add_argument('tag')
    p.add_argument('seed',type=int)
    p.add_argument('--reps',type=int,default=4)
    p.add_argument('--legacy',type=int)
    p.add_argument('--also',action='store_true')
    args=p.parse_args()
    source=candidate(args.version)
    digest=hashlib.sha256(source.read_bytes()).hexdigest()
    print(source.name,digest,flush=True)
    folder=root/args.tag
    sp.run([sys.executable,'-B',here/'cases.py',args.tag,str(args.seed)],check=True)
    if args.legacy is not None:
        sys.path.insert(0,str(build))
        import test_v4
        legacy=test_v4.generate(args.legacy)
        assert len(legacy)==12
    else:legacy=[folder]
    controls=[(args.reference,[folder])]
    if args.also and args.reference!='v5':controls.append(('v5',legacy))
    for ref,cases in controls:
        assert hashlib.sha256(source.read_bytes()).hexdigest()==digest
        dest=root/(args.tag+'vs'+ref)
        print(ref,time.strftime('%H:%M:%S'),flush=True)
        result=sp.run([sys.executable,'-B',here.parent/'duel.py',source,
                       '--scorer',build/'score.exe','--baseline',candidate(ref),
                       '--cases',*cases,'--report',dest,'--repeat',str(args.reps),'--jobs','1'])
        if result.returncode:raise SystemExit(result.returncode)
        assert json.loads((dest/'hashes.json').read_text())['trial']==digest
        sp.run([sys.executable,'-B',here/'stats.py',dest,'--brief'],check=True)

if __name__=='__main__':main()
