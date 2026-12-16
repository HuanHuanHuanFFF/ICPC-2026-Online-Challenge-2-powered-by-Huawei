"""Compare exact conditional frontiers on each same real pair. Does not affect the actual decision clock."""
from pairbench import *
def make5(native,toll):
    s=make(native,toll)
    frag=(HERE/'flank.hpp').read_text()
    if native:
        frag=frag.replace('tryIt<true,true>','tryIt<true>').replace('tryIt<false,true>','tryIt<true>')
    s=one(s,'struct Repair {','bool boundaryNow;struct Repair {')
    s=one(s,'template<bool direct=false>void scan(',frag+'\ntemplate<bool direct=false>void scan(')
    s=one(s,'if(!(direct||pairtest)&&(arcMode','if(direct&&boundaryNow)return fullPivot(limit,limitPrice,basePrice);if(!(direct||pairtest)&&(arcMode')
    s=one(s,'scans[3]{},timing[3]{}','scans[5]{},timing[5]{}')
    s=one(s,'double xx[2],yy[2];ll work[3];bool actual=false;','double xx[3],yy[3];ll work[5];bool actual=false,alternate=false;')
    s=one(s,'for(int j=0;j<3;j++){\n  int mode=(j+count%3)%3;','for(int j=0;j<5;j++){\n  int mode=(j+count%5)%5;boundaryNow=mode>=3;')
    s=one(s,'}else actual=win(r);','''}else if(mode==2)actual=win(r);
  else if(mode==3){xx[2]=quote(a,r.next,1.e100);yy[2]=quote(b,r.alternate,1.e100);}
  else alternate=win(r);''')
    s=one(s,'scanned=stamp+work[2];','''if(xx[0]!=xx[2]||yy[0]!=yy[2]||work[0]!=work[3]||actual!=alternate||work[4]>work[3])abort();
 boundaryNow=false;scanned=stamp+work[2];''')
    s=one(s,'\\n",intent,count,changes',' %lld %lld %lld %lld\\n",intent,count,changes')
    s=one(s,'timing[2],steps,chains);','timing[2],steps,chains,scans[3],scans[4],timing[3],timing[4]);')
    return s
def show():
    rows=readcsv(HERE/'flankbench.csv')
    for native in ['0','1']:
        for c in [0,300,2000]:
            a=[q for q in rows if q['native']==native and int(q['exact'])>2*c*int(q['count'])]
            if not a:continue
            total=lambda k:sum(int(q[k]) for q in a)
            print(native,'min mean',c,len(a),total('count'),'exact',total('exact_ns')/total('full_ns'),'fast',total('fast_ns')/total('bound_ns'),'work',total('cut')/total('pruned'))
if __name__=='__main__':
    if len(sys.argv)==1:run(make5,'flank',[(0,1),(1,1)],'full cut full_ns bound_ns')
    show()
