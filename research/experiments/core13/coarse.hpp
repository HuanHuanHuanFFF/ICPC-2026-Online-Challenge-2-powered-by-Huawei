// Contract all non-selected arcs for one series of ejections. An active
// seam is stored by its tail task, not its current rank. This set of tails
// is invariant under every move whose three cuts belong to it.
int coarseMode,markAt[N],markTime;
int pool[N],pooled;
long long stepsC,activeC,totalC;
void coarsen(){
    ++markTime;
    pooled=0;
    int k=coarseMode==1?2:coarseMode==2?3:coarseMode==3?5:coarseMode==4?8:
         coarseMode==5?2:coarseMode==6?3:coarseMode==7?4:coarseMode==9?2:2+rnd(4);
    auto &a=cur.a;
    auto activate=[&](int j){
        int x=a[j];
        if(markAt[x]!=markTime)pool[pooled++]=x,markAt[x]=markTime;
    };
    for(int i=-rnd(k);i<=n;i+=k){
        int l=max(i,0),r=min(i+k-1,n);
        int pick=l+rnd(r-l+1);
        if(coarseMode>=5){
            double top=-INF;
            for(int q=l;q<=r;++q){
                double v=tab[a[q]][a[q+1]].credit+.27*globalSearch::gumbel[rnd(16384)];
                if(v>top)pick=q,top=v;
            }
        }
        activate(pick);
    }
    if(coarseMode>=9){
        int count=pooled;
        for(int i=0;i<count;++i){
            int x=pool[i];
            if(goodNext[x].empty()||rnd(4))continue;
            int z=goodNext[x][rnd(min(9,int(goodNext[x].size())))];
            activate(pos[z]-1);
        }
    }
}
template<class Visit>
inline void sparseCuts(int h,int radius,Visit &take){
    int c[2*18+1],middle=18;
    int d=radius<0?5:radius<=11?8:radius<=22?12:18;
    int low=middle,high=middle;
    auto &a=cur.a;
    c[middle]=h;
    for(int i=h+1;i<=n&&high<middle+d;++i)if(markAt[a[i]]==markTime)c[++high]=i;
    for(int i=h-1;i>=0&&low>middle-d;--i)if(markAt[a[i]]==markTime)c[--low]=i;
    for(int i=low;i<middle;++i){
        for(int j=i+1;j<middle;++j)take.template trial<true>(c[i],c[j],h);
        for(int j=middle+1;j<=high;++j)take.template trial<true>(c[i],h,c[j]);
    }
    for(int i=middle+1;i<=high;++i)
        for(int j=i+1;j<=high;++j)take.template trial<true>(h,c[i],c[j]);
    ++stepsC;activeC+=high-low+1;
}
int coarseRoot(){
    int h=pool[rnd(pooled)];
    auto pressure=[](int x){return tab[x][cur.a[pos[x]+1]].credit;};
    for(int j=rnd(6);j;--j){
        int x=pool[rnd(pooled)];
        if(pressure(x)>pressure(h))h=x;
    }
    return pos[h];
}
