"""Recheck the principal M/H48 claims, offline. Default pure-only needs Python's standard library. Read the adjacent Chinese README for the private-data options.
No contest solver, Git write, network, permanent extracted file, or formal submission."""
from pathlib import Path
import argparse,hashlib,os,subprocess,sys,tempfile
if not __debug__:raise SystemExit('Please run with ordinary Python, not -O or PYTHONOPTIMIZE; this snapshot intentionally checks assertions.')
sys.dont_write_bytecode=True
def sha(b):return hashlib.sha256(b).hexdigest()
def main():
 a=argparse.ArgumentParser(description=__doc__);a.add_argument('--pure-only',action='store_true');a.add_argument('--extremal',action='store_true',help='also verify the unrestricted-budget and exact-budget raw-score extremal fixtures T689-691');g=a.add_mutually_exclusive_group();g.add_argument('--r-files',type=Path);g.add_argument('--repo',type=Path);h=a.add_mutually_exclusive_group();h.add_argument('--raw',type=Path,nargs=2,metavar=('CLUSTER470_IN','MIX500_IN'));h.add_argument('--h42-before',type=Path);a.add_argument('--pin',action='store_true',help='also check the 10 locked R/mix500 background/membership cells');a.add_argument('--ceiling',action='store_true',help='also verify the finite R/cluster470 top two, using all four original R blobs');a.add_argument('--expected-manifest');a.add_argument('--verbose',action='store_true');z=a.parse_args()
 do_R=bool(z.r_files or z.repo or z.raw or z.h42_before or z.pin or z.ceiling);assert not(z.pure_only and do_R),'--pure-only cannot be combined with private R input arguments'
 if do_R and (not(z.r_files or z.repo)or not(z.raw or z.h42_before)):a.error('use --r-files DIR or --repo REPO together with --raw CLUSTER MIX or --h42-before SNAPSHOT')
 top=Path(__file__).resolve().parent;receipt=sha((top/'SHA256SUMS').read_bytes())
 if z.expected_manifest and z.expected_manifest.lower()!=receipt:raise SystemExit('Unexpected snapshot manifest. Stopping before running any included verifier.')
 matches=[row.split('  ',1)[0]for row in (top/'SHA256SUMS').read_text().splitlines()if row.endswith('  VERIFY_AND_UNPACK.py')]
 if len(matches)!=1 or (top/'VERIFY_AND_UNPACK.py').is_symlink()or sha((top/'VERIFY_AND_UNPACK.py').read_bytes())!=matches[0]:raise SystemExit('Unexpected snapshot verifier bytes.')
 from VERIFY_AND_UNPACK import verify
 src=verify(top);print('Verified complete H48 snapshot; SHA256SUMS SHA256:',receipt,flush=True)
 keep={n:v for n,v in src.items()if n.endswith('.py')}
 env=dict(os.environ);env.pop('PYTHONPATH',None);env['OMP_NUM_THREADS']=env['OPENBLAS_NUM_THREADS']='1';env.update(GIT_NO_LAZY_FETCH='1',GIT_ALLOW_PROTOCOL='',GIT_TERMINAL_PROMPT='0',GIT_OPTIONAL_LOCKS='0')
 with tempfile.TemporaryDirectory(prefix='cf2291a-m48-')as d:
  temp=Path(d);ex=temp/'source';ex.mkdir()
  for n,b in keep.items():(ex/n).write_bytes(b)
  def run(path,args=(),check=None,caption=None):
   p=subprocess.run([sys.executable,'-E','-B',str(path),*map(str,args)],cwd=temp,env=env,stdout=subprocess.PIPE,stderr=subprocess.STDOUT)
   out=p.stdout.decode('utf-8',errors='replace')
   if p.returncode or(check and check.encode()not in p.stdout):raise SystemExit('Failed '+path.name+': '+out[-1600:])
   if z.verbose:print(out,end=''if out.endswith('\n')else'\n')
   if caption:print(caption,flush=True)
  def f(t):return next(ex.glob(f'verify_T{t}_*.py'))
  run(f(657),check='0.073677470850482',caption='T657: 250 fixed groups; every nonempty proper flip qualitatively loses, final H wins.')
  run(f(658),check='0.220608159029110',caption='T658: a different physical input attains both native bounds simultaneously.')
  run(f(673),check='-0.074256734309134',caption='T673: all 500! words feasible; two Pareto-frontier words, true third score verified.')
  run(f(678),check='77.959504700420',caption='T678: scattered switches change the native bound; the two-switch lower intermediates need not form a true primitive valley.')
  run(f(679),check='[49600002, 498] [496002, 498]',caption='T679: three or more switches obey the exact single/complement native identity; score needs its quality correction.')
  if z.extremal:
   run(f(689),check='88.143456520491383',caption='T689: physical two-switch single-fixture sharp bounds differ: contiguous 0.79800 versus scattered 88.14346.')
   run(f(690),check='69.551732740100519',caption='T690: three scattered switches, six strictly three-way inferior proper switches; sharp complete gain on a synthetic n=500 instance.')
   run(f(691),check='32.426165527694',caption='T691: an extra exact-budget requirement changes the single-fixture ceiling; verified by rational outward brackets.')
   run(f(697),check='all seven displayed parent and proper observations identical',caption='T697: seven identical 3-decimal observations, strict proper subsets, opposite joint decisions on small physical inputs.')
   run(f(698),check='4.233508379888322',caption='T698: seven matching 12-decimal observations coexist with opposite four-point-apart joint outcomes on two physical 500-job fixtures.')
   run(f(699),check='0.141855811525162 -0.141855811525162',caption='T699: seven native controls suffice for three or more fixed switches; omitting any proper control can flip the physical joint response.')
  if not do_R:return
  oids={'t59-proof.jsonl':'256c71a4aeb6fab19d44b5dcfa8a3ddf781166f6','t61-out.csv':'70d9215ee95fa0180f7882c0c8e6e0cec17d8d92'}
  if z.ceiling:oids.update({'t43-final.csv':'bc608acaf970f35923a55493f46266d0842ba636','t100-wins.csv':'38bbd110cbccd9eb7a70e92a3115f69a3ddc1b03'})
  r=temp/'original';r.mkdir()
  for name,oid in oids.items():
   if z.r_files:b=(z.r_files.expanduser().resolve()/name).read_bytes()
   else:
    p=subprocess.run(['git','--no-replace-objects','-C',str(z.repo.expanduser().resolve()),'cat-file','blob',oid],stdout=subprocess.PIPE,stderr=subprocess.PIPE,env=env)
    if p.returncode:raise SystemExit('The original R Git object '+oid+' is not available locally; no fetch will be attempted. Supply --r-files if available.')
    b=p.stdout
   assert hashlib.sha1(('blob %d\0'%len(b)).encode()+b).hexdigest()==oid;(r/name).write_bytes(b)
  if z.raw:cluster,mix=[x.expanduser().resolve()for x in z.raw]
  else:
   v=z.h42_before.expanduser().resolve();assert sha((v/'SHA256SUMS').read_bytes())=='f498152a95fbd24e46a9c8674a538fbf56e3d2d076ed32216f262488e6763ea2'
   assert sha((v/'UNPACK_AND_VERIFY.py').read_bytes())=='047f0a63e6abc9efb61472483d618d9621766bc3783e898cace5652b329c3042'
   old=temp/'h42-src';rd=temp/'raw';run(v/'UNPACK_AND_VERIFY.py',[old],check='Restored exact source')
   run(top/'REBUILD_H48_R_FIXTURES.py',['--helpers',old,'--output',rd],check='Wrote the two exact original fixtures')
   cluster,mix=rd/'dev3-cluster470.in',rd/'dev3-mix500.in'
  rr=r/'t61-out.csv';run(top/'CHECK_H48_FIXED_WITNESS.py',[cluster,r/'t59-proof.jsonl',rr],'0.000171334643179','T641: real synthetic input, independent all-pairs bill: standalone controls lose, joint +0.000171334643179.')
  run(f(662),[mix,rr],'0.008387986842','T662: three archived higher ends, all six one-sided complete controls worse in all three native metrics.')
  if z.ceiling:
   run(f(686),[cluster,r/'t59-proof.jsonl',r/'t43-final.csv',r/'t100-wins.csv',rr],'33.363436848561518','T686: reverse raw cluster record certificate; unique H first, Q second, any genuinely new nested step at least 0.004050237208 below Q.')
   run(f(694),[cluster,r/'t59-proof.jsonl',r/'t43-final.csv',r/'t100-wins.csv',rr],'0.000060378123167 -0.000006310316441','T694: real R four-word control check; mark just one private synthetic risk entry +.247 versus +.248 and the sign flips.')
   run(f(702),[r/'t43-final.csv'],'0.0191031410048054800','T702: the 25-second strict-rank gate would discard the stronger 120-second arm on two actual R charts; ties retained.')
   run(f(703),[r,cluster,mix],'0.016536508448','T703: on the two available raw fixtures, authentic short-run parents and retrospective one-sided controls checked separately (5 of 7 pairs).')
  if z.pin:
   run(f(669),[mix,rr],'-0.125423210678110','T669: 1,291 correct-traveler, fixed-backbone legal full words; all lose.')
   run(f(670),[mix,rr],'0.140208796768','T670: eight additional fixed membership/background cells; reciprocal preference survives all legal placements.')
   run(f(671),[mix,rr],'sign(all,noR,noG)','T671: actual pin-adjacent arcs unchanged within each treatment; fee changes and non-pin joins rechecked.')
   run(f(672),[mix,rr],'-0.000177134457811','T672: all four fixed words can remain legal while the best diagonal changes with B.')
if __name__=='__main__':main()
