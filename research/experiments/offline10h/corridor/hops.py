"""C53 endpoint-only larger jumps via Held--Karp over the interior of each jump."""
from triple import *
def build_hops():
    src=(here/'jump.hpp').read_text()
    src=src.replace('layer[5]','layer[8]').replace('limit<=4','limit<=7').replace('int x[4]','int x[7]')
    a=src.index('                        do{')
    b=src.index('\n',src.index('}while(d>1&&next_permutation(x,x+d));'))
    src=src[:a]+r'''                        int pred[7]={},cnt=1<<d;
                        static int spent[128];
                        static Entry values[128][7];
                        for(int i=0;i<d;i++)for(int j=0;j<d;j++)if(pre[x[i]][x[j]])pred[j]|=1<<i;
                        spent[0]=u.s.output;
                        for(int mask=1;mask<cnt;mask++){
                            int lead=__builtin_ctz(mask),slot=t-d+__builtin_popcount(mask);
                            spent[mask]=spent[mask^(1<<lead)]+V[x[lead]].o;
                            for(int q=mask;q;q&=q-1){
                                int i=__builtin_ctz(q),prior=mask^(1<<i),y=x[i];
                                auto&h=values[mask][i];
                                h.value=-1.e100;
                                if((pred[i]&~prior)||slot<V[y].l||slot>V[y].r)continue;
                                auto take=[&](const Entry&prev,bool seed){
                                    auto e=E[prev.tail][y];
                                    double val=prev.value+e.g-risk*e.e;
                                    if(val>h.value)h={val,y,prev.prev,seed?U(y):(prev.word<<9)|y};
                                };
                                if(prior==0){
                                    for(int z=u.first;z<u.last;z++){
                                        auto parent=src.labels[z];parent.prev=z;take(parent,true);
                                    }
                                }else{
                                    for(int z=prior;z;z&=z-1){
                                        auto&r=values[prior][__builtin_ctz(z)];
                                        if(r.value>-1.e99)take(r,false);
                                    }
                                }
                                if(h.value<-1.e99)continue;
                                h.value-=fee*(ll(spent[prior])*V[y].p);++options;
                                if(mask!=cnt-1)continue;
                                if(serial[y]!=counter){
                                    serial[y]=counter;head[y]=dest.labels.size();dest.labels.push_back(h);
                                }else if(h.value>dest.labels[head[y]].value)dest.labels[head[y]]=h;
                            }
                        }'''+src[b:]
    dest=out/'hops.hpp';dest.write_text(src)
    c=(here/'jump.cpp').read_text().replace('"jump.hpp"','"hops.hpp"')
    c=c.replace('high[5]','high[8]').replace('fill_n(high,5','fill_n(high,8').replace('k>=4','k>=7').replace('d<=4','d<=7')
    c=edit(c,'for(int k=1;k<=ceiling;k++){','for(int k=4;k<=ceiling;k++){')
    a=c.index('        FILE*in=fopen(');b=c.index('fflush(log);',a)
    c=c[:a]+'        '+c[b:]
    dst=out/'hops.cpp';dst.write_text(c)
    assert not run(['g++','-std=gnu++23','-O3','-I.',str(dst),'-o',str(out/'hops.exe')],35)
    assert not run([str(out/'hops.exe'),'1300'],12)
def trial(width,filter,label,limit):
    loc=sorted((out/'oldpairs').glob('dev*.bin'))
    if filter:loc=[p for p in loc if p.stem in filter]
    base=out/label
    assert not run([str(out/'hops.exe'),str(width),str(out/'AL262-roots'),str(out/'c43'),str(base),*map(str,loc)],limit)
    old4={x['case']:x for x in read(out/'c47.csv') if x['j']=='-1' and x['k']=='4'}
    scores=read(base.with_suffix('.csv'))
    for x in scores:
        if x['k']=='4':assert abs(float(x['gain'])-float(old4[x['case']]['gain']))<1.e-8
    for k in range(4,width+1):
        a=[x for x in scores if int(x['k'])==k]
        print(k,len(a),sum(float(x['gain']) for x in a),sum(float(x['ns']) for x in a)/1.e9,sum(float(x['gain'])>float(old4[x['case']]['gain'])+1.e-8 for x in a))
    import jump
    jump.report(label)
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--build',action='store_true');p.add_argument('--width',type=int,default=7)
    p.add_argument('--only',nargs='+');p.add_argument('--label',default='c53');p.add_argument('--limit',type=int,default=65)
    a=p.parse_args()
    if a.build:build_hops()
    trial(a.width,a.only,a.label,a.limit)
