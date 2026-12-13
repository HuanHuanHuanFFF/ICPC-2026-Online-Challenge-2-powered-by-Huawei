namespace inspect {
constexpr int M=66;
int seen[M][M][M],roundId;
ll candidates,visited,accepted,geometry;
struct Audit {
    int h;
    auto line(int u,int v,bool test){
        if(test)abort();
        return [=,this](int t){
            int p=min({u,v,t}),r=max({u,v,t}),q=u+v+t-p-r;
            if(h!=p&&h!=q&&h!=r)abort();
            if(u==p?v!=q:u==q?v!=r:v!=p)abort();
            if(p<0||p>=q||q>=r||r>n||seen[p][q][r]==roundId)abort();
            seen[p][q][r]=roundId;
            ll l=sumLen[v]-sumLen[u],m=sumPrice[v]-sumPrice[u];
            ll dc=m*sumLen[t]-l*sumPrice[t]+l*sumPrice[u]-m*sumLen[u];
            ll direct=(sumLen[r]-sumLen[q])*(sumPrice[q]-sumPrice[p])
                     -(sumLen[q]-sumLen[p])*(sumPrice[r]-sumPrice[q]);
            if(dc!=direct)abort();
            ++geometry;
        };
    }
};
bool brute(int p,int q,int r) {
    // Check every position and every edge after an independent index map.
    auto place=[=](int x){
        return p<x&&x<=q?x+r-q:q<x&&x<=r?x-q+p:x;
    };
    for(int i=1;i<=n;++i){
        int x=cur.a[i],j=place(i);
        if(j<lo[x]||j>hi[x])return false;
        for(int y:succ[x])if(place(pos[y])<=j)return false;
    }
    return true;
}
void go() {
    for(int rep=0;rep<260;++rep){
        memset(defect::hintOutside,0,sizeof(defect::hintOutside));
        n=7+rnd(58);
        cur={};
        unrestricted=!(rep%4);
        for(int i=1;i<=n;++i){
            succ[i].clear();pred[i].clear();
            cur.a[i]=i;
            swap(cur.a[1+rnd(i)],cur.a[i]);
            len[i]=rnd(50001);price[i]=1+rnd(10000);
        }
        refresh(1,n);
        for(int i=1;i<=n;++i) {
            int x=cur.a[i];
            lo[x]=unrestricted?1:1+rnd(i);
            hi[x]=unrestricted?n:i+rnd(n-i+1);
            for(int j=1;j<i;++j)if(rnd(30)<rep%6){
                int y=cur.a[j];succ[y].push_back(x);pred[x].push_back(y);
            }
        }
        for(int h=0;h<=n;++h){
            int radius=rnd(2)?1+rnd(18):-1-rnd(5);
            ++roundId;
            Audit v{h};defect::neighbors(h,radius,v);
            int expected=0,actual=0;
            for(int p=0;p<h+1;++p)for(int q=p+1;q<n;++q)for(int r=q+1;r<=n;++r){
                if(p!=h&&q!=h&&r!=h)continue;
                int d=q-p,k=r-q;
                bool near=radius>0?max(d,k)<=radius:min(d,k)<=-radius;
                bool good=near&&brute(p,q,r),got=seen[p][q][r]==roundId;
                if(good!=got){cerr<<"wrong "<<rep<<' '<<h<<' '<<radius<<' '<<p<<' '<<q<<' '<<r<<'\n';abort();}
                ++visited;candidates+=near;accepted+=good;
            }
        }
    }
    if(geometry!=accepted)abort();
    cerr<<roundId<<" anchors "<<visited<<" triples "<<candidates<<" in range "<<accepted<<" valid\n";
}
}
int main(){inspect::go();}
