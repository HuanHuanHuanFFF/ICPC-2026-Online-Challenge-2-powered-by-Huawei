// Each root is keyed by its left task ID. A successful exchange reactivates
// the changed boundaries, independent of where those tasks have moved.
struct Frontier{
    int list[N],count=0;
    int failures[N]{};
    bool hot[N]{};
    void wake(int x){
        failures[x]=0;
        if(!hot[x]){
            list[count++]=x;
            hot[x]=true;
        }
    }
    void touch(const Route &old,int extra){
        for(int j=0;j<=n;++j){
            int x=old.a[j];
            int i=x?pos[x]:0;
            if(old.a[j+1]!=cur.a[i+1]){
                wake(x);
                if(extra){
                    if(i)wake(cur.a[i-1]);
                    if(i<n)wake(cur.a[i+1]);
                }
            }
        }
    }
    int choose(int freq,int cool){
        int h=rnd(n+1);
        if(count && rnd(8)<freq){
            int k=rnd(count);
            int x=list[k];
            list[k]=list[--count];
            hot[x]=false;
            return x?pos[x]:0;
        }
        int tour=rnd(6);
        auto score=[&](int p){
            int x=cur.a[p];
            return tab[x][cur.a[p+1]].credit-cool*.21*min(8,failures[x]);
        };
        for(int j=0;j<tour;++j){
            int i=rnd(n+1);
            if(score(i)>score(h))h=i;
        }
        return h;
    }
};
long long attempts,closures,acceptedDepth,deeps;
void frontRun(double until,int width,int freq,int flags){
    Frontier active;
    attempts=closures=acceptedDepth=deeps=0;
    cur=best;refresh(1,n);
    priceEdges(cur.quality);
    double begin=elapsed();
    for(double t=begin;t<until;t=elapsed()){
        double p=(t-begin)/(until-begin);
        double temp=.43*exp(log(.052/.43)*p);
        for(int rep=0;rep<8;++rep){
            int h=active.choose(freq,flags&1);
            int v=rnd(12);
            int radius=v==0?51:v<5?22:11;
            if(!width && v<4)radius=-1-rnd(5);
            double discount=.70+.03*rnd(11);
            double jitter=(.026+.019*rnd(6)+temp*.35)*.55;
            int limit=flags&4?24:12;
            int steps=descend(h,limit,radius,discount,jitter,temp,width);
            ++attempts;
            if(steps){
                ++closures;acceptedDepth+=steps;deeps+=steps>1;
                if(flags||freq)active.touch(tree[0].s,flags&2);
            }else ++active.failures[cur.a[h]];
        }
    }
}
