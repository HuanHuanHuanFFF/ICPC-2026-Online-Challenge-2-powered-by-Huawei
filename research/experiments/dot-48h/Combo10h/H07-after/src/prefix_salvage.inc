namespace PrefixSalvage {
struct Digest{ll cost[N]={};int gain[N]={},risk[N]={};};
int scan,states,vetted,adopted,nonbest,overtouched;
double lift,worstGap;
void digest(Digest&t,const Plan&u){
 ll accumulated=0;
 for(int i=1;i<=n;++i){
    int x=u.a[i];auto e=E[u.a[i-1]][x];
    t.cost[i]=t.cost[i-1]+accumulated*V[x].p;
    t.gain[i]=t.gain[i-1]+e.g; t.risk[i]=t.risk[i-1]+e.e;
    accumulated+=V[x].o;
 }
}
bool recover(Plan&out,const Plan&a,const Plan&d,int active,double stop){
 if(cpu()+.001>=stop)return false;
 ++scan;
 bitset<N> diff;vector<int> through{0};
 bool anchor=false;
 for(int i=1;i<=n;++i){
    diff.flip(a.a[i]);diff.flip(d.a[i]);
    if(i==active)anchor=diff.any();
    if(diff.none())through.push_back(i);
 }
 if(active&& !anchor)return false;
 Digest X,Y;digest(X,a);digest(Y,d);
 bool done=false;double old=-1e90;int left=0,right=0;
 ll cc=0;int gg=0,rr=0;
 for(int l:through){
    if((active&&l>=active)||cpu()>=stop)break;
    for(int r:through){
       if(r<=l||r<=active)continue;
       ++states;
       ll c=a.c+Y.cost[r]-Y.cost[l]-X.cost[r]+X.cost[l];
       if(c>B)continue;
       Edge e=E[a.a[l]][d.a[l+1]]-E[a.a[l]][a.a[l+1]];
       if(r<n)e=e+E[d.a[r]][a.a[r+1]]-E[a.a[r]][a.a[r+1]];
       int g=a.g+Y.gain[r]-Y.gain[l+1]-X.gain[r]+X.gain[l+1]+e.g;
       int k=a.e+Y.risk[r]-Y.risk[l+1]-X.risk[r]+X.risk[l+1]+e.e;
       double s=(g==0&&n>1?-60.:log(double(max(1,g))))-c*invB-.000002*k;
       if(s>old+1.e-13){old=s;left=l;right=r;done=true;cc=c;gg=g;rr=k;}
    }
 }
 if(!done)return false;
 out=a;for(int i=left+1;i<=right;++i)out.a[i]=d.a[i];out.assess();
 if(out.c!=cc||out.g!=gg||out.e!=rr||!SignatureIdeal::fits(out))return false;
 ++vetted;nonbest+=d.value()<=a.value();overtouched+=d.c>B;
 lift=max(lift,out.value()-d.value());
 if(out.value()>a.value()+1.e-13)++adopted;
 else worstGap=min(worstGap,out.value()-a.value());
 return true;
}
}
