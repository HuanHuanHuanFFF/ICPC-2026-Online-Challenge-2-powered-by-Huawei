// Probe two near-cap tables in isolation, with a known Smith-optimal answer.
int main() {
    for (int w : {22,3}) {
        n=w==22 ? 22 : 500;
        best=cheapest=Route();
        bestValue=-INF;
        fixedCost=0;
        Route inc,opt;
        rescue13::Slots slots;
        int at=0;
        for (int i=1;i<=n;i++) {
            before[i].reset(); after[i].reset();
            pred[i].clear(); succ[i].clear();
            goodPrev[i].clear(); goodNext[i].clear();
            len[i]=i; price[i]=1;
            fixedCost+=1+i;
            lo[i]=1; hi[i]=n;
            slots.push_back(i);
            opt.a[i]=i;
        }
        for (int r=w;r>=1;r--) for (int i=r;i<=n;i+=w) {
            inc.a[++at]=i;
            if (i>w) {
                succ[i-w].push_back(i);
                pred[i].push_back(i-w);
            }
        }
        inc.measure(); opt.measure();
        budget=opt.cost;
        prepare(); record(inc);
        chainPath::reverseOrder=false;
        chainPath::cover();
        assert(int(chainPath::chains.size())==w && cheapest.cost>budget);
        double st=elapsed();
        bool done=rescue13::weave(slots,0,4800000,st+0.001);
        cout<<"n="<<n<<" cutoff=0.001 t="<<elapsed()-st<<endl;
        assert(!done && cheapest.a==inc.a && cheapest.cost==inc.cost);
        st=elapsed();
        done=rescue13::weave(slots,0,4800000,st+4.2);
        cout<<"n="<<n<<" cutoff=4.2 t="<<elapsed()-st<<" done="<<done<<endl;
        assert(done && best.a==opt.a && best.cost==opt.cost);
    }
}
