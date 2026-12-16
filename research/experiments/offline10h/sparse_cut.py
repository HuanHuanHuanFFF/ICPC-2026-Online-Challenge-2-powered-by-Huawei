from junction import *
def code():
    s=program()
    s=one(s,'#include <cstdio>','#include <cstdio>\n#include <bitset>\n#include <unordered_map>')
    s=one(s,'using namespace Junction;', (HERE/'sparse_cut.hpp').read_text()+'\nusing namespace Junction;')
    s=one(s,'cut[K+1]','cut[N]');s=one(s,'k<=K+1','k<=n+1')
    s=one(s,'bool ok=query(cut,k-1,off,candidate);', '''bool ok=Sparse::fit(cut,k-1,off,candidate);iterations=Sparse::book.size()-2;''')
    return s
def tests(label,limit):
    rows=[];usage=[];adv=[]
    for c in dev():
        pack=sections(c,501)
        if not pack:continue
        z,h,perms,neigh,samples=pack
        a=[old for q,old,new,cut in samples]
        jobs=[(i,cut,limit) for i,(q,old,new,cut) in enumerate(samples)]
        path=DATA/(label+'.bin');binfile(z,a,jobs,path)
        st,out,err=invoke([BIN/'sparse_cut.exe'],path,timeout=180)
        assert st['exit']==0,(err,st);usage.append(dict(case=c,**st))
        for line,(q,old,new,cut) in zip(out.decode().splitlines(),samples,strict=True):
            w=line.split();ok=int(w[3]);reach=exact=valid=0;gain=0.
            if ok:
                y=list(map(int,w[11:]));res=sol(z,y);root=sol(z,old)
                assert res and res[:3]==tuple(map(int,w[7:10]))
                assert tangent(z,root,res)>=tangent(z,root,sol(z,new))
                e,f=arcs(np.stack([old,y]))
                assert cut==np.nonzero((e!=f)[np.r_[0,old]])[0].tolist()
                valid=int(res[2]<=z.B);gain=res[-1]-root[-1] if valid else 0.
                reach=int(gain+1.e-9>=float(q['gain']));exact=int(y==new)
                if len(cut)<=17:assert tangent(z,root,res)==tangent(z,root,sol(z,new))
            r=dict(case=c,index=q['index'],lag=float(q['interval']),cuts=len(cut),ok=ok,valid=valid,exact=exact,reach=reach,goal=float(q['gain']),gain=gain,labels=int(w[6]),ns=int(w[5]))
            if r['lag']>=10 and len(cut)>17 and valid:adv.append(dict(**r,order=' '.join(map(str,y))))
            rows.append(r)
        print(c,len(jobs),round(st['wall'],3),flush=True)
    write(HERE/'evidence'/(label+'-process.csv'),usage);write(WORK/(label+'-full.csv'),rows)
    if adv:write(HERE/'evidence'/(label+'-extra.csv'),adv)
    out=[]
    for k in [0,18]:
        for lag in [0,1,10,30]:
            q=[x for x in rows if x['lag']>=lag and x['cuts']>=k];yes=[x for x in q if x['ok']]
            v=dict(min_cut=k,lag=lag,n=len(q),**{w:sum(x[w] for x in q) for w in ['ok','valid','exact','reach','goal','gain']},largest=max([x['cuts'] for x in yes]+[0]),med_ns=np.median([x['ns'] for x in yes]) if yes else 0)
            print(k,lag,len(q),len(yes),v['reach'],v['largest'],v['med_ns']);out.append(v)
    write(HERE/'evidence'/(label+'-summary.csv'),out)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--label',default='t35');a.add_argument('--limit',type=int,default=14000)
    a.add_argument('--make',action='store_true');p=a.parse_args()
    if p.make:
        src=code();compile_cpp('sparse_cut',src,('T35',build.sha(src.encode())),['-O3','-std=gnu++23','-march=native'])
    tests(p.label,p.limit)
