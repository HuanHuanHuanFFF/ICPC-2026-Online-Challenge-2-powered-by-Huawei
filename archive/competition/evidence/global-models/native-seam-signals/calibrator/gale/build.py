#!/usr/bin/env python3
"""Deterministic exact-owner overlay. Corpus ranking, paid sham, cutoff, activity counters.
Static builds are independent CPP23 text; competition size requires the separate verified token compactor."""
import argparse,hashlib,json,subprocess,sys
from pathlib import Path
H=Path(__file__).resolve().parent;C=H.parent;R=C.parents[3];sha=lambda b:hashlib.sha256(b).hexdigest()
p=argparse.ArgumentParser();p.add_argument('--tmp',type=Path,required=True);p.add_argument('--static',type=int,choices=range(4));p.add_argument('--pack',action='store_true');p.add_argument('--nofixed',action='store_true');p.add_argument('--skipcompile',action='store_true');a=p.parse_args();a.tmp.mkdir(exist_ok=True,parents=True);orig=R/'solvers/submitted/402677798-GaleBarge.cpp';src=orig.read_text();assert sha(orig.read_bytes())=='1f530676f841925e1b7d2f4e32ca1070b8981ae4b12101cf8dc2fe3106e30de3'
def fix(s,t):
    global src;assert src.count(s)==1,(s,src.count(s));src=src.replace(s,t)
diag=a.static is None
if diag and not a.nofixed:
    t=json.loads((C/'teacher-build.json').read_text());ref=a.tmp.parent/'fixed-teacher.cpp'
    if not ref.exists():raise SystemExit('First run ../build_teacher.py --tmp <PARENT_OF_--tmp>')
    assert sha(ref.read_bytes())==t['diagnostic_source_sha256'];src=ref.read_text()
fallback='calMode=[](){const char*s=std::getenv("CF_CAL_MODE");return s?std::atoi(s):3;}()'if diag else 'calMode='+str(a.static)
glob='int calL[N],calH[N];static short calAdj[N][N];'+('static int 'if diag else 'static constexpr int ')+fallback+';'
if diag:glob+='''static int calOX,calOV,calOK;
static bitset<N> calBorn[N],calSeen[N],calTaken[N];static ll calOffers,calNovelOffers,calAccepted,calNovelAccepted;'''
fix('qt read(){qT hM::read',glob+'qt read(){qT hM::read')
fix('Xi l Zt Xi r Zt','Xi l Zt Xi r Zt calL[i]=V[i].l;calH[i]=V[i].r;')
# Source arrays are filled after the original input-only window tighten, but save the original
# endpoints above preserve independent feature equivalence.
q=json.loads((C/'weights.json').read_text());wf=q['models']['relational'];co='static constexpr double ccf[22]={'+','.join(repr(wf[n])for n in q['feature_names'])+'};'
helper=(H/'scorer.inc').read_text()
if diag:helper=helper.replace('if(calMode&1)copy(newrow.begin(),newrow.end(),hy[u]);','''if(calMode&1)copy(newrow.begin(),newrow.end(),hy[u]);for(int i=0;i<t&&i<55;i++){int v=hy[u][i];if(rr[u][v]>55)calBorn[u].set(v);}''')
helper=co+'\n'+helper+'\n'
fix('J main(){read zn',helper+'\nJ main(){read zn'+(' if(std::getenv("CF_CAL_DUMP")){ie(Q+n*85000.);ncal::cook();for(int u=1;u<=n;u++){int z[N]={};for(int v=1;v<=n;v++)if(ncal::cc[u][v])z[ncal::cc[u][v]]=v;for(int i=1;i<=ncal::nout[u];i++)printf("%d ",z[i]);puts("");}return 0;} ' if diag else ' '))
fix('ie(Q+n*85000.);X fr','ie(Q+n*85000.);ncal::cook();X fr')
fix('W Xh-=wk Xh;}','W Xh-=wk Xh;if(calMode&2)W[x][y]+=(int)lround(.25*aa*calAdj[x][y]/1024.);}')
if diag:
    fix('cK v zd iN YU gl','cK v;calOX=calOV=0 zd iN YU gl')
    fix('v=hy Zc[aV(zf k,8+aV(48)))];','v=hy Zc[aV(zf k,8+aV(48)))];calOX=x;calOV=v;++calOffers;if(calBorn[x][v]){calSeen[x].set(v);++calNovelOffers;}')
    fix('v.apply()zd fT','v.apply();if(calOX&&ix[calOX]+1==ix[calOV]){++calAccepted;if(calBorn[calOX][calOV]){++calNovelAccepted;calTaken[calOX].set(calOV);}}zd fT')
    fix('zv res=ak?bq::dz(ah):am;','''zv res=ak?bq::dz(ah):am;int cn0=0,cn1=0,cn2=0,ct0=0,ct1=0,ct2=0;for(int u=1;u<=n;u++){ct0+=calBorn[u].count();ct1+=calSeen[u].count();ct2+=calTaken[u].count();}for(int i=1;i<n;i++){int u=res.a[i],v=res.a[i+1];cn0+=calBorn[u][v];cn1+=calSeen[u][v];cn2+=calTaken[u][v];}fprintf(stderr,"CAL_STRONG %d %lld %lld %lld %lld %d %d %d %d %d %d\\n",calMode,calOffers,calNovelOffers,calAccepted,calNovelAccepted,ct0,ct1,ct2,cn0,cn1,cn2);''')
name='strong-fixed'if diag and not a.nofixed else'strong-instrumented'if diag else 'GaleArcModel'+['Paid','Rank','Price','Full'][a.static]
sf=a.tmp/(name+'.cpp');sf.write_text(src)
if a.pack:
    # Owned ordinary source-token compactor, proof checks lexical expansion modulo invertible private renaming.
    # Inline its single extern marker dependency by inserting a no-op leading comment before the source.
    sys.path.insert(0,str(R/'solvers/search-dynamics/protected-continuation'));import pack
    # Only addition follows this final marker; zero renaming is needed for overlay identifiers.
    src=src+'\n// Contest-only proposal.\n'
    v=pack.pack(src);lhs=pack.pp(src);rhs=[pack.last_back.get(x,x)for x in pack.pp(v)]
    if lhs!=rhs:
        i=next((i for i,(x,y)in enumerate(zip(lhs,rhs))if x!=y),min(len(lhs),len(rhs)));raise AssertionError((i,lhs[i-9:i+10],rhs[i-9:i+10]))
    sf.write_text(v);print('verified',len(lhs),'complete preprocessed tokens; file bytes',sf.stat().st_size,flush=True)
if not a.skipcompile:subprocess.run(['g++','-std=gnu++23','-O2','-pipe',str(sf),'-o',str(a.tmp/name)],check=True)
print(name,sha(sf.read_bytes()),sf.stat().st_size)
