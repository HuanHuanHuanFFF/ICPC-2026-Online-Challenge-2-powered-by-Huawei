// A spatial cut through a history of interval permutations.
// Cells at adjacent ranks agree on the number of shared writes retained.
// A write interval is connected, so these pairwise equalities suffice for
// a consistent order ideal. The two resulting labels price the seam exactly.
namespace surface {
struct Cell{
    int left,right,id,via;
    ll owned;
    double value;
};
struct Counts{
    long long passes,events,cells,links,mixed,wins,large,dropped;
    double elapsed,gain;
} ctr;
vector<Cell> line[N];
Route source;
int mode,steps,entries;
void init(const Route &root){
    source=root;steps=entries=0;
    for(int j=0;j<=n;++j){
        line[j].clear();
        line[j].push_back({0,0,root.a[j],0,0,0});
    }
}
inline int task(int j){return line[j].back().id;}
inline void emit(int i,int x,bool l,bool r,ll priceChange){
    const Cell c=line[i].back();
    line[i].push_back({c.left+l,c.right+r,x,-1,c.owned+priceChange,0.});
    ++entries;
}
inline void swapAt(int i){
    int u=task(i),v=task(i+1);
    emit(i,v,false,true,len[v]*price[u]-len[u]*price[v]);
    emit(i+1,u,true,false,0);
    ++steps;
}
void exchange(int p,int q,int r,const Route &prev,const Route &next,int style){
    if(style==4||entries>60000||(q-p)*(r-q)>6500){
        for(int j=p+1;j<=r;++j)
            emit(j,next.a[j],j>p+1,j<r,j==p+1?next.cost-prev.cost:0);
        ++steps;
        return;
    }
    if(style==3)style=1+(steps&1);
    if(style==1){
        for(int j=0;j<r-q;++j)for(int i=q+j;i>p+j;--i)swapAt(i);
    }else{
        for(int j=0;j<q-p;++j)for(int i=q-j;i<r-j;++i)swapAt(i);
    }
}
// For unrelated endpoints, reduce A^{-1}B by sorting on the final rank.
// Every crossed pair disagrees between A and B and cannot have a DAG arc.
// Only the final chosen states must meet the position windows.
void reduce(const Route &last,int style){
    int dest[N];
    for(int j=1;j<=n;++j)dest[last.a[j]]=j;
    if(style==1){
        for(int j=1;j<=n;++j){
            int k=j;
            while(k<n&&task(k)!=last.a[j])++k;
            while(k>j)swapAt(--k);
        }
    }else if(style==2){
        for(int j=n;j>=1;--j){
            int k=j;
            while(k>1&&task(k)!=last.a[j])--k;
            while(k<j)swapAt(k++);
        }
    }else{
        for(int t=0;t<n;++t)
            for(int j=1+t%2;j<n;j+=2)
                if(dest[task(j)]>dest[task(j+1)])swapAt(j);
    }
}
inline double arc(int x,int y,double inv){
    Edge v=edge[x][y];
    return v.gain*inv-v.risk*2.e-6;
}
Route project(int tangent){
    double inv=1./max(1,tangent),unit=1./budget;
    ++ctr.passes;ctr.events+=steps;ctr.cells+=entries;
    for(int i=1;i<=n;++i){
        auto &A=line[i-1];auto &B=line[i];
        int l=0,r=0;
        for(auto &b:B){
            b.value=-INF;b.via=-1;
            if(lo[b.id]>i||hi[b.id]<i)continue;
            while(l<int(A.size())&&A[l].right<b.left)++l;
            r=max(l,r);
            while(r<int(A.size())&&A[r].right==b.left)++r;
            ctr.links+=r-l;
            for(int k=l;k<r;++k){
                auto &a=A[k];
                double v=a.value+arc(a.id,b.id,inv);
                if(v>b.value)b.value=v,b.via=k;
            }
            b.value-=b.owned*unit;
        }
    }
    int index=int(max_element(line[n].begin(),line[n].end(),
            [](const Cell&a,const Cell&b){return a.value<b.value;})-line[n].begin());
    double score=line[n][index].value;
    ll predicted=source.cost;
    Route out;
    bool first=true,final=true;
    for(int j=n;j>=1;--j){
        assert(index>=0);
        auto &x=line[j][index];
        first&=index==0;final&=index==int(line[j].size())-1;
        out.a[j]=x.id;predicted+=x.owned;index=x.via;
    }
    out.measure();
    assert(out.cost==predicted);
    assert(abs(score-((out.quality-qsum)*inv-out.risk*2.e-6-(out.cost-source.cost)*unit))<2.e-9);
    int where[N]{};
    for(int j=1;j<=n;++j){
        int x=out.a[j];
        assert(!where[x]&&lo[x]<=j&&j<=hi[x]);where[x]=j;
    }
    for(int x=1;x<=n;++x)for(int y:succ[x])assert(where[x]<where[y]);
    ctr.mixed+=!first&&!final;
    return out;
}
void harvest(){
    if(!entries)return;
    Route r=project(source.quality);
    if(r.cost>budget){++ctr.dropped;return;}
    if(r.value()>bestValue+1.e-12){
        int where[N]{},distance=0;
        for(int j=0;j<=n;++j)where[best.a[j]]=best.a[j+1];
        for(int j=0;j<=n;++j)distance+=where[r.a[j]]!=r.a[j+1];
        ++ctr.wins;ctr.large+=distance>=10;
        ctr.gain+=(r.value()-bestValue)/edgeScale;
        record(r);
    }
}
}
