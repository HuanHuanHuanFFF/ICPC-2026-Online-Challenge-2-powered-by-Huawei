namespace CutTangency {
using i128=__int128_t;
constexpr ll den=500000;
struct Peak{ll a=-(1LL<<58),b=-(1LL<<58);int j=-1;void offer(ll z,int x){
  if(z>a)b=a,a=z,j=x;else b=max(b,z);
}};
struct Abacus{Causeway::Shape s;ll sum=0,g0=0;double safe=1e40;};
int examined,finite ,strict,approx;double maxGain,spent;
bool prepare(Abacus&out,const Causeway::Shape& z,const Plan& ref,double end){
 if(ref.g<=0||B<=0)return false;
 auto&s=out.s;s=z;s.constant=z.realConstant;s.unary=z.realUn;s.cap=z.realCap;
 out.g0=ref.g;out.sum=0;
 const int src=0,sink=n+1;const int x=z.x,y=z.y,m=z.job.size();
 s.req.set(src);s.req.set(x);s.forbid.set(y);s.forbid.set(sink);
 Peak rows[N],cols[N];
 for(int a=src;a<=n;++a){
   if((a&7)==0&&cpu()>=end)return false;
   for(int b=1;b<=sink;++b){
     if(a==b||(a==x&&b!=y)||(b==y&&a!=x))continue;
     ll q=0;
     if(a==src){if(b==sink||V[b].l>1)continue;}
     else if(b==sink){if(V[a].r<n)continue;}
     else{
        if(V[a].l+1>V[b].r||V[a].r+1<V[b].l||anc[a][b]||(desc[a]&anc[b]).any())continue;
        auto e=E[a][b];q=den*e.g-ll(ref.g)*e.e;
     }
     rows[a].offer(q,b);cols[b].offer(q,a);
   }
 }
 auto price=[&](const Peak&p,int j,bool outflow){
    if(p.j<0)return false;
    out.sum+=p.a;
    if(p.b<=-(1LL<<57))return true;
    int a=outflow?j:p.j,b=outflow?p.j:j;
    if(a==x&&b==y)return true;
    const ll d=p.a-p.b;
    const i128 q=(i128(B)*d)/(i128(2)*den*ref.g);
    const ll fee=ll(min(i128(B/160),q)); // safe weakening of the lower bound
    Causeway::penalty(s,a,b,fee);Causeway::penalty(s,b,a,fee);
    return true;
 };
 for(int i=src;i<=n;++i)if(!price(rows[i],i,true))return false;
 for(int i=1;i<=sink;++i)if(!price(cols[i],i,false))return false;
 s.scale=1;
 for(int i=0;i<m;++i){ll v=abs(s.unary[i]);for(int j=0;j<m;++j)v+=s.cap[i][j]+s.cap[j][i];s.scale=max(s.scale,v+1);}
 return cpu()<end;
}
long double convert(ll lower,ll total,ll g0){
 return logl(g0)+(Q-g0)/(long double)g0+total/(2.L*den*g0)-lower/(long double)B;
}
pair<bool,long double> upper(Abacus&s,int steps,double end){
 ++examined;double t0=cpu();
 ll maxV=-(1LL<<61),l=-s.s.scale,h=s.s.scale,k=0;
 for(int i=0;i<steps&&l<=h&&cpu()<end;++i){
   auto z=Causeway::solve(s.s,k,end);if(z.count<0)break;
   maxV=max(maxV,z.val);
   if(z.count==s.s.q)break;
   if(z.count>s.s.q)l=k+1;else h=k-1;
   k=l+(h-l)/2;
 }
 spent+=cpu()-t0;
 if(maxV<=-(1LL<<60))return {false,1e49L};
 ++finite;long double z=convert(maxV,s.sum,s.g0);s.safe=(double)z+1e-10;
 return {true,z+1e-10L};
}
long double fixed(const Abacus&s,const Causeway::Set&a){
 return convert(Causeway::value(s.s,a,false),s.sum,s.g0)+1e-10L;
}
}
