from mix import *
import importlib.util,tempfile
spec=importlib.util.spec_from_file_location('prevtiny',V/'named-bridges/small.py');prev=importlib.util.module_from_spec(spec);spec.loader.exec_module(prev)
def main():
 rng=random.Random(61847);cs=collections.Counter();examples={};mx={}
 for n in range(5,13):
  U=tuple(range(1,n+1))
  for it in range(30):
   T=tuple(rng.sample(U,n))
   if T==U:continue
   with tempfile.TemporaryDirectory()as td:
    f=Path(td)/'g';f.write_text(prev.generate(rng,n,U,T));d=prev.prev.Instance(f);A=Native(Track(d,U,T,'canonical_U'),T);B=Native(Track(d,U,T,'canonical_T'),U);X,ea=prev.prev.allstates(A.ep);Y,eb=prev.prev.allstates(B.ep);WA=set(X.values());WB=set(Y.values());bank=WA|WB;ja={w:d.judge(word(w))for w in bank};top=max(ja[w]['score']for w in bank);g=ja[max((U,T),key=lambda w:ja[w]['score'])]['quality_milli'];F,_=screen(A,B);AA=InputSide(d,A);BB=InputSide(d,B)
    for x,y in F:
     for k in F[x,y]:
      i,j=k[:2];prod_b,side=cmp(d,U,T,AA,BB,x,y,k,g,True);br=[{z for z in W if(z[i],z[j])==s}for W,s in((WA,(x,y)),(WB,(y,x)))];assert all(br)
      blk=[[{Wspan(z,i,j)[h]for z in bro}for h in range(3)]for bro in br];zz=[{tuple(w)for w in itertools.product(*ps)}for ps in blk]
      assert all({tuple(Wspan(z,i,j))for z in bro}==z0 for bro,z0 in zip(br,zz))
      common_all=bool(zz[0]&zz[1]);U0=[set().union(blk[0][h],blk[1][h])for h in range(3)]
      C={};fi=set()
      for src in itertools.product((0,1),repeat=3):
       for o in (0,1):
        for t in itertools.product(*(blk[s][h]for h,s in enumerate(src))):
         W=splice(t,x,y,o)
         if W not in C:C[W]=d.judge(word(W))
         assert C[W]['valid'];fi.add(W)
      bb=max(C[w]['score']for w in fi);fresh=len(fi-bank);cs['all_mixed_full_population_across_geometries']+=len(fi);cs['physically_new_words_across_geometries']+=fresh;cs['geometries_without_true_portal']+=int(not common_all);cs['no_portal_still_generates_new']+=int(not common_all and fresh>0)
      modes=['native_no_mix','one_source_may_flip','actual_mixed_label','all'];ts=[[[s.vals(h,j,z)for j,q in enumerate(s0)for z in range(len(q)+1)]for h,s0 in enumerate(s.traces)]for s in side];truth={}
      def add(k,z):truth[k]=max(truth.get(k,-1000),z)
      for src in itertools.product((0,1),repeat=3):
       for o in(0,1):
        for zzb in itertools.product(*(set(ts[ss][h])for h,ss in enumerate(src))):
         W=splice(zzb,x,y,o);s=C[W]['score'];add(('selector',o,*src),s);add('all',s)
         if len(set(src))==1:
          add('one_source_may_flip',s)
          if src[0]==o:add('native_no_mix',s)
         else:add('actual_mixed_label',s)
      assert all(abs(v['score']-truth[e])<1e-8 for e,v in prod_b['best'].items());cs['literal_small_all_trace_controls']+=len(truth)
      opt=max((v['score'],w)for w,v in C.items());vo=prod_b['best']['all'];cs['mix_beat_both_entire_original_charts']+=int(bb>top+1e-9);cs['fast_traces_beat_both_entire_charts']+=int(vo['score']>top+1e-9);cs['same_true_opt_in_two_extremal_traces']+=int(abs(vo['score']-bb)<1e-9)
      if fresh and (not common_all or not examples):
       p='absent'if not common_all else'present';phi=max((len(set(zip(w,w[1:]))-set(itertools.chain.from_iterable(zip(z,z[1:])for z in bank))),w) for w in fi-bank)
       if p not in examples or phi[0]>examples[p]['new_arcs']:examples[p]=dict(n=n,U=U,T=T,cells=[x,y,i,j],members=[list(v)for v in Wspan(next(iter(br[0])),i,j)],new_arcs=phi[0],word=phi[1],n_A=len(WA),n_B=len(WB),joint_source_without_markers=[len(z)for z in zz],local_pop=[[len(u)for u in z]for z in blk],all_mixed_words=len(fi),new_words=fresh)
      if vo['score']>top+1e-9 and vo['score']-top>mx.get('gain',0):mx=dict(n=n,U=U,T=T,physical_case=f.read_text(),cells=[x,y,i,j],source_best=top,mixed=vo,gain=vo['score']-top,has_whole_bridge=common_all)
      cs['matched_geometries']+=1
    cs['real_inputs']+=1
 print(dict(cs),'best physical',mx.get('gain'),flush=True);(here/'small.json').write_text(json.dumps(dict(source=sha(Path(__file__).read_bytes()),calculator=sha((here/'mix.py').read_bytes()),counts=cs,geometry_examples=examples,true_scored_mixed_best=mx),indent=1)+'\n')
if __name__=='__main__':main()
