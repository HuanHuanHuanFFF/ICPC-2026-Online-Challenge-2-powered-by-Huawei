from debt import *
import random,itertools,importlib.util,tempfile
m=importlib.util.spec_from_file_location('bn_small',here.parent/'switches/small.py');prev=importlib.util.module_from_spec(m);m.loader.exec_module(prev)
def run():
 R=random.Random(490135);cnt=collections.Counter()
 for n in range(4,10):
  for a in range(6):
   U=tuple(range(1,n+1));T=tuple(R.sample(U,n));other=[tuple(R.sample(U,n))for _ in range(3)];DG=[(x,y)for x in U for y in U if x<y and all(z.index(x)<z.index(y)for z in [T,*other])and R.random()<.13];txt='\n'.join([f'{n} 5 22000000',*[f'{R.randrange(1,101)} {R.randrange(220)} {R.randrange(1,160)} 5'for _ in U],*[' '.join(str(R.randrange(101))for _ in U)for _ in U],*[' '.join(f"0.{R.randrange(1000):03d}"for _ in U)for _ in U],str(len(DG)),*[f'{x} {y}'for x,y in DG],*[f'{min(w.index(x)for w in(U,T,*other))+1} {max(w.index(x)for w in(U,T,*other))+1}'for x in U]])+'\n'
   with tempfile.TemporaryDirectory()as td:
    p=Path(td)/'orig.in';p.write_text(txt);d=prev.Instance(p);assert all(d.judge(word(w))['valid']for w in(U,T,*other));r,cat,f=measure(d,U,T,other[:1],other[1:],True);N=cat[0].ep.N;pred=collections.defaultdict(set);vs={};lev={}
    for j,t in enumerate(cat,1):
     st,ed=prev.allstates(t.ep)
     for a,b in ed:
      if t.rev:a,b=b,a
      pred[b].add(a)
     for I,w in st.items():
      dep=N-I.bit_count()if t.rev else I.bit_count();assert w not in lev or lev[w]==dep;lev[w]=dep
      if w in vs:continue
      z=d.judge(word(w));assert z['valid'];ix=lambda a,b:(a-1)*n+b-1;A=[ix(a,b)for a,b in zip(w,w[1:])];D={e:sum([500000*(d.S[kk]-d.S[e])-f.g*(d.R[kk]-d.R[e])for ww in(U,T)for kk in[ix(a,b)for a,b in zip(ww,ww[1:])]])for e in A};X=f.vec(w);assert(X[2],X[3],X[4],X[5],X[10],X[11])==(sum(e not in f.known for e in A),sum(e not in f.A for e in A),sum(e not in f.B for e in A),sum(e not in f.known and D[e]>0 for e in A),sum(max(0,D[e])for e in A if e not in f.known),sum(D[e]for e in A if e not in f.known));vs[w]=(z['score'],X[2:])
     if j not in(2,6):continue
     ll=r['layers'][str(j)];ws=sorted(lev,key=lev.__getitem__)
     for h,lo,up in zip(H,ll['lo'],ll['up']):
      for k,(low,high)in enumerate(zip(lo,up)):
       best={};bound=-10**30
       for w in ws:
        s,marks=vs[w];value=marks[k]if h is None or s<f.w[1]*math.exp(-float(h))-1e-10 else bound;best[w]=max(value,min((best[x]for x in pred[w]),default=bound))
       truth=best[T];assert (low is None or low<=truth)and(high is None and truth==bound or high is not None and truth<=high),(h,k,low,truth,high);cnt['whole_fiber_event_side_joint_checks']+=1
    cnt['true_original_instances']+=1;cnt['explicit_union_words']+=len(vs)
 (here/'small.json').write_text(json.dumps(dict(src=sha(Path(__file__).read_bytes()),calculator=sha((here/'debt.py').read_bytes()),counts=cnt),indent=1)+'\n');print(cnt)
if __name__=='__main__':run()
