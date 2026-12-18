"""Compact salvage kernel. Reuses the earlier full experiment insertion sites."""
from pair_release import *
import salvage

def integrate(s,mode):
    if mode not in (1,2,3):raise ValueError(mode)
    s=salvage.integrate(s)
    head=s.index('// Only rotations and separated')
    end=s.index('struct Repair {',head)
    h=s[head:end]
    keep=h[h.index(' int g=cur.g+q.dx.g'):h.index(' if constexpr(verify){\n  if(nearFilter)')]
    keep=one(keep,'++raised;','')
    keep=one(keep,' if constexpr(verify){if(!pass)abort();}','')
    compact=r'''namespace Salvage {
Plan choice;
double gate,goal;
int maxRisk;
bool any;
void init(){
 for(int i=0;i<=n;i++)for(int j=0;j<=n;j++)maxRisk=max(maxRisk,E[i][j].e);
}
void start(double origin){goal=ORIGIN_LIMIT;any=false;}
inline void prepare(){
 gate=cur.g?cur.g*(goal-cur.value())-abs(price-cur.g)*.000008*maxRisk-5.:-1.e100;
}
[[gnu::noinline]]void collect(int a,int b,int c,int d){
 Move q{a,b,c,d};q.eval();
'''+keep+''' }
inline void offer(int a,int b,int c,int d,ll fee,int raw,double coeff){
 if(raw-fee*coeff>gate)collect(a,b,c,d);
}
void finish(Plan& keep,double& peak,int& changed,int& lo,int& hi){
 if(!any||goal<=peak)return;
 if(goal>bestVal){best=choice;bestVal=goal;}
 UPDATE_CHAIN
}
}
'''
    compact=one(compact,'ORIGIN_LIMIT','origin' if mode==3 else 'bestVal')
    compact=one(compact,'UPDATE_CHAIN','peak=goal;keep=choice;changed=max(1,changed);lo=0;hi=n;' if mode!=1 else '')
    return s[:head]+compact+s[end:]
def production(mode):
    p=parent_release()
    data=integrate(p.full('V208').decode(),mode).encode()
    build=p.pack(data)
    if p.size(build)>65535:build=compact_spaces(build)
    return data,build
if __name__=='__main__':test(int(sys.argv[1]),len(sys.argv)>2,production,'collect')
