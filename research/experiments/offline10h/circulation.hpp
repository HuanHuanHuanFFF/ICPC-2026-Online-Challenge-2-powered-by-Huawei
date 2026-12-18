// T71. Four bags with identical one-edge marginals on a frozen archive.
namespace Bundle{
constexpr int K=16,M=K*N;
struct Arc{int x,y,next,color,link;};
struct Pool{
    uint64_t stream;
    int count,deg[N],index[K][N],go[N][K],tail[N],here[N],avail[N],stack[M];
    Arc item[M];
    uint32_t step(){
        uint64_t z=(stream+=0x9e3779b97f4a7c15ULL);
        z=(z^(z>>30))*0xbf58476d1ce4e5b9ULL;
        z=(z^(z>>27))*0x94d049bb133111ebULL;
        return uint32_t(z^(z>>31));
    }
    int ask(int s){
        assert(s>0);
        uint32_t x=step(),d=uint32_t(-uint32_t(s))%uint32_t(s);
        while(x<d)x=step();
        return int(x%uint32_t(s));
    }
    void make(const int *root,int size,const int hist[][N]){
        assert(size>=0&&size<=K);count=0;
        fill(deg,deg+n+1,0);
        for(int t=0;t<=n;t++)tail[root[t+1]]=root[t];
        for(int k=0;k<size;k++)for(int a=0;a<=n;a++){
            int b=hist[k][a],v=tail[b];
            if(v==a){index[k][a]=-1;continue;}
            item[count]={a,b,v,k,-1};
            go[a][deg[a]++]=index[k][a]=count++;
        }
    }
    void split(){
        for(int i=0;i<=n;i++){
            here[i]=-1;avail[i]=deg[i];
            for(int k=deg[i];k>1;k--)swap(go[i][k-1],go[i][ask(k)]);
        }
        for(int i=0;i<=n;i++)if(avail[i]){
            int u=i,h=0;here[u]=0;
            while(avail[u]){
                int e=go[u][--avail[u]];
                stack[h++]=e;
                u=item[e].next;
                if(here[u]<0){here[u]=h;continue;}
                int a=here[u];assert(h-a>=2);
                for(int k=a;k<h;k++){
                    int j=k+1==h?a:k+1;
                    item[stack[k]].link=stack[j];
                    if(k>a)here[item[stack[k]].x]=-1;
                }
                h=a;
            }
            assert(i==u&&!h);here[u]=-1;
        }
    }
    int follow(int k,int type){
        auto &e=item[k];int v=e.next;
        if(type==1)return ask(count);
        if(type==2)return go[v][ask(deg[v])];
        if(type==3)return index[e.color][v];
        assert(type==4&&e.link>=0);return e.link;
    }
    int draw(int *chosen,int quota,int len,int type){
        if(!count)return 0;
        if(type==4)split();
        int k=0;
        for(int i=0;i<quota;i++){
            k=(i%len==0)?ask(count):follow(k,type);
            assert(k>=0&&k<count);chosen[i]=k;
        }
        return quota;
    }
};
Pool pool;
void packet(int *h,const int *p){
    for(int i=0;i<=n;i++)h[p[i]]=p[i+1];
}
}
