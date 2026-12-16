// Diagnostics only. Read target solely during replay, never during the parent run.
namespace Reach {
vector<double> ticks;
size_t at;
uint64_t hash=0;
FILE *ft;
double stamp(){
#ifdef MEASURE
    assert(at<ticks.size());
    return ticks[at++];
#else
    double z=clock()*(1./CLOCKS_PER_SEC);
    ticks.push_back(z);return z;
#endif
}
enum { ROT,SWAP,CHORD,CHOSEN,STRONG,ACCEPT,RECORD,START,WARM,NC };
enum { ENTER,VISIT,SAVED,IMPROVED,BEFORE,TAIL,NM };
constexpr int K=6;
#ifdef MEASURE
int pos[N];
unsigned int counts[NC][N][N];
unsigned char motifs[NM][K][N];
bool search,terminal;
inline void touch(int d,int x,int y){
    assert(x>=0&&x<=n&&y>=0&&y<=n);
    ++counts[d][x][y];
}
inline void offer(int d,const int *p,int a,int b,int c,int z){
    if(b==c){
        touch(d,p[a],p[b+1]);touch(d,p[b],p[z+1]);touch(d,p[z],p[a+1]);
    }else{
        touch(d,p[a],p[c+1]);touch(d,p[b],p[z+1]);touch(d,p[c],p[a+1]);touch(d,p[z],p[b+1]);
    }
}
void order(int d,int st,const int *p){
    int l=0;
    for(int i=1;i<n;i++){
        int x=p[i],y=p[i+1];touch(d,x,y);
        if(pos[x]+1==pos[y]){
            if(l<K)l++;
            for(int k=0;k<l;k++)motifs[st][k][pos[x]-k]=1;
        }else l=0;
    }
}
void bestHit(const int *p){
    order(search?RECORD:WARM,search?(terminal?TAIL:IMPROVED):BEFORE,p);
}
void enter(const int *p){search=true;order(START,ENTER,p);}
void edge(const int *p,int i,int pivot){
    if(i<=0||i>=n)return;
    int x=p[i],y=p[i+1];touch(CHOSEN,x,y);
    if(i!=pivot)touch(STRONG,x,y);
    if(pos[x]+1!=pos[y])return;
    int a=0,b=0;
    while(a<K-1&&i-a>1&&pos[p[i-a-1]]+a+1==pos[x])a++;
    while(b<K-1&&i+b+1<n&&pos[p[i+b+2]]==pos[y]+b+1)b++;
    for(int l=0;l<=a;l++)for(int r=0;r<=b&&l+r<K;r++)motifs[VISIT][l+r][pos[x]-l]=1;
}
#endif
void open(){
#ifdef MEASURE
    ft=fopen(getenv("OFF_TAPE"),"rb");assert(ft);
    fseek(ft,0,SEEK_END);long bytes=ftell(ft);rewind(ft);
    assert(bytes>0&&bytes%8==0);ticks.resize(bytes/8);
    if(fread(ticks.data(),8,ticks.size(),ft)!=ticks.size())abort();
    fclose(ft);
    auto fp=fopen(getenv("OFF_TARGET"),"r");assert(fp);
    for(int i=0;i<n;i++){
        int x;if(fscanf(fp,"%d",&x)!=1||x<1||x>n)abort();pos[x]=i;
    }
    fclose(fp);
#else
    ticks.reserve(1<<18);
#endif
}
void close(){
#ifdef MEASURE
    assert(at==ticks.size());
    auto f=fopen(getenv("OFF_COUNTS"),"wb");assert(f);
    for(auto &m:counts)for(int i=0;i<=n;i++)fwrite(m[i],4,n+1,f);
    for(auto &m:motifs)for(auto &q:m)fwrite(q,1,n,f);
    if(fclose(f))abort();
#else
    ft=fopen(getenv("OFF_TAPE"),"wb");assert(ft);
    if(fwrite(ticks.data(),8,ticks.size(),ft)!=ticks.size())abort();
    if(fclose(ft))abort();
#endif
}
}
#ifdef MEASURE
#define OBSERVE(...) do {__VA_ARGS__;} while(false)
#else
#define OBSERVE(...) ((void)0)
#endif
