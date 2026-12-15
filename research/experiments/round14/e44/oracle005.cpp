#define main submission
#include "../../../solvers/CF2291A-EvoX-Relay44-Astra-V49.cpp"
#undef main
mt19937 gen(88271);
double brute,second;
int calls;
void check_route(int pos,int last,int len, long long mask,double value,int dep[]) {
    if(pos==n){
        ++calls; if(value>brute){second=brute;brute=value;}else second=max(second,value);
        return;
    }
    for(int j=0;j<Ideal::m;j++)if(!(mask>>j&1) && !(dep[j]&~mask)){
        auto v=Ideal::b[j];
        if(v.lo<=pos && pos<=v.hi){
            auto gain=S[last][v.x]-Ideal::rho*R[last][v.x]-Ideal::mu*len*v.p;
            check_route(pos+v.len,v.y,len+v.o,mask|(1LL<<j),value+gain,dep);
        }
    }
}
int main(){
    n=9;Q=400000;B=100000000000;
    int valid=0,wins=0;
    for(int it=0;it<2000;it++){
        for(int i=1;i<=n;i++){
            in[i].clear();out[i].clear();O[i]=gen()%50001;P[i]=gen()%10000+1;L[i]=1;H[i]=n;
            for(int j=1;j<=n;j++) S[i][j]=gen()%100001,R[i][j]=gen()%1001;
        }
        Route &other=Ideal::sibling;
        for(Route* r:{&best,&cur,&other}){
            iota(r->a+1,r->a+n+1,1);shuffle(r->a+1,r->a+n+1,gen);r->count();
        }
        if(cur.value()>best.value())swap(best,cur);
        if(other.value()>best.value())swap(best,other);
        record=best.value();
        for(int i=1;i<=n;i++)if(gen()%2==0){
            L[i]=min({best.pos[i],cur.pos[i],other.pos[i]});
            H[i]=max({best.pos[i],cur.pos[i],other.pos[i]});
        }
        for(int i=1;i<=n;i++) for(int j=1;j<=n;j++)if(best.pos[i]<best.pos[j] && cur.pos[i]<cur.pos[j] && other.pos[i]<other.pos[j] && gen()%3==0)out[i].push_back(j),in[j].push_back(i);
        Route old=best;double start=record;
        scale=1e10;
        Ideal::runner.a[1]=0;
        Ideal::blend(1e8,true);
        if(Ideal::m<2)continue;
        if(Ideal::expired || !Ideal::state[0].size)abort();
        int dep[N]={};
        for(int i=0;i<Ideal::m;i++)for(int j=0;j<i;j++){
            int y=Ideal::b[i].x,x=Ideal::b[j].x;
            if(cur.pos[x]<cur.pos[y] && other.pos[x]<other.pos[y])dep[i]|=1<<j;
        }
        second=brute=-1e100;
        check_route(0,0,0,0,0,dep);
        double v=-1e100;auto &z=Ideal::state[0];
        for(int i=0;i<z.size;i++)v=max(v,z.opt[i].val);
        if(abs(v-brute)>1e-5 || !legal(best))abort();
        if(second>-1e90) {
            auto &r=Ideal::runner;
            if(!r.a[1] || !legal(r))abort();
            int k=1,last=0;
            double v=0;
            while(k<=n) {
                int j=0;
                while(j<Ideal::m && Ideal::b[j].x!=r.a[k])j++;
                if(j>=Ideal::m)abort();
                auto &b=Ideal::b[j];
                v+=S[last][b.x]-Ideal::rho*R[last][b.x]-Ideal::mu*r.u[k-1]*b.p;
                last=b.y;k+=b.len;
            }
            if(abs(v-second)>1e-5)abort();
        }
        valid++;wins+=record>start;
    }
    printf("ok %d, leaves %d, improved %d\n",valid,calls,wins);
}
