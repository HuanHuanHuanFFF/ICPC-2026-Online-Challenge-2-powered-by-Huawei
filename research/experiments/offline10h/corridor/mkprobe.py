"""Build and collect challenger sets from the frozen AL262. No git or external access."""
from drive import *
import hashlib, argparse
base=here.parents[1]/'dot-48h/A/H14-before/A-lead/scripts/circuit/AL262-Quay.cpp'
old=root/'build/cf2291/offline5h'
def first(s,old,new):
    assert s.count(old)==1,(old,s.count(old))
    return s.replace(old,new)
def raw():
    b=base.read_bytes()
    assert hashlib.sha256(b).hexdigest()=='00ad059878bb101454ce964fa96c20f69fb4e0d2784632093285e34c1c7be94b'
    return b.decode('ascii')
def compiler(source,name):
    src=out/(name+'.cpp')
    src.write_bytes(source.encode('ascii'))
    dst=out/(name+'.exe')
    assert not run(['g++','-std=gnu++23','-O2',str(src),'-o',str(dst)],80)
    print(name,len(source),hashlib.sha256(src.read_bytes()).hexdigest(),flush=True)
def build():
    s=raw()
    hook=(here/'probe.hpp').read_text()
    s=first(s,'void chained(double end){',hook+'\nvoid chained(double end){')
    s=first(s,'double orig=cur.value(),record=bestVal;', 'Probe::begin(origin,progress);double orig=cur.value(),record=bestVal;')
    s=first(s,'Learn::sample(r.pivot,val);','Learn::sample(r.pivot,val);Probe::snapshot(k+1,cur);')
    s=first(s,'book.undo();if(Learn::count)','book.undo();Probe::finish(origin,keep,changed,cur,kbest,bestVal,record,T,progress);if(Learn::count)')
    s=first(s,'int main(){read();','int main(int argc,char**argv){Probe::open(argc,argv);read();')
    s=first(s,'auto& res=feasible?best:cheap;', 'Probe::close();auto& res=feasible?best:cheap;')
    compiler(s,'observe')
def collect(label,split,seconds,seed,interval,cases=None):
    folder=out/label;folder.mkdir(exist_ok=True)
    for path in sorted((old/'cases').glob('dev'+split+'-*.in')):
        if cases and path.stem not in cases:continue
        p=folder/(path.stem+'.bin')
        temp=p.with_suffix('.part')
        with open(path,'rb') as f:
            assert not run([str(out/'observe.exe'),str(seconds),str(seed),str(interval),str(temp)],int(seconds+6),f,p.with_suffix('.log'))
        assert 0<temp.stat().st_size<16e6
        temp.replace(p)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--build',action='store_true')
    p.add_argument('--label',default='')
    p.add_argument('--split',default='0')
    p.add_argument('--seconds',type=float,default=.8)
    p.add_argument('--seed',type=int,default=43176469)
    p.add_argument('--interval',type=int,default=8)
    p.add_argument('cases',nargs='*')
    args=p.parse_args()
    if args.build:build()
    if args.label:collect(args.label,args.split,args.seconds,args.seed,args.interval,args.cases)
