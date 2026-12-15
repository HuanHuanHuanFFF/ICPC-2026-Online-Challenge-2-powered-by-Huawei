namespace gate {
using namespace defect;
struct Tally{
    int count,chosen,violated,recovered,improved,after,tries;
} totals;
int mode;
bool pick(){
    int x=0,y=0;
    double top=-1.e50;
    bool windows=mode>=4&&mode<=6;
    if(mode==7||mode==8)windows=rnd(2);
    for(int j=0;j<40;++j){
        int i=choose(1,n);
        int a=cur.a[i];
        if(windows){
            int room=min(i-lo[a],hi[a]-i);
            if((lo[a]==1&&hi[a]==n)||room>16)continue;
            double key=.31*globalSearch::gumbel[rnd(16384)]-.044*room;
            if(key>top)top=key,x=a,y=0;
        }else for(int b:succ[a]){
            if(pos[b]-i>36||hi[a]<=lo[b]||(after[a]&before[b]).any())continue;
            double key=.25*globalSearch::gumbel[rnd(16384)]-.027*(pos[b]-i);
            if(key>top)top=key,x=a,y=b;
        }
    }
    if(!x)return false;
    u=x;v=y;
    l=lo[u];r=hi[u];on=true;
    if(v){
        auto erase=[](vector<int>&a,int x){
            auto k=find(a.begin(),a.end(),x);
            assert(k!=a.end());swap(*k,a.back());a.pop_back();
        };
        erase(succ[u],v);erase(pred[v],u);
    }else{
        lo[u]=max(1,l-22);hi[u]=min(n,r+22);
    }
    return true;
}
void reset(){
    if(v){
        succ[u].push_back(v);pred[v].push_back(u);
    }else lo[u]=l,hi[u]=r;
    on=false;
}
void solve(double until){
    priceEdges(best.quality);
    tree[0].edit={};
    // If all original windows are free, the artificially retained
    // tightened windows must still be respected inside each move.
    unrestricted=false;
    while(elapsed()<until){
        ++totals.count;
        cur=best;refresh(1,n);
        double high=bestValue;
        if(!pick())continue;
        ++totals.chosen;
        int length=mode==8?500:mode%3==2?245:120;
        bool seen=false,restored=false;
        int follow=pos[u];
        for(int i=0;i<length;++i){
            if(!(i&15)&&elapsed()>=until)break;
            double t=double(i)/length;
            violations=int(denied());
            int a=pos[u],b=v?pos[v]:a;
            if(v&&b<a)swap(a,b);
            int h=rnd(3)==0?follow:choose(max(0,a-16),min(n,b+15));
            if(v&&rnd(3)==0)h=a+rnd(b-a);
            if(!v&&rnd(4)==0)h=a-rnd(2);
            push=t<.32?(mode%3==0?.0:mode%3==1?1.4:2.7):t<.55?0.:-1.8;
            double temp=(mode==7?.8:.49)*exp(-2.6*t);
            int radius=rnd(4)==0?-2-rnd(3):rnd(2)?14:25;
            ++totals.tries;
            int steps=descend<true>(h,int(6+13*t),radius,.72+.03*rnd(10),.044+.13*temp,temp,0);
            if(steps){
                follow=h;
                if(denied())seen=true;
                else if(seen)restored=true;
            }
        }
        reset();
        totals.violated+=seen;totals.recovered+=restored;
        totals.improved+=bestValue>high;totals.after+=restored&&bestValue>high;
        assert(rescue13::valid(best));
    }
}
}
int main(int,char**argv){
    readInput();prepare();
    Route start;
    ifstream f(argv[1]);for(int i=1;i<=n;++i)f>>start.a[i];
    if(!f)return 2;
    start.measure();record(start);softBudget=budget;
    globalSearch::priceArcs();
    double dur=atof(argv[2]);int mask=atoi(argv[3]);
    for(int m=0;m<9;++m)if(mask>>m&1){
        gate::totals={};gate::mode=m;
        cur=best=start;bestValue=start.value();seed=0xc7778bb0d733f7aaULL;
        if(!m)defect::surge(elapsed()+dur,0);
        else gate::solve(elapsed()+dur);
        auto z=gate::totals;
        cerr<<m<<" "<<z.count<<" "<<z.chosen<<" "<<z.violated<<" "<<z.recovered<<" "
            <<z.improved<<" "<<z.after<<" "<<z.tries<<"\n";
        for(int i=1;i<=n;++i)cout<<best.a[i]<<(i==n?'\n':' ');
    }
}
