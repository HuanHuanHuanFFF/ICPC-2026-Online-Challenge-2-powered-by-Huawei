// Solve a bounded epsilon auction on actual currently occupied ports.
// Introduce a zero-gain incumbent option and warm intervention rent;
// the restricted optimal matching is allowed to be a disconnected cover.
// Never assign it to 'cur'. Give its nonincumbent buyers a short lease.
struct Bids {
    struct Option {int j; float score;};
    struct Buyer {Arc *at;Arc saved;float pay;};
    Buyer buy[N];
    int b=0;
    void set(double f) {
        for(int k=0;k<b;++k) {
            Buyer &u=buy[k];
            u.at->value=u.saved.value+f*u.pay;
            u.at->credit=max(0.,u.saved.credit-f*u.pay);
        }
    }
    void price(int l,int r,Lease *original) {
        static Option opt[N][25];
        b=0;
        int deg[N],match[N],queue[N],q=0;
        float toll[N];
        auto &a=cur.a;
        for(int i=l;i<=r;++i){
            int x=a[i];
            float base=original[i].saved.credit;
            deg[i]=1;match[i]=-1;toll[i]=0;queue[q++]=i;
            opt[i][0]={i,0};
            const auto &next=goodNext[x];
            for(int h=0;h<min(40,(int)next.size())&&deg[i]<=24;++h){
                int y=next[h],j=pos[y]-1;
                if(j<l||j>r||i==j||i==j+1)continue;
                ll d=sumLen[j]-sumLen[i],e=sumPrice[j]-sumPrice[i];
                double u=unitCost*(d*::price[x]-e*len[x]);
                double v=unitCost*(len[y]*e-::price[y]*d);
                if(i<j){
                    if(hi[x]<j)u+=.7;
                    else for(int z:succ[x])if(pos[z]<=j){u+=.7;break;}
                    if(lo[y]>i+1)v+=.7;
                    else for(int z:pred[y])if(pos[z]>i){v+=.7;break;}
                }else{
                    if(lo[x]>j+1)u+=.7;
                    else for(int z:pred[x])if(pos[z]>j){u+=.7;break;}
                    if(hi[y]<i)v+=.7;
                    else for(int z:succ[y])if(pos[z]<=i){v+=.7;break;}
                }
                double cost=.50*clamp(min(u,v),-.8,1.5)+.0027*abs(i-j);
                double w=base-tab[x][y].credit-cost+.33+.09*globalSearch::gumbel[rnd(16384)];
                if(w>-.8)opt[i][deg[i]++]={j,float(w)};
            }
        }
        for(int count=0;q&&count<15*(r-l+1);++count){
            int i=queue[--q],bestj=-1;
            float top=-1e8f,second=top;
            for(int k=0;k<deg[i];++k){
                auto [j,w]=opt[i][k];
                float v=w-toll[j];
                if(v>top)second=top,top=v,bestj=j;
                else if(v>second)second=v;
            }
            toll[bestj]+=min(2.f,top-second)+.055f;
            if(match[bestj]>=0)queue[q++]=match[bestj];
            match[bestj]=i;
        }
        if(marketMode<=2)for(int i=l;i<=r;++i)
            original[i].rent*=match[i]>=0&&match[i]!=i?1.62:.38;
        if(marketMode==1)return;
        for(int j=l;j<=r;++j){
            int i=match[j];
            if(i<0||i==j)continue;
            Arc &z=tab[a[i]][a[j+1]];
            buy[b++]={&z,z,marketMode==4?.43f:.20f};
        }
    }
};
