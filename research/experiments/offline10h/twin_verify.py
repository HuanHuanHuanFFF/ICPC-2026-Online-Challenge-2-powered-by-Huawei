"""Independent root -> two single relocations -> simultaneous, including hard constraints."""
from junction import *
import triad
import check
def explicit(z,q):
    ids=np.array(q)-1;h=np.argsort(ids)
    needed=int((h<z.windows[:,0]).sum()+(h>z.windows[:,1]).sum())
    breach=int(np.sum(h[z.edges[:,0]]>=h[z.edges[:,1]]))
    bill=int(z.L*z.p.sum()+np.dot(z.o,z.q)+sum(int(z.o[ids[j]])*sum(int(z.p[u]) for u in ids[j+1:]) for j in range(len(ids))))
    return needed,breach,bill-int(z.B)
def probe(source,suite,save=False):
    e=HERE/'evidence';winners=read(e/(source+'-winners.csv'))
    records=read(e/(source+'-records.csv'))
    table={(x['case'],int(x['key'])):x for x in records};observed=[];checks=[];exe=check.scorer() if save else None
    for x in winners:
        name=x['case'];k=int(x['key']);z,h,a,t=triad.subset(name,suite,512)
        root=a[next(i for i,b in enumerate(t) if b[0]==k)]
        r=table[name,k]
        i,j,l,m,u,v=[int(r[b]) for b in 'abcdrs']
        f=sol(z,root)
        gain=[]
        for s1,s2 in [(0,0),(1,0),(0,1),(1,1)]:
            old={}
            if s1:old[u]=root[i:j]
            if s2:old[v]=root[l:m]
            order=[]
            for pos in range(z.n+1):
                if pos and not(s1 and i<pos<=j) and not(s2 and l<pos<=m):order.append(root[pos-1])
                order.extend(old.get(pos,[]))
            assert len(set(order))==len(order)==z.n
            wc,pc,b=explicit(z,order)
            t0=bench.score(z,[c-1 for c in order])
            assert (t0['status']=='ok')==(wc==pc==0 and b<=0)
            if s1!=s2:
                g=r['first' if s1 else 'second']
                if g=='illegal':assert wc or pc or b>0
                else:assert abs(float(g)-(t0['score']-f[3]))<1.e-9
            if s1 and s2:
                assert x['order']==' '.join(map(str,order))
                assert t0['status']=='ok' and abs(t0['score']-float(x['score']))<1.e-10
            row=dict(batch=source,case=name,key=k,first=s1,second=s2,window=wc,dag=pc,excess=b,status=t0['status'],score=t0['score'],winner=int(s1 and s2))
            observed.append(row)
            if save and (source.endswith('front') or source.endswith('wide') or float(x['gain'])>.015):
                a0=dict(case=name,input_sha=h,version=source,order=order,**t0)
                checks.append(dict(**row,**check.check_record(a0,exe)))
    return observed,checks
def main():
    e=HERE/'evidence'
    for u,v in [('t80-micro','t81-micro'),('t80front-records','t81front-records')]:
        x=read(e/(u+'.csv'));y=read(e/(v+'.csv'))
        for a,b in zip(x,y):
            for col in ['all','pairs','admit','pos','joint','neither','coupled','root','score']:
                assert a[col]==b[col],(col,a,b)
        print(u,len(x),len(y))
    observed=[];checks=[]
    for name,suite in [('t81front','front4'),('t81late','late'),('t81short','short5'),('t81wide','front4')]:
        if not (e/(name+'-winners.csv')).exists():continue
        a,b=probe(name,suite,True);observed+=a;checks+=b
        print(name,len(a),len(b),flush=True)
    write(e/'t81-forks.csv',observed);write(e/'t81-judged.csv',checks)
if __name__=='__main__':main()
