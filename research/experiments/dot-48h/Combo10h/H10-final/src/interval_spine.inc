namespace IntervalSpine {
constexpr int LEN=23,W=6;
struct Patch{
  ll cost=0;
  int g=0,r=0;
  unsigned short a[LEN]{};
  unsigned char len=0;
};
struct Frame{
  vector<Patch> moves[N];
  ll cheapTail[N]{};
  double screen[LEN][LEN][4];
  Patch pick[LEN][LEN][4];
  const Plan& a;
  Frame(const Plan&p):a(p){}
  void solo(int t){
    Patch p;p.len=1;p.a[0]=a.a[t];moves[t].push_back(p);
  }
  void interval(int t,int k,double until,int flavor){
    int must[LEN]={},room[LEN]={},x[LEN]; ll base=0,sum=0;
    int o[LEN],p[LEN];
    for(int i=0;i<k;++i){
       x[i]=a.a[t+i];o[i]=V[x[i]].o;p[i]=V[x[i]].p;
       base+=sum*p[i];sum+=o[i];
       for(int j=0;j<k;++j)if(V[x[i]].l<=t+j&&t+j<=V[x[i]].r)room[j]|=1<<i;
    }
    for(int i=0;i<k;++i)for(int j=0;j<k;++j)if(anc[x[i]][x[j]])must[i]|=1<<j;
    for(int i=0;i<k;++i)for(int j=0;j<k;++j)fill(screen[i][j],screen[i][j]+4,-1e90);
    int route[LEN];double mass=max(1,a.g),co=.000002*mass,px=mass*invB;
    auto record=[&](ll fee,int g,int r,bool active){
       if(!active)return;
       double w=g-co*r;
       double z[4]={-double(fee),w,w-.75*px*fee,w-5.*px*fee};
       int u=route[0],v=route[k-1];
       for(int h=0;h<4;++h)if(z[h]>screen[u][v][h]){
          screen[u][v][h]=z[h];Patch& q=pick[u][v][h];
          q.cost=fee-base;q.g=g;q.r=r;q.len=k;
          for(int j=0;j<k;++j)q.a[j]=x[route[j]];
       }
    };
    if(k<=7){
       auto steps=[&](auto&& go,int at,int used,ll mass,ll expense,int g,int r,bool moved)->void{
          if(at==k){record(expense,g,r,moved);return;}
          for(int um=room[at]&~used;um;um&=um-1){
             int u=__builtin_ctz(unsigned(um));
             if(must[u]&~used)continue;
             Edge e=at?E[x[route[at-1]]][x[u]]:Edge{};
             route[at]=u;go(go,at+1,used|1<<u,mass+o[u],expense+mass*p[u],g+e.g,r+e.e,moved||u!=at);
          }
       };
       steps(steps,0,0,0,0,0,0,false);
    }else{
       auto take=[&](int c,int d,int shape){
          int at=0,mask=0;ll fee=0,vol=0;int g=0,r=0;
          auto append=[&](int lo,int hi){
             for(int j=lo;j<hi;++j){
                if(!(room[at]>>j&1)||(must[j]&~mask))return false;
                auto e=at?E[x[route[at-1]]][x[j]]:Edge{};
                fee+=vol*p[j];vol+=o[j];g+=e.g;r+=e.e;mask|=1<<j;route[at++]=j;
             }return true;
          };
          if(shape==0){if(!append(d,k)||!append(0,d))return;}
          else if(shape==1){if(!append(d,k)||!append(c,d)||!append(0,c))return;}
          else {if(!append(c,d)||!append(0,c)||!append(d,k))return;}
          record(fee,g,r,true);
       };
       for(int d=1;d<k;++d)take(0,d,0);
       for(int d=2;d<k-1;++d)for(int c=1+((d+flavor)&1);c<d;c+=2){
          if(cpu()>=until)return;
          take(c,d,1);take(c,d,2);
       }
    }
    vector<Patch> bag;
    for(int u=0;u<k;++u)for(int v=0;v<k;++v)for(int j=0;j<4;++j)if(screen[u][v][j]>-1e80){
       const Patch& z=pick[u][v][j];bool dupe=false;
       for(int h=0;h<j;++h)if(screen[u][v][h]>-1e80&&
             equal(z.a,z.a+k,pick[u][v][h].a)){dupe=true;break;}
       if(!dupe)bag.push_back(z);
    }
    const int cap=k<=4?24:18;
    if(int(bag.size())<=cap){
       auto& A=moves[t];A.insert(A.end(),bag.begin(),bag.end());return;
    }
    vector<int> left(bag.size());iota(left.begin(),left.end(),0);
    bitset<LEN> enter,exit;
    auto& A=moves[t];int count=0;
    for(int h=0;h<cap;++h){
       int iBest=-1;double sBest=-1e100;
       for(size_t j=0;j<left.size();++j){
          const auto& z=bag[left[j]];
          double val=z.g-co*z.r;
          if(h%6==0)val=-double(z.cost);
          else if(h%6!=1)val-=(h%6==2?.65:(h%6==3?2.5:(h%6==4?6.:.24)))*px*z.cost;
          if(h%6!=0){
             val+=5500*(!enter[z.a[0]%LEN]+!exit[z.a[k-1]%LEN]);
          }
          if(val>sBest){sBest=val;iBest=j;}
       }
       if(iBest<0)break;
       const Patch& z=bag[left[iBest]];
       A.push_back(z);enter.set(z.a[0]%LEN);exit.set(z.a[k-1]%LEN);
       swap(left[iBest],left.back());left.pop_back();++count;
    }
  }
  void build(double until,int flavor){
    for(int t=1;t<=n;++t)solo(t);
    for(int w:{3,4,7,11,17,23}){
       int step=w<=4?1:(w==7?4:6);
       for(int t=1+flavor%step;t+w-1<=n;t+=step){
          if(cpu()+.00038>=until)return;
          interval(t,w,until,flavor);
       }
    }
  }
  void lower(){
    for(int t=n;t>0;--t){
       ll q=LLONG_MAX/4;
       for(auto& x:moves[t])q=min(q,x.cost+cheapTail[t+x.len]);
       cheapTail[t]=q;
    }
  }
};
struct Label{ll c;int g,r,prev,w;short start,last;};
struct Bin{Label keep[W];unsigned char size=0;};
struct Stage{vector<Bin> row;vector<int> live;short at[N]{};};
long long created,work,nodes,uppers,clipped,seams,joined,bothComp;
int attempted,done,changed,many,maxWidth;
double gain,duration;
struct Solver{
 const Plan&base;
 Frame& F;
 double until,price;
 Stage stage[N];
 vector<Label> parents;
 int cap;
 Solver(const Plan&p,Frame&f,double stop,int width):base(p),F(f),until(stop),price(max(1,p.g)),cap(width){}
 bool le(const Label& u,const Label& v)const{return u.c<=v.c&&u.g>=v.g&&u.r<=v.r;}
 double bonus(const Label&v)const{return v.g-.000002*price*v.r;}
 void push(int right,Label z){
   if(z.c+F.cheapTail[right+1]>B){++uppers;return;}
   Stage& S=stage[right];int h=S.at[z.last]-1;
   if(h<0){h=S.row.size();S.at[z.last]=h+1;S.row.emplace_back();}
   Bin& g=S.row[h];
   for(int i=0;i<g.size;++i)if(le(g.keep[i],z))return;
   for(int i=0;i<g.size;)if(le(z,g.keep[i]))g.keep[i]=g.keep[--g.size];else ++i;
   if(g.size<cap){g.keep[g.size++]=z;return;}
   ++clipped;
   Label pool[W+1];copy_n(g.keep,cap,pool);pool[cap]=z;
   bool chosen[W+1]={};int cnt=0;
   for(int style=0;style<6&&cnt<cap;++style){
      double v=-1e90;int k=-1;const double mu=price*invB*(style==1?0.:(style==2?.20:(style==3?1.:(style==4?4.:16.))));
      for(int i=0;i<=cap;++i){
         double q=style==0?-double(pool[i].c):(bonus(pool[i])-mu*(pool[i].c-base.c));
         if(q>v){v=q;k=i;}
      }
      if(!chosen[k])chosen[k]=true,g.keep[cnt++]=pool[k];
   }
   while(cnt<cap){
      double val=-1e90;int ix=-1;
      for(int j=0;j<=cap;++j)if(!chosen[j]){
         double s=bonus(pool[j])-price*invB*(pool[j].c-base.c);
         if(s>val){val=s;ix=j;}
      }
      chosen[ix]=true;g.keep[cnt++]=pool[ix];
   }
 }
 bool run(Plan&out,bool strict){
   F.lower();
   parents.reserve(n*34);
   push(0,{base.c,Q,0,-1,-1,0,0});
   unsigned loops=0;
   for(int t=0;t<n;++t){
      auto& A=stage[t];
      if(A.row.empty())continue;
      if(cpu()+.0006>=until)return false;
      ++nodes;
      auto& M=F.moves[t+1];maxWidth=max(maxWidth,int(M.size()));
      for(auto& d:A.row)for(int p=0;p<d.size;++p){
         Label a=d.keep[p];
         const int id=parents.size();parents.push_back(a);
         for(int h=0;h<int(M.size());++h){
            const Patch& w=M[h];if(!(++loops&8191)&&cpu()+.0005>=until)return false;
            Edge s=E[a.last][w.a[0]];
            push(t+w.len,{a.c+w.cost,a.g+w.g+s.g,a.r+w.r+s.e,id,h,short(t+1),short(w.a[w.len-1])});
            ++work;
         }
      }
   }
   ++done;
   double best=strict&&base.c<=B?base.value()+1.e-13:-1.e90;
   Label save{};bool found=false;
   for(auto& y:stage[n].row)for(int j=0;j<y.size;++j){
      Label w=y.keep[j];if(w.c>B)continue;
      double v=(w.g?log(double(w.g)):-60.)-w.c*invB-.000002*w.r;
      if(v>best){best=v;save=w;found=true;}
   }
   if(!found)return false;
   Plan q;
   int num=0,side=0,recover=0;bool high=false,low=false;
   for(Label x=save;x.prev>=0;x=parents[x.prev]){
      auto& v=F.moves[x.start][x.w];
      if(v.len>1){++num;high|=base.c+v.cost>B;low|=v.cost<0;}
      for(int j=0;j<v.len;++j){q.a[x.start+j]=v.a[j];++recover;}
   }
   if(recover!=n)return false;
   q.assess();
   if(q.c!=save.c||q.g!=save.g||q.e!=save.r||q.c>B)return false;
   bitset<N> seen;
   for(int t=1;t<=n;++t){
      const int x=q.a[t];
      if(x<1||x>n||t<V[x].l||t>V[x].r||seen[x]||(anc[x]&~seen).any())return false;
      seen.set(x);side+=q.a[t]!=base.a[t];
   }
   joined+=num>1;bothComp+=high&&low;many=max(many,side);++changed;
   out=q;return true;
 }
};
bool run(Plan&out,const Plan&a,double stop,int flavor,bool strict=true){
 if(n<7||cpu()+.014>=stop)return false;
 const double t=cpu();++attempted;
 auto F=make_unique<Frame>(a);
 F->build(t+.48*(stop-t),flavor);
 for(int j=1;j<=n;++j)created+=F->moves[j].size();
 auto s=make_unique<Solver>(a,*F,stop,W);
 bool ok=s->run(out,strict);duration+=cpu()-t;
 if(ok)gain=max(gain,out.value()-a.value());
 return ok;
}
}
