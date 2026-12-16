"""T22g. Contract compulsory common chains before the potential is computed."""
from bound import *
import re
def packaged(k,period=2):
    s=build_new(k)
    def mix(t):
        return t.replace('O[','countO[').replace('P[','countP[').replace('C0','fixed0')
    i=s.index('void sorted0()');j=s.index('void setupBound(){')
    q=mix(re.sub(r'\bn\b','m',s[i:j]))
    q=one(q,'[](int x,int y)','[&](int x,int y)')
    q=one(q,'iota(ordinal+1,ordinal+m+1,1);','copy(first+1,first+m+1,ordinal+1);')
    q=one(q,'for(int x=1;x<=m;x++){','for(int ii=1;ii<=m;ii++){int x=first[ii];')
    q=one(q,'for(int y=1;y<=m;y++)c+=max<I>(0,I(countO[x])*countP[y]-I(countO[y])*countP[x]);',
          'for(int jj=1;jj<=m;jj++){int y=first[jj];c+=max<I>(0,I(countO[x])*countP[y]-I(countO[y])*countP[x]);}')
    s=s[:i]+(HERE/'shrink.hpp').read_text()+'\n'+q+s[j:]
    i=s.index('void setupBound(){');j=s.index('    struct Gate{')
    q=one(s[i:j],'if(!w0[n]){sorted0();tangents();}','shrink();sorted0();tangents();')
    q=mix(q.replace('h0[n]','h0[m]'))
    q=one(q,'for(int i=A[0];i;i=A[i])','for(int i=A[0];i;i=A[tailOf[i]])')
    s=s[:i]+q+s[j:]
    i=s.index('    inline I used(');j=s.index('        printf(')
    q=mix(s[i:j])
    for a,b in [
        ('memcpy(answer,order,sizeof order);','unpack();'),
        ('if(t!=n+1','if(t!=m+1'),('if(seen[y]||t>n)','if(seen[y]||t>m)'),
        ('follow(y,t+1','follow(tailOf[y],t+1'),
        ('!(t&3)','!(t&'+str(period-1)+')')
    ]:q=one(q,a,b)
    assert q.count('follow(0,1,fixed0,0,Q,0,')==2
    s=s[:i]+q.replace('follow(0,1,fixed0,0,Q,0,','follow(0,1,fixed0,0,Q+bonus,risk0,')+s[j:]
    return s
def benchmark(s,tag,label,prepare,small,loops):
    if prepare:compile_cpp(tag,s,(label,build.sha(s.encode())),flags=['-O3','-std=gnu++23','-march=native'])
    text=inspect.getsource(run2)+inspect.getsource(test_small)+inspect.getsource(real)
    ns=dict(globals())
    exec(text.replace("'bracket","'"+tag),ns)
    if small:ns['test_small']()
    if loops:ns['real'](loops)
if __name__=='__main__':
    a=argparse.ArgumentParser();a.add_argument('--k',type=int,default=1);a.add_argument('--make',action='store_true');a.add_argument('--test',action='store_true');a.add_argument('--real',type=int,default=0);a.add_argument('--period',type=int,default=2,choices=(1,2,4,8))
    z=a.parse_args();benchmark(packaged(z.k,z.period),f'chain{z.k}_{z.period}','T22g',z.make,z.test,z.real)
