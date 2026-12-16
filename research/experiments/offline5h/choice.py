"""Two-replica early choice with a paid budget. Does not retime the original schedule."""
from analyze import *
T=[.1,.25,.44,.7,1.,1.5,2.,2.5]
def effects2(rows):
    group=collections.defaultdict(list)
    for r in rows:
        if r['seconds']==5:group[r['case'],r['version']].append(r)
    out=[]
    for (case,ver),rr in sorted(group.items()):
        if len(rr)!=5:continue
        z,_=readcase(case)
        s=np.zeros((len(T),5,3))
        for i,r in enumerate(rr):
            a=records(r)
            for j,t in enumerate(T):
                for k,at in enumerate([t,5-t]):
                    idx=a['t'].searchsorted(at,side='right')-1
                    if idx>=0:
                        opt=bench.score(z,a['a'][idx].astype(int)-1)
                        assert opt['status']=='ok'
                        s[j,i,k]=opt['score']
                s[j,i,2]=r['score']
        for t,v in zip(T,s):
            cur=[];left=[];oracle=[];end=[];win=[];ceiling=[]
            for a,b in itertools.combinations(v,2):
                if b[0]>a[0]:a,b=b,a
                end0=(a[2]+b[2])*.5
                choose=(a+b)*.5 if a[0]==b[0] else a
                cur.append(choose[1]-end0);left.append(choose[2]-end0)
                oracle.append(max(a[1],b[1])-end0);ceiling.append(max(a[2],b[2])-end0)
                if b[2]!=a[2]:win.append(.5 if a[0]==b[0] else float(a[2]>b[2]))
            out.append(dict(case=case,version=ver,t=t,paid=np.mean(cur),free=np.mean(left),oracle=np.mean(oracle),
                            free_max=np.mean(ceiling),accuracy=np.mean(win) if win else .5,loss=np.mean(v[:,2]-v[:,1])))
    return out
def show(out):
    print(len(out),'groups by time')
    for ver in ['ALL']+BASE:
        print(ver,'t n paid lower upper free cutoff_max extra_max rank_accuracy truncation_loss')
        for t in T:
            h=[r for r in out if (r['version']==ver or ver=='ALL') and r['t']==t]
            x=graph_means(h,'paid')
            print(t,len(x),*(round(v,6) for v in [x.mean(),*bootstrap(x),*[np.mean([r[k] for r in h]) for k in ['free','oracle','free_max','accuracy','loss']]]))
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--save',type=Path)
    opt=p.parse_args()
    out=effects2(load('ref'));show(out)
    if opt.save:
        assert len(out)==len(T)*3*64
        table(opt.save,out)
