namespace Close {
int mode=0;
double top,limit0,value0,scale0;
bool enabled,improved;
Plan pocket;
Move choice;
long long calls,checks,copies,updates,used;
inline void start(double orig,double T,double progress){
    enabled=mode!=0;
    if(!enabled)return;
    top=-1.e60;
    if(mode==1)top=bestVal;
    if(mode==2)top=orig;
    if(mode==4)top=orig-1.4*T/price;
    if(mode==5&&progress<.48)top=bestVal;
}
bool available;
inline void stage(){
    if(!enabled)return;
    ++calls;improved=false;
    value0=cur.value();scale0=.008*abs(price-cur.g)+5.;
    limit0=cur.g>0?(top-value0)*cur.g-scale0:-1.e60;
}
inline void note(double raw,int a,int b,int c,int d){
    if(!enabled||raw<=limit0)return;
    ++checks;
    Move q{a,b,c,d,0,{}};q.eval();
    auto nxt=cur.g+q.dx.g;
    double val=(nxt==0&&n>1?-60.:log((double)max(1,nxt)))-(cur.c+q.dc)*invB-.000002*(cur.e+q.dx.e);
    if(val>top){
        choice=q;improved=true;top=val;
        limit0=cur.g>0?(top-value0)*cur.g-scale0:-1.e60;
    }
}
inline void remember(){
    if(!enabled||!improved)return;
    ++copies;
    auto q=choice;pocket=cur;
    int *p=pocket.a+q.a+1;
    for(int j=q.c+1;j<=q.d;j++)*p++=cur.a[j];
    for(int j=q.b+1;j<=q.c;j++)*p++=cur.a[j];
    for(int j=q.a+1;j<=q.b;j++)*p++=cur.a[j];
    pocket.g+=q.dx.g;pocket.e+=q.dx.e;pocket.c+=q.dc;
    available=true;
#ifdef SHADOW_LOG
    Plan cmp=pocket;cmp.assess();
    assert(cmp.g==pocket.g&&cmp.e==pocket.e&&cmp.c==pocket.c&&cmp.c<=B&&abs(cmp.value()-top)<1.e-12);
    bool seen[N]={};
    for(int i=1;i<=n;i++){
        int x=pocket.a[i];
        assert(x>=1&&x<=n&&!seen[x]&&V[x].l<=i&&V[x].r>=i);seen[x]=true;
        for(int y:V[x].pre)assert(seen[y]);
    }
#endif
}
#ifdef SHADOW_LOG
struct Counts{
    long long chains,found,better,real,record,same,miss;
    double amount,activity,newrec,terminal;
} profiles[4];
double bestShadow=-1.e60;
void trace(double f,double kbest,double orig,double T){
    auto &r=profiles[min(3,int(4*f))];
    ++r.chains;
    if(!available)return;
    ++r.found;bestShadow=max(bestShadow,top);
    if(top>bestVal+1.e-13){r.record++;r.newrec+=(top-bestVal)*price/edgeScale;}
    if(top<=kbest+1.e-13)return;
    ++r.better;
    if(top==orig)++r.same;
    if(top>orig+1.e-13)++r.real;
    if(kbest<orig&&top>orig)++r.miss;
    auto soft=[&](double s){double q=(s-orig)*price/T;return (max(q,0.)+exp(min(0.,q)))*T/edgeScale;};
    r.activity+=soft(top)-soft(kbest);
    r.amount+=max(0.,top-max(kbest,orig))*price/edgeScale;
}
void done(){
    if(bestShadow>bestVal)profiles[3].terminal=100.*(exp(bestShadow)-exp(bestVal))/(Q+100000.*(n-1));
    FILE* f=fopen(getenv("OFF_SHADOW"),"wb");assert(f);
    fwrite(profiles,sizeof(Counts),4,f);
    long long log0[]={calls,checks,copies};fwrite(log0,8,3,f);
    if(fclose(f))abort();
}
#else
inline void finish(double &kbest,double orig,int &lo,int &hi,int &changed,Plan &keep){
    if(!available)return;
    if(top>bestVal){++updates;best=pocket;bestVal=top;}
    if(mode!=1&&top>kbest&&top!=orig){
        kbest=top;keep=pocket;lo=0;hi=n;changed=1;++used;
    }
}
#endif
}
