"""Recompute costs, feasibility and real scores independently of V11 and score.exe."""
from exp import *
from math import exp
from collections import defaultdict
def fixed(v):
    x,dot,y=v.partition('.')
    return int(x)*1000+int((y+'000')[:3])
def audit(names):
    groups=defaultdict(list)
    for k in names:
        for r in csv.DictReader((out/(k+'.csv')).open()):
            key=r['name']
            groups[key].append((out/k/(key+'.'+r['round']+'.'+r['mode']+'.out'),r))
    count=0;worst=0
    for key,files in groups.items():
        if key.startswith('bench'):
            assert key[5] in '012' and key[7:] in cases
            inp=b/(key+'.in')
        else:inp=out/(key+'.in')
        z=iter(inp.read_text().split())
        n,L,B=(int(next(z)) for _ in range(3))
        Q=0;fixedcost=0;O=[];P=[]
        for x in range(n):
            Q+=fixed(next(z))
            O.append(int(next(z)));P.append(int(next(z)))
            fixedcost+=O[-1]*int(next(z))+P[-1]*L
        S=[fixed(next(z)) for _ in range(n*n)]
        R=[fixed(next(z)) for _ in range(n*n)]
        links=[(int(next(z))-1,int(next(z))-1)for i in range(int(next(z)))]
        window=[(int(next(z)),int(next(z)))for i in range(n)]
        for file,r in files:
            a=[int(x)-1 for x in file.read_text().split()]
            assert sorted(a)==list(range(n))
            pos=[0]*n;fee=fixedcost;prefix=0
            for i,x in enumerate(a,1):
                pos[x]=i
                assert window[x][0]<=i<=window[x][1]
                fee+=prefix*P[x];prefix+=O[x]
            assert all(pos[x]<pos[y] for x,y in links)
            assert fee<=B and fee==int(r['cost'])
            gain=sum(S[x*n+y] for x,y in zip(a,a[1:]))
            risk=sum(R[x*n+y] for x,y in zip(a,a[1:]))
            v=100*(Q+gain)/(Q+100000*(n-1))*exp(-fee/B-2e-6*risk)
            err=abs(v-float(r['points']));worst=max(worst,err)
            assert err<2e-8,(file,err)
            count+=1
    print('independent checks:',count,'graphs',len(groups),'worst',worst)
if __name__=='__main__':audit(sys.argv[1:])
