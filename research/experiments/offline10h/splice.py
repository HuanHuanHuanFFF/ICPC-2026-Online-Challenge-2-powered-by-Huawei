"""T28. Full calendar and double transport pass, constant policy 4."""
import publish,odds
from lab import *
def header():
    h=odds.calendar()
    for a,b in [
        ('q,nx[N]','q'),(',same[N]',''),(',match[N][N]',''),('nx[x]=j+1==k?0:seq[q][j+1];',''),
        ('v=0,total=0','v,total=0'),('if(y&&t+1>=L[y]&&t+1<=R[y])v+=prob[x][t]*source[t+1];',''),('same[x]=v/total;','')]:
        h=one(h,a,b)
    s=(HERE/'odds.hpp').read_text()
    for a,b in [
        ('int mode;\n',''),('double sec,edge[N][N],mu[N],var[N],tot,excess;','double edge[N][N],mu[N],var[N];'),('int trigger;\n',''),
        ('if(mode==3||mode>=4)',''), ('if(mode>=4)',''),('double start=cpu();',''),
        ('if(!mode||n<2)return;',''),('if(mode!=1)calendar();','calendar();'),('mode==1?0.:',''),('mode==1?1.:',''),
        ('for(int i=0;i<=n;i++)excess+=abs(c[i]-1.);',''),
        ('double factor=mode==5?1.8:mode==6?-1.:mode==7?0.:mode==8?.45:1.;',''),
        ('edgeScale*factor*v','edgeScale*v'),('tot+=v*v;trigger+=v>.1;',''),('sec=cpu()-start;','')]:
        s=one(s,a,b)
    s='\n'.join(t.strip() for t in s.splitlines() if t.strip())
    return h+'\n'+s+'\n'
def integrate(s):
    s=one(s,'void chained(double end){',header()+'void chained(double end){')
    s=one(s,'fluxCredit();Learn::init();','fluxCredit();Odds::patch();Learn::init();')
    return s
def full():
    assert sha(publish.file('V209'))=='fbd0b1524b2eaa345f8c5c24414209eaa60ca979c973e42dade043e19acbd2ae'
    return integrate(publish.full('V209').decode()).encode()
if __name__=='__main__':
    data=full()
    x=publish.pack(data)
    print('length',len(data),len(x),publish.size(x))
    print('tokens',publish.hash_tokens(publish.release.expanded(x))==publish.hash_tokens(publish.release.expanded(data)))
