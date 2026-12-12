// Two legal walks can switch lanes exactly when their prefix ideals agree.
// The cumulative output is then common, but the terminal identity matters.
// Each DP state stores a whole segment between successive common ideals.
long long joins,released,saved,harvested;
double yield;
bool splice(Route &s,const Route &candidate){
    ++joins;
    int where[N],end[N];
    unsigned char prev[N][2];
    const Route *lanes[2]={&s,&candidate};
    for(int i=1;i<=n;++i)where[s.a[i]]=i;
    int far=0,count=0,last=0;
    double dp[2]={},newdp[2],slope=1./max(1,s.quality);
    ll acc=0;
    auto val=[&](int x,int y){
        Edge f=edge[x][y];
        return f.gain*slope-f.risk*2e-6;
    };
    for(int i=1;i<=n;++i){
        far=max(far,where[candidate.a[i]]);
        if(i<far)continue;
        if(last+1==i){
            ++last;
            if(!count||s.a[i-1]==candidate.a[i-1])continue;
        }
        int from=(last==i?i-1:last);
        int l=from+1;
        if(i>l)++released;
        for(int t=0;t<2;++t){
            const auto &a=lanes[t]->a;
            double v0=dp[0]+val(s.a[from],a[l]);
            double v1=dp[1]+val(candidate.a[from],a[l]);
            prev[count][t]=v1>v0;
            double score=max(v0,v1);
            ll cost=0;
            acc=len[a[l]];
            for(int j=l+1;j<=i;++j){
                int x=a[j];cost+=acc*price[x];acc+=len[x];
                score+=val(a[j-1],x);
            }
            newdp[t]=score-cost/double(budget);
        }
        dp[0]=newdp[0];dp[1]=newdp[1];end[count++]=last=i;
    }
    if(!count)return false;
    Route r=s;
    int t=dp[1]>dp[0];
    for(int j=count-1;j>=0;--j){
        if(t){
            int l=j?end[j-1]+1:1;
            copy(candidate.a.begin()+l,candidate.a.begin()+end[j]+1,r.a.begin()+l);
        }
        t=prev[j][t];
    }
    r.measure();
#ifdef HARVEST_TEST
    assert(rescue13::valid(r));
#endif
    if(r.cost>budget||r.value()<=s.value()+1e-12)return false;
    if(r.value()>max(s.value(),candidate.value())+1e-12)++saved;
    if(r.value()>bestValue+1e-12){
        ++harvested;
        yield+=(r.value()-bestValue)/edgeScale;
    }
    record(r);
    s=r;
    return true;
}
