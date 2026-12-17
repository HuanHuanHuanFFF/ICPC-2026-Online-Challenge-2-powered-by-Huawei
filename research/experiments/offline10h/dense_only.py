"""T64b. Same information on the last small forced-matching example."""
from reroute import *
def dense():
    c,tag,lag,p,q=next(y for y in transitions(False) if y[0]=='dev3-dense480')
    z,h=run.readcase(c);goal=sol(z,q)[-1];cut,_=truth(p,q)
    assert len(cut)==99
    ans=[]
    for mode in [0,1,2]:
        if memory()<2170:print('drain');break
        (x,),t=solve(z,[p],[(0,cut,mode,65536)],'dense')
        y=x.pop('order');s=sol(z,y)
        hit=s[-1]+1.e-9>=goal
        ans.append(dict(case=c,tag=tag,input_sha=h,goal=goal,wait=lag,hit=int(hit),same=int(y==q),**x,**t,order=' '.join(map(str,y))))
        print(mode,x,hit,t,flush=True)
    if ans:write(HERE/'evidence/t64-deeper.csv',ans)
if __name__=='__main__':dense()
