"""T18. Recenter the exact strict tangent cut on all actual improvements."""
from support import *
def main():
    pool=fetch();rows=[]
    for label in ['t18','t18b']:
        prev=read(HERE/'evidence'/(label+'.csv'))
        for r in prev:
            if float(r['delta'])<=1.e-9:continue
            c=r['case'];z,h=run.readcase(c);k=int(r['k'])
            roots=choose(z,pool[c],k)
            y=tuple(int(t)-1 for t in r['order'].split())
            assert abs(check(z,y)-float(r['score']))<1.e-9
            arcs=set(x for w in roots for x in successors(w))
            assert set(successors(y))<=arcs
            for i in range(3):
                if memory()<2450:return
                t=time.process_time();d=solve(z,[y]+roots,14,True)
                d.update(case=c,k=k,iteration=i,baseline=r['ref'],input_sha=h,cpu=time.process_time()-t)
                print(c,k,i,d['status'],d['delta'],flush=True)
                rows.append(d);write(HERE/'evidence'/'support-centers.csv',rows)
                if d['delta']<=1.e-9:break
                y=tuple(int(t)-1 for t in d['order'].split())
                assert set(successors(y))<=arcs
if __name__=='__main__':main()
