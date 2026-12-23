"""Build original-input, one-TU solver / same-work causal and six-slot exhaustive diagnostics."""
from pathlib import Path
import sys,argparse,hashlib
here=Path(__file__).resolve().parent
p=argparse.ArgumentParser();p.add_argument('out',type=Path);p.add_argument('--mode',choices=['release','diag','fixed','audit','warm','atlas','polish','triage'],default='release');p.add_argument('--elastic',action='store_true');p.add_argument('--lifted',action='store_true');p.add_argument('--repay',action='store_true');p.add_argument('--triad',action='store_true');p.add_argument('--warmtriad',action='store_true');p.add_argument('--unpacked',action='store_true');a=p.parse_args()
if a.warmtriad:a.triad=True
if a.repay or a.triad:a.lifted=True
if a.lifted:a.elastic=True
base=here.parents[1]/'submitted/402677798-GaleBarge.cpp';bb=base.read_bytes();assert hashlib.sha256(bb).hexdigest()=='1f530676f841925e1b7d2f4e32ca1070b8981ae4b12101cf8dc2fe3106e30de3';s=bb.decode()
def sub(x,y):
 global s
 assert s.count(x)==1,(x,s.count(x));s=s.replace(x,y)
inc=(here/'shoulder.inc').read_text()
if a.elastic:
 s=s[:s.index('qd b7{')]+s[s.index('qd b8{'):];assert 'eu::fB' in s
 slip=(here/'elastic.inc').read_text().replace('static int shifts[13][N];','');inc=inc[:inc.index('struct Small {')]+slip+inc[inc.index('struct Candidate {'):]
 inc=inc.replace('static void prepare(', 'static int shifts[13][N];static void prepare(').replace('where[x]=t;prefixO[t]', 'where[x]=t;for(int d=-6;d<=6;d++)shifts[d+6][t]=shifts[d+6][t-1]+(t+d<V[x].l||t+d>V[x].r);prefixO[t]')
 inc=inc.replace('Small{}.solve(q,i,j,0,pairpick);','').replace('Small{}.solve(q,i,j,k,tripick);','Slip{}.solve(q,i,j,k);')
 inc=inc.replace('for(int i=0;i<p.names;i++)out.a[p.at[i]]=p.job[i];', 'int old=1,now=1,used=0;for(int g=0;g<3;g++){int h=p.at[2*g];while(old<h)out.a[now++]=q.a[old++];old+=2;while(used<p.at[2*g+1])out.a[now++]=p.job[used++];}while(old<=n)out.a[now++]=q.a[old++];if(now!=n+1||used!=6)return false;')
 # Replace the former native sparse-hole stage rather than adding the same work on top; every neutral rebase starts at the same shelf type.
 inc=inc.replace('if(arm==1)return;++adopted;', 'if(arm!=1)++adopted;').replace('shelf=ah;active=true;cur=ah=seed;ag=seed.value();', 'shelf=bq::dz(ah);active=true;\n#ifdef SHOULDER_DIAGNOSTIC\n if(arm==1)seed=ah;\n#endif\n cur=ah=seed;ag=seed.value();reset();for(int t=0;t<=n;t++)aO[cur.a[t]]=W[cur.a[t]][cur.a[t+1]];bq::a=bq::iX{};dt::aU=cur;dt::cp=true;')
 if a.mode=='atlas':
  assert not a.lifted
  aa=inc.index('  for(int u=0;u<rescue.cnt+meet.cnt;u++)');bb0=inc.index('\n }\n}\nstatic bool make',aa);inc=inc[:aa]+(here/'atlas_loop.inc').read_text()+inc[bb0:]
 if a.lifted:
  inc=inc[:inc.index('struct Slip {')]+(here/'lifted.inc').read_text().replace('static int shiftbad[73][N],offid[N];','')+inc[inc.index('struct Candidate {'):];inc=inc.replace('static int shifts[13][N];','static int shiftbad[73][N],offid[N];').replace('d=-6;d<=6;d++)shifts[d+6][t]=shifts[d+6][t-1]', 'd=-36;d<=36;d++)shiftbad[d+36][t]=shiftbad[d+36][t-1]')
  inc=inc.replace('at[6]{},job[6]{};', 'at[9]{},job[36]{};').replace('int x=0,y=0;', 'int x=0,y=0,testWidth=0,testPin=0;').replace('Slip{}.solve(q,i,j,k);', 'Lift{}.solve(q,i,j,k,1);Lift{}.solve(q,i,j,k,6);').replace('if(!(done&7)&&cpu()>=end)', 'if(cpu()>=end)')
  inc=inc.replace('int h=p.at[2*g];while(old<h)out.a[now++]=q.a[old++];old+=2;while(used<p.at[2*g+1])', 'int h=p.at[3*g];while(old<h)out.a[now++]=q.a[old++];old=p.at[3*g+1]+1;while(used<p.at[3*g+2])').replace('used!=6)return false;', 'used!=p.names)return false;')
  inc=inc.replace('if(arm!=1)++adopted;', 'winningWidth=p.testWidth;pinInitial=p.testPin;if(arm==1||p.quality<=ah.value()+1e-13)return;++adopted;')
  beg=inc.index('shelf=bq::dz(ah);active=true;');end=inc.index('dt::cp=true;',beg)+len('dt::cp=true;');inc=inc[:beg]+'if(p.quality<=ah.value()+1e-13)return;cur=seed;retain();reset();for(int t=0;t<=n;t++)aO[cur.a[t]]=W[cur.a[t]][cur.a[t+1]];'+inc[end:];inc=inc.replace('six=%.12f fina=%.12f', 'six=%.12f fina=%.12f winspan=%d nominee=%d span1pin=%.12f span1free=%.12f span6pin=%.12f span6free=%.12f lifted=%d').replace('tripick.quality,out.value());emit', 'tripick.quality,out.value(),winningWidth,pinInitial,fixedPin,fixedFree,liftPin,liftFree,attemptedLift);emit');inc=inc.replace('cpu()+.105','cpu()+.139')
 if a.triad:
  import triad_build;inc=triad_build.build(inc)
  if a.warmtriad:
   left=inc.index('struct Lift {');right=inc.index('struct Candidate {',left);inc=inc[:left]+(here/'triad_warm_lift.inc').read_text()+inc[right:];inc=inc.replace('Lift{}.solve(q,r.a,r.b,r.c,6);','').replace('d=-36;d<=36;d++','d=-4;d<=4;d++')
 if a.repay:
  import repay_build;inc=repay_build.build(inc)
 sub('qt fX(zB','\n'+inc+'\nqt fX(zB');start=s.index('qD qf gK=Y;');stop=s.index('qD qf fs=Y;',start);s=s[:start]+"qD qf gK=Y;if(!gK&&af>.38&&n>=8&&qp-bi>.22){gK=true;shoulder::entry(qp);bi=cpu();if(bi>=qp)return;af=(bi-qw)/(qp-qw);}"+s[stop:]
 if a.warmtriad:
  # First candidate whose three-contact circuit is picked immediately after the original warmup.
  # Preserve the verified original .38 sparse-hole solver and its full charge. All effects beyond the native edits below are in the new module.
  source=base.read_text();where=source.index('qd b7{');to=source.index('qd b8{');s=s.replace('qd b8{',source[where:to]+'qd b8{',1);ca=source.index('qD qf gK=Y;');cb=source.index('qD qf fs=Y;',ca);sa=s.index('qD qf gK=Y;');sb=s.index('qD qf fs=Y;',sa);s=s[:sa]+source[ca:cb]+s[sb:];sub('fX(bU zl','shoulder::entry(bU);fX(bU zl')
  if a.mode=='release':
   # Remove the now-unreferenced original shoulder nomination code in this release only.
   ia=s.index('struct Candidate {');ib=s.index('// Simultaneous cyclic contact nomination',ia);s=s[:ia]+s[ib:]
   # Positive-only treatment leaves the native archive unchanged when rejected, so its historical negative-entry fallback is unreachable.
   ia=s.index('static const ab& finish(const ab& q)');ib=s.index('\n}\n#pragma GCC pop_options',ia);s=s[:ia]+'static const ab& finish(const ab& q){return q;}'+s[ib:]
   # Fewer fields are live on the byte-limited warm production path; final native assess still validates the chosen word.
   s=s.replace('struct PermPick {double quality=-1e90;ll fee=0;int gain=0,risk=0,names=0,at[9]{},job[36]{};', 'struct PermPick {double quality=-1e90;int names=0,at[9]{},job[36]{};')
   s=s.replace('p.fee=a.c;p.gain=a.g;p.risk=a.e;', '').replace('return out.c==p.fee&&out.g==p.gain&&out.e==p.risk&&bT::fK(out);','return bT::fK(out);')
   s=s.replace('static ab shelf,seed;', 'static ab seed;').replace('static bool active=false;', '').replace('static int where[N],maskid[N],prefixO[N],prefixP[N],price[N][N];','static int where[N],maskid[N],price[N][N];').replace('prefixO[t]=prefixO[t-1]+V[x].o;prefixP[t]=prefixP[t-1]+V[x].p;','')
   s=s.replace('if(met==7&&p.quality>pairpick.quality)pairpick=p;', '').replace('pairpick=PermPick{};tripick=', 'tripick=').replace('static PermPick pairpick,tripick;','static PermPick tripick;')

else:
 sub('qt fX(zB','\n'+inc+'\nqt fX(zB');sub('fX(bU zl','shoulder::entry(bU);fX(bU zl')
sub('zv res=ak?bq::dz(ah):am;','zv res=shoulder::finish(ak?bq::dz(ah):am);')
if a.mode!='release':
 s='#define SHOULDER_DIAGNOSTIC\n'+s
 sub('J main(){read zn','J main(){shoulder::initdiag();read zn')
if a.mode in ('fixed','warm','audit','atlas','polish','triage'):
 sub('J main(){shoulder::initdiag();read zn','J native_original_main(){shoulder::initdiag();read zn')
 if a.mode=='fixed':
  sub('qj X zh{F clock()*(1./CLOCKS_PER_SEC zl','static bool scReplay=false;static long long scWork=1;extern long long aC,cN;qj X zh{if(scReplay)return max(double(aC)/scWork,double(cN)/4000000.)*4.52;F clock()*(1./CLOCKS_PER_SEC zl')
  sub('YV bf(Xd b,J d z1 aC;', 'YV bf(Xd b,J d){if(scReplay&&aC>=scWork)return;++aC;')
  sub('YV fb(YA j){++aC;', 'YV fb(YA j){if(scReplay&&aC>=scWork)return;++aC;')
  # Identical subset of native: discard only time-triggered sidecars from the common fixed-count replay.
  u=s.index('qD qf gK=Y;',s.index('qt fX(zB'));v=s.index('eU r{};r.ad=',u);s=s[:u]+s[v:]
  sub('qf wv=aR&&bq::h2(cN,af,qp);','qf wv=false;')
 if a.mode=='warm':
  # Replace only the internal warm-up temperature clock. 4096 attempts per warm chunk, native RNG.
  sub('qt eV(', 'static int scWarmChunks=128;qt eV(')
  sub('X f=(zh-qw)/(ax-qw z5', 'X f=double(hV)/scWarmChunks; if(')
 suffix=(here/('triad_audit.inc' if a.triad and a.mode=='audit' else 'repay_audit.inc' if a.repay and a.mode=='audit' else 'lift_audit.inc' if a.lifted and a.mode=='audit' else 'elastic_audit.inc' if a.elastic and a.mode=='audit' else a.mode+'.inc')).read_text()
 if a.lifted and a.mode=='fixed':suffix=suffix.replace('shoulder::last=made;', 'shoulder::winningWidth=p.testWidth;shoulder::pinInitial=p.testPin;shoulder::last=made;').replace('if(shoulder::arm>=2){', 'if(shoulder::arm>=2&&p.quality>root.value()+1e-13){')
 if a.repay and a.mode=='fixed':suffix=repay_build.append(suffix)
 s+='\n'+suffix
if a.mode=='release'and not a.unpacked:
 sys.path.insert(0,str(here.parent/'protected-continuation'));import pack
 import re,itertools
 # Bijection on private labels not used in the native code. The pp-equality check below inverts BOTH mappings.
 reserved=set(pack.pp(bb.decode()))|set(pack.lex(bb.decode()));all_names=set(pack.lex(s));used=reserved|all_names
 words="shoulder PermPick pairpick tripick maskid prefixP prefixO quality names price Small slots focalA focalB fixedG fixedR fixedC unary recruit select path count dfs solve prepare where risk need high low edge menuCap recruitCap offer Bucket rate spot Candidate active quote fee gain holder source seed shelf best base old from enter last pickedX pickedY slots depth collect make rescue meet prepare val recruitCap first second gather foci queue where prefixO prefixP Small picked requests early done edge select unary count offer prepare Candidate by need used right bound focalA focalB holder intSlots old inputs accepted short gq readmin from to initdiag strong".split()
 if a.elastic:words='Slip shifts origin width head tail outsum lengths unit host needs unary fixedBefore third homeMask fees innerFee outputs pay trace mark used depth arrived prev gain risk wide geometry here which point coreP before after localWord ref'.split()+words
 if a.warmtriad:words='lastunit inverseArc ranker shiftbad stagecut duplicate again choices label contact forceLinks perRing reportRing entry finish inside totalOld Lift srcB srcA owes host release peek sumP source trace pinned third gap lastunit geom6 geom4 count trace adopted stagecut forceLinks'.split()+words
 names=(c+d for c in 'KLMNUVW' for d in 'abcdefghijklmnopqrstuvwxyz0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZ' if c+d not in used)
 mp={name:next(names) for name in words if name in all_names and name not in reserved};backmap={v:k for k,v in mp.items()}
 short=re.sub(r'\b[A-Za-z_]\w*\b',lambda m:mp.get(m[0],m[0]),s)
 packed=pack.pack(short);orig=pack.pp(s);back=[backmap.get(x,x)for x in(pack.last_back.get(t,t)for t in pack.pp(packed))];assert orig==back,'expanded tokens differ';s=packed;print('verified expanded tokens',len(orig))
a.out.write_text(s);b=s.encode();print(a.mode,len(b),len(s.replace('\n','\r\n').encode()),hashlib.sha256(b).hexdigest())
