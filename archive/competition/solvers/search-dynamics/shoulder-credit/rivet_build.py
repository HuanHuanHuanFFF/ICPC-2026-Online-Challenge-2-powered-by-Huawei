"""Paid, fixed-native-ticket experiment for deliberately severe multiring programs and temporary physical contact locks."""
from pathlib import Path
import tempfile,argparse,subprocess,sys
here=Path(__file__).resolve().parent;p=argparse.ArgumentParser();p.add_argument('dst',type=Path);a=p.parse_args()
with tempfile.TemporaryDirectory()as dd:
 src=Path(dd)/'base.cpp';subprocess.run([sys.executable,str(here/'build.py'),str(src),'--warmtriad','--mode','fixed'],check=True);s=src.read_text()
def rep(u,v):
 global s
 assert s.count(u)==1,(u,s.count(u));s=s.replace(u,v)
rep('qk eU{','''
static int pristineNext[N],rivetNext[N],genHold[N],rivetCount=0,genCount=0,lockMin=1000;static long long stopAt=0,lockRejected=0,lockChecks=0,lockMiss=0;
static int rivetAlive(const ab& z,const int *table){int v=0;for(int i=1;i<n;i++)if(table[z.a[i]]==z.a[i+1])++v;return v;}
static int rivetCut(int a){int x=cur.a[a],y=cur.a[a+1];return x&&y&&rivetNext[x]==y;}
static void inspectGuard(){if(!rivetCount||aC>stopAt)return;if((aC&8191)==0){++lockChecks;int z=rivetAlive(cur,rivetNext);lockMin=min(lockMin,z);lockMiss+=z!=rivetCount;}}
qk eU{''')
rep('qj qt db(X h,Xd b,J c,J d,J nx){','qj qt db(X h,Xd b,J c,J d,J nx){if(rivetCount&&aC<=stopAt&&(rivetCut(a)||rivetCut(b)||rivetCut(c)||rivetCut(d))){++lockRejected;return;}')
s=s.replace('if(scReplay&&aC>=scWork)return;++aC;', 'if(scReplay&&aC>=scWork)return;++aC;inspectGuard();')
rep('int x=0,y=0,testWidth=0,testPin=0;', 'int x=0,y=0,testWidth=0,testPin=0,ax[3]{},ay[3]{};')
rep('int gap[3],left[3],right[3],job[6],','int ax[3],ay[3],gap[3],left[3],right[3],job[6],')
rep('while(old<=n)a.a[++h]=ref->a[old++];a.assess();','while(old<=n)a.a[++h]=ref->a[old++];if(genCount&&rivetAlive(a,genHold)!=genCount)return;a.assess();')
rep('tail0=q.a[a];head0=q.a[b+1];','tail0=q.a[a];head0=q.a[b+1];ax[0]=q.a[a];ax[1]=q.a[b];ax[2]=q.a[c];ay[0]=q.a[b+1];ay[1]=q.a[c+1];ay[2]=q.a[a+1];')
rep('p.testPin=__builtin_popcount((unsigned)met);p.testWidth=1;', 'for(int j=0;j<3;j++)if(met&(1<<j)){p.ax[j]=ax[j];p.ay[j]=ay[j];}p.testPin=__builtin_popcount((unsigned)met);p.testWidth=1;')
rep('if(k<=i||!ranker[k][i])continue;', 'if(k<=i||!ranker[k][i]||genHold[q.a[i]]||genHold[q.a[j]]||genHold[q.a[k]]||pristineNext[q.a[i]]==q.a[j+1]||pristineNext[q.a[j]]==q.a[k+1]||pristineNext[q.a[k]]==q.a[i+1])continue;')
rep('cK q=r.qO;a4 Zg=q;q.g3 zn','cK q=r.qO;if(rivetCount&&aC<=stopAt&&(rivetCut(q.a)||rivetCut(q.b)||rivetCut(q.c)||rivetCut(q.d))){++lockRejected;break;}a4 Zg=q;q.g3 zn')
start=s.index(' shoulder::init=root;',s.index('// Read just one previously witnessed feasible word.'));s=s[:start]+(here/'rivet_replay.inc').read_text();a.dst.write_text(s)
