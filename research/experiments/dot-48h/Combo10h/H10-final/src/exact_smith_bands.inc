namespace ExactSmithBands {
using Bits=bitset<N>;
int offers,smallBands,maxWidth,finished,improved,certificates,aborted;
long long transitions;
double hardestGap,lift;
struct Geometry {
 vector<vector<int>> bands;
 bool make(const SmithFence::Law& law,double stop){
    if(!law.may||!law.same||int(law.Q.size())!=n)return false;
    Bits closure[N];int far[N]={};
    for(int i=n-1;i>=0;--i){
       if(!(i&7)&&cpu()>=stop)return false;
       int x=law.Q[i];closure[x]=law.next[x];
       for(size_t s=law.next[x]._Find_first();s<=size_t(n);s=law.next[x]._Find_next(s))closure[x]|=closure[s];
    }
    for(int i=0;i<n;++i){
       int x=law.Q[i];far[i]=i;
       for(int j=n-1;j>i;--j){int y=law.Q[j];if(!closure[x][y]&&law.r[x]>=law.l[y]){far[i]=j;break;}}
    }
    long long count=0;int prev=0,q=0;
    for(int i=0;i<n;++i){
       q=max(q,far[i]);
       if(q!=i)continue;
       int k=i-prev+1;maxWidth=max(maxWidth,k);
       if(k>14)return false;
       count+=ll(k)*(1u<<k);
       if(count>3600000LL)return false;
       bands.emplace_back(law.Q.begin()+prev,law.Q.begin()+i+1);prev=i+1;
    }
    smallBands=bands.size();return prev==n;
 }
};
struct Saved{vector<unsigned char> back;vector<int> last;};
bool solve(Plan&out,const Geometry&F,const SmithFence::Law&v,double weight,double stop,double& projected){
 vector<Saved> history;int globalPos=0;double prev[N],nextValue[N];fill(prev,prev+N,-1e90);prev[0]=0.;
 const double penalty=.000002*weight;
 vector<int> prior{0};
 for(const auto&A:F.bands){
    if(cpu()+.0007>=stop)return false;
    const int k=A.size(),L=1<<k;
    auto idx=[&](int bit,int x){return bit*k+x;};
    vector<double> dp(L*k,-1e90);
    Saved row;row.back.assign(L*k,255);row.last.resize(k);
    int requires0[14]={},room[14]={};
    for(int j=0;j<k;++j){
       int x=A[j];
       for(int i=0;i<k;++i)if(v.pre0[x][A[i]])requires0[j]|=1<<i;
       for(int pos=0;pos<k;++pos)if(v.l[x]<=globalPos+pos+1&&v.r[x]>=globalPos+pos+1)room[pos]|=1<<j;
       if(requires0[j]||!(room[0]>>j&1))continue;
       double best=-1e90;
       for(int p:prior){
          const auto edge=E[p][x];double z=prev[p]+edge.g-penalty*edge.e;
          if(z>best){best=z;row.last[j]=p;}
       }
       dp[idx(1<<j,j)]=best;
    }
    for(int mask=1;mask<L;++mask){
       if(!(mask&255)&&cpu()>=stop)return false;
       int t=__builtin_popcount(unsigned(mask));if(t==k)continue;
       int todo=room[t]&~mask;
       for(int ls=mask;ls;ls&=ls-1){
          int last=__builtin_ctz(unsigned(ls));double now=dp[idx(mask,last)];
          if(now<-1.e80)continue;
          int at=A[last];
          for(int z=todo;z;z&=z-1){
             int j=__builtin_ctz(unsigned(z));if(requires0[j]&~mask)continue;
             auto w=E[at][A[j]];double q=now+w.g-penalty*w.e;++transitions;
             int i=idx(mask|1<<j,j);
             if(q>dp[i]+1.e-9){dp[i]=q;row.back[i]=last;}
          }
       }
    }
    fill(nextValue,nextValue+N,-1e90);
    prior.clear();
    for(int j=0;j<k;++j){double z=dp[idx(L-1,j)];if(z>-1e80)prior.push_back(A[j]),nextValue[A[j]]=z;}
    if(prior.empty())return false;
    copy(nextValue,nextValue+N,prev);history.push_back(move(row));globalPos+=k;
 }
 if(prior.empty())return false;
 int task=*max_element(prior.begin(),prior.end(),[&](int x,int y){return prev[x]<prev[y];});
 projected=prev[task];Plan word;int t=n;
 for(int i=int(F.bands.size())-1;i>=0;--i){
    auto&A=F.bands[i];auto&h=history[i];int k=A.size(),left=(1<<k)-1;
    int z=find(A.begin(),A.end(),task)-A.begin();
    while(left){
       if(z<0||z>=k||!(left>>z&1))return false;
       word.a[t--]=A[z];int a=left;left^=1<<z;
       if(!left){task=h.last[z];break;}
       z=h.back[a*k+z];
    }
 }
 if(t!=0||task!=0)return false;
 word.assess();if(word.c!=B)return false;
 Bits seen;for(int i=1;i<=n;++i){
    int x=word.a[i];if(x<1||x>n||seen[x]||i<v.l[x]||i>v.r[x]||(v.pre0[x]&~seen).any())return false;
    seen.set(x);
 }
 out=word;return true;
}
bool run(Plan&out,const SmithFence::Law&law,const Plan&a,double stop){
 if(!law.same||cpu()+.001>=stop)return false;++offers;Geometry g;if(!g.make(law,stop))return false;
 Plan top=a;double gap=1e9;bool success=false;
 for(double slope:{1.,.84,1.16,1.,1.}){
    if(cpu()+.0011>=stop)break;
    double w=max(1.,slope*top.g),obj;Plan q;
    if(!solve(q,g,law,w,stop,obj)){++aborted;break;}
    ++finished;success=true;
    if(q.value()>top.value()+1.e-13)top=q;
    // Every schedule in this exact-budget model costs B.
    if(top.g>0){
       double upper=log(w)-1.+(Q+obj-w)/w;
       double x=upper-top.value();
       if(x>=-1.e-9)gap=min(gap,x);
       if(x<=2.e-9&&x>=-1.e-9){
          ++certificates;gap=max(0.,x);break;
       }
    }
 }
 if(gap<1e8)hardestGap=max(hardestGap,gap);
 if(!success)return false;
 out=top;++improved;lift=max(lift,out.value()-a.value());return true;
}
}
