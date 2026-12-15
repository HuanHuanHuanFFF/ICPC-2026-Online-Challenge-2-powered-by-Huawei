from assemble import raw,replace,header
from pathprobe import prefix,test,add_meter
import sys

def inject(s):
    s=replace(s,'struct Move {','bool recall(int k);\nstruct Move {')
    s=replace(s,'    bool apply() const {\n        return exchangeBlocks(p+1,q,q+gap+1,r,INF,-1,false);','''    int replay=0;
    bool apply() const {
        if(replay)return recall(replay);
        return exchangeBlocks(p+1,q,q+gap+1,r,INF,-1,false);''')
    s=replace(s,'static Node tree[maxNodes];','static Node tree[maxNodes];\n'+header('core13/memory.hpp')+'''
bool recall(int k){
    ++library13::stat[(k-1)/2].extend;
    cur=library13::picked[k].target;
    refresh(1,n);
    record(cur);
    return true;
}
''')
    s=replace(s,'    tree[0].h=h;','''    tree[0].h=h;
    int root=cur.a[h];
    if(profile)library13::start();''')
    s=replace(s,'        Removed history[4*maxNodes];','        Removed history[4*maxNodes+50];')
    s=replace(s,'            ban(e.p);ban(e.q);ban(e.r);','''            if(e.replay){
                auto &w=library13::picked[e.replay].action;
                for(int j=0;j<w.size;++j)ban(library13::startpos[w.patch[j].x]);
                continue;
            }
            ban(e.p);ban(e.q);ban(e.r);''')
    s=replace(s,'        while(size) {\n            auto x=history[--size];','''        if(profile){
            if(!at)library13::replay(root,take);
            library13::save(root,at,take.close);
        }
        while(size) {
            auto x=history[--size];''')
    return s

if __name__=='__main__':
    s=test(inject(add_meter(prefix())))
    s=replace(s,'        profile=m;meter={};','''        profile=m;meter={};
        memset(library13::stat,0,sizeof(library13::stat));
        memset(library13::bank,0,sizeof(library13::bank));''')
    s=replace(s,r'<<meter.regain<<"\n";',r'''<<meter.regain;
        for(auto c:library13::stat)cerr<<" "<<c.saved<<" "<<c.requested<<" "<<c.match<<" "<<c.legal
            <<" "<<c.cross<<" "<<c.reverse<<" "<<c.extend<<" "<<c.kept<<" "<<c.gain;
        cerr<<"\n";''')
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
