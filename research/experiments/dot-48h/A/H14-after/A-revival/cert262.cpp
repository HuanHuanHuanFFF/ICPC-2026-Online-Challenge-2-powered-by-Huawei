#include<bits/stdc++.h>
using namespace std;
using I=long long;using V=vector<int>;
int main(int argc,char**argv){
  int seed=argc>1?atoi(argv[1]):262791,q=argc>2?atoi(argv[2]):5,L=argc>3?atoi(argv[3]):22,groups=argc>4?atoi(argv[4]):4,core=argc>5?atoi(argv[5]):42;
  string path=argc>6?argv[6]:"data/lock262-"+to_string(seed);
  int k=L*q,n=groups*k+core;assert(n<=500&&q>=1&&core>0);
  mt19937 r(seed);V ids(n),p(n+1),o(n+1),a(n+1),lo(n+1),hi(n+1),v(n+1),g(q+1,1);
  iota(ids.begin(),ids.end(),1);shuffle(ids.begin(),ids.end(),r);int pos=0;
  const int L0=27186;I B=0;
  for(int i=1;i<=n;i++){
     p[i]=r()%10000+1;o[i]=r()%50001;v[i]=r()%10000+1;
     B+=1LL*p[i]*L0+1LL*o[i]*v[i];
  }
  for(int i=0;i<q;i++)g[i+1]=(L+1)*g[i];
  int total=g[q];assert(total<18000000);
  vector<I>d(total);vector<unsigned char> last(total);
  int begin=1,end=n;vector<pair<int,int>> edge;I all=0;
  for(int group=0;group<groups;group++){
     int left=k/3+r()%(k/3+1);vector<V> x(q,V(L+1)),sum(q,V(L+1));V slot(k);
     for(int i=0;i<left;i++)slot[i]=begin+i;
     for(int i=left;i<k;i++)slot[i]=end-k+1+i;
     for(int i=0;i<q;i++)for(int j=1;j<=L;j++){
        int y=x[i][j]=ids[pos++];lo[y]=begin;hi[y]=end;
        sum[i][j]=sum[i][j-1]+o[y];if(j>1)edge.emplace_back(x[i][j-1],y);
     }
     begin+=left;end-=k-left;
     int go=0,gp=0;for(int i=pos;i<n;i++)go+=o[ids[i]],gp+=p[ids[i]];
     int cur[50]={};assert(q<50);
     for(int s=1;s<total;s++){
        int t=s,m=0,u=0;for(int i=0;i<q;i++){int z=cur[i]=t%(L+1);t/=(L+1);m+=sum[i][z];u+=z;}
        I opt=LLONG_MAX;int h=0;
        for(int i=0;i<q;i++)if(cur[i]){
           int y=x[i][cur[i]];
           I v=d[s-g[i]]+1LL*(m-o[y]+(u>left?go:0))*p[y]+1LL*(u<=left?gp:0)*o[y];
           if(v<opt)opt=v,h=i;
        }
        last[s]=h;d[s]=opt;
     }
     all+=d.back();int s=total-1;
     for(int u=k-1;u>=0;u--){
        int h=last[s];a[slot[u]]=x[h][s/g[h]%(L+1)];s-=g[h];
     }
     assert(!s);cout<<group<<" split "<<left<<" / "<<k-left<<" dp "<<d.back()<<" states "<<total<<"\n";
  }
  int go=0;
  for(int i=begin;i<=end;i++){
     int x=a[i]=ids[pos++];lo[x]=hi[x]=i;
     all+=1LL*go*p[x];go+=o[x];
  }
  assert(pos==n);go=0;I test=0;
  for(int i=1;i<=n;i++){test+=1LL*go*p[a[i]];go+=o[a[i]];}
  assert(test==all);B+=test;
  ofstream f(path+".in"),out(path+".wit");assert(f&&out);
  f<<n<<' '<<L0<<' '<<B<<'\n';
  for(int i=1;i<=n;i++)f<<90<<' '<<o[i]<<' '<<p[i]<<' '<<v[i]<<'\n';
  for(int i=1;i<=2*n;i++)for(int j=1;j<=n;j++)f<<0<<(j==n?'\n':' ');
  f<<edge.size()<<'\n';for(auto [x,y]:edge)f<<x<<' '<<y<<'\n';
  for(int i=1;i<=n;i++)f<<lo[i]<<' '<<hi[i]<<'\n',out<<a[i]<<(i==n?'\n':' ');
  cout<<seed<<" n "<<n<<" C "<<B<<" m "<<edge.size()<<"\n";
}
