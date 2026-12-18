 struct Component{Bits inside,reach;unsigned require=0,ban=0;};
 struct Entry{ll c;int g,e;};
 static Entry diff(const Plan&p,const Plan&q){return {p.c-q.c,p.g-q.g,p.e-q.e};}
 pair<bool,bool> exact(Plan& out,double end){
    vector<Component> b;
    for(int i=0;i<this->b.m;++i){
       if(!(i&15)&&cpu()+.0008>=end)return {};
       if(!permitted(force[i]))continue;
       auto it=find_if(b.begin(),b.end(),[&](const Component&x){return x.reach==force[i];});
       if(it==b.end()){
          if(b.size()==18)return {};
          Component q; q.inside.set(i);q.reach=force[i];b.push_back(q);
       }else it->inside.set(i);
    }
    int k=b.size();if(!k){++exactComplete;return {true,false};}
    ++exactTried;maxWidth=max(maxWidth,k);
    for(int i=0;i<k;++i)for(int j=0;j<k;++j){
       if(i==j)continue;
       if((b[i].reach&b[j].inside).any())b[i].require|=1u<<j;
       for(size_t u=b[i].inside._Find_first();u<(size_t)this->b.m;u=b[i].inside._Find_next(u))
          if((mutex[u]&b[j].inside).any()){b[i].ban|=1u<<j;break;}
    }
    Entry single[18],dual[18][18]{};
    for(int i=0;i<k;++i){
       if(cpu()+.001>=end)return {};
       Plan q=schedule(b[i].inside);
       single[i]=diff(q,a);
       for(int j=0;j<i;++j){
          Plan p=schedule(b[i].inside|b[j].inside);Entry x=diff(p,a);
          const Entry u=single[i],v=single[j];
          dual[i][j]=dual[j][i]={x.c-u.c-v.c,x.g-u.g-v.g,x.e-u.e-v.e};
       }
    }
    Entry now{a.c,a.g,a.e},selected=now;unsigned mask=0,winner=0;
    double high=a.value();bool all=true;
    for(unsigned i=1;i<(1u<<k);++i){
       if(!(i&255)&&cpu()+.0005>=end){all=false;break;}
       int p=__builtin_ctz(i);unsigned change=1u<<p,tail=mask&~change;Entry z=single[p];
       for(unsigned s=tail;s;s&=s-1){
          int j=__builtin_ctz(s);const auto v=dual[p][j];z.c+=v.c;z.g+=v.g;z.e+=v.e;
       }
       int sign=(mask&change)?-1:1;
       now.c+=sign*z.c;now.g+=sign*z.g;now.e+=sign*z.e;mask^=change;
       ++patterns;
       if(now.c>B||now.g<=0)continue;
       bool okay=true;
       for(unsigned s=mask;s;s&=s-1){
          int j=__builtin_ctz(s);if((b[j].require&~mask)||(b[j].ban&mask)){okay=false;break;}
       }
       if(!okay)continue;
       ++closureLegal;
       double sc=log(double(now.g))-now.c*invB-.000002*now.e;
       if(sc>high+1.e-13){high=sc;winner=mask;selected=now;}
    }
    if(all)++exactComplete;
    if(!winner)return {all,false};
    Bits bits;
    for(unsigned s=winner;s;s&=s-1)bits|=b[__builtin_ctz(s)].inside;
    Plan p=schedule(bits);if(p.c!=selected.c||p.g!=selected.g||p.e!=selected.e||p.c>B)return {false,false};
    bitset<N> seen;
    for(int t=1;t<=n;++t){
       int x=p.a[t];if(t<V[x].l||t>V[x].r||(anc[x]&~seen).any())return {false,false};
       seen.set(x);
    }
    out=p;
    maxFlip=max(maxFlip,(int)bits.count());++exactWin;
    return {all,true};
 }
