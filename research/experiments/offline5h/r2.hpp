namespace Repeat {
int mode,ns,stage,seen[N][N],price0[N][N],warm;
double next;
vector<pair<int,int>> edges;
void capture(){
    ns++;
    for(int i=0;i<=n;i++){
        int x=best.a[i],y=best.a[i+1];
        if(!seen[x][y]++)edges.emplace_back(x,y);
    }
}
void pre(double t){
    if(mode && feasible && t>next){capture();next+=.245;warm++;}
}
void visit(double progress) {
    if(!mode || stage>16 || progress<.05*stage)return;
    ++stage;
    if(stage<=11)capture();
    double b=stage==1?0.:stage>=17?0.:stage>13?.25*(17-stage):1.;
    double a=b*(mode==1?.18:mode==2?-.18:mode==3?(stage<=7?-.16:.15):mode==5?-.11:0.)*edgeScale;
    if(mode==4)return;
    static int successor[N];
    if(mode==5)for(int i=0;i<=n;++i)successor[best.a[i]]=best.a[i+1];
    for(auto [i,j]:edges){
        double freq=mode==5?int(successor[i]==j):double(seen[i][j])/ns;
        int v=lround(a*freq),d=v-price0[i][j];price0[i][j]=v;
        W[i][j]+=d;Learn::prior[i][j]+=d;
    }
    for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
}
inline int key(int i){
    int x=cur.a[i],y=cur.a[i+1];
    return W[x][y]+(mode==4&&stage<17?int(.45*edgeScale*seen[x][y]/ns):0);
}
}
