"""Matched graph-level differences; endpoint decomposition is descriptive only."""
from exp import *
from math import log
import statistics as st
from collections import defaultdict
from itertools import product

def compare(name,x='v11'):
    data=defaultdict(lambda:defaultdict(dict))
    modes=set()
    for r in csv.DictReader((out/(name+'.csv')).open()):
        modes.add(r['mode'])
        data[r['name']][int(r['round'])][r['mode']]=r
    for y in sorted(modes-{x}):
        ds=[];chs=[0.,0.,0.];rr=defaultdict(float)
        for graph,rounds in data.items():
            f=(out if graph.startswith('made') else b)/(graph+'.in')
            if not graph.startswith('made'):
                assert graph.startswith('bench') and graph[5] in '012' and graph[7:] in cases
            with f.open() as t:
                n,init,B=map(int,next(t).split())
                Q=sum(float(next(t).split()[0]) for _ in range(n))
            d=[]
            for k,row in rounds.items():
                if x not in row or y not in row:continue
                a=row[x];c=row[y]
                pa=float(a['points']);pc=float(c['points']);z=pc-pa
                m=z/(log(pc)-log(pa)) if z else pa
                share=(log((Q+float(c['gain']))/(Q+float(a['gain']))),
                       (int(a['cost'])-int(c['cost']))/B,.002*(float(a['risk'])-float(c['risk'])))
                for h,u in enumerate(share):chs[h]+=m*u/len(rounds)
                d.append(z);rr[k]+=z
            if not d:continue
            ds.append(st.mean(d))
        print(name,y,'vs',x,'ng',len(ds),'pos',sum(z>0 for z in ds),'sum',round(sum(ds),6),
              'drop',round(sum(ds)-max(ds),6),'median',round(st.median(ds),5),'min',round(min(ds),5),
              'round',*[round(v,5) for v in rr.values()],'channels',*[round(v,5) for v in chs])
        print('graph',*[round(v,5) for v in ds])
if __name__=='__main__':
    for name in sys.argv[1:]:
        compare(name)
        if name=='full_extra':compare(name,'lowshift')
