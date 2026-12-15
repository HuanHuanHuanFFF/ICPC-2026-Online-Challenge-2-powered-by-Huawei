// For a structure-feasible stable split, every interval restriction is
// structure-feasible. Check *all* restrictions, including non-max-weight ones.
namespace part13 {
inline bool better(const Route &s,const Route &inc,bool costs){
    return costs ? s.cost<inc.cost : s.cost<=budget && s.value()>inc.value();
}
Route crop(const Route &s,int l,int r,const bitset<N> &take,bool costs){
    const auto &p=s.a;
    Route z=s;
    int left=0,right=0;
    // Each non-trivial crop has a representative starting in 0 and ending in 1.
    for(int a=l;a<r;++a)if(!take[a]){
        int last[2]{p[a-1],0};
        ll u=0,v=0,dc=0;
        int g=0,e=0;
        auto add=[&](int x,int y,int k){
            Edge b=edge[x][y];g+=b.gain*k;e+=b.risk*k;
        };
        for(int b=a;b<=r;++b){
            int x=p[b];
            add(p[b-1],x,-1);
            if(!take[b]){
                if(last[1])add(last[1],x,1);
                last[1]=x;
                u+=len[x];v+=price[x];
                continue;
            }
            dc+=len[x]*v-price[x]*u;
            add(last[0],x,1);
            last[0]=x;
            ll nc=s.cost+dc;
            if(costs){
                if(nc<z.cost)z.cost=nc,left=a,right=b;
            }else if(nc<=budget){
                Edge mid=edge[x][p[a]],out=edge[last[1]][p[b+1]],old=edge[x][p[b+1]];
                int q=s.quality+g+mid.gain+out.gain-old.gain;
                int risk=s.risk+e+mid.risk+out.risk-old.risk;
                if(q<=0)continue;
                if(z.quality>0 && (q-z.quality)/double(z.quality)
                     -2e-6*(risk-z.risk)-(nc-z.cost)/double(budget)<-1e-13)continue;
                if(log(double(q))-2e-6*risk-nc/double(budget)>z.value()+1e-13){
                    left=a;right=b;z.cost=nc;z.quality=q;z.risk=risk;
                }
            }
        }
    }
    if(left){
        int t=left;
        for(int k:{1,0})for(int i=left;i<=right;++i)if(take[i]==k)z.a[t++]=s.a[i];
        z.measure();
    }
    return z;
}
}
