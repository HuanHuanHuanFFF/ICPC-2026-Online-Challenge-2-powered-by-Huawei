// Min-cost adjacent block interchanges. For each left block the range of
// compatible right blocks is a prefix. Track the least O/p in every prefix:
// comparing against just the minimizer certifies whether ANY improvement exists.
int smithSweep(){
    int accepted=0,order[N];
    for(int i=1;i<n;++i){int j=1+rnd(i);if(i!=j)order[i]=order[j];order[j]=i;}
    for(int at=1;at<n;++at){
        int j=order[at],z=0;
        int slow[N],limit[N];
        int end=j;
        for(int i=j+1;i<=n;++i){
            int x=cur.a[i];
            if(lo[x]==i)break;
            if(!z||(sumLen[i]-sumLen[j])*(sumPrice[z]-sumPrice[j])
                 < (sumLen[z]-sumLen[j])*(sumPrice[i]-sumPrice[j]))z=i;
            slow[i]=z;
            limit[i]=min(i==j+1?n:limit[i-1],i-lo[x]);
            end=i;
        }
        ll bestDelta=0;
        int l=0,r=0;
        for(int i=j;i>=1&&end>j;--i){
            int x=cur.a[i];
            end=min(end,j+hi[x]-i);
            for(int y:succ[x])if(pos[y]>j)end=min(end,pos[y]-1);
            while(end>j&&limit[end]<j-i+1)--end;
            if(end==j)break;
            int b=slow[end];
            ll dc=(sumLen[b]-sumLen[j])*(sumPrice[j]-sumPrice[i-1])
                 -(sumPrice[b]-sumPrice[j])*(sumLen[j]-sumLen[i-1]);
            if(dc<bestDelta)l=i,r=b,bestDelta=dc;
        }
        if(l){
            if(!exchangeBlocks(l,j,j+1,r,0.,0,true))abort();
            ++accepted;
        }
    }
    return accepted;
}
void drop(double until){
    cur=cheapest;refresh(1,n);
    while(elapsed()<until&&cheapest.cost>budget&&smithSweep()){}
}
