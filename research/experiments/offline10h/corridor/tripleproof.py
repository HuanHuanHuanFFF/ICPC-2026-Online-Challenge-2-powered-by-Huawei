from triple import *
from fractions import Fraction as F
def make():
    s,c=sources()
    s=edit(s,'struct Label{Z val;int item,prev,first,middle;};','struct Label{Z val;int item,prev,first,middle;Z alt=-(Z(1)<<120);};')
    s=edit(s,'struct Builder{',r'''struct Builder{
    Z other;
    bool contains(int t,const Set&a,int x){
        int side=(x+1)%4;
        const auto&w=rows[t%4];
        Set goal=a;goal.mask[x>>6]^=1ULL<<(x&63);
        int key=a.hash[side]&(w.m-1);
        for(int j=w.bucket[side][key];j>=0;j=w.sets[j].link[side])
            if(w.sets[j].set.code==(a.code^x)&&w.sets[j].set.same(goal))return true;
        return false;
    }''')
    s=edit(s,'++joins;extra+=d>1;',r'''if(d>=2&&contains(t-d+1,u.set,first))continue;
                                if(d==3&&contains(t-1,next,end))continue;
                                ++joins;extra+=d>1;''')
    s=edit(s,'Z best=-(Z(1)<<120);int at=-1;', 'Z best=-(Z(1)<<120),second=best;int at=-1;')
    s=edit(s,'if(val>best)best=val,at=i;',r'''second=max(second,r.alt+unit*e.g-risk*e.e);
                                    if(val>best){second=max(second,best);best=val;at=i;}
                                    else second=max(second,val);''')
    s=edit(s,'if(stamp[end]!=id){','h.alt=second-fee;\n                                if(stamp[end]!=id){')
    s=edit(s,'if(h.val>old.val)old=h;',r'''if(h.val>old.val){h.alt=max(h.alt,old.val);old=h;}
                                    else old.alt=max(old.alt,h.val);''')
    s=edit(s,'result=a[0];',r'''other=-(Z(1)<<120);
        for(int j=0;j<(int)last.labels.size();j++)
            other=max(other,j==choice?last.labels[j].alt:last.labels[j].val);
        result=a[0];''')
    c=edit(c,'#include "triple.hpp"','#include "triplecert.hpp"')
    c=edit(c,'Plan z;Z optimum=-(Z(1)<<120);','Plan z;Z optimum=-(Z(1)<<120),also=optimum;')
    c=edit(c,'optimum=max(optimum,tangent(z,v[0].g));',r'''Z score=tangent(z,v[0].g);
                if(score>optimum)also=optimum,optimum=score;
                else also=max(also,score);''')
    c=edit(c,'&&optimum==mb.optimum);','&&optimum==mb.optimum);assert(also==mb.other||max(also,mb.other)<-(Z(1)<<119));')
    c=edit(c,'    ofstream solution(out+".orders");',r'''    opt=ifstream(source+"/../c50/"+tag+".orders");
    while(opt>>gen){
        Plan a;
        for(int j=1;j<=n;j++)opt>>a.a[j];
        a.assess();assert(a.valid());if(a.points()>root.points())root=a;
    }
    ofstream solution(out+".orders");''')
    a=c.index('    fprintf(log,"case,attempt')
    b=c.index('    fclose(log);',a)
    c=c[:a]+r'''    fprintf(log,"case,labels,sets,ns,B,G,E,C,g,e,c,diff,runner\n");
    auto st=Clock::now();Plan z;
    assert(mb.solve(v,root.g,z));
    assert(structok(z)&&mb.optimum==tangent(z,root.g));
    auto decimal=[](Z a){
        string s;bool neg=a<0;if(neg)a=-a;
        for(;a;a/=10)s=char('0'+a%10)+s;
        return s.empty()?string("0"):neg?"-"+s:s;
    };
    Z top=tangent(root,root.g);
    fprintf(log,"%s,%lld,%lld,%lld,%lld,%d,%d,%lld,%d,%d,%lld,%s,%s\n",tag.c_str(),mb.labels,mb.used,us(st),B,root.g,root.e,root.c,z.g,z.e,z.c,decimal(mb.optimum-top).c_str(),decimal(mb.other-top).c_str());
    for(int j=1;j<=n;j++)solution<<z.a[j]<<' ';
    solution<<'\n';
''' +c[b:]
    (out/'triplecert.hpp').write_text(s)
    f=out/'triplecert.cpp';f.write_text(c)
    assert not run(['g++','-O3','-std=gnu++23','-I.',str(f),'-o',str(out/'triplecert.exe')],45)
    assert not run([str(out/'triplecert.exe'),'2200'],20)
def apply():
    loc=out/'c51';loc.mkdir(exist_ok=True)
    meta=read(out/'oldpairs.csv');final=[]
    for f in sorted((out/'c50').glob('*.csv')):
        x=read(f)[-1]
        if x['certified']=='1':continue
        c=x['case']
        record(c,[r for r in meta if r['case']==c],loc,'triplecert.exe','c39')
        row=read(loc/f.name)[0];print(row)
        assert row['diff']==x['difference']
        assert int(row['runner'])<=0
        B,G,E,C,g,e,cost=[int(row[k]) for k in ('B','G','E','C','g','e','c')]
        data=bench.parse(old/'cases'/(c+'.in'));order=(loc/(c+'.orders')).read_text()
        res=bench.inspect(data,order)
        assert res['cost']==cost and round(res['quality']*1000)==g and round(res['E']*1000)==e
        r=F(cost-C,B)+F(e-E,500000);a=total=F(1);degree=0
        if cost<=B:
            for degree in range(1,81):
                a*=r/degree;total+=a
                if degree%2 and G*total>=g:break
            else:raise ValueError(c)
        final.append(dict(**row,degree=degree,order=order.strip()))
    if final:save(out/'c51.csv',final)
if __name__=='__main__':make();apply()
