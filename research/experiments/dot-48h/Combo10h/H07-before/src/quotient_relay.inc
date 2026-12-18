namespace QuotientRelay {
using namespace CycleQuotient;
int calls,groupsFound,visited,finished,pockets,relays,crossWins,fromLower,levels;
double gain,spent;
bool geometry(const Plan&p){
 bitset<N> s;
 for(int i=1;i<=n;++i){int x=p.a[i];if(x<1||x>n||s[x]||V[x].l>i||V[x].r<i||(anc[x]&~s).any())return false;s.set(x);}
 return p.c<=B;
}
vector<Plan> pocketsOf(const Plan&a,const Plan&b,double end,bool all=false){
 Map d{};
 if(cpu()+.002>=end||a.c>B||b.c>B||!build(d,a,b,end))return {};
 ++groupsFound;
 Triple base{a.c,a.g,a.e};const int h=d.m;
 Triple check=base;
 int moved[K]={},total=0;
 for(int i=1;i<=n;++i)if(a.a[i]!=b.a[i]){
    if(d.ids[a.a[i]]<0)return {};
    ++moved[d.ids[a.a[i]]];++total;
 }
 if(total<2)return {};
 for(int j=0;j<h;++j){check=check+d.gain[j];for(int i=0;i<j;++i)check=check+d.mix[i][j];}
 if(check.cost!=b.c||check.g!=b.g||check.r!=b.e)return {};
 struct Stamp{double val=-1e90;U flags=0;Triple v{};};
 array<Stamp,5> cache;vector<Stamp> profiles;
 bool complete=true;int counter=0;
 auto dfs=[&](auto&& self,int k,U in,U off,Triple v,int dist)->void{
    if((++counter&63)==0&&cpu()+.0003>=end){complete=false;return;}
    if(!complete)return;
    if(k==h){
       if(v.cost>B)return;
       const double z=measure(v);
       if(all)profiles.push_back({z,in,v});
       else{
          const int bin=min(4,dist*5/(total+1));
          if(z>cache[bin].val)cache[bin]={z,in,v};
       }
       return;
    }
    Triple cost=v+d.lower[k],ch=d.gain[k];
    for(U i=in;i;i&=i-1){int u=__builtin_ctz(i);cost=cost+d.loCross[u][k];ch=ch+d.mix[u][k];}
    if(cost.cost>B)return;
    bool prefer=ch.g-max(1,a.g)*(.000002*ch.r+ch.cost*invB)>0;
    for(int i=0;i<2&&complete;++i){
       const U bit=U(1)<<k;const bool z=prefer^(i==1);
       if(z){if(!(off&d.need[k]))self(self,k+1,in|bit,off,v+ch,dist+moved[k]);}
       else if(!(in&d.who[k]))self(self,k+1,in,off|bit,v,dist);
    }
 };
 dfs(dfs,0,0,0,base,0);visited+=counter;finished+=complete;
 if(!all)for(auto t:cache)if(t.val>-1e80)profiles.push_back(t);
 vector<Plan> ans;
 for(const auto& t:profiles){
    if(!t.flags||t.flags==((U(1)<<h)-1))continue;
    Plan q=a;
    for(int i=1;i<=n;++i){int k=d.ids[a.a[i]];if(k>=0&&(t.flags>>k&1))q.a[i]=b.a[i];}
    q.assess();if(q.c==t.v.cost&&q.g==t.v.g&&q.e==t.v.r&&geometry(q))ans.push_back(q);
 }
 return ans;
}
bool run(Plan&out,const Plan&a,const Plan&b,const Plan&c,double end,int mode=0,bool all=false){
 const double start=cpu();if(start+.007>=end)return false;
 ++calls;auto near=pocketsOf(a,b,min(end-.004,start+(end-start)*.45),all);
 if(near.empty())return false; pockets+=near.size();
 const double goal=max({a.value(),b.value(),c.value()});
 double top=goal;
 if(mode==1)stable_sort(near.begin(),near.end(),[](const Plan&a,const Plan&b){return a.value()>b.value();});
 if(mode==2)near.assign(1,*max_element(near.begin(),near.end(),[](const Plan&a,const Plan&b){return a.value()<b.value();}));
 bool hit=false;int k=0;
 for(const auto& q:near){
    if(cpu()+.004>=end)break;
    Plan z;++relays;
    if(q.value()>top+1.e-13){out=q;top=q.value();hit=true;++levels;}
    double old=top;
    if(CycleQuotient::run(z,c,q,min(end,cpu()+.015),true)&&z.value()>top+1.e-13){
       out=z;top=z.value();hit=true;++crossWins;
       if(q.value()<max(a.value(),b.value())-1.e-13)++fromLower;
    }
    if(++k==(mode==1?2:64))break;
 }
 if(hit)gain=max(gain,top-goal);spent+=cpu()-start;return hit;
}
}
