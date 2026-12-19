#define main original_bands_main
#include "bands.cpp"
#undef main
using PI=pair<int,int>;
static vector<PI> arcset(const Edit&x,const Edit*y,int n){
 int q[8]={x.a,x.a+x.w,x.b,x.b+x.w,-1,-1,-1,-1};if(y){q[4]=y->a;q[5]=y->a+y->w;q[6]=y->b;q[7]=y->b+y->w;}
 sort(q,q+8);vector<PI> z;for(int k=0;k<8;k++){int p=q[k];if(p<0||(k&&p==q[k-1]))continue;int a=p==0?-1:Gate::mate(x,p-1),b=p==n?n:Gate::mate(x,p);if(y){if(p>0)a=Gate::mate(*y,a);if(p<n)b=Gate::mate(*y,b);}if(a+1!=b)z.emplace_back(a,b);}sort(z.begin(),z.end());return z;
}
int cross(const Edit&x,const Edit&y){return (x.a<y.a&&y.a<x.b&&x.b<y.b)||(y.a<x.a&&x.a<y.b&&y.b<x.b);}
int kt(const Edit&x,const Edit*y){int d=x.w*(2*(x.b-x.a)-x.w);if(y)d+=y->w*(2*(y->b-y->a)-y->w)-2*x.w*y->w*cross(x,*y);return d;}
int main(int argc,char**argv){try{
 if(argc<6)return 2;ifstream in(argv[1]),pr(argv[2]);Graph f(in);vector<int>base(f.n);for(int&i:base){pr>>i;--i;}Gate g(f,base,4);
 vector<int>target;for(int k=3;k+2<argc;k+=3){int a=stoi(argv[k]),b=stoi(argv[k+1]),w=stoi(argv[k+2]),id=-1;for(int i=0;i<(int)g.m.size();i++){auto&t=g.m[i];if(t.a==a&&t.b==b&&t.w==w){id=i;break;}}if(id<0)throw runtime_error("missing target move");target.push_back(id);}
 int t0=target[0],t1=target.size()==2?target[1]:-1;const auto&x=g.m[t0];auto*y=t1<0?nullptr:&g.m[t1];I tc=x.c,tg=x.g,tr=x.r,det=0;int tct=0;if(y)g.joint(x,*y,tc,tg,tr,tct,det);
 auto ta=arcset(x,y,f.n);long double want=g.gain(tc,tg,tr),minErr=1e99L;int K=kt(x,y),bestI=-1,bestJ=-1,bK=0,bAr=0;I legal=0,match=0;long double got=0;bool bpass=false;I cbest=0;
 auto excluded=[&](const Edit&z){return Gate::clash(z,x)||(y&&Gate::clash(z,*y));};
 auto fit=[&](int i,int j){const auto&u=g.m[i];auto*v=j<0?nullptr:&g.m[j];if(excluded(u)||(v&&excluded(*v)))return;
  I c=u.c,gg=u.g,r=u.r,h=0;int ct=0;if(v){if(!g.geo(u,*v))return;g.joint(u,*v,c,gg,r,ct,h);if(ct!=tct||cross(u,*v)!=cross(x,*y))return;}else if(u.dir)return;
  if(c+g.base.c>g.B)return;auto ar=arcset(u,v,f.n);vector<PI> hit;set_intersection(ar.begin(),ar.end(),ta.begin(),ta.end(),back_inserter(hit));if(!hit.empty())return;int k=kt(u,v);long double value=g.gain(c,gg,r);if(value>=0)return;legal++;
  long double aa=(value-want)/.006L,bb=(int)ar.size()-(int)ta.size(),cc=logl((k+5.L)/(K+5.L))/logl(1.25L);bool pass=fabsl(aa)<=1&&fabsl(bb)<=1&&fabsl(cc)<=1;match+=pass;long double err=aa*aa+bb*bb+cc*cc;
  if(bestI<0||pass>bpass||(pass==bpass&&err<minErr)){bpass=pass;minErr=err;bestI=i;bestJ=j;got=value;bK=k;bAr=ar.size();cbest=c;}
 };
 auto similar=[&](const Edit&z,const Edit&t){return z.w==t.w&&(z.b-z.a)*2>=t.b-t.a&&(z.b-z.a)<=2*(t.b-t.a);};
 vector<int> a,b;for(int i=0;i<(int)g.m.size();i++){if(similar(g.m[i],x)&&!excluded(g.m[i]))a.push_back(i);if(y&&similar(g.m[i],*y)&&!excluded(g.m[i]))b.push_back(i);}
 if(!y)for(int i:a)fit(i,-1);else{
  vector<char>isb(g.m.size(),0);for(int j:b)isb[j]=1;vector<int>vis(g.m.size(),-1);
  for(int i:a){const auto&u=g.m[i];auto emit=[&](int j){if(j==i||!isb[j]||vis[j]==i)return;vis[j]=i;fit(i,j);};
   if(tct>=2){for(int p=0;p<u.nc;p++)for(int q=p+1;q<u.nc;q++)for(int j:g.s2[g.twoKey(u.cuts[p],u.cuts[q],true)])emit(j);}
   else if(tct==1){for(int p=0;p<u.nc;p++)for(auto e:g.s1[g.oneKey(u.cuts[p])^1])emit(e.j);}
   else{uint64_t s=uint64_t(i+17)*0xa0761d6478bd642fULL;for(int k=0;!b.empty()&&k<128;k++){s^=s>>12;s^=s<<25;s^=s>>27;emit(b[(s*0x2545f4914f6cdd1dULL)%b.size()]);}}
  }
 }
 cout<<setprecision(16)<<"{\"target_gain\":"<<want<<",\"target_C_delta\":"<<tc<<",\"target_K\":"<<K<<",\"target_arcs\":"<<ta.size()<<",\"nonsharing_feasible_considered\":"<<legal<<",\"within_all_calipers\":"<<match<<",\"matched\":"<<(bpass?"true":"false");
 if(bestI>=0){cout<<",\"control\":["<<g.fmt(g.m[bestI]);if(bestJ>=0)cout<<','<<g.fmt(g.m[bestJ]);cout<<"],\"control_gain\":"<<got<<",\"control_C_delta\":"<<cbest<<",\"control_K\":"<<bK<<",\"control_arcs\":"<<bAr<<",\"squared_distance\":"<<minErr;}cout<<"}\n";return 0;
 }catch(exception&e){cerr<<e.what()<<'\n';return 3;}}
