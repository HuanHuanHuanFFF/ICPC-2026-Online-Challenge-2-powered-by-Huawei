// T65. Penalize the minimal illegal subchains of an assignment.
// Every cut is independent of any future permutation.
L bestAsg[N][N],initialBound,pricedBound,offset0;
int rounds,violated;
inline int witness(int i,const State &s){
    int l=L0[i],h=R0[i],size=len[i],u=i;
    Bits before=pre[i],after=post[i],seen;seen.set(i);
    for(int j=1;j<=k&&u<k;j++){
        int y=s.row[u]+1;
        if(y==i||before[y])return j;
        l=max(l,L0[y]-size);h=min(h,R0[y]-size);
        if(l>h)return j;
        seen.set(y);before|=pre[y];after|=post[y];
        before&=~seen;after&=~seen;
        if((before&after).any())return j;
        size+=len[y];u=y;
    }
    return k+1;
}
void strengthen(int mode){
    L offset=0;pricedBound=initialBound=-FORB;rounds=violated=0;
    offset0=0;
    if(mode<3)return;
    L first=mode==3?2500000000LL:mode==4?6000000000LL:mode==5?900000000LL:3500000000LL;
    int steps=mode==6?128:36;
    for(int step=0;step<steps;step++){
        State s;for(int i=0;i<k;i++)if(!s.reprice(i))return;
        s.evaluate(false);rounds++;
        int r[N];r[k]=k+1;bool legal=true;
        for(int i=0;i<k;i++){
            r[i]=witness(i,s);
            if(r[i]<=k)legal=false;
        }
        if(!step)initialBound=s.objective;
        if(s.objective-offset>pricedBound||legal){
            pricedBound=s.objective-offset;offset0=offset;
            for(int i=0;i<k;i++)copy_n(cost[i],k,bestAsg[i]);
        }
        if(legal)break;
        for(int i=0;i<k;i++){
            int size=r[i],y=s.row[i]+1;
            if(size>k||r[y]<size)continue;
            int p=i;bool ok=true;
            for(int j=0;j<size;j++){
                if(p<i)ok=false;
                p=s.row[p]+1;
            }
            if(p==i&&!ok)continue; // one representative per circuit
            L lambda=llround(first/sqrt((1.+.12*step)*max(size-1,1)));
            offset+=lambda*(size-1);
            violated++;
            p=i;
            for(int j=0;j<size;j++){
                int q=s.row[p];cost[p][q]+=lambda;p=q+1;
            }
        }
    }
    if(rounds)for(int i=0;i<k;i++)copy_n(bestAsg[i],k,cost[i]);
}
