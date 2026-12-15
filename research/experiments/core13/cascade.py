"""Let a selected ejection open multiple mutually exclusive continuations.
The alternate queue still carries one debt at a time. Tests new seams
and the displaced interior; no two-credit additive estimate is used.
"""
from assemble import replace,raw
from pathprobe import prefix
import sys

def make():
    s=prefix('v14')
    s=replace(s,'struct Pending {\n    Move m;\n    int from;\n};',r'''struct Pending {
    Move m;
    int from;
    int alternative;
};
int cascade;
long long states,alternates,trials,successes,attempts,divergent,productive;
int redirected[maxNodes];''')
    s=replace(s,'    Pending live[4*maxNodes];','''    Pending live[8*maxNodes];
    ++trials;
    redirected[0]=0;''')
    s=replace(s,'        const Node &node=tree[at];','        ++states;\n        const Node &node=tree[at];')
    s=replace(s,'        auto [m,from]=live[f];','        auto [m,from,alt]=live[f];')
    s=replace(s,'        tree[at+1]={cur,from,tree[from].depth+1,m.h,m};',r'''
        redirected[at+1]=redirected[from]||alt;
        if(alt)++divergent;
        int next=m.h;
        if(cascade&&!m.gap&&!alt){
            int middle=m.p+m.r-m.q;
            auto debt=[&](int pos){
                return tab[cur.a[pos]][cur.a[pos+1]].credit;
            };
            double fixed=m.rank-discount*debt(m.h);
            auto invite=[&](int z,double key){
                if(z==m.h||key<max(finish.rank,cutoff)-.35)return;
                ++alternates;
                Move secondary=m;secondary.h=z;secondary.rank=key;
                live[count++]={secondary,from,1};
            };
            double strongest=-INF;
            int pick=-1;
            for(int z:{m.p,middle,m.r}){
                if(z==m.h)continue;
                if(debt(z)>strongest)strongest=debt(z),pick=z;
            }
            if(cascade==1||cascade==2||cascade==6)
                invite(pick,fixed+discount*strongest+(cascade==2?.16:0.));
            if(cascade==3||cascade==4||cascade==5||cascade==6||cascade==7){
                int x=m.p+1;
                double bestLocal=-INF;
                for(int j=m.p+1;j<m.r;++j){
                    if(j==middle)continue;
                    double key=debt(j)+.09*globalSearch::gumbel[rnd(16384)];
                    if(key>bestLocal)bestLocal=key,x=j;
                }
                if(bestLocal>-INF/2){
                    double v=cascade==3?debt(x):cascade==4?.4*debt(x):min(.75f,debt(x));
                    if(cascade==7&&rnd(4)==0)next=x;
                    else invite(x,fixed+discount*v);
                }
            }
            if(cascade>=8){
                auto rank=[&](int z){
                    int x=cur.a[z],y=cur.a[z+1];
                    int slack=(x?hi[x]-z:n)+(y?z+1-lo[y]:n);
                    double plaus=min(1.,sqrt((slack+1.)/20.));
                    return debt(z)*plaus+(cascade==8?.18:.34)*globalSearch::gumbel[rnd(16384)];
                };
                double a=rank(next);
                for(int z:{m.p,middle,m.r}){
                    if(z==m.h)continue;
                    double v=rank(z);
                    if(v>a)next=z,a=v;
                }
            }
            if(next!=m.h)++attempts,redirected[at+1]=1;
        }
        tree[at+1]={cur,from,tree[from].depth+1,next,m};''')
    s=replace(s,'            return tree[tail].depth+1;',r'''
            ++successes;
            productive+=redirected[tail];
            return tree[tail].depth+1;''')
    return s+r'''
int main(int,char**argv){
    readInput();prepare();Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();chainPath::reverseOrder=true;chainPath::cover();
    using namespace defect;
    int width=schedule().bridgeWidth;
    lens::style=globalSearch::numArcs>.859*n*(n-1)&&chainPath::chains.size()>.55*n&&!width;
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(cascade=0;cascade<10;++cascade)if(mask>>cascade&1){
        cur=best=start;bestValue=start.value();seed=0x7c4ac4e511799e8dULL;
        states=alternates=trials=successes=attempts=divergent=productive=0;
        orbit(elapsed()+dur,width);
        Route q=best;q.measure();
        if(!rescue13::valid(best)||q.cost>budget||q.cost!=best.cost||q.quality!=best.quality||q.risk!=best.risk)return 3;
        cerr<<cascade<<" "<<trials<<" "<<states<<" "<<alternates<<" "<<divergent<<" "<<attempts
            <<" "<<successes<<" "<<productive<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
'''
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(make())
