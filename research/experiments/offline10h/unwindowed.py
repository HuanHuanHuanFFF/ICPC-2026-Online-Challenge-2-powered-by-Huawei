"""T47c. A no-positive-tangent certificate for every noncrossing odd-cycle forest.
Contains deliberately relaxed plans. Never pass these to a scorer as candidate tours.
"""
from weave import *
def main():
    rows=[]
    for c in dev(0,1,2,3):
        z,h,a,tags=triad.subset(c,'front2',1)
        q=SimpleNamespace(n=z.n,Q=z.Q,L=z.L,B=z.B,p=z.p,q=z.q,o=z.o,s=z.s,r=z.r,edges=z.edges,windows=np.tile([0,z.n-1],(z.n,1)))
        obs,t=query(q,a,'relaxed')
        x=obs[0];actual=sol(z,x['order'])
        if actual:assert x['gain']<1.e-10
        rows.append(dict(case=c,sha=h,positive=x['positive'],depth=x['deep'],relaxed=x['gain'],duration=x['ns'],states=x['visited'],**t))
    write(HERE/'evidence/t47-no-window.csv',rows)
    print(len(rows),sum(x['positive']==0 for x in rows),sum(x['relaxed'] for x in rows))
if __name__=='__main__':main()
