"""C50, allow up to two consecutive unrecorded sets. Construct from the checked C48 sources."""
from tracepop import *
def edit(s,x,y):
    assert s.count(x)==1,(x,s.count(x));return s.replace(x,y)
def sources():
    p=(here/'islands.hpp').read_text()
    for s,r in [('hash[3]','hash[4]'),('link[3]','link[4]'),('bucket[3]','bucket[4]'),('rows[3]','rows[4]'),('%3','%4'),('side<3','side<4'),('h<3','h<4'),('^s.hash[2])','^s.hash[2]^s.hash[3])'),('min(2,t)','min(3,t)'),('16000000','28000000')]:p=p.replace(s,r)
    p=edit(p,'trace.clear();','trace.clear();trace.reserve(28000000);')
    p=edit(p,'int item,prev,first;','int item,prev,first,middle;')
    a=p.index('    int added(');b=p.index('\n};',a)
    p=p[:a]+'''    bool addlist(const Set&b,int d,int*x)const{
        if(d==1){
            int j=code^b.code;
            if(!j||j>n)return false;
            x[0]=j;int h=j>>6;
            if((mask[h]^b.mask[h])!=(1ULL<<(j&63)))return false;
            for(int t=0;t<8;t++)if(t!=h&&mask[t]!=b.mask[t])return false;
            return true;
        }
        int count=0;
        for(int j=0;j<8;j++){
            if(mask[j]&~b.mask[j])return false;
            for(U w=b.mask[j]^mask[j];w;w&=w-1){
                if(count>=d)return false;
                x[count++]=64*j+__builtin_ctzll(w);
            }
        }
        return count==d;
    }'''+p[b:]
    a=p.index('                            if(side==2');b=p.index('                                Z best=',a)
    p=p[:a]+'''                            if(side>=2&&u.set.hash[1]==next.hash[1])continue;
                            if(side>=3&&u.set.hash[2]==next.hash[2])continue;
                            int jobs[3];
                            if(!u.set.addlist(next,d,jobs))continue;
                            ++matched;
                            do{
                                int first=jobs[0],end=jobs[d-1];
                                bool valid=true;
                                Z fee=0;int spent=u.set.output;
                                for(int g=0;g<d;g++){
                                    int j=jobs[g],slot=t-d+g+1;
                                    if(slot<V[j].l||slot>V[j].r){valid=false;break;}
                                    for(int h=0;h<g;h++)if(pre[j][jobs[h]])valid=false;
                                    if(!valid)break;
                                    if(g){auto y=E[jobs[g-1]][j];fee+=risk*y.e-unit*y.g;}
                                    fee+=toll*spent*V[j].p;spent+=V[j].o;
                                }
                                if(!valid)continue;
                                ++joins;extra+=d>1;
'''+p[b:]
    p=edit(p,'int end=last?last:first;\n                                Label h={best-fee,end,at,last?first:0};','Label h={best-fee,end,at,d>1?first:0,d==3?jobs[1]:0};')
    p=edit(p,'                            }\n                        }\n                    }\n                    if(validate)','                            }while(d>1&&next_permutation(jobs,jobs+d));\n                        }\n                    }\n                    if(validate)')
    p=edit(p,'(U(h.prev)<<18)|(h.first<<9)|h.item','(U(h.prev)<<27)|(h.first<<18)|(h.middle<<9)|h.item')
    p=edit(p,'choice=v>>18;', 'choice=v>>27;')
    p=edit(p,'if((v>>9)&511)result.a[t--]=(v>>9)&511;','if((v>>9)&511)result.a[t--]=(v>>9)&511;\n            if((v>>18)&511)result.a[t--]=(v>>18)&511;')
    c=(here/'islands.cpp').read_text().replace('"islands.hpp"','"triple.hpp"')
    c=edit(c,'bool ok=true,active=false;','bool ok=true;int active=0;')
    c=edit(c,'if(active&&!seen[mask])','if(active>=2&&!seen[mask])')
    c=edit(c,'active=!seen[mask];','active=seen[mask]?0:active+1;')
    c=edit(c,'assert(t==1||covered[t-1]);','assert(t<=2||covered[t-1]||covered[t-2]);')
    c=edit(c,'while(opt>>gen){','''for(int pass=0;pass<2;pass++){
        if(pass)opt=ifstream(source+"/../c48/"+tag+".orders");
        while(opt>>gen){''')
    c=edit(c,'ofstream solution(out+".orders");','}\n    ofstream solution(out+".orders");')
    return p,c
def build():
    h,c=sources()
    (out/'triple.hpp').write_text(h)
    src=out/'triple.cpp';src.write_text(c)
    assert not run(['g++','-std=gnu++23','-O3','-I.',str(src),'-o',str(out/'triple.exe')],50)
    assert not run([str(out/'triple.exe'),'2200'],40)
def batch(only):
    meta=read(out/'oldpairs.csv');loc=out/'c50';loc.mkdir(exist_ok=True)
    for c in sorted(set(r['case'] for r in meta)):
        if only and c not in only:continue
        f=loc/(c+'.csv')
        if f.exists() and read(f):continue
        record(c,[r for r in meta if r['case']==c],loc,'triple.exe','c39')
        print(c,read(f)[-1]['certified'],flush=True)
    src=(here/'islands.py').read_text().replace('c48','c50').split("if __name__==")[0]
    d={};exec(compile(src,'islands.py','exec'),d);d['report']()
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--build',action='store_true');a.add_argument('--only',nargs='+')
    q=a.parse_args()
    if q.build:build()
    batch(q.only)
