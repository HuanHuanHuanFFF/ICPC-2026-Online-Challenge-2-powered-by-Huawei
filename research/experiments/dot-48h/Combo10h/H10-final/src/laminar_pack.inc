bool run(Plan& out,const Plan&a,double stop){
 if(cpu()+.018>=stop||n<38)return false;
 const double t=cpu();Engine e(a);vector<Move> pool;pool.reserve(n*4);
 double collect=min(stop-.010,t+.032);
 for(int l=1;l<n;++l){
    if(!(l&3)&&cpu()>=collect)break;
    array<Move,5> keep{};
    array<double,5> best;best.fill(-1e88);
    for(int r=l+3;r<=n;++r){
       if(!(r&63)&&cpu()>=collect)break;
       if(!e.bounds(l,r))continue;++windows;
       Move x;if(!e.gen(l,r,x))continue;++offers;
       const double merit=x.merit,fee=x.c*invB;
       const double rnk[5]={merit,merit+1.2*fee,merit-2.4*fee,
                           merit+.41*fee+double(r-l)*.000004,
                           merit-.48*fee-double(r-l)*.000002};
       for(int k=0;k<5;++k)if(rnk[k]>best[k]){best[k]=rnk[k];keep[k]=x;}
    }
    for(int i=0;i<5;++i)if(keep[i].l&&none_of(keep.begin(),keep.begin()+i,[&](const Move& q){return q.r==keep[i].r;}))
       pool.push_back(keep[i]);
 }
 if(pool.size()<2){paid+=cpu()-t;return false;}bands+=(int)pool.size();
 vector<int> rank0(pool.size()),rank1(pool.size()),rank2(pool.size());
 iota(rank0.begin(),rank0.end(),0);rank1=rank2=rank0;
 auto order=[&](int x,int y,double bias){
    const double u=pool[x].merit+bias*pool[x].c*invB,v=pool[y].merit+bias*pool[y].c*invB;
    if(u!=v)return u>v;
    return pool[x].l==pool[y].l?pool[x].r<pool[y].r:pool[x].l<pool[y].l;
 };
 sort(rank0.begin(),rank0.end(),[&](int x,int y){return order(x,y,0.);});
 sort(rank1.begin(),rank1.end(),[&](int x,int y){return order(x,y,1.95);});
 sort(rank2.begin(),rank2.end(),[&](int x,int y){return order(x,y,-2.6);});
 bool did=false;double high=a.value();
 for(int mode=0;mode<10;++mode){
    if(cpu()+.0035>=stop)break;
    vector<Move> pick;pick.reserve(maxMove);
    auto add=[&](int j){
       if(j<0||j>=(int)pool.size())return false;
       Move q=pool[j];
       if(any_of(pick.begin(),pick.end(),[&](const Move& x){return !Engine::compatible(x,q);}))return false;
       pick.push_back(q);return true;
    };
    if(mode==0)add(rank0[0]);
    if(mode>=1&&mode<=3)add(rank1[min(mode-1,(int)rank1.size()-1)]);
    if(mode>=4&&mode<=6)add(rank2[min(mode-4,(int)rank2.size()-1)]);
    if(mode>=7)add(rank0[min(mode-6,(int)rank0.size()-1)]);
    if(mode>=1&&mode<=3){
       for(int j:rank2)if(pool[j].c<0&&add(j))break;
    }
    if(mode>=4&&mode<=6){
       for(int j:rank1)if(pool[j].c>0&&add(j))break;
    }
    const auto& seq=mode<=3?rank0:(mode<=6?rank1:rank2);
    for(int j:seq){if((int)pick.size()>=maxMove)break;add(j);}
    if(pick.size()<2){++zeroMenus;continue;}
    ++menus;Plan q;
    if(e.solve(pick,q,min(stop,cpu()+.011))&&q.value()>high+1.e-13){
       did=true;out=q;high=q.value();gain=max(gain,high-a.value());
    }
 }
 paid+=cpu()-t;return did;
}
