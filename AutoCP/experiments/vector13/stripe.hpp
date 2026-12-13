    __attribute__((noinline))
    void finalist(int u,int v,int t,double gain,double priority,bool test) {
        int p,q,r;
        if(u>v)p=v,q=t,r=u;
        else if(t<u)p=t,q=u,r=v;
        else p=u,q=v,r=t;
        const auto &a=cur.a;
        float A=tab[a[p]][a[q+1]].credit, B=tab[a[r]][a[p+1]].credit, C=tab[a[q]][a[r+1]].credit;
        float high=max({A,B,C});
        if(min({A,B,C})<0) {
            if(gain<=max(close.rank,1e-6)||high<0)return;
            priority=-INF;
        }
        int h=high==A?p:high==B?p+r-q:r;
        submit(p,q,r,gain,priority,h,test);
    }
    // Fix one paid arc u→v. The remaining cut t is cyclically after v.
    // Its cost is the linear form dP L_t − dL P_t + const.
    struct Sweep {
        Selector &sel;
        int u,v,i,y;
        ll dL,dP,constant;
        double base;
        float credit;
        bool test;
        __attribute__((always_inline)) inline void operator()(int t) const {
            const auto &a=cur.a;
            ll dc=dP*sumLen[t]-dL*sumPrice[t]+constant;
            if(!flex&&dc>budget-cur.cost)return;
            int x=a[t],j=a[t+1];
            Arc b=tab[y][j],c=tab[x][i];
            double gain=base-dc*unitCost+b.value+(c.value-tab[x][j].value);
            double priority=gain+sel.discount*max(credit,max(b.credit,c.credit))
                            +sel.temperature*rolls[(sel.cursor++)&16383];
            if(gain>sel.close.rank||priority>sel.next.rank)
                sel.finalist(u,v,t,gain,priority,test);
        }
    };
    inline Sweep line(int u,int v,bool test) {
        const auto &a=cur.a;
        int x=a[u],i=a[u+1],y=a[v],j=a[v+1];
        ll dL=sumLen[v]-sumLen[u],dP=sumPrice[v]-sumPrice[u];
        Arc e=tab[x][j];
        return {*this,u,v,i,y,dL,dP,dL*sumPrice[u]-dP*sumLen[u],
            prefix+(e.value-tab[x][i].value)-tab[y][j].value,e.credit,test};
    }
