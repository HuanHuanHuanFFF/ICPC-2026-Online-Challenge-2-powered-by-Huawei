int main(){
 read(); Trim::run();lists(Q+n*85000.);
 for(int i=1;i<=n;i++)cur.a[i]=Input::read();
 int goal[N]={};
 for(int i=1;i<=n;i++)goal[i]=Input::read();
 cur.assess();reset();initW();
 auto& a=Bridge::m;
 for(int mode=0;mode<=4;mode++){
  double start=cpu();
  a.prepare(mode==3?.175:.25,mode==1?6:mode==2?20:10,mode==4?0.:.44);
  double prep=cpu()-start;
  bool ok=a.fit();
  double dt=cpu()-start;
  if(!ok){printf("%d 0\n",mode);continue;}
  double rep=repeatMass();
  int pos[N],step[N],changed=0;
  for(int i=1;i<=n;i++)pos[goal[i]]=i;
  double d=0,d0=0,level=0,near=0,vol=0;
  static double avg[N];fill(avg+1,avg+n+1,0.);
  for(int t=1;t<=n;t++){
   double z=0.;for(int i=1;i<=n;i++)z+=a.F[t][i]*a.G[t][i];
   for(int i=1;i<=n;i++)avg[i]+=t*a.F[t][i]*a.G[t][i]/z;
  }
  for(int i=1;i<=n;i++){
   d0+=abs(ix[i]-pos[i]);
   d+=abs(avg[i]/max(a.mass[i],1e-24)-pos[i]);
   level+=abs(a.charge[i]);
   near+=abs(a.dyn[ix[i]][i]);
   vol+=abs(a.dyn[ix[i]][i]-a.dyn[pos[i]][i]);
  }
  auto edge=[&](int i,int j,int t,int z){
   return W[i][j]+(z>=1?a.charge[i]+a.charge[j]:0)+(z==2?a.dyn[t][i]-a.dyn[t+1][j]:z==3?a.dyn[ix[i]][i]-a.dyn[ix[j]][j]:0);
  };
  printf("%d 1 %d %.6f %.6f %.7f %.7f %.7f %.7f %.7f %.7f %.7f %.7f %.7f ",mode,a.arcs,prep,dt,a.first,a.last,a.worst,rep/(n-2),d0/n,d/n,level/n/edgeScale,near/n/edgeScale,vol/n/edgeScale);
  for(int z=0;z<4;z++){
   double win=0,count=0;
   for(int s=1;s<n;s++){
    int x=cur.a[s],y=cur.a[s+1];if(pos[y]==pos[x]+1)continue;
    int v=edge(x,y,s,z);
    for(int t=1;t<n;t++){
     int i=cur.a[t],j=cur.a[t+1];if(pos[j]!=pos[i]+1)continue;
     int k=edge(i,j,t,z);win+=k>v?1:k==v?.5:0;count++;
    }
   }
   printf("%.8f ",count?win/count:-1.);
  }
  puts("");
 }
}
