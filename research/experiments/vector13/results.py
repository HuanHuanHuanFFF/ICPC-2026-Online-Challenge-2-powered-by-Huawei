"""Per-input averages and independent verification of recorded official scores."""
import csv
import math
import statistics as st
import sys
from run import lab, build


def verify(file):
    tokens=iter(file.read_bytes().split())
    take=lambda:int(next(tokens))
    milli=lambda:round(float(next(tokens))*1000)
    n,L0,B=take(),take(),take()
    s=0
    out=[0]*(n+1); price=[0]*(n+1)
    c0=0
    for i in range(1,n+1):
        s+=milli()
        out[i],price[i]=take(),take()
        c0+=price[i]*L0+take()*out[i]
    gain=[milli() for _ in range(n*n)]
    risk=[milli() for _ in range(n*n)]
    edges=[(take(),take()) for _ in range(take())]
    windows=[(0,0)]+[(take(),take()) for _ in range(n)]
    assert next(tokens,None) is None
    def eval_route(route):
        a=list(map(int,route.read_bytes().split()))
        assert sorted(a)==list(range(1,n+1))
        where=[0]*(n+1)
        q,exposure,length,c=s,0,0,c0
        for i,x in enumerate(a):
            lo,hi=windows[x]
            where[x]=i+1
            assert lo<=i+1<=hi
            c+=length*price[x]
            length+=out[x]
            if i:
                j=(a[i-1]-1)*n+x-1
                q+=gain[j];exposure+=risk[j]
        assert c<=B and all(where[x]<where[y] for x,y in edges)
        u=s+100000*(n-1)
        return 100*(q/u if u else 1.)*math.exp(-c/B-.000002*exposure)
    return eval_route


def ratios(left,right):
    def rate(a,key):
        return sum(float(r[key]) for r in a)/sum(float(r['elapsed']) for r in a)
    return [rate(right,k)/rate(left,k) for k in ['roots','states','accepted','depth']]


def summary(log):
    rows=list(csv.DictReader((log/'table.csv').open()))
    tags=list(dict.fromkeys(r['tag'] for r in rows))
    print(log.name,'tags',tags,'runs',len(rows),'max_wall',max(float(r['wall']) for r in rows))
    if len(tags)!=2 or 'states' not in rows[0]:
        return rows
    totals=[0.]*(1+max(int(r['rep']) for r in rows))
    speed=[];deltas=[]
    for k in sorted({r['name'] for r in rows}):
        a,b=([r for r in rows if r['name']==k and r['tag']==t] for t in tags)
        assert len(a)==len(b)==len(totals)
        speed.append(ratios(a,b))
        gains=[]
        for i,(x,y) in enumerate(zip(a,b)):
            assert x['start']==y['start'] and int(x['rep'])==i==int(y['rep'])
            gains.append(float(y['result'])-float(x['result']))
            totals[i]+=gains[-1]
        deltas.append(st.mean(gains))
        print(k[7:].ljust(9),*(f'{x:.3f}' for x in speed[-1]),'|',
              *(f"{st.mean(float(x['gain']) for x in g):+.5f}" for g in (a,b)),
              f'{deltas[-1]:+.5f}')
    print('GM',' '.join(f'{st.geometric_mean(v):.3f}' for v in zip(*speed)))
    print('mean sum',round(sum(deltas),6),'wo best',round(sum(deltas)-max(deltas),6),
          'WDL',sum(v>0 for v in deltas),sum(v==0 for v in deltas),sum(v<0 for v in deltas),
          'rep sums',' '.join(f'{t:+.5f}' for t in totals))
    print('gains', [sum(float(r['gain']) for r in rows if r['tag']==t)/len(totals) for t in tags])
    return rows


def main():
    todo={}
    full={}
    for name in sys.argv[1:]:
        if name.startswith('--'):continue
        for row in summary(lab/name):
            ans=lab/name/f"{row['name']}_{row['rep']}_{row['tag']}.out"
            todo.setdefault(row['name'],[]).append((ans,float(row['result'])))
            if 'states' not in row and row['tag'] in ('base','candidate','phased'):
                full.setdefault(name,{}).setdefault(row['name'],{}).setdefault(row['tag'],[]).append(float(row['result']))
    for tag in ('candidate','phased'):
        difs={}
        for group in full.values():
            for name,data in group.items():
                if not {'base',tag}<=set(data):continue
                assert len(data['base'])==len(data[tag])
                difs.setdefault(name,[]).extend(x-y for x,y in zip(data[tag],data['base']))
        ds=[]
        for name,dif in sorted(difs.items()):
            ds.append(st.mean(dif))
            print(tag,name,' '.join(f'{x:+.6f}' for x in dif),'avg',f'{ds[-1]:+.6f}')
        if ds:
            print(tag,'full sum',sum(ds),'wo best',sum(ds)-max(ds),'wo worst',sum(ds)-min(ds))
    if '--verify' in sys.argv:
        worst=0.;total=0
        for name,group in todo.items():
            assert name.startswith(('bench0-','bench1-'))
            fn=verify(build/(name+'.in'))
            for path,val in group:
                worst=max(worst,abs(val-fn(path)))
                total+=1
        print('verified',total,'max error',worst)
        assert worst<1e-8


if __name__=='__main__':main()
