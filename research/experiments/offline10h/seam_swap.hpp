// T37. Exact price for any pairwise disjoint subset of swaps at the new seams.
// This is called after q.apply(), before computing the next continuation.
namespace Patch{
int mode;
long long visits,ran,exam,positive,opportunity,combined,raised,saved,checked,interacted;
double recorded,peak,empty,effort;
struct Arm{int i;Edge delta;ll cost;};
inline Edge mixed(const int *p,int z){
    int a=p[z],b=p[z+1],c=p[z+2],d=p[z+3];
    return E[a][d]+E[b][c]-E[a][c]-E[b][d];
}
inline double data(int g,int r,ll c){
    return (g==0&&n>1?-60.:log(double(max(g,1))))-c*invB-.000002*r;
}
inline bool offer(Move q,Plan& keep,double& kbest,int& lo,int& hi,double val,double progress){
    ++visits;
    if(mode==5&&progress<.48)return false;
    bool alter=mode==3||mode==4||mode==5||mode==7;
    double target=alter?min(kbest,bestVal):bestVal;
    target=max(target,val);
    if(mode!=6&&mode!=7&&(target-val)*max(cur.g,1)>1.65*edgeScale)return false;
    ++ran;const int *p=cur.a;
    int t[4]={q.a,q.a+q.d-q.c,q.a+q.d-q.b,q.d};Arm y[4];int sz=0;
    for(int j=0;j<4;j++){
        int h=t[j];if(h<=0||h>=n||(j&&h==t[j-1]))continue;
        int b=p[h],c=p[h+1];
        if(V[b].r<=h||V[c].l>=h+1||anc[c].test(b))continue;
        int a=p[h-1],d=p[h+2];
        y[sz++]={h,E[a][c]+E[c][b]+E[b][d]-E[a][b]-E[b][c]-E[c][d],
                 ll(V[c].o)*V[b].p-ll(V[b].o)*V[c].p};
    }
    if(!sz)return false;
    int pick=0;double mx=target;ll cc=0;int gg=0,ee=0;
    for(int s=1;s<(1<<sz);s++){
        if(mode==4&&(s&(s-1)))continue;
        int last=-10,g=cur.g,r=cur.e;ll c=cur.c;bool ok=true;
        for(int v=s;v;v&=v-1){
            const auto &a=y[__builtin_ctz(v)];
            if(a.i==last+1){ok=false;break;}
            if(a.i==last+2){
                Edge extra=mixed(p,last);g+=extra.g;r+=extra.e;interacted++;
            }
            g+=a.delta.g;r+=a.delta.e;c+=a.cost;last=a.i;
        }
        if(!ok)continue;
        ++exam;
#ifdef AUDIT_PATCH
        if((ran&255)==1){
            Plan u=cur;
            for(int v=s;v;v&=v-1){int j=y[__builtin_ctz(v)].i;swap(u.a[j],u.a[j+1]);}
            u.assess();assert(c==u.c&&r==u.e&&g==u.g);
            int rank[N]={};for(int j=1;j<=n;j++){
                int x=u.a[j];assert(!rank[x]&&V[x].l<=j&&j<=V[x].r);
                for(int z:V[x].pre)assert(rank[z]);rank[x]=j;
            }
            ++checked;
        }
#endif
        if(c>B)continue;
        if(cur.g&&g-cur.g<(mx-val+(c-cur.c)*invB+.000002*(r-cur.e)-1.e-11)*cur.g)continue;
        double w=data(g,r,c);
        if(w>mx+1.e-13){mx=w;pick=s;gg=g;ee=r;cc=c;}
    }
    if(!pick)return false;
    positive++;combined+=int((pick&(pick-1))!=0);
    double scale=100./(Q+100000.*(n-1));
    if(mx>bestVal)opportunity++,peak+=scale*(exp(mx)-exp(bestVal));
    if(mode==1){empty+=mx;return false;}
    Plan trial=cur;
    for(int v=pick;v;v&=v-1){int j=y[__builtin_ctz(v)].i;swap(trial.a[j],trial.a[j+1]);}
    trial.c=cc;trial.g=gg;trial.e=ee;
    if(mx>bestVal){
        raised++;recorded+=scale*(exp(mx)-exp(bestVal));
        bestVal=mx;best=trial;
    }
    if(alter&&mx>kbest){
        lo=min(lo,max(0,q.a-1));hi=max(hi,min(n,q.d+1));
        saved++;keep=trial;kbest=mx;return true;
    }
    return false;
}
}
