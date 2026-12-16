from labfast import *
import collections
from duel import validate
from combined import executable
def source(s,mode=None):
    table=(HERE/'frontier.hpp').read_text().replace('#pragma once','')
    tile=(HERE/'mosaic.hpp').read_text().replace('#pragma once','').replace('#include "frontier.hpp"','')
    s='#include <chrono>\n'+table+'\n'+tile+'\n'+s.replace('pick(span(','pick(::span(')
    s=one(s,'void anneal(double start,','\n'+(HERE/'probe.hpp').read_text()+'\nvoid anneal(double start,')
    s=one(s,'if(!(f<1.))break;double T=', 'if(!(f<1.))break;if(!cost)Opportunity::hot(start,stop,f);double T=')
    s=one(s,'if(cpu()>=end)return;cur=best;reset();initW();', 'double enter=cpu();if(enter>=end)return;Opportunity::front(enter);cur=best;reset();initW();')
    s=one(s,'Flux::capture(progress);if(Flux::rounds',r'''if(Opportunity::gap(progress,now))for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
Flux::capture(progress);if(Flux::rounds''')
    s=one(s,'auto& res=feasible?best:cheap;', 'auto& res=feasible?best:cheap;Opportunity::output();')
    if mode is None:
        s=one(s,'int main(){read();','int main(){read();Opportunity::mode=atoi(getenv("ARM"));seed=strtoull(getenv("KEY"),nullptr,10);')
        s=one(s,'Opportunity::output();',r'''Opportunity::output();fprintf(stderr,"%lld %lld %lld %.8f\n",chains,steps,scanned,cpu());''')
    else:s=one(s,'int main(){read();',f'int main(){{read();Opportunity::mode={mode};')
    return s.encode()
def parse(row):
    s=row.split();assert len(s)==20
    return {k+str(i):t for i in range(4) for k,t in zip(['seen','adopt','at','gain','spent'],s[i*5:i*5+5])}
def profile():
    f=executable(source(playback(al()),99),'p21')
    folder=WORK/'p21';folder.mkdir(exist_ok=True);data=[]
    for p in sorted((OLD/'reach').glob('dev0-*.json')):
        r=json.loads(p.read_text());case=r['case']
        path=OLD/'cases'/(case+'.in')
        assert sha(path)==r['input_sha'] and sha(p.with_suffix('.tape'))==r['tape_sha']
        stamp=folder/'clock'
        stamp.write_bytes(zlib.decompress(p.with_suffix('.tape').read_bytes()))
        meta=dict(case=case,input_sha=sha(path),binary=sha(f),ref=sha(p))
        q=folder/p.name
        if q.exists():
            d=json.loads(q.read_text());assert all(d[k]==v for k,v in meta.items())
        else:
            with path.open('rb') as file:
                st,out,err=run([f],file,dict(TAPE=str(stamp),LIMIT='4.52',KEY=str(r['seed'])),'p21',25)
            extra,head=err.decode().splitlines()
            assert list(map(int,head.split()))==r['stat'] and list(map(int,out.split()))==r['order']
            d=dict(**meta,**st,**parse(extra))
            q.write_text(json.dumps(d))
        data.append(d)
        print(case,d['gain0'],d['gain1'],d['gain2'],d['gain3'],round(cost(),2),flush=True)
    report(data,HERE/'p21.csv')
    for i in range(4):
        print(i,*(sum(float(x[k+str(i)]) for x in data) for k in ['seen','gain','spent']))
def stage(label,group,arms,seeds,frozen=None,seconds=4.52):
    f=frozen if frozen is not None else executable(source(al()),'p22')
    folder=WORK/label;folder.mkdir(exist_ok=True)
    files=[p for g in group for p in sorted((OLD/'cases').glob('dev'+str(g)+'-*.in'))]
    assert len(files)==16*len(group)
    rng=random.Random(90417822);rng.shuffle(files);records=[]
    for seed in seeds:
        for p in files:
            case=p.stem
            variants=arms[:];rng.shuffle(variants)
            for i,v in enumerate(variants):
                dest=folder/f'{case}_{v}_{seed}.json';q=dest.with_suffix('.txt')
                meta=dict(case=case,arm=v,idx=i,seed=seed,binary=sha(f),input_sha=sha(p))
                if frozen is not None:meta['seconds']=seconds
                assert meta['input_sha']==json.loads(p.with_suffix('.json').read_text())['sha256']
                if dest.exists():
                    d=json.loads(dest.read_text());assert all(d[k]==a for k,a in meta.items()) and sha(q)==d['order']
                else:
                    with p.open('rb') as file:st,out,err=run([f],file,dict(ARM=str(v),KEY=str(seed),DURATION=str(seconds)),label,5,True)
                    q.write_bytes(out)
                    d=dict(**meta,**st,status='ok',order=sha(q),score=0.)
                    if st['timeout'] or st['os_lifetime']>5:d['status']='timeout'
                    elif st['rss']>256*1024**2:d['status']='memory'
                    elif st['exit']:d['status']='exit'
                    else:
                        stats,end=err.decode().splitlines();d.update(parse(stats))
                        d.update(zip(['chains','steps','scanned','internal'],end.split()))
                        try:score,c,g,e=validate(p,out)
                        except Exception:d['status']='invalid'
                        else:d.update(score=score,fee=c,g=g,e=e)
                    dest.write_text(json.dumps(d))
                    print(case,v,d['status'],round(d['score'],6),round(cost(),2),flush=True)
                records.append(d)
    report(records,HERE/(label+'.csv'))
    with (HERE/(label+'-orders.txt')).open('w') as fp:
        for r in records:
            q=folder/f"{r['case']}_{r['arm']}_{r['seed']}.txt"
            print(r['case'],r['arm'],r['seed'],*q.read_text().split(),file=fp)
def stats(label):
    rows=[json.loads(p.read_text()) for p in (WORK/label).glob('*.json')]
    root={(x['case'],x['seed']):x for x in rows if x['arm']==0}
    print('rows',len(rows),'fail',sum(x['status']!='ok' for x in rows))
    for v in sorted({x['arm'] for x in rows}):
        d=collections.defaultdict(list);g=[];t=[];freq=[];ratio=[]
        for r in rows:
            k=r['case'],r['seed']
            if r['arm']!=v or k not in root:continue
            d[k[0]].append(r['score']-root[k]['score'])
            g.append(sum(float(r.get('gain'+str(i),0)) for i in range(4)))
            t.append(sum(float(r.get('spent'+str(i),0)) for i in range(4)))
            if 'steps' in r and 'steps' in root[k]:ratio.append(float(r['steps'])/float(root[k]['steps']))
        x=[statistics.mean(q) for q in d.values()]
        if not x:continue
        rng=random.Random(385072);ci=sorted(statistics.mean(rng.choices(x,k=len(x))) for _ in range(2000))
        print(v,len(x),*(round(j,6) for j in [statistics.mean(x),statistics.median(x),ci[50],ci[1949],statistics.mean(g),statistics.mean(t),statistics.mean(ratio)]),sum(a>0 for a in x),sum(a<0 for a in x))
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('--shadow',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--label',default='p22');p.add_argument('--group',default='0')
    p.add_argument('--arms',default='0,1,2,3,4,5');p.add_argument('--seeds',default='981386941')
    a=p.parse_args()
    if a.shadow:profile()
    if a.run:stage(a.label,list(map(int,a.group.split(','))),list(map(int,a.arms.split(','))),list(map(int,a.seeds.split(','))))
    if not a.shadow or a.run:stats(a.label)
