"""Prefix incidence of the fixed 500 labels in frame.py, for price inequalities."""
from frame import *


def layers():
    windows,edges=rails()
    markers=labels()
    hot_req=[0]*14
    for j,k in edges:
        if k>=487:
            assert j>=487
            hot_req[k-487]|=1<<(j-487)
    hot_options={}
    for m in range(1<<14):
        if all(m&(1<<j)==0 or hot_req[j]&m==hot_req[j] for j in range(14)):
            hot_options[m]=tuple(j+487 for j in range(14) if m&(1<<j)==0 and hot_req[j]&m==hot_req[j])
    # The first twelve are six unordered pairs, with 10 movable until Y52.
    tail=Y[12:]
    early_req=[0]*12
    for j,k in edges:
        if k<=12:
            assert j<=12
            early_req[k-1]|=1<<(j-1)
    early_options={}
    for m in range(1<<12):
        if all(m&(1<<j)==0 or early_req[j]&m==early_req[j] for j in range(12)):
            early_options[m]=tuple(j+1 for j in range(12) if m&(1<<j)==0 and early_req[j]&m==early_req[j])
    # Position table after p steps. (hot mask, head mask, last task, matched indices).
    open_sets={(0,0,0,15):0}
    free=0
    size=(len(hot_options),len(early_options))
    for p in range(1,501):
        upcoming={}
        trans=[]
        for (hm,em,prev,match),start in open_sets.items():
            t=free-hm.bit_count()-em.bit_count()
            if t<0 or t>len(tail):
                raise ValueError(t)
            if p in STATIC:
                options=(p,)
            else:
                options=hot_options[hm]+early_options[em]
                if t<len(tail) and (em&3072)==3072 and (tail[t]!=89 or em&512):
                    options+=(tail[t],)
            length=1+50000*hm.bit_count()-87*(hm&1)-2*((hm>>1)&1)
            for x in options:
                lo,hi=windows[x]
                if not lo<=p<=hi:
                    continue
                hnew=hm|1<<(x-487) if x>=487 else hm
                enew=em|1<<(x-1) if x<=12 else em
                if p>=487:
                    if hnew&((1<<(p-486))-1)!=(1<<(p-486))-1:
                        continue
                qmatch=sum(1<<j for j in range(4) if match>>j&1 and markers[j][p-1]==x)
                state=(hnew,enew,x,qmatch)
                target=upcoming.setdefault(state,len(upcoming))
                pp,o=at(x)
                trans.append((start,target,prev,x,length*pp+o))
        yield len(open_sets),len(upcoming),trans,tuple(upcoming) if p==500 else ()
        if p not in STATIC:
            free+=1
        open_sets=upcoming
    assert all(hm==16383 and em==4095 for hm,em,last,flag in open_sets)


def examine():
    count=[1]
    stats=[]
    for before,after,arcs,final in layers():
        out=[0]*after
        for i,j,prev,x,c in arcs:
            out[j]+=count[i]
        count=out
        stats.append((after,len(arcs)))
    print("prefix states",sum(s[0] for s in stats),"transition count",sum(s[1] for s in stats))
    print("words",sum(count))


if __name__=="__main__":
    examine()
