"""Time-resolved controlled perturbations of the temporary edge objective."""
from lesstest import test
from assemble import replace,raw
import sys

def sweep(s):
    s=replace(s,'struct Lease {',r'''
int feedback;
long long drift[8],timePoints[8],occasions[8],rewards;
struct Lease {''')
    s=replace(s,'int choose(int l,int r) {',r'''
struct Offer {
    Arc *arc=nullptr;
    Arc saved;
    float bonus;
    void assign(int cut,float beta,bool global){
        arc=nullptr;
        int x=cur.a[cut],y=cur.a[cut+1];
        if(!x)return;
        const auto &options=goodNext[x];
        if(options.empty())return;
        float high=-1e10f;
        for(int rep=0;rep<9;++rep){
            int v;
            if(global||rep<3)v=pos[options[rnd(min(20,int(options.size())))]];
            else v=cut+1+rnd(81)-40;
            if(v<=0||v>n)continue;
            int z=cur.a[v];
            if(z==y||z==x||globalSearch::loss[x][z]>1e20)continue;
            if(lo[z]>cut+21 || hi[z]<cut-20)continue;
            float value=tab[x][z].value-tab[cur.a[v-1]][z].value
                    +.14f*float(globalSearch::gumbel[rnd(16384)])-.004f*abs(v-cut-1);
            if(value>high)high=value,arc=&tab[x][z];
        }
        if(arc){
            saved=*arc;
            bonus=beta*(.6f+.16f*rnd(7));
            ++rewards;
        }
    }
    void set(float strength){
        if(!arc)return;
        arc->value=saved.value+bonus*strength;
        arc->credit=max(0.f,saved.credit-bonus*strength);
    }
};
int choose(int l,int r) {''')
    s=replace(s,'''    Lease old[N];
    while(elapsed()<until){
        for(int j=0;j<=n;++j){''',r'''    Lease old[N];Offer tips[N];
    double control=1;
    while(elapsed()<until){
        double day=(elapsed()-begin)/(until-begin);
        int tick=min(7,int(8*day));
        for(int j=0;j<=n;++j){
            if(feedback>=4)tips[j].assign(j,feedback==4?.14f:feedback==5?.32f:.24f,feedback==6);''')
    s=replace(s,'double strength=max(0.,1-1.6*i/period)*(1.2-t);',r'''double strength=max(0.,1-1.6*i/period)*(1.2-t)*control;
            if(feedback>=4)for(int j=0;j<=n;++j)tips[j].set(float(strength));
            if(feedback==2||feedback==7)temp*=sqrt(control);
            if(feedback==3)temp*=control,strength/=control;''')
    s=replace(s,'''        for(int j=0;j<=n;++j)old[j].set(0);''',r'''
        int movedArcs=0;
        for(int j=0;j<=n;++j){
            old[j].set(0);
            if(feedback>=4)tips[j].set(0);
            movedArcs+=owner[cur.a[j]]!=cur.a[j+1];
        }
        ++timePoints[tick];
        drift[tick]+=movedArcs;
        occasions[tick]+=n+1;
        if((feedback>0&&feedback<4)||feedback==7){
            double target=.67*exp(-3.2*day);
            double z=clamp(.14*log((3.+target*n)/(movedArcs+2.)),-.12,.12);
            control=clamp(control*exp(z),.48,1.65);
        }''')
    return s

def probe():
    s=sweep(test())
    s=replace(s,'for(int m=0;m<=8;++m)','for(int m=0;m<8;++m)')
    a=s.index('        factorT=m==2')
    b=s.index('        Route tested=best;',a)
    s=s[:a]+r'''        factorT=factorS=1;rewards=0;
        fill_n(drift,8,0);fill_n(timePoints,8,0);fill_n(occasions,8,0);
        feedback=m;
        double end=elapsed()+duration;
        tide(end,w);
'''+s[b:]
    a=s.index('        cerr<<m<<')
    b=s.index('        for(int i=1;i<=n;',a)
    return s[:a]+r'''        cerr<<m<<' '<<leases<<' '<<rewards;
        for(int j=0;j<8;++j)cerr<<' '<<drift[j]/double(max(1LL,occasions[j]));
        cerr<<'\n';
'''+s[b:]

if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8') as f:f.write(probe())
