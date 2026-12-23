
namespace Ballast{
int nxt[N],head[16],tail[16],num=0,anchor=0,toll=0,mode=1;bool live=false;
void set(const Plan&base,const Plan&word){for(int j=1;j<n;j++)nxt[base.a[j]]=base.a[j+1];nxt[base.a[n]]=0;num=0;for(int j=1;j<n&&num<16;j++)if(nxt[word.a[j]]!=word.a[j+1]){head[num]=word.a[j];tail[num++]=word.a[j+1];}anchor=num;
 if(mode==2){bool used[N]{};for(int t=0;t<num;t++){int z=-1,bd=2147483647;for(int i=1;i<n;i++){int x=word.a[i],y=word.a[i+1];if(used[i]||nxt[x]!=y)continue;int d=abs(E[x][y].g-E[head[t]][tail[t]].g)+30*abs(E[x][y].e-E[head[t]][tail[t]].e);if(d<bd){bd=d;z=i;}}if(z<0){num=t;break;}used[z]=true;head[t]=word.a[z];tail[t]=word.a[z+1];}}}
void start(){if(!mode||!num)return;toll=lround(edgeScale*.90);live=true;for(int i=0;i<num;i++)W[head[i]][tail[i]]+=toll;}
void end(double progress){if(!live||progress<.16)return;live=false;for(int i=0;i<num;i++)W[head[i]][tail[i]]-=toll;for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];}
}
