// C13. Prefix-truncated moves from A toward B. Exact combinatorial width bound for any parents.
// K=5: each cut has at most 252 sets and at most 1512 entering set/last labels.
namespace Corridor {
constexpr int K=5,M=1<<(2*K),Z=2*K+1,G=252,L=G*(K+1);
struct Group{int mask,output,head;};
struct Label{int id,link;double val;};
struct Engine{
    int left[N],right[N],wanted[N],start[N],next[N],slot[N];
    unsigned trace[N][L];
    Group groups[2][G];
    Label labels[2][L];
    int stamp[M],index[M];
    int maxWidth,activity,groupsVisited,labelsVisited;
    double optimum;
    template<int sign>void clip(const Plan&a,int k){
        int id[K],end[K],size=0;
        for(int rank=1;rank<=n;rank++){
            int t=sign==1?rank:n+1-rank;
            int x=a.a[t],q=sign==1?wanted[x]:n+1-wanted[x];
            if(q<=rank)continue;
            for(int j=size-1;j>=0;j--)if(end[j]<=rank){
                --size;id[j]=id[size];end[j]=end[size];
            }
            if(size==k){
                int j=0;
                for(int i=1;i<k;i++)if(end[i]<end[j])j=i;
                if(q<=end[j])continue;
                (sign==1?right:left)[id[j]]=t;
                --size;id[j]=id[size];end[j]=end[size];
            }
            id[size]=x;end[size++]=q;
            (sign==1?right:left)[x]=wanted[x];
        }
    }
    void intervals(const Plan&a,const Plan&b,int k){
        for(int i=1;i<=n;i++){left[a.a[i]]=right[a.a[i]]=i;wanted[b.a[i]]=i;}
        clip<1>(a,k);clip<-1>(a,k);
    }
    // The incumbent order must be feasible. B need only be a permutation.
    bool solve(const Plan&a,const Plan&b,int k,Plan&z,int cap=100000000){
        assert(k>=1&&k<=K&&a.g>0);
        intervals(a,b,k);
        double H=a.g,charge=H*invB,penalty=.000002*H;
        fill_n(start,n+1,0);fill_n(slot,n+1,-1);fill_n(stamp,1<<(2*k),0);
        for(int x=1;x<=n;x++){next[x]=start[left[x]];start[left[x]]=x;}
        int live[Z],count=0,size=1,enter[Z],pred[Z];
        groups[0][0]={0,0,0};labels[0][0]={0,-1,0.};
        maxWidth=activity=groupsVisited=labelsVisited=0;
        for(int t=1;t<=n;t++){
            auto *now=groups[1-(t&1)],*after=groups[t&1];
            auto *curr=labels[1-(t&1)],*later=labels[t&1];
            int due=0,mask=0,admit=0;
            for(int x=start[t];x;x=next[x]){
                assert(count<2*k+1);slot[x]=count;live[count++]=x;
            }
            for(int i=0;i<count;i++){
                int x=live[i];enter[i]=0;
                if(right[x]==t)due|=1<<i;
                else{enter[i]=mask+1;mask+=enter[i];}
                pred[i]=0;
                bool good=V[x].l<=t&&t<=V[x].r;
                for(int v:V[x].pre){
                    if(slot[v]>=0)pred[i]|=1<<slot[v];
                    else if(left[v]>t){good=false;break;}
                }
                if(good)admit|=1<<i;
            }
            int num=0,nlabels=0;
            for(int g=0;g<size;g++){
                const Group&state=now[g];
                int todo=due&~state.mask;
                if(todo&(todo-1))continue;
                int candidates=(todo?todo:~state.mask)&admit;
                int base=0;
                for(int w=state.mask;w;w&=w-1)base|=enter[__builtin_ctz(w)];
                for(int u=candidates;u;u&=u-1){
                    int j=__builtin_ctz(u),x=live[j];
                    if(pred[j]&~state.mask)continue;
                    int nm=base|enter[j],g2;
                    if(stamp[nm]==t)g2=index[nm];
                    else{
                        assert(num<G);
                        g2=num++;stamp[nm]=t;index[nm]=g2;
                        after[g2]={nm,state.output+V[x].o,-1};
                    }
                    auto&target=after[g2];
                    double value=-1.e100;int at=-1;
                    for(int h=state.head;h>=0;h=curr[h].link){
                        Edge e=E[curr[h].id][x];
                        double v=curr[h].val+e.g-penalty*e.e;
                        if(v>value)value=v,at=h;
                    }
                    value-=charge*(ll(state.output)*V[x].p);
                    assert(nlabels<L&&at>=0);
                    trace[t][nlabels]=(at<<9)|x;
                    later[nlabels]={x,target.head,value};target.head=nlabels++;
                }
            }
            assert(num&&nlabels);
            size=num;groupsVisited+=num;labelsVisited+=nlabels;
            if(labelsVisited>cap)return false;
            int nextCount=0;
            for(int i=0;i<count;i++){
                int x=live[i];
                if(due>>i&1)slot[x]=-1;
                else{slot[x]=nextCount;live[nextCount++]=x;}
            }
            count=nextCount;maxWidth=max(maxWidth,count);activity+=count;
        }
        assert(!count&&size==1&&!(maxWidth&1));
        int at=-1;optimum=-1.e100;
        auto&row=labels[n&1];
        for(int h=groups[n&1][0].head;h>=0;h=row[h].link)
            if(row[h].val>optimum)optimum=row[h].val,at=h;
        z=a;
        for(int t=n;t>=1;t--){
            unsigned e=trace[t][at];
            z.a[t]=e&511;at=e>>9;
        }
        z.assess();
        return true;
    }
};
}
