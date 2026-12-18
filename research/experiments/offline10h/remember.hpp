namespace Catalog{
static int used[N][N],count[N][N],last[N][N],succ[N],paid[N][N];
static int pairX[N*N],pairY[N*N],k;
int mode,epoch,post,refresh,notes;double at;
void hit(bool live=false){
    if(!mode||!post)return;
    epoch++;
    for(int i=0;i<=n;i++){
        int x=best.a[i],y=best.a[i+1];
        if(!used[x][y]){
            pairX[k]=x;pairY[k++]=y;used[x][y]=epoch;
        }
        if(succ[x]!=y||epoch==1){count[x][y]++;notes++;}
        succ[x]=y;last[x][y]=epoch;
    }
}
double next;int stamped;
void tick(double progress){
    if(!mode)return;
    if(!post){post=1;hit();}
    if(progress<at||stamped==epoch&&progress<next)return;
    at=progress+.008;next=progress+.035;stamped=epoch;refresh++;
    double a=mode==2?-.085:mode==3?.18:mode==4?.03:mode==8?-.085:.085;
    if(mode==10)a=0.;
    if(mode==9&&progress<.50)a=0.;
    a*=edgeScale*clamp((progress-.04)*10.,0.,1.)*clamp((.94-progress)*9.,0.,1.);
    double norm=mode==6?1./max(1,epoch):1.;
    for(int t=0;t<k;++t){
        int x=pairX[t],y=pairY[t];
        bool missing=succ[x]!=y;
        double coef=(missing||mode==5||mode==8)?1.:0.;
        if(mode==6)coef*=max(.0,1.-2.*norm*(epoch-last[x][y]));
        if(mode==7)coef*=min(1.5,.5*count[x][y]);
        int val=lround(coef*a),d=val-paid[x][y];paid[x][y]=val;
        W[x][y]+=d;Learn::prior[x][y]+=d;
    }
    for(int i=0;i<=n;i++)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
}
}
