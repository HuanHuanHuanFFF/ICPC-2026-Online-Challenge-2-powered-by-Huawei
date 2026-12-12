from make import *
from summary import full
import re

def duel(name,names,ix,rounds,cases=cases,extra=None):
    folder=out/name
    folder.mkdir(exist_ok=True)
    with (out/(name+'.csv')).open('w',newline='') as f:
        w=csv.writer(f)
        w.writerow('name round mode points time cost gain risk valid'.split())
        for j in range(rounds):
            for i,inp in enumerate(inputs(ix,cases) if extra is None else extra):
                shift=(i+j)%len(names)
                runlist=names[shift:]+names[:shift]
                if len(names)==2 and j%4 in [2,3]:runlist=runlist[::-1]
                for exe in runlist:
                    y=folder/(inp.stem+f'.{j}.'+exe+'.out')
                    dt,log=run(exe,inp,y)
                    s=score(inp,y)
                    q=dict(r.split(': ',1) for r in s.splitlines())
                    if q['valid']!='yes':raise RuntimeError(s)
                    w.writerow([inp.stem,j,exe,q['points'],f'{dt:.5f}',q['cost'].split(' / ')[0],q['gain'],q['risk'],1])
                    f.flush()
                    print(inp.stem,j,exe,q['points'],round(dt,4),flush=True)
    if 'v11' in names:full(name)

def v11():
    gen('v11',code());build('v11')
def first():
    v11()
    t=field(code())
    t=patch(t,'int marketMode;','constexpr int marketMode=3;')
    a=t.index('    if(marketMode>=10 && reachPorts)')
    b=t.index('\n}\n}',a)
    gen('field3',t[:a]+t[b:])
    build('field3')
    duel('full_field',['v11','field3'],'0',2)

def chosen(exe,n,ix,rounds):
    if exe=='clear':
        t=patch(clear(code()),'int marketMode;',f'constexpr int marketMode={n};')
        cls=cases[:2]
    elif exe=='warm':
        from warmlab import warm
        t=patch(warm(code()),'int waiverMode=0;',f'constexpr int waiverMode={n};')
        cls=cases[:10]
    else: raise KeyError(exe)
    e=exe+str(n)
    gen(e,t);build(e)
    duel('full_'+e+ix,['v11',e],ix,rounds,cls)

if __name__=='__main__':
    if sys.argv[1]=='first': first()
    else: chosen(sys.argv[1],int(sys.argv[2]),sys.argv[3],int(sys.argv[4]))
