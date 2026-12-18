namespace CompanionIdeals {
using Bits=bitset<N>;
struct Deal{Bits S;int cut=0,k=0,shift=0;double v=-1e9;ll cross=0;};
int offered,coherent,complete,promote,peak,wide;
double scoreGain,paid;
struct Lease{
 int l[N],r[N];
 Lease(const Plan&a,const Plan&b,const Deal&it){
   int pos[N],other[N];
   for(int i=1;i<=n;++i)pos[a.a[i]]=i,other[b.a[i]]=i;
   for(int x=1;x<=n;++x){
      l[x]=V[x].l;r[x]=V[x].r;
      int k=pos[x],h=other[x];bool exists=it.S[x];
      bool changes=(k<=it.cut)!=exists;
      int lo=changes?min(k,h)-2:k-2,hi=changes?max(k,h)+2:k+2;
      V[x].l=max(l[x],exists?lo:max(lo,it.cut+1));
      V[x].r=min(r[x],exists?min(hi,it.cut):hi);
   }
 }
 ~Lease(){for(int x=1;x<=n;++x)V[x].l=l[x],V[x].r=r[x];}
};
vector<Deal> prescribe(const Plan&a,const Plan&b,double end){
 int apos[N],bpos[N];ll O[N]{},P[N]{};
 for(int t=1;t<=n;++t){int x=a.a[t];apos[x]=t;bpos[b.a[t]]=t;O[t]=O[t-1]+V[x].o;P[t]=P[t-1]+V[x].p;}
 Bits base;
 vector<Deal> pool;
 for(int t=1;t<n;++t){
    base.set(a.a[t]);if(t<11||t>n-11||t%max(3,n/33))continue;
    if(cpu()+.001>=end)break;
    int plus[4],minus[4],u=0,v=0;
    for(int i=1;i<=t&&u<4;++i){
       int x=b.a[i];if(apos[x]>t)plus[u++]=x;
    }
    for(int i=t;i>=1&&v<4;--i){
       int x=a.a[i];if(bpos[x]>t)minus[v++]=x;
    }
    ll o=O[t],p=P[n]-P[t];const ll root=o*p;
    Deal q;q.S=base;q.cut=t;
    double potential=0;
    for(int k=0;k<min(u,v);++k){
       int x=plus[k],y=minus[k];
       if(V[x].l>t||V[y].r<=t)break;
       o+=V[x].o-V[y].o;p+=V[y].p-V[x].p;
       q.S.set(x);q.S.reset(y);q.k=k+1;
       q.shift+=abs(apos[x]-bpos[x])+abs(apos[y]-bpos[y]);
       q.cross=o*p-root;
       const Edge ex=E[b.a[bpos[x]-1]][x]+E[x][b.a[bpos[x]+1]];
       const Edge ey=E[a.a[apos[y]-1]][y]+E[y][a.a[apos[y]+1]];
       potential+=(ex.g-ey.g)/double(max(1,a.g))-.000002*(ex.e-ey.e);
       q.v=potential-double(q.cross)*invB+.00012*min(q.shift,n/2)
                      -.00005*abs(t-n/2);
       if(q.k>=1&&q.shift>=16)pool.push_back(q);
    }
 }
 vector<Deal> selected;
 for(int p=0;p<3&&!pool.empty();++p){
    int where=-1;double best=-1e9;
    for(size_t i=0;i<pool.size();++i){
       auto z=pool[i];double k=z.v;
       for(auto y:selected){
          if(z.cut==y.cut&&z.S==y.S){k=-1e10;break;}
          k-=.003/(1.+abs(z.cut-y.cut)/4);
          k-=.0013*(z.k==y.k);
       }
       if(k>best)best=k,where=i;
    }
    if(where<0)break;
    selected.push_back(pool[where]);swap(pool.back(),pool[where]);pool.pop_back();
 }
 return selected;
}
bool actual(const Plan&q,const Deal&d){
 Bits set;for(int j=1;j<=d.cut;++j)set.set(q.a[j]);return set==d.S;
}
bool tryAll(Plan&out, Deal& what,const Plan&a,const Plan&b,double stop){
 if(n<28||cpu()+.012>=stop)return false;
 const double start=cpu();
 auto g=prescribe(a,b,start+.014);
 if(g.empty())return false;
 bool ok=false;double m=-1e90;
 for(auto& c:g){
    if(cpu()+.005>=stop)break;
    ++offered;
    bool safe=true;
    for(int j=1;j<=n;++j)if(c.S[j]&&(anc[j]&~c.S).any()){safe=false;break;}
    if(!safe)continue;
    ++coherent;
    Plan q;bool did;
    {
       Lease lease(a,b,c);
       did=SlidingFees::compute(q,nullptr,min(stop,cpu()+.054));
    }
    if(!did||!actual(q,c)||q.c>B)continue;
    ++complete;peak=max(peak,c.shift);wide=max(wide,c.k);
    if(!ok||q.value()>m){ok=true;what=c;out=q;m=q.value();}
 }
 paid+=cpu()-start;
 if(ok)scoreGain=max(scoreGain,out.value()-a.value());
 return ok;
}
void take(double stop){
 Plan p=best,scout=cur,q;Deal c;
 if(!tryAll(q,c,p,scout,stop)||q.value()<=bestVal+1.e-13)return;
#ifndef IDEAL_COMPANION_KEEP
 cur=q;retain();reset();++promote;
 for(int i=0;i<=n;++i)oldW[cur.a[i]]=W[cur.a[i]][cur.a[i+1]];
#endif
}
}
