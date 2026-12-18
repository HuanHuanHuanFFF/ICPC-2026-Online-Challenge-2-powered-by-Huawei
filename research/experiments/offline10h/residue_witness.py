"""T93. A two-coordinate bill from the 52.573-second sample; not a solver."""
from junction import *
def main():
    rows=read(HERE/'evidence/wait52.csv')
    z,h=run.readcase(rows[0]['case']);n=z.n
    assert all(t['input_sha']==h for t in rows)
    x,y=[list(map(int,t['order'].split())) for t in rows]
    old=sol(z,x);new=sol(z,y)
    a0=np.array(x)-1
    order=np.r_[0,np.argsort(a0)[np.array(y)-1]+1]
    B=np.roll(order,-1)[np.argsort(order)];f=(B-1)%(n+1)
    J=np.where(f!=np.arange(n+1))[0].tolist()
    P=np.r_[0,np.cumsum(z.p[a0])];O=np.r_[0,np.cumsum(z.o[a0])]
    H=np.eye(len(J),dtype=np.int64);v=np.zeros(len(J),dtype=np.int64)
    for t in order:
        if f[t]==t:continue
        for s,i in [(-1,f[t]),(1,t)]:
            k=J.index(i);H[k]+=s*v;v[k]+=s
    assert np.all(v==0) and np.all(H==-H.T)
    i,j=np.argwhere(H==1)[0]
    u=-H[j];w=H[i]
    assert np.array_equal(np.outer(u,w)-np.outer(w,u),H)
    A=[int(u@v[J]) for v in [P,O]];C=[int(w@v[J])for v in [P,O]]
    extra=A[0]*C[1]-A[1]*C[0];paid=int(P@O[f]-O@P[f])
    assert extra==165353113 and extra+paid==new[2]-old[2]
    write(HERE/'evidence/t93-witness.csv',[dict(cut=k,next=int(f[k]),p=int(P[k]),o=int(O[k]),a=int(u[t]),b=int(w[t])) for t,k in enumerate(J)])
    print(A,C,paid,extra,new[2]-old[2])
if __name__=='__main__':main()
