"""Post-run accounting, not an ablation. Split the observed score difference
by log mean into log quality, transport and risk, from saved permutations."""
from probe import root,build
from assemble import auto
from finalaudit import reports
import math,sys,csv,json,hashlib,statistics

def analyze(case,rows,folder,i):
    words=case.read_bytes().split()
    n,l0,b=map(int,words[:3])
    jobs=[tuple(map(float,words[t:t+4]))for t in range(3,3+4*n,4)]
    start=3+4*n
    gain=[words[t:t+n]for t in range(start,start+n*n,n)]
    start+=n*n
    risk=[words[t:t+n]for t in range(start,start+n*n,n)]
    data=iter(map(int,words[start+n*n:]))
    edges=[(next(data),next(data))for _ in range(next(data))]
    window=[(next(data),next(data))for _ in range(n)]
    assert next(data,None)is None
    def terms(role,j):
        items=[int(v)-1 for v in (folder/f'{i}-{j}.{role}.out').read_bytes().split()]
        assert sorted(items)==list(range(n))
        pos=[0]*n
        size=l0;money=0;utility=0
        for t,v in enumerate(items,1):
            pos[v]=t
            assert window[v][0]<=t<=window[v][1]
            q,o,p,r=jobs[v]
            money+=size*int(p)+int(o)*int(r)
            size+=int(o)
            utility+=round(1000*q)
        assert all(pos[x-1]<pos[y-1]for x,y in edges)
        assert money<=b
        utility+=sum(round(float(gain[x][y])*1000)for x,y in zip(items,items[1:]))
        danger=sum(round(float(risk[x][y])*1000)for x,y in zip(items,items[1:]))
        return (utility,money,danger)
    arr=[]
    for j,row in enumerate(rows):
        u,c,r=terms('base',j);v,d,s=terms('trial',j)
        a=float(row['base']);z=float(row['trial'])
        assert int(row['repeat'])==j and row['case']==case.name
        if not u or not v:
            assert u==v and a==z
            uq=0.
        else:uq=math.log(v/u)
        cf=(c-d)/b
        rs=2.e-6*(r-s)
        dv=uq+cf+rs
        assert abs(a*math.expm1(dv)-(z-a))<1.e-7,(case.name,a,z,dv)
        mean=a if abs(dv)<1.e-10 else (z-a)/dv
        arr.append([z-a,mean*uq,mean*cf,mean*rs,int(c==b),int(d==b)])
    return [statistics.mean(x)if i<4 else sum(x)for i,x in enumerate(zip(*arr))]

def run(tag):
    dirs=[build,build/'rescue13',build/'slot13',root/'checkLimit21',root/'pin123']
    for name in ('hold*','forestHold*','pinHold*'):dirs+=list(root.glob(name))
    with (auto/tag).open('x',encoding='utf8',newline='')as f:
        w=csv.writer(f,lineterminator='\n')
        w.writerow('subset report case delta quality transport risk base_exact_cap trial_exact_cap'.split())
        for key,names in dict(reports,light=['quiet21L']).items():
            summary=[]
            for name in names:
                folder=root/name
                meta=json.loads((folder/'run.json').read_text())
                sha=json.loads((folder/'hashes.json').read_text())
                with (folder/'pairs.csv').open()as h:rows=list(csv.DictReader(h))
                for i,case in enumerate(meta['cases']):
                    inp=next(p/case for p in dirs if (p/case).is_file()and
                             hashlib.sha256((p/case).read_bytes()).hexdigest()==sha['cases'][i])
                    data=analyze(inp,rows[i::len(meta['cases'])],folder,i)
                    w.writerow([key,name,case,*data]);summary.append(data)
            print(key,len(summary),*[round(sum(x),6)for x in zip(*summary)],flush=True)

if __name__=='__main__':run(sys.argv[1])
