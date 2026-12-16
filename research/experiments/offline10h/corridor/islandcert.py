from tracepop import *
from fractions import Fraction as F
def fix(s,a,b):assert s.count(a)==1,(a,s.count(a));return s.replace(a,b)
def build():
    s=(here/'islands.hpp').read_text()
    s=fix(s,'struct Builder{',r'''
struct Candidate{Z value;U word;};
struct Near{Z loss;U word;int next;};
struct Builder{
    Z maxloss;
    vector<Near> alternates;
    vector<int> first;
    vector<Candidate> seq;
    bool includes(int layer,const Set&prior,int x){
        const auto&w=rows[layer%3];int part=(x%3+1)%3;
        int offset=prior.hash[part]&(w.m-1);
        Set q=prior;q.put(x);
        for(int i=w.bucket[part][offset];i>=0;i=w.sets[i].link[part])
            if(w.sets[i].set.code==q.code&&w.sets[i].set.same(q))return true;
        return false;
    }
''')
    s=fix(s,'v.head=dst.labels.size();','v.head=dst.labels.size();seq.clear();')
    s=fix(s,'++joins;extra+=last!=0;',r'''if(last&&includes(t-1,u.set,first))continue;
                                ++joins;extra+=last!=0;''')
    s=fix(s,'if(val>best)best=val,at=i;',r'''seq.push_back({val-fee,(U(i)<<18)|(last?first<<9:0)|(last?last:first)});
                                    if(val>best)best=val,at=i;''')
    s=fix(s,'assert(v.tail>v.head);',r'''assert(v.tail>v.head);
                first.resize(trace.size()+v.tail,-1);
                for(auto&c:seq){
                    int idx=head[c.word&511];auto&f=dst.labels[idx];
                    Z gap=f.val-c.value;assert(gap>=0);
                    U used=(U(f.prev)<<18)|(f.first<<9)|f.item;
                    if(gap>=maxloss||used==c.word)continue;
                    auto&link=first[trace.size()+idx];alternates.push_back({gap,c.word,link});link=alternates.size()-1;
                }
                if(alternates.size()>5000000)return false;''')
    (out/'islandproof.hpp').write_text(s)
    c=(here/'discharge.cpp').read_text()
    c=fix(c,'#include "discharge.hpp"','#include "islandproof.hpp"')
    c=fix(c,'Weave::Builder mb;','Islands::Builder mb;')
    c=fix(c,'while(opt>>gen){','''for(int i=0;i<2;i++){
        if(i)opt=ifstream(source+"/../c48/"+tag+".orders");
        while(opt>>gen){''')
    c=fix(c,'ofstream record(out+".proof");','ofstream record(out+".proof");')
    c=fix(c,'    Islands::Builder mb;', '    }\n    Islands::Builder mb;')
    c=fix(c,'assert(mb.solve(v,0,z));','assert(mb.solve(v,root.g,z));')
    c=fix(c,'mb.start.size()==mb.trace.size()+1','mb.first.size()==mb.trace.size()')
    a=c.index('        auto a=mb.trace[i];')
    b=c.index('    };\n    const auto&final=',a)
    c=c[:a]+r'''        auto go=[&](uint64_t word,Z cost){
            int d=t;z.a[d+1]=word&511;--d;
            if((word>>9)&511){z.a[d+1]=(word>>9)&511;--d;}
            self(self,d,word>>18,cost);
        };
        go(mb.trace[i],loss);
        for(int j=mb.first[i];j>=0;j=mb.alternates[j].next){
            auto&step=mb.alternates[j];go(step.word,loss+step.loss);
        }
'''+c[b:]
    c=fix(c,'mb.rows[n&1]','mb.rows[n%3]')
    c=fix(c,'int i=mb.offsets[t]+h;','int i=mb.offsets[t+1]+h;')
    c=fix(c,'mb.extras.size()','mb.alternates.size()')
    file=out/'islandproof.cpp';file.write_text(c)
    assert not run(['g++','-O3','-std=gnu++23','-I.','-I'+str(out),str(file),'-o',str(out/'islandproof.exe')],60)
def pilot():
    rows=read(out/'oldpairs.csv');final=[]
    folder=out/'c49';folder.mkdir(exist_ok=True)
    for item in sorted((out/'c48').glob('dev*.csv')):
        r=read(item)[-1]
        if r['certified']=='1':continue
        case=r['case'];(folder/(case+'.gap')).write_text(r['difference'])
        record(case,[x for x in rows if x['case']==case],folder,'islandproof.exe','c39')
        stats=read(folder/(case+'.csv'))[0];assert stats['clipped']=='0'
        lines=(folder/(case+'.proof')).read_text().splitlines()
        B,G,E,C=map(int,lines[0].split())
        assert len(lines)-1==int(stats['legal'])
        z=bench.parse(old/'cases'/(case+'.in'));assert z.B==B
        highest=0
        for line in lines[1:]:
            g,e,c,*seq=map(int,line.split())
            a=bench.score(z,[i-1 for i in seq])
            assert a['status']=='ok' and abs(a['quality']*1000-g)<1e-5 and abs(a['E']*1000-e)<1e-5 and a['cost']==c
            r=F(c-C,B)+F(e-E,500000);term=ss=F(1)
            for degree in range(1,81):
                term*=r/degree;ss+=term
                if degree%2 and G*ss>=g:break
            else:raise ValueError('unproved '+case)
            highest=max(highest,degree)
        print(stats,'degree',highest);final.append(dict(**stats,degree=highest))
    if final:save(out/'c49.csv',final)
if __name__=='__main__':build();pilot()
