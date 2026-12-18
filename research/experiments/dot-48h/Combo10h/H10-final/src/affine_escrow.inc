int paired,fitted,circleMax,overparents,bothOver,bridgeWins,profiles;double mixLift;
bool mix(Plan&out,const Plan&original,const Problem& p,const array<int,WIDE>& base,
         const array<int,WIDE>& other,double stop,double floorValue){
 if(cpu()+.0004>=stop)return false;
 ++paired;Plan L,R0;
 if(!p.candidate(L,original,base.data(),false)||!p.candidate(R0,original,other.data(),false))return false;
 int inside[WIDE],comp[WIDE],count=0;
 for(int i=0;i<p.nK;++i)inside[base[i]]=i;
 fill(comp,comp+p.nK,-1);
 for(int i=0;i<p.nK;++i)if(base[i]!=other[i]&&comp[i]<0){
    int j=i;while(comp[j]<0){comp[j]=count;j=inside[other[j]];}
    if(j!=i)return false;
    ++count;
 }
 if(count<2||count>WIDE/2)return false;
 ++fitted;circleMax=max(circleMax,count);overparents+=L.c>B||R0.c>B;bothOver+=L.c>B&&R0.c>B;
 constexpr int K=WIDE/2;
 ll ax[K]={},xy[K][K]={};int ag[K]={},ar[K]={};
 for(int i=0;i<p.nK;++i)if(comp[i]>=0){
    int c=comp[i],j=base[i],k=other[i];
    ax[c]+=p.F[i][k]-p.F[i][j];ag[c]+=p.G[i][k]-p.G[i][j];ar[c]+=p.R[i][k]-p.R[i][j];
 }
 if(!p.exact())for(int i=0;i<p.nK;++i)for(int j=i+1;j<p.nK;++j){
    const int x=comp[i],y=comp[j];if(x<0&&y<0)continue;
    const ll v=-p.ex[i][j];if(!v)continue;
    const ll z=(base[i]>base[j])*v;
    if(x==y){ax[x]+=(other[i]>other[j])*v-z;continue;}
    const ll zi=(other[i]>base[j])*v,zj=(base[i]>other[j])*v;
    if(x>=0)ax[x]+=zi-z;
    if(y>=0)ax[y]+=zj-z;
    if(x>=0&&y>=0)xy[x][y]+=((other[i]>other[j])*v-zi-zj+z),xy[y][x]=xy[x][y];
 }
 unsigned bits=0,win=0;bool found=false;ll c=L.c,wc=0;int g=L.g,r=L.e,wg=0,wr=0;
 double best=floorValue;
 for(unsigned j=0;j<(1u<<count);++j){
    if(!(j&255u)&&cpu()>=stop)break;
    if(j){int b=__builtin_ctz(j);bits^=1u<<b;int sign=(bits>>b)&1u?1:-1;
       c+=sign*ax[b];g+=sign*ag[b];r+=sign*ar[b];
       if(!p.exact())for(int k=0;k<count;++k)if(k!=b)ax[k]+=sign*xy[b][k];
    }
    ++profiles;if(c>B)continue;
    const double v=(g==0&&n>1?-60.:log(double(max(1,g))))-c*invB-.000002*r;
    if(v>best+1.e-13){best=v;win=bits;wc=c;wg=g;wr=r;found=true;}
 }
 if(!found)return false;
 int order[WIDE];for(int i=0;i<p.nK;++i)order[i]=(comp[i]>=0&&((win>>comp[i])&1))?other[i]:base[i];
 if(!p.candidate(out,original,order)||out.c!=wc||out.g!=wg||out.e!=wr)return false;
 double parent=max(L.c<=B?L.value():-1e90,R0.c<=B?R0.value():-1e90);
 if(parent>-1e80&&out.value()>parent+1.e-13){++bridgeWins;mixLift=max(mixLift,out.value()-parent);}
 return true;
}
