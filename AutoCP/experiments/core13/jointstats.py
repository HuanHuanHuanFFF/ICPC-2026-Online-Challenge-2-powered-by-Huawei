"""Within-root paid-arc retention, conditional on a real positive closure.
Use one observation per positive-versus-negative pair. Train on other maps
only; keep all and expanded-only summaries separate because of selection."""
from probe import root
import csv,itertools,sys,os
os.environ['OPENBLAS_NUM_THREADS']='1'
import numpy as np

def features(x):
    s1,s2=x['single1'],x['single2']
    return np.array([x['key'],x['rank'],x['plain'],x['transport'],abs(x['transport']),
                     s1+s2,abs(s1-s2),max(0,x['interaction']),min(0,x['interaction'])])

def compare(x,m):
    if len(x)<4:return
    # Ridge-regularised pairwise logit; pairs enter as (winner-loser).
    data=np.array(x)
    fold=np.array(m)
    keep=[]
    for n in (5,7,9):
        out=np.zeros(len(fold))
        for g in set(m):
            a=data[fold!=g,:n]
            scale=np.sqrt(np.mean(a*a,axis=0)+1e-6)
            a=a/scale
            beta=np.zeros(n)
            for _ in range(16):
                p=1/(1+np.exp(np.clip(a@beta,-40,40)))
                step=np.linalg.solve((a.T*(p*(1-p)))@a+np.eye(n)*2,a.T@p-2*beta)
                beta+=step
                if np.linalg.norm(step)<1e-6:break
            out[fold==g]=(data[fold==g,:n]/scale)@beta
        keep.append(np.logaddexp(0,-out))
        print(n,'acc',round(float(np.mean(out>0)),5),'loss',round(float(np.mean(keep[-1])),6))
    print('maps with lower loss using joint',sum(np.mean(keep[2][fold==g])<np.mean(keep[1][fold==g]) for g in set(m)),len(set(m)))

def main():
    groups=[]
    for f in sorted((root/sys.argv[1]).glob('*.csv')):
        with f.open()as log:
            for _,a in itertools.groupby(csv.DictReader(log),key=lambda r:r['turn']):
                groups.append((f.stem,[{k:float(v) for k,v in x.items()}for x in a]))
    print('roots',len(groups))
    for actual in (False,True):
        x=[];m=[];cnt=[0]*5
        for tag,g in groups:
            if actual:g=[z for z in g if z['expanded']]
            for z in g:
                cnt[0]+=1
                cnt[1]+=z['label']>0
                cnt[2]+=z['interaction']>1e-5
                cnt[3]+=z['interaction']< -1e-5
                cnt[4]+=z['label']>0 and z['interaction']>1e-5
            for u,v in itertools.permutations(g,2):
                if u['label']<=v['label']:continue
                x.append(features(u)-features(v));m.append(tag)
        print('expanded only',actual,'rows hits positive negative hit_positive',cnt,'pairs',len(x))
        compare(x,m)

if __name__=='__main__':main()
