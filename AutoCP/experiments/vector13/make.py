"""Generate named experiments by localized substitutions on V14."""
from pathlib import Path

here=Path(__file__).resolve().parent


def one(s,a,b,n=1):
    assert s.count(a)==n, (s.count(a),a)
    return s.replace(a,b)


def splice(s,a,b,replacement):
    i=s.index(a)
    j=s.index(b,i)
    return s[:i]+replacement+s[j:]


def inc(name):
    return (here/(name+'.hpp')).read_text(encoding='utf8')+'\n'


def threshold(s):
    # No gain below the closure floor is ever accepted. Likewise, every live
    # branch entry must meet the branch floor at the current or a later node.
    s=one(s,'        Selector<true> take{discount,jitter,prefix,{},{}};', '''        Selector<true> take{discount,jitter,prefix,{},{}};
        take.close.rank=max(cutoff,finish.rank);
        take.next.rank=take.close.rank-.3500000001;''')
    s=one(s,'next.rank=branch[3].rank;', 'next.rank=max(next.rank,branch[3].rank);')
    return s


def cold(s):
    s=one(s,'    template<bool filter>\n    inline void trial', '''    __attribute__((noinline))
    void submit(int p,int q,int r,double gain,double priority,int h,bool filter) {
        if(filter&&!lens::legal(p,q,r))return;
        if(gain>close.rank)close={gain,p,q,r,0};
        if(priority>next.rank)keep({priority,p,q,r,h,0,gain});
    }
    template<bool filter>
    __attribute__((always_inline)) inline void trial''')
    s=splice(s,'        // 链内不能重复添回', '    inline void operator()(int p,int q,int r)', '''        float credit=max(left.credit,max(mid.credit,right.credit));
        double priority;
        if(min(left.credit,min(mid.credit,right.credit))<0) {
            if(gain<=max(close.rank,1e-6)||credit<0)return;
            priority=-INF;
        } else {
            priority=gain+discount*credit+temperature*globalSearch::gumbel[rnd(16384)];
            if(!(priority>next.rank||gain>close.rank))return;
        }
        int h=credit==left.credit?p:credit==mid.credit?p+r-q:r;
        submit(p,q,r,gain,priority,h,filter);
    }
''')
    return s


def stream(s):
    s=one(s,'double unitCost;', '''double unitCost;
float rolls[16384];''')
    s=one(s,'void priceEdges(int quality) {', '''void priceEdges(int quality) {
    unsigned u0=233;
    for(int i=0;i<16384;++i){
        u0=u0*1664525+1013904223;
        rolls[i]=float(globalSearch::gumbel[u0>>18]);
    }''')
    s=one(s,'    Move branch[4]{};', '''    Move branch[4]{};
    unsigned cursor=rnd(16384);''')
    s=one(s,'unsigned cursor=rnd(16384);','unsigned cursor=unsigned(rnd(16384));')
    s=splice(s,'        float credit=max(left.credit,', '        int h=credit==left.credit?', '''        float credit=max(left.credit,max(mid.credit,right.credit));
        double priority=gain+discount*credit+temperature*rolls[(cursor++)&16383];
        if(!(priority>next.rank||gain>close.rank))return;
        if(min(left.credit,min(mid.credit,right.credit))<0){
            if(gain<=max(close.rank,1e-6)||credit<0)return;
            priority=-INF;
        }
''')
    return s


def stripe(s):
    s=stream(cold(threshold(s)))
    s=splice(s,'    template<bool filter>\n    __attribute__((always_inline)) inline void trial','    // 隔着固定窗',inc('stripe'))
    s=one(s,'        for(int k=1;k<=cap;++k) {', '''        auto row=visit.line(rev?j:h,rev?h:j,false);
        for(int k=1;k<=cap;++k) {''')
    s=one(s,'''            if constexpr(rev) visit(f,j,h);
            else visit(h,j,f);''','            row(f);')
    s=one(s,'        for(int r=h+1;r<=end;++r) {', '''        auto row=visit.line(p,h,false);
        for(int r=h+1;r<=end;++r) {''')
    s=one(s,'            visit(p,h,r);','            row(r);')
    s=one(s,'    lens::complete(u,v,width,take);', '''    auto row=take.line(u,v,true);
    lens::complete(u,v,width,row);''')
    import re
    s=re.sub(r'take\.template trial<true>\(([iuvt]),([iuvt]),([iuvt])\);',
             lambda m:'take(i);' if 'i' in m.groups() else 'row(t);',s)
    return s


def parameter(s):
    return one(s,'namespace defect {', '''#define PARAMETER_13
namespace defect {
int profile13;''')


def shape(s):
    s=parameter(stripe(s))
    return splice(s,'        if(style==1){','        while(size) {',inc('shape'))


def pocket(s):
    s=parameter(stripe(s))
    s=one(s,'constexpr int maxNodes=36;',inc('pocket')+'constexpr int maxNodes=36;')
    return splice(s,'        if(style==1){','        while(size) {',inc('pocket_gate'))


def front(s):
    return splice(s,'// 欠边是第一个断点','template<class Visit>\ninline void neighbors',inc('front'))


def fastapply(s):
    return one(s,'        return exchangeBlocks(p+1,q,q+gap+1,r,INF,flex?0:-1,false);', '''        if(gap)return exchangeBlocks(p+1,q,q+gap+1,r,INF,flex?0:-1,false);
        auto &a=cur.a;
        auto swapHead=[&](int i,int j){
            auto u=edge[a[i]][a[i+1]],v=edge[a[i]][a[j+1]];
            cur.risk+=v.risk-u.risk;
            cur.quality+=v.gain-u.gain;
        };
        cur.cost+=(sumLen[r]-sumLen[q])*(sumPrice[q]-sumPrice[p])
                 -(sumLen[q]-sumLen[p])*(sumPrice[r]-sumPrice[q]);
        swapHead(p,q);swapHead(q,r);swapHead(r,p);
        int temp[N];
        int *b=copy(a.begin()+q+1,a.begin()+r+1,temp);
        copy(a.begin()+p+1,a.begin()+q+1,b);
        ll u=sumLen[p],v=sumPrice[p];
        for(int i=p+1;i<=r;++i){
            int x=temp[i-p-1];a[i]=x;pos[x]=i;
            sumLen[i]=u+=len[x];sumPrice[i]=v+=price[x];
        }
#ifdef VERIFY_13
        Route check=cur;check.measure();
        if(check.quality!=cur.quality||check.risk!=cur.risk||check.cost!=cur.cost||(!flex&&cur.cost>budget))abort();
        for(int i=1;i<=n;++i){
            int x=a[i];if(pos[x]!=i||lo[x]>i||hi[x]<i)abort();
            for(int w:pred[x])if(pos[w]>=i)abort();
        }
#endif
        record(cur);return true;''')


def ribbon(s):
    s=parameter(fastapply(front(stripe(s))))
    return splice(s,'        if(style==1){','        while(size) {',inc('ribbon'))


def sieve(s):
    s=parameter(fastapply(front(stripe(s))))
    s=one(s,'// Outside arm h fixed.',inc('sieve')+'// Outside arm h fixed.')
    s=one(s,'int thin=abs(radius);','int thin=section(radius);',2)
    s=one(s,'            neighbors(node.h,extent,take);','''            if(!width&&extent>0){
                if(profile13==6)extent=min(extent,8);
                else if(profile13==7)extent=min(extent,6);
                else if(profile13>=10)extent=32;
            }
            neighbors(node.h,extent,take);''')
    return s


def compact(s):
    # Exact long long geometry; floats only rank candidates.
    s=one(s,'''        double base;
        float credit;''','''        float base,credit,unit,rate,heat;''')
    s=one(s,'''            double gain=base-dc*unitCost+b.value+(c.value-tab[x][j].value);
            double priority=gain+sel.discount*max(credit,max(b.credit,c.credit))
                            +sel.temperature*rolls[(sel.cursor++)&16383];''','''            float gain=base-float(dc)*unit+b.value+(c.value-tab[x][j].value);
            float priority=gain+rate*max(credit,max(b.credit,c.credit))
                            +heat*rolls[(sel.cursor++)&16383];''')
    s=one(s,'prefix+(e.value-tab[x][i].value)-tab[y][j].value,e.credit,test};',
          'float(prefix+(e.value-tab[x][i].value)-tab[y][j].value),e.credit,float(unitCost),float(discount),float(temperature),test};')
    return s


def inline(s):
    s=one(s,'    inline Sweep line(','    __attribute__((always_inline)) inline Sweep line(')
    s=one(s,'    __attribute__((noinline))\n    void submit', '    __attribute__((always_inline)) inline void submit')
    s=one(s,'            if(gain>sel.close.rank||priority>sel.next.rank)',
          '            if(__builtin_expect((gain>sel.close.rank)|(priority>sel.next.rank),false))')
    return s


def release(s):
    s=inline(fastapply(front(stripe(s))))
    s=one(s,'// CF2291A - V14 - search at controlled successor distance',
          '// CF2291A - vector13: V14 with cyclic line selection and thin-arm screening')
    s=one(s,'    int nlook=18;', '    constexpr int nlook=18;')
    s=one(s,'''        if(style==1){
            neighbors(node.h,extent<0?6:min(12,extent),take);
            fillPorts(node.h,take,5,9,10);
        }
        else {
            neighbors(node.h,extent,take);''','''        if(style==1){
            // Tie far targets to the best priced ports. Keep both directions.
            neighbors(node.h,4,take);
            fillPorts(node.h,take,5,4,4);
        }
        else {
            // Never truncate a long-thin draw. On local draws retain the full
            // exploration at the root and every fourth expanded state.
            if(!width&&extent>0&&at%4)extent=min(4,extent);
            neighbors(node.h,extent,take);''')
    s=one(s,'''        take.close.rank=max(cutoff,finish.rank);''', '''        // The closure needs to beat both thresholds. No branch below this
        // floor can enter the queue, even if it would win the local top 4.
        take.close.rank=max(cutoff,finish.rank);''')
    s=one(s,'float rolls[16384];', '''// One random starting point per state; subsequent perturbations are streamed.
float rolls[16384];''')
    s=one(s,'        if(gap)return exchangeBlocks','''        // Feasibility of these triples has already been established. Update
        // the original integer terms, independent of the line's proxy score.
        if(gap)return exchangeBlocks''')
    s=one(s,'template<bool forked>\nstruct Selector {','struct Selector {')
    s=splice(s,'        if constexpr (forked) {','    __attribute__((always_inline)) inline void submit','''        int i=3;
        while(i>0 && e.rank>branch[i-1].rank) {
            branch[i]=branch[i-1];
            --i;
        }
        branch[i]=e;
        next.rank=max(next.rank,branch[3].rank);
    }
''')
    s=one(s,'using Select=Selector<false>;', '')
    s=one(s,'Selector<true> take{','Selector take{')
    s=one(s,'int blocked[N], epoch;','')
    return s


def phased(s,on):
    """Preserve V14 draws and search geometry until the controlled orbit."""
    s=release(s)
    s=one(s,'    bool apply() const {','    bool apply(bool boost) const {')
    s=one(s,'        if(gap)return exchangeBlocks','        if(!boost||gap)return exchangeBlocks')
    s=one(s,'if(!m.apply())','if(!m.apply(boost))')
    s=one(s,'if(finish.apply())','if(finish.apply(boost))')
    s=one(s,'struct Selector {','template<bool boost>\nstruct Selector {')
    s=one(s,'unsigned cursor=unsigned(rnd(16384));','unsigned cursor=boost?unsigned(rnd(16384)):0;')
    s=one(s,'''            double gain=base-dc*unitCost+b.value+(c.value-tab[x][j].value);
            double priority=gain+sel.discount*max(credit,max(b.credit,c.credit))
                            +sel.temperature*rolls[(sel.cursor++)&16383];''','''            double gain,priority;
            float high=max(credit,max(b.credit,c.credit));
            if constexpr(boost){
                gain=base-dc*unitCost+b.value+(c.value-tab[x][j].value);
                priority=gain+sel.discount*high+sel.temperature*rolls[(sel.cursor++)&16383];
            }else{
                // Preserve V14 evaluation order and the exact draws per proposal
                // before orbit. The ring order determines the float additions.
                float A=tab[a[u]][a[v+1]].value-tab[a[u]][i].value;
                float B=b.value-tab[y][a[v+1]].value;
                float C=c.value-tab[x][j].value;
                double start=sel.prefix-dc*unitCost;
                gain=u>v?start+B+A+C:t<u?start+C+B+A:start+A+C+B;
                priority=min(credit,min(b.credit,c.credit))<0?-INF:
                    gain+sel.discount*high+sel.temperature*globalSearch::gumbel[rnd(16384)];
            }''')
    s=one(s,'template<bool tilted=false>', 'template<bool tilted=false,bool boost=false>')
    s=one(s,'        Selector take{','        Selector<boost> take{')
    s=one(s,'            neighbors(node.h,4,take);','            neighbors(node.h,boost?4:extent<0?6:min(12,extent),take);')
    s=one(s,'            fillPorts(node.h,take,5,4,4);','            fillPorts(node.h,take,5,boost?4:9,boost?4:10);')
    s=one(s,'if(!width&&extent>0&&at%4)', 'if(boost&&!width&&extent>0&&at%4)')
    if on:
        s=one(s,'if(!descend<true>(h,int(7+14*t)', 'if(!descend<true,true>(h,int(7+14*t)')
    return s


def make(s,tag):
    for t in tag.split('_'):
        if t=='gate':
            s=threshold(s)
        elif t=='cold':
            s=cold(threshold(s))
        elif t=='flow':
            s=stream(cold(threshold(s)))
        elif t=='line':
            s=stripe(s)
        elif t=='shape':
            s=shape(s)
        elif t=='pocket':
            s=pocket(s)
        elif t=='front':
            s=front(s)
        elif t=='fast':
            s=fastapply(s)
        elif t=='verify':
            s='#define VERIFY_13\n'+s
        elif t=='ribbon':
            s=ribbon(s)
        elif t=='sieve':
            s=sieve(s)
        elif t=='f':
            s=compact(s)
        elif t=='inline':
            s=inline(s)
        elif t=='release':
            s=release(s)
        elif t=='dual':
            s=splice(s,'template<class Visit>\ninline void neighbors','namespace lens {',inc('dual'))
        elif t in ('compat','phased'):
            s=phased(s,t=='phased')
        else:
            raise ValueError(t)
    return s
