"""T51. Charge the forced adjacency regret of independent density-adjusted jobs."""
from bench10 import *
def integrate(s):
    head=(HERE/'rankloss.hpp').read_text()
    s=one(s,'int wk[N][N];',head+'\nint wk[N][N];')
    s=one(s,'Mast::load();','Mast::load();RankLoss::prior();')
    s=one(s,'W[x][y]-=wk[x][y];','''if(RankLoss::mode==9)wk[x][y]=RankLoss::correction(x,y);
if(RankLoss::mode==10)wk[x][y]+=RankLoss::correction(x,y);
W[x][y]-=wk[x][y];if(RankLoss::mode!=9&&RankLoss::mode!=10)W[x][y]-=RankLoss::correction(x,y);''')
    return one(s,'W[x][y]-=u[x]+v[y]-wk[x][y];','''W[x][y]-=u[x]+v[y]-wk[x][y]+((!good[x][y]&&RankLoss::mode!=9&&RankLoss::mode!=10)?RankLoss::correction(x,y):0);''')
def source():
    return harness(integrate(al()),'RankLoss',stats=r'''fprintf(stderr,"Loss %.9g %.9g %.0f %.0f\n",RankLoss::duration,RankLoss::full,RankLoss::hit,RankLoss::tried);''')
if __name__=='__main__':
    p=argparse.ArgumentParser();p.add_argument('--make',action='store_true');p.add_argument('--run',action='store_true')
    p.add_argument('--variants',default=','.join(map(str,range(13))));p.add_argument('--dev',default='0');p.add_argument('--slots',type=int,default=1)
    p.add_argument('--seconds',type=float,default=2.2);p.add_argument('--label',default='t51')
    o=p.parse_args()
    if o.make:modes('T51',source(),range(13))
    if o.run:
        jobs=panel(['T51_'+k for k in o.variants.split(',')],dev(*map(int,o.dev.split(','))),o.seconds,[1136987261,613549873] if o.label=='t51' else [301558613,2527800231])
        execute(o.label,jobs,o.slots);report(o.label,'T51_0',True)
