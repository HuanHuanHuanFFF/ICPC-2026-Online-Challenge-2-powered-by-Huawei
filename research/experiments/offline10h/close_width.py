"""Reprice the tangent maximizer when the threshold tangent alone does not decide."""
from cert_waits import *
def solve2():
    exe=BIN/'limit52.exe';assert exe_info('limit52')['source_sha']==build.sha(driver().encode())
    table=read(HERE/'evidence/wait-limits.csv')
    rows=[]
    for q in table:
        if q['lo']==q['hi']:continue
        c=q['case'];i=int(q['index'])
        z,h=run.readcase(c);t=loadraw(c,100,7,z.n)['a']
        root,target=t[i-1].tolist(),t[i].tolist()
        for k in range(int(q['lo']),int(q['hi'])):
            cut=[0]*k;d=target;tp=sol(z,target);old=tp
            for j in range(4):
                p=DATA/'centered.bin';binfile(z,[root,d],[(0,cut,0)],p)
                t0,out,e=invoke([exe],p)
                assert t0['exit']==0,e
                w=out.decode().split();d=list(map(int,w[11:]));u=sol(z,d)
                assert u[:3]==tuple(map(int,w[7:10])) and span(root,d)<=k
                y=tangent(z,old,u);r=compare(z,u,tp)
                rows.append(dict(case=c,index=i,k=k,step=j,D=old[0],bound=y,sign=r,quality=u[0],risk=u[1],cost=u[2],score=u[3],valid=int(u[2]<=z.B)))
                print(i,k,j,y,r)
                if (y==0 or r>=0) and u[2]<=z.B:break
                old=u
            assert y==0 and r<0 and u[2]<=z.B
    write(HERE/'evidence/wait-reprice.csv',rows)
if __name__=='__main__':solve2()
