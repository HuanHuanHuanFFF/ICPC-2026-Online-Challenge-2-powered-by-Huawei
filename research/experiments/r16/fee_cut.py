"""V129 residual network + V131.2 controller. Maximize a lower bound on real inversion savings."""
from prepare import a,r,source,sha
out=r/'main'
old=source(129).read_text(encoding='utf8')
body=old[old.index('struct ClosureFlow {'):old.index('/** 对后继偏序求最小密度初始集')]
body=body.replace('I capacity','ll capacity').replace('I c)','ll c)').replace('I send','ll send').replace('I amount','ll amount').replace('I f =','ll f =').replace('level + n + 2','level + sink + 1')
body=body.replace('I sent','ll sent')
base=source('131.2').read_text(encoding='utf8')
assert sha(source('131.2'))=='1d129bfb0076f15608bb0d2afda9e390c6c3f797f797c22e6824c9f76844ef8b'
code='\nnamespace Split {\n'+body+r'''
} net;
// 给整段指定二元前后秩，块内和同侧保序。只对顺序费用给出保守保证。
// i 在 j 前且 w=O_i P_j-O_j P_i。z 为前组标记。
// w>0 时反转节省至少 w(z_j-z_i) 或 0，二者可任选其一。
// w<0 时图上的 j 到 i 弧恰好支付反转损失。对依赖附加硬容量。
bool project(const Route& base,Route& dest) {
    constexpr ll inf=1LL<<59;
    int width=min(n,48+pick(n)),lo=1+pick(n-width+1),hi=lo+width-1;
    int cuts[48],q=0;
    cuts[q++]=lo-1;
    int step=max(2,width/(13+pick(20)));
    for(int k=lo;k<hi && q<40;k+=step){
        float high=neg;int which=k;
        for(int j=k;j<min(k+step,hi);j++){
            float v=original[base.a[j]][base.a[j+1]]+.24f*gumbel();
            if(v>high)high=v,which=j;
        }
        cuts[q++]=which;
    }
    cuts[q]=hi;
    int o[48]{},p[48]{};
    ll bias[48]{};
    bitset<N> ancestors[48],member[48];
    net.sink=q+1;net.edges=0;
    fill(net.head,net.head+q+2,-1);
    int threshold=2+pick(4);
    double unit=min(1e12,(.008+.10*uniform01())/max(1.e-20,slope));
    for(int j=1;j<=q;j++){
        for(int k=cuts[j-1]+1;k<=cuts[j];k++){
            int x=base.a[k];o[j]+=O[x];p[j]+=P[x];
            ancestors[j]|=before[x];member[j].set(x);
        }
        for(int i=1;i<j;i++){
            if((ancestors[j]&member[i]).any()){net.add(j,i,inf);continue;}
            ll w=1LL*o[i]*p[j]-1LL*o[j]*p[i];
            if(w<0)net.add(j,i,-w);
            if(w>0 && pick(5)<threshold)bias[j]+=w,bias[i]-=w;
        }
        if(j>1){
            int k=cuts[j-1];
            ll cost=ll(unit*clamp(.55f-original[base.a[k]][base.a[k+1]],.08f,1.4f));
            net.add(j-1,j,cost);net.add(j,j-1,cost);
        }
    }
    ll certificate=0;
    for(int i=1;i<=q;i++){
        if(bias[i]>0)net.add(0,i,bias[i]),certificate+=bias[i];
        if(bias[i]<0)net.add(i,q+1,-bias[i]);
    }
    while(net.layers()){
        copy(net.head,net.head+q+2,net.work);
        certificate-=net.send(0,inf);
    }
    if(certificate<=0)return false;
    dest=base;int k=lo;
    for(int front=1;front>=0;front--)
        for(int i=1;i<=q;i++)if(int(net.level[i]>=0)==front)
            for(int j=cuts[i-1]+1;j<=cuts[i];j++)dest.a[k++]=base.a[j];
    dest.count();
#ifdef AUDIT_SPLIT
    if(k!=hi+1 || base.c-dest.c<certificate)abort();
#endif
    return base.c-dest.c>=certificate && legal(dest);
}
bool enter(double end) {
    Route z{},chosen{};
    double high=-1;
    for(int rep=0;rep<5 && seconds()<end;rep++)
        if(project(best,z) && z.value()>high)high=z.value(),chosen=z;
    if(high<0)return false;
#ifdef AUDIT_SPLIT
    fprintf(stderr,"P %lld %.12g\n",best.c-chosen.c,high-record);
#endif
    cur=chosen;keep(cur);
    return true;
}
}
'''
def sub(x,y):
    global base
    assert base.count(x)==1,x
    base=base.replace(x,y)
sub('void solve(double end) {',code+'\nvoid solve(double end) {')
sub('if(family && burst && (probe || pick(10)<(family==2?7:3))) {','''bool split=n>=32 && wide && burst && epoch%4==2 && Split::enter(end);
        if(!split && family && burst && (probe || pick(10)<(family==2?7:3))) {''')
sub('if(bond && z<32 && nd) {','''if(split && nd && z<40)h=cur.pos[changed[pick(nd)]];
            if(bond && z<32 && nd) {''')
sub('if(bond)loss[bond][partner]=original[bond][partner];','''if(bond)loss[bond][partner]=original[bond][partner];
#ifdef AUDIT_SPLIT
        if(split)fprintf(stderr,"R %.12g\\n",record);
#endif''')
for k,s in [('Split',base),('SplitControl',base.replace('cur=chosen;keep(cur);','volatile int charge=chosen.g; (void)charge;'))]:
    f=out/(k+'.cpp')
    f.write_text(s,encoding='utf8',newline='\n')
    print(k,len(f.read_bytes()),sha(f))
    assert len(f.read_bytes())<=65535
