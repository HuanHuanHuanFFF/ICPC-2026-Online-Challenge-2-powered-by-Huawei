from first import *
STATIC=[i for i in range(15,486,2) if i not in (89,441)]
f=[0]+[i for i in range(1,501)if i not in STATIC]
SLOTS=(9,90,*range(356,377,2),441)
HOTM=[1,2]+[x for x in HOT if x not in (1,2)]
Y=f[1:253]
YC=Y[:238]+[Y[237+i]for i in TAIL]
marks={k:486+j for k,j in zip(SLOTS,HOTM,strict=True)}

def arrange(occupation,cold):
    it=iter(cold)
    return [v if v in STATIC else occupation[v] if v in occupation else next(it) for v in range(1,501)]


def points():
    Lw=list(range(1,501))
    Hw=arrange({i:486+v for i,v in enumerate(HOT,1)},YC)
    Mw=arrange(marks,YC[:13]+YC[14:51]+YC[13:14]+YC[51:])
    Uw=arrange({1:487,**{486+i:486+i for i in range(2,15)}},[v for i in range(1,13,2)for v in (i+1,i)]+Y[12:])
    return Lw,Hw,Mw,Uw

def check():
    q=points()
    arcs=[set(zip(w,w[1:]))for w in q]
    for i,w in enumerate(q):
        print("index",i,"fee",bill(w))
        assert sorted(w)==q[0]
        print("common",[(k,len(arcs[i]&arcs[k])) for k in range(4) if i!=k])
        for g in range(1,500):
            if w[g-1]>486 or w[g]>486 or g in (15,16,87,88,89,90,91,439,440,441,442,443,484,485,486):
                print(g,w[g-1],w[g],sum((1<<j)for j in range(4)if (w[g-1],w[g])in arcs[j]))
    groups={}
    for i,w in enumerate(q):
        for j in range(1,500):
            a,b=w[j-1:j+1]
            mask=sum(1<<t for t in range(4)if (a,b)in arcs[t])
            groups.setdefault(mask,set()).add((a,b))
    print({k:len(v) for k,v in groups.items()})
    print("U windows",range_at(bill(q[3])-L,485000))
    print("X",[(p,f.index(p)) for p in SLOTS])


if __name__=="__main__":
    check()
