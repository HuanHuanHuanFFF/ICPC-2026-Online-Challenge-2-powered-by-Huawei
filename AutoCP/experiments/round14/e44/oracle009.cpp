#define main submission
#include "marked009.cpp"
#undef main
mt19937 gen(88271);
double brute;
int calls;
void check_route(int pos,int last,int len, long long mask,double value,int dep[]) {
    if(pos==n){
        ++calls; brute=max(brute,value);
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
        Route other{};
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
        for(int j=0;j<=n;j++)for(int i=0;i<=n;i++)original[j][i]=gen()%1000*.001;
        Ideal::blend(1e8);
        if(Ideal::m<2)continue;
        if(Ideal::expired || !Ideal::state[0].size)abort();
        int dep[N]={};
        int locate[N]={};
        for(int i=0;i<Ideal::m;i++){
            auto &v=Ideal::b[i];
            for(int j=0;j<v.len;j++)locate[old.a[v.start+j]]=i;
            for(int j=0;j<v.len;j++)for(int y:in[old.a[v.start+j]])
                if(locate[y]!=i)dep[i]|=1<<locate[y];
        }
        for(int i=0;i<Ideal::m;i++)for(int j=0;j<i;j++){
            int y=Ideal::b[i].x,x=Ideal::b[j].x;
            int mid=0;
            for(int k=0;k<Ideal::m;k++){
                int p=cur.pos[Ideal::b[k].x];
                mid+=cur.pos[x]<p && p<cur.pos[y];
            }
            int a=Ideal::released1,b=Ideal::released2;
            if(i!=a && i!=b && j!=a && j!=b && cur.pos[x]<cur.pos[y])dep[i]|=1<<j;
        }
        brute=-1e100;
        check_route(0,0,0,0,0,dep);
        double v=-1e100;auto &z=Ideal::state[0];
        for(int i=0;i<z.size;i++)v=max(v,z.opt[i].val);
        if(abs(v-brute)>1e-5 || !legal(best))abort();
        valid++;wins+=record>start;
    }
    printf("ok %d, leaves %d, improved %d\n",valid,calls,wins);
}
