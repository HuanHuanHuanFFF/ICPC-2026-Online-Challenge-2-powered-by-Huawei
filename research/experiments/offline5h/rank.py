"""Does a charge help forecast survival of current arcs in independent long runs?"""
from analyze import *
import build
def build_tool():
    winner=build.original('AL262').read_text()
    assert winner.count('int main(){')==1
    s=winner.split('int main(){')[0]+'\n'
    driver=(HERE/'locks_driver.cpp').read_text().replace('#include "locks.hpp"',(HERE/'locks.hpp').read_text())
    p=build.SRC/'locks.cpp'
    p.write_bytes((s+driver).encode())
    build.compile_solver('locks',p,build.PARENTS['AL262'])
def run_tool(case,rows,k):
    raw=inputfile(case).read_bytes()+b'\n'+str(len(rows)).encode()+b'\n'
    raw+=b'\n'.join((' '.join(map(str,r['order']))).encode() for r in rows)+b'\n'
    proc=subprocess.run([str(BIN/'locks.exe'),str(k)],input=raw,capture_output=True,timeout=35,creationflags=PRIO)
    if proc.returncode:raise RuntimeError((case,proc.returncode,proc.stderr.decode(errors='replace')[-1300:]))
    parts=np.fromstring(proc.stdout.decode(),dtype=np.float64,sep=' ').reshape(len(rows),len(rows[0]['order'])-1,-1)
    ti=np.fromstring(proc.stderr.decode(),dtype=np.float64,sep=' ').reshape(len(rows),3)
    assert parts.shape[2]==10
    return parts,ti
def auc(s,y):
    p=int(y.sum());q=len(y)-p
    if not p*q:return np.nan
    ind=s.argsort()
    r=np.arange(len(s))+.5
    # midranks, accounting for ties
    v=s[ind];eq=v[1:]==v[:-1]
    if eq.any():
        b=np.r_[0,np.flatnonzero(~eq)+1,len(v)]
        r=np.repeat((b[:-1]+b[1:])*.5,np.diff(b))
    return (np.sum(r*y[ind])-.5*p*p)/(p*q)
def compare(case,rows,k):
    by={(r['version'],r['seed']):r for r in rows}
    short=[r for r in rows if r['seconds']==5 and (r['version'],SEED[7]) in by]
    if not short:return [],[]
    mat,ti=run_tool(case,short,k)
    out=[];dot=[]
    for i,r in enumerate(short):
        v=r['version'];order=r['order'];a=np.array(order)-1
        others=[q['order'] for q in short if q['version']==v and q['seed']!=r['seed']]
        assert len(others)==4
        l=by[v,SEED[7]]
        f=arc_counts(others)[a[:-1],a[1:]]
        y=arc_counts([l['order']])[a[:-1],a[1:]]
        raw,w,sj,sh,dj,dh,part,scale,span,cone=mat[i].T
        vals={'raw':raw,'W':w,'single':w-sj-sh,'marg':w-dj-dh,
            'half':w-.5*(dj+dh),'double':w-2*(dj+dh),'density':w-dj,'lag':w-dh,'early':w-part-dh,
            'singleJ':w-sj,'singleH':w-sh,'cost':-dj-dh,'consensus':f,'space':-span,
            'ALcone':w-np.minimum(scale*2.,cone*.22)}
        rec=dict(case=case,version=v,seed=r['seed'],base=y.mean(),init=ti[i,0],project=ti[i,1],flows=int(ti[i,2]),
                 share=float(sum(dj)/max(1.e-12,sum(dh+dj))))
        for name,x in vals.items():rec[name]=auc(x,y)
        out.append(rec)
        dot.append(np.stack([raw/scale,w/scale,sj/scale,sh/scale,dj/scale,dh/scale,part/scale,
                            np.minimum(cone/scale,3.),span/len(order),f,y],axis=1))
    return out,dot
def summary(out):
    print('n',len(out),'graphs',len(set(x['case'] for x in out)))
    if not out:return
    fields=list(out[0])[3:]
    for k in fields:
        vals=[r[k] for r in out];x=[r[k]-r['W'] for r in out]
        print(k,'% .6f'%np.nanmean(vals),'vsW % .6f'%np.nanmean(x),'wins',sum(q>0 for q in x))
    for case in sorted(set(r['case'] for r in out)):
        h=[r for r in out if r['case']==case]
        print(case,' '.join('%s %.4f'%(k,np.nanmean([r[k] for r in h])) for k in ['W','single','marg','lag','consensus','share']))
def fit(x,y,reg=.0001):
    w=np.zeros(x.shape[1])
    for k in range(12):
        p=1/(1+np.exp(np.clip(-x@w,-35,35)))
        g=x.T@(y-p)-reg*w
        h=x.T@(x*(p*(1-p))[:,None])+reg*np.eye(len(w))
        change=np.linalg.solve(h,g)
        w+=change
        if abs(change).max()<1.e-7:break
    return w
def sharefit(out,features):
    names=['raw','W','sj','sh','dj','dh','part','cone','span','cons','y']
    combos=[[1],[1,2,3],[1,4,5],[1,2,3,4,5],[1,8],[1,8,9],[1,8,9,2,3,4,5]]
    z=[];lab=[]
    for row,m in zip(out,features):
        # center per route, then fit linear ranking with balanced class weight by demeaning
        y=m[:,-1];lab.append(y)
        z.append(m[:,:-1]-m[:,:-1].mean(axis=0))
    sets=sorted(set(r['case'] for r in out))
    if len(sets)<4:return
    # Leave whole graph out, never treating arcs as independent uncertainty units.
    for cols in combos:
        fold=[];ww=[]
        for s in range(4):
            test=[i for i,r in enumerate(out) if sets.index(r['case'])%4==s]
            train=[i for i,r in enumerate(out) if sets.index(r['case'])%4!=s]
            x=np.vstack([z[i][:,cols] for i in train]);y=np.concatenate([lab[i] for i in train])
            w=fit(x,y)
            ww.append(w)
            fold.extend(auc(z[i][:,cols]@w,lab[i]) for i in test)
        print('/'.join(names[j] for j in cols),round(float(np.nanmean(fold)),6),np.mean(ww,axis=0).round(3))
def compute(k,save=None,fitmodel=False):
    groups=collections.defaultdict(list)
    for r in load('ref'):groups[r['case']].append(r)
    out=[];feats=[]
    for case,rows in sorted(groups.items()):
        if len(rows)!=24:continue
        x,m=compare(case,rows,k)
        out.extend(x);feats.extend(m)
    summary(out)
    if fitmodel:sharefit(out,feats)
    if save:
        assert len(out)==960
        table(save,out)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('-k',type=int,default=48)
    p.add_argument('--make',action='store_true')
    p.add_argument('--fit',action='store_true')
    p.add_argument('--save',type=Path)
    args=p.parse_args()
    if args.make:build_tool()
    compute(args.k,args.save,args.fit)
