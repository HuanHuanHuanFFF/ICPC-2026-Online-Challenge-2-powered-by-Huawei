// Independent full product-grid certificate with arbitrary internal windows,
// direct cross-chain precedence, and fixed jobs separating several shores.
#include<bits/stdc++.h>
using namespace std;
using I=long long;using V=vector<int>;
int main(int argc,char**argv){
  int seed=argc>1?atoi(argv[1]):264922,q=argc>2?atoi(argv[2]):5,L=argc>3?atoi(argv[3]):22,groups=argc>4?atoi(argv[4]):4,fixed=argc>5?atoi(argv[5]):12,holes=argc>6?atoi(argv[6]):4,cross=argc>7?atoi(argv[7]):18,shrink=argc>8?atoi(argv[8]):24;
  string path=argc>9?argv[9]:"data/lock264-"+to_string(seed);
  int k=L*q,n=groups*(k+fixed);assert(n<=500&&q>=1&&q<=32&&fixed>=holes&&((fixed>0)==(holes>0))&&k>holes&&0<=shrink&&shrink<=100);
  mt19937 r(seed);V ids(n),p(n+1),o(n+1),a(n+1),lo(n+1),hi(n+1),v(n+1),g(q+1,1),where(n+1),pos(n+1),order(n+1);
  iota(ids.begin(),ids.end(),1);shuffle(ids.begin(),ids.end(),r);int it=0;
  int L0=14711;I B=0;
  for(int i=1;i<=n;i++){
     p[i]=r()%10000+1;o[i]=r()%50001;v[i]=r()%10000+1;
     B+=1LL*p[i]*L0+1LL*o[i]*v[i];
  }
  for(int i=0;i<q;i++){assert(g[i]<=18000000/(L+1));g[i+1]=(L+1)*g[i];}
  int total=g[q];
  vector<I>d(total);vector<unsigned char> last(total);
  int before=0;set<pair<int,int>> edge;I all=0;
  for(int group=0;group<groups;group++){
     int z=k+fixed,base=group*z;
     vector<V>x(q,V(L+1)),sum(q,V(L+1)),pred(n+1,V(q));
     V cut(k+1),free(k-1),slot,inside,chain;int local=0;
     iota(free.begin(),free.end(),1);shuffle(free.begin(),free.end(),r);
     for(int h=0;h<fixed;h++)cut[free[h%holes]]++;
     for(int i=0;i<q;i++)for(int j=1;j<=L;j++){
        int y=x[i][j]=ids[it++];where[y]=i;pos[y]=j;
        all+=1LL*before*p[y];local+=o[y];
        sum[i][j]=sum[i][j-1]+o[y];if(j>1)edge.emplace(x[i][j-1],y);
        chain.push_back(i);
     }
     shuffle(chain.begin(),chain.end(),r);V cr(q),so(k),sp(k);
     int fixedO=0,fixedP=0,t=base;
     for(int ix=0;ix<k;ix++){
       for(int u=0;u<cut[ix];u++){
          int y=ids[it++];a[++t]=y;lo[y]=hi[y]=t;
          all+=1LL*(before+fixedO)*p[y];fixedO+=o[y];fixedP+=p[y];local+=o[y];
       }
       so[ix]=fixedO;sp[ix]=fixedP;slot.push_back(++t);
       int j=chain[ix],y=x[j][++cr[j]];
       inside.push_back(y);order[y]=ix;
       lo[y]=base+1;hi[y]=base+z;
       if(int(r()%100)<shrink){
          lo[y]+=r()%(t-base);hi[y]=t+r()%(base+z+1-t);
       }
     }
     before+=local;
     for(int i=0;i<cross;i++){
       int u=r()%k,v=r()%k;if(u>v)swap(u,v);
       int y=inside[u],b=inside[v];
       if(where[y]!=where[b])edge.emplace(y,b),pred[b][where[y]]=max(pred[b][where[y]],pos[y]);
     }
     for(int i=0;i<k;i++)sp[i]=fixedP-sp[i];
     int cur[32]={};const I INF=1LL<<60;int live=0;
     for(int s=1;s<total;s++){
        int t=s,m=0,u=0;for(int i=0;i<q;i++){int z=cur[i]=t%(L+1);t/=(L+1);m+=sum[i][z];u+=z;}
        I opt=INF;int h=0;
        for(int i=0;i<q;i++)if(cur[i]&&d[s-g[i]]<opt){
           int y=x[i][cur[i]];
           if(lo[y]>slot[u-1]||hi[y]<slot[u-1])continue;
           bool ok=true;for(int j=0;j<q;j++)if(pred[y][j]>cur[j]){ok=false;break;}
           if(!ok)continue;
           I v=d[s-g[i]]+1LL*(m-o[y]+so[u-1])*p[y]+1LL*sp[u-1]*o[y];
           if(v<opt)opt=v,h=i;
        }
        last[s]=h;d[s]=opt;live+=opt<INF;
     }
     assert(d.back()<INF);
     all+=d.back();int s=total-1;
     for(int u=k-1;u>=0;u--){
        int h=last[s];a[slot[u]]=x[h][s/g[h]%(L+1)];s-=g[h];
     }
     assert(!s);cout<<group<<" dp "<<d.back()<<" states "<<total<<" reached "<<live<<" holes";
     for(int i=0;i<k;i++)if(cut[i])cout<<" "<<i<<":"<<cut[i];
     cout<<"\n";
  }
  assert(it==n);int go=0;I test=0;
  for(int i=1;i<=n;i++){
    int x=a[i];test+=1LL*go*p[x];go+=o[x];order[x]=i;
    assert(lo[x]<=i&&hi[x]>=i);
  }
  for(auto [x,y]:edge)assert(order[x]<order[y]);
  assert(test==all&&edge.size()<=5000);B+=test;
  ofstream f(path+".in"),out(path+".wit");assert(f&&out);
  f<<n<<' '<<L0<<' '<<B<<'\n';
  for(int i=1;i<=n;i++)f<<90<<' '<<o[i]<<' '<<p[i]<<' '<<v[i]<<'\n';
  for(int i=1;i<=2*n;i++)for(int j=1;j<=n;j++)f<<0<<(j==n?'\n':' ');
  f<<edge.size()<<'\n';for(auto [x,y]:edge)f<<x<<' '<<y<<'\n';
  for(int i=1;i<=n;i++)f<<lo[i]<<' '<<hi[i]<<'\n',out<<a[i]<<(i==n?'\n':' ');
  cout<<seed<<" n "<<n<<" C "<<B<<" m "<<edge.size()<<"\n";
}
