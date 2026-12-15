// For cuts h->i->j->h, old debt d(h) and edge deficits c(h,i),
// deleting i->j next is worth at most
//     d(h)+[d(i)-c(h,i)]+[d(j)-c(j,h)]-fee(h,i,j)
// under exact row+column prices, with full reimbursement. The other
// two choices of free edge give two more pairs of simultaneous bids.
// Price all three choices by coupling bids at each possible junction.
int marketMode;
namespace clearing {
pair<int,int> arcs[5005];
int windows[N],nw,na;
inline void init(){
    na=nw=0;
    for(int i=1;i<=n;++i){
        if(lo[i]>1||hi[i]<n)windows[nw++]=i;
        for(int j:succ[i])arcs[na++]={i,j};
    }
}
// Evaluate exact legality only for candidates that beat a live cutoff.
inline bool legal(int p,int q,int r){
    for(int k=0;k<na;++k){
        auto [x,y]=arcs[k];
        if(pos[x]>p && pos[x]<=q && pos[y]>q && pos[y]<=r)return false;
    }
    for(int k=0;k<nw;++k){
        int x=windows[k],j=pos[x];
        if(j>p&&j<=q&&hi[x]<j+r-q)return false;
        if(j>q&&j<=r&&lo[x]>j+p-q)return false;
    }
    return true;
}
}
