namespace RegionDraft {
using Mode=LeaseBank::Mode;
constexpr int GMAX=LeaseBank::GMAX;
int offered,built,attempted,below,changed,anchors,anchorsSurvive,better,novelWins,processed,largest,setsP;
double deficit,isolatedGain,localGain,duration;
struct Draft{
 const Plan&a;const vector<vector<Mode>>& menu;double stop;int need,dist;
 ll low[GMAX+1]={};int topG[GMAX+1]={},lowR[GMAX+1]={},edits[GMAX+1]={},reach[GMAX+1]={};
 int path[GMAX]={},save[GMAX]={},steps=0;
 ll c0=0;int g0=0,r0=0;double best;bool found=false;
 Draft(const Plan&q,const vector<vector<Mode>>&m,double end,int edits0,int reach0,double mark)
    :a(q),menu(m),stop(end),need(edits0),dist(reach0),best(mark){
    for(int i=int(menu.size())-1;i>=0;--i){
       ll c=1LL<<60;int g=-1000000000,r=1000000000,m=0,t=0;
       for(auto&x:menu[i])c=min(c,x.fee),g=max(g,x.qual),r=min(r,x.risk),m=max(m,int(x.edit.size())),t=max(t,x.reach);
       low[i]=low[i+1]+c;topG[i]=topG[i+1]+g;lowR[i]=lowR[i+1]+r;edits[i]=edits[i+1]+m;reach[i]=max(reach[i+1],t);
    }
 }
 void visit(int i,ll c,int g,int r,int m,int used,int depth){
    if((++steps&31)==0&&cpu()>=stop)return;
    const int n0=menu.size();
    if(used+n0-i<2||m+edits[i]<need||max(depth,reach[i])<dist)return;
    if(c+low[i]>B||LeaseBank::Pick::value(c+low[i],g+topG[i],r+lowR[i])<=best+1.e-13)return;
    if(i==n0){
       ++processed;
       const double v=LeaseBank::Pick::value(c,g,r);
       if(v>best+1.e-13){best=v;c0=c;g0=g;r0=r;copy(path,path+i,save);found=true;}
       return;
    }
    int j=0;
    for(auto&x:menu[i]){
       path[i]=j++;visit(i+1,c+x.fee,g+x.qual,r+x.risk,m+x.edit.size(),used+!x.edit.empty(),max(depth,x.reach));
       if(!(steps&31)&&cpu()>=stop)return;
    }
 }
 bool solve(Plan&out){
    if(menu.size()<2)return false;
    visit(0,a.c,a.g,a.e,0,0,0);if(!found)return false;
    out=a;
    for(size_t i=0;i<menu.size();++i)for(auto [s,x]:menu[i][save[i]].edit)out.a[s]=x;
    out.assess();
    return out.c==c0&&out.g==g0&&out.e==r0&&AffineLease::validate(out);
 }
};
bool generate(Plan&out,const Plan&a,double stop){
 if(n<35||cpu()+.0019>=stop)return false;
 ++offered;const AffineLease::Cursor P(a);
 const int need=max(6,min(19,n/18)),dist=max(5,n/17);
 double mark=-1e90;bool ok=false;Plan q;
 for(int total:{2,3,4,5})for(int skew:{0,1}){
    if(cpu()+.0021>=stop)break;
    int low=1;vector<vector<Mode>> m;++setsP;
    for(int k=1;k<=total;++k){
       if(cpu()+.0009>=stop)break;
       int cut=k==total?n:max(low,min(n,k*n/total+(skew?(k%2?1:-1)*n/(total*6):0)))-1;
       if(cut<low)continue;
       auto v=LeaseBank::alternatives(a,P,low,cut,min(stop-.0005,cpu()+.004));
       if(v.size()>1)m.push_back(move(v));
       low=cut+2;
    }
    if(m.size()<2)continue;
    Draft draw(a,m,min(stop,cpu()+.0049),need,dist,mark);
    if(draw.solve(q)){ok=true;out=q;mark=q.value();}
 }
 built+=ok;return ok;
}
struct Track{
 int x[2]={},pivot[2]={};bool left[2]={};
 Track(const Plan&a,const Plan&d){
    int where[N]={};
    for(int i=1;i<=n;++i)where[a.a[i]]=i;
    int peak=0,rev=0,dx=-1,dr=-1,moved=0;
    for(int i=1;i<=n;++i){
       int j=where[d.a[i]];
       if(j!=i)++moved;
       if(j-i>dx)dx=j-i,peak=i;
       if(i-j>dr)dr=i-j,rev=i;
    }
    if(dx>3){x[0]=d.a[peak];pivot[0]=(peak+where[x[0]])/2;left[0]=true;}
    if(dr>3){x[1]=d.a[rev];pivot[1]=(rev+where[x[1]])/2;}
    largest=max(largest,moved);
 }
 int evaluate(const Plan&q)const{
    int good=0;
    for(int k=0;k<2;++k)if(x[k]){
       int j=1;while(j<=n&&q.a[j]!=x[k])++j;
       if(j<=n&&((j<=pivot[k])==left[k]))++good;
    }
    return good;
 }
};
struct Rail{
 int x[2],lo[2],hi[2];
 Rail(const Track& t){for(int k=0;k<2;++k){
    x[k]=t.x[k];if(x[k]){lo[k]=V[x[k]].l;hi[k]=V[x[k]].r;
       if(t.left[k])V[x[k]].r=min(hi[k],t.pivot[k]);
       else V[x[k]].l=max(lo[k],t.pivot[k]+1);
    }
 }}
 ~Rail(){for(int k=0;k<2;++k)if(x[k])V[x[k]].l=lo[k],V[x[k]].r=hi[k];}
};
void paid(){
 const double clock0=cpu(),end=min(LIMIT-.70,clock0+.66);
 if(end-clock0<.26)return;
 const Plan incoming=best;Plan seed;
 if(!generate(seed,incoming,min(end-.235,clock0+.047)))return;
 ++attempted;
 double now=cpu();cur=best;reset();anneal(now,now+.46*(end-now),false);
 Plan parked=best;Track trace(parked,seed);
 const double raw=seed.value();below+=raw<parked.value();deficit=min(deficit,raw-parked.value());
#ifdef DRAFT_ORIGIN
 cur=best=parked;bestVal=parked.value();
#else
 cur=best=seed;bestVal=raw;
#endif
 anchors+=trace.evaluate(best);
 double t=cpu(),side=min(t+.063,end-.022);
 if(t+.022<side){
#if defined(DRAFT_ORIGIN) || defined(DRAFT_OPEN)
    reset();anneal(t,side,false);
#else
    Rail lock(trace);reset();anneal(t,side,false);
#endif
 }
 reset();anneal(cpu(),end,false);
 const int held=trace.evaluate(best);anchorsSurvive+=held;changed+=held>0;
 isolatedGain=max(isolatedGain,bestVal-raw);
 if(bestVal>parked.value()+1.e-13)++better,novelWins+=held>0,localGain=max(localGain,bestVal-parked.value());
 else best=parked,bestVal=parked.value();
 cur=best;reset();duration+=cpu()-clock0;
}
}
