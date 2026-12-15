// Directed edge transmission between nearby trajectories. Job 0 closes
// the path. Since the predecessor at each head must be unique, all tails
// of a cycle of pred_A(succ_B(x)) must switch to B together.
long long visits,swappable,mixed,feasible,records;
double seconds,extra;
int mergePolicy;
inline void transmit(const Route &b){
    ++visits;
    Route a=best;
    int out[N],donor[N],predA[N],group[N]{};
    for(int i=0;i<=n;++i){
        out[a.a[i]]=a.a[i+1];
        predA[a.a[i+1]]=a.a[i];
        donor[b.a[i]]=b.a[i+1];
    }
    int k=0;
    for(int i=0;i<=n;++i)if(!group[i]&&out[i]!=donor[i]){
        ++k;
        for(int x=i;!group[x];x=predA[donor[x]])group[x]=k;
    }
    if(k<2)return;
    ++swappable;
    Route q;
    int flag[N]{};
    int checked[N]{},stamp=0;
    auto evaluate=[&]{
        ++mixed;
        int x=0;
        ++stamp;
        for(int t=1;t<=n;++t){
            x=flag[group[x]]?donor[x]:out[x];
            if(!x||lo[x]>t||hi[x]<t)return;
            for(int y:pred[x])if(checked[y]!=stamp)return;
            checked[x]=stamp;
            q.a[t]=x;
        }
        ++feasible;
        q.measure();
        if(q.cost<=budget && q.value()>bestValue){
            ++records;
            extra+=q.value()-bestValue;
            record(q);
        }
    };
    if(k<=5){
        for(int m=1;m<(1<<k)-1;++m){
            for(int g=1;g<=k;++g)flag[g]=m>>(g-1)&1;
            evaluate();
        }
    }else{
        for(int i=0;i<8;++i){
            int j=1+rnd(k);
            fill_n(flag+1,k,i&1);
            flag[j]^=1;
            evaluate();
        }
    }
}
