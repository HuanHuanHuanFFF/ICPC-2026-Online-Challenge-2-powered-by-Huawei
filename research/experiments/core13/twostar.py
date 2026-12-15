from pathprobe import prefix,test,add_meter
from assemble import replace,raw,header
import sys

def inject(s):
    s=replace(s,'    bool apply() const {\n        return exchangeBlocks(p+1,q,q+gap+1,r,INF,-1,false);',
          '''    int left=0,right=0;
    bool apply() const {
        if(left){
            bool ok=exchangeBlocks(p+1,left,left+1,q,INF,0,false)
                    &&exchangeBlocks(q+1,right,right+1,r,INF,0,false);
#ifdef BRAID_CHECK
            assert(ok);
            Route r=cur;r.measure();
            assert(r.cost==cur.cost&&r.quality==cur.quality&&r.risk==cur.risk&&cur.cost<=budget);
            for(int k=1;k<=n;++k){
                int x=r.a[k];
                assert(lo[x]<=k&&hi[x]>=k&&pos[x]==k);
                for(int y:pred[x])assert(pos[y]<k);
            }
#endif
            return ok;
        }
        return exchangeBlocks(p+1,q,q+gap+1,r,INF,-1,false);''')
    s=replace(s,'        Removed history[4*maxNodes];','        Removed history[5*maxNodes];')
    s=replace(s,'            if(e.gap) ban(e.q+e.gap);','''            if(e.gap) ban(e.q+e.gap);
            if(e.left){ban(e.left);ban(e.right);}''')
    s=replace(s,'constexpr int maxNodes=36;',header('core13/twostar.hpp')+'\nconstexpr int maxNodes=36;')
    s=replace(s,'        if(style==1){','''        int len=profile==1||profile==6?8:profile==2||profile==4||profile==7?13:24;
        bool wide=profile==6||profile==7;
        if(profile&&((profile==4||profile==5)?!at:profile==8?!rnd(3):true)){
            braid(node.h,len,take);
            if(wide)extent=min(7,abs(extent));
        }
        if(style==1){''')
    return s

if __name__=='__main__':
    s=test(inject(add_meter(prefix())))
    with (raw/(sys.argv[1]+'.cpp')).open('x',encoding='utf8')as f:f.write(s)
