from run import *
from check import np
def main():
    rows=[]
    for f in sorted(base.glob('bench[01]-*.in')):
        a=np.loadtxt(out/'angles'/(f.stem+'.err'))
        c=np.loadtxt(out/'wave'/(f.stem+'.err'))
        r=np.loadtxt(out/'costReplay'/(f.stem+'.err'))
        rows.append((a,c,r))
    a,c,r=(np.array(x) for x in zip(*rows))
    for j,q in enumerate(a[0,:,0]):
        y=a[:,j,1]-c[:,0]
        print('q%.2f gain %.5f se %.5f %d/24 cost %.6f t %.3f'%(q,y.mean(),y.std(ddof=1)/np.sqrt(len(y)),sum(y>1e-6),a[:,j,2].mean(),a[:,j,4].mean()))
    for tag,idx in [('all',slice(None)),('g0',slice(None,12)),('g1',slice(12,None))]:
        y=a[idx,1:,1].max(axis=1)-c[idx,0]
        print(tag,'envelope %.6f W %d time %.4f'%(y.mean(),sum(y>1e-6),a[idx,1:,4].sum(1).mean()))
    z=a[:,0,3]
    for s,v in [('seed',r[:,4]),('v7-tail',r[:,3]),('seed-tail',r[:,7])]:
        print('zero-only vs '+s,'mean cost change %.7f W %d L %d'%(np.mean(z-v),sum(z<v-1e-6),sum(z>v+1e-6)))
if __name__=='__main__':
    main()
