"""In the hot phase heat the two components of the cost separately.
When a task is priced by its isotonic projection, the discarded slope
is positive lag pressure along the DAG. Reference coefficients stay exact."""
from assemble import replace,raw
from pathprobe import prefix
from concert import probe
import sys

def edit(s):
    s=replace(s,'namespace twin {',r'''
namespace twin {
int mode,draws,spins,both;
double relax[N],balance[N];
double tension=0,globalBeta=1;
double potential;
void decompose(){
    struct Link {int a,b;double flux;};
    vector<Link> net;
    double mass[N],t[N];
    for(int i=1;i<=n;++i){
        mass[i]=len[i]+5.*price[i];
        t[i]=len[i]/mass[i];
        for(int j:succ[i])net.push_back({i,j,0.});
    }
    for(int it=0;it<128;++it){
        double diff=0.;
        for(auto &[x,y,f]:net){
            double d=max(-f,(t[x]-t[y])/(1./mass[x]+1./mass[y]));
            f+=d;
            t[x]-=d/mass[x];t[y]+=d/mass[y];
            diff=max(diff,abs(d));
        }
        if(diff<1.e-5)break;
    }
    for(int i=1;i<=n;++i)balance[i]=(len[i]-t[i]*mass[i])*.2;
    potential=0;
    for(auto &[x,y,f]:net)potential+=f;
}
inline void updateFlux(int l,int r){
    if(!mode||mode>=6)return;
    for(int i=l;i<=r;++i)relax[i]=relax[i-1]+balance[cur.a[i]];
}''')
    s=replace(s,'            float z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*cost+gumbel();',
               '''            double correction=0;
            if(tension!=0.){
                ll m=sumLen[end]-sumLen[split]+5*(sumPrice[end]-sumPrice[split]);
                correction=(relax[split]-relax[t])*m-(o+5*h)*(relax[end]-relax[split]);
                if(!left)correction=-correction;
            }
            float z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-beta*(globalBeta*cost+tension*correction)+gumbel();''')
    s=replace(s,'    int A=half<true>(t,r,cap,first);','    ++draws;\n    int A=half<true>(t,r,cap,first);')
    s=replace(s,'    refresh(l+1,h);\n    ++hits;',r'''    refresh(l+1,h);
    updateFlux(l+1,h);
    ++hits;++spins;both+=ai&&bi;''')
    s=replace(s,'    bool combine=chainPath::chains.size()>.15*n;',r'''    bool combine=chainPath::chains.size()>.15*n;
    if(mode>0&&mode<=5)decompose();
    updateFlux(1,n);''')
    s=replace(s,'        temperature=float(12.5*exp(-1.9*t+offset));',r'''        temperature=float(12.5*exp(-1.9*t+offset));
        double hot=clamp(1.65-2.45*t,0.,1.);
        tension=hot*(mode==1?-1.:mode==2?1.5:mode==3?4.:mode==4?-2.5:mode==5?-1.:0.);
        globalBeta=1.+hot*(mode==5?1.:mode==6?1.4:mode==7?-.8:mode==8?3.:mode==9?-.5:0.);
        if(mode>=10)globalBeta=exp(hot*(mode==10?1.4:-1.4));''')
    s=replace(s,'                defect::descend(h,3+int(8*t),radius,discount,.03+.14*heat,heat,0);',
               '''                defect::unitCost=globalBeta/(budget*edgeScale);
                defect::descend(h,3+int(8*t),radius,discount,.03+.14*heat,heat,0);''')
    loc=s.rindex('            }\n        }\n    }\n}\n}')
    s=s[:loc]+'''            }
            updateFlux(1,n);
'''+s[loc+len('            }\n'):]
    return s

def build():
    f=probe()
    f=f[f.index('int main(int,char**argv)'):]
    f=replace(f,'    for(int i=0;i<=4096;++i)lookup[i]=log1p(exp(-i/256.));','')
    f=replace(f,'    int skip=start.a[1]%8;', '    int skip=start.a[1]%12;')
    f=replace(f,'string data[8];Route ans[8];','string data[12];Route ans[12];')
    f=f.replace('it<8','it<12').replace('(it+skip)%8','(it+skip)%12').replace('i<8;++i)if(mask','i<12;++i)if(mask')
    return edit(prefix('v17'))+f
if __name__=='__main__':
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(build())
