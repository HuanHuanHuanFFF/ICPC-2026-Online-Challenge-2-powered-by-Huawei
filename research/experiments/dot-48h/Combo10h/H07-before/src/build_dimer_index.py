from pathlib import Path
p=Path('src')
base=p.joinpath('Dimer-live.cpp').read_text()
ref=base[base.index('namespace DimerEngine {'):base.index('void chained(double end){')]
s=ref
code=p.joinpath('dimer_index.inc').read_text()
a='void evaluate(const Bowl&f,Patch&q)';assert s.count(a)==1;s=s.replace(a,code+a)
s=s.replace('double end){\n const double t0=cpu();if(n<12','double end,int frames=0){\n const double t0=cpu();if(n<12')
a='for(int tick=0;cpu()<end;++tick){\n   double phase=clamp((cpu()-t0)/(end-t0),0.,1.);'
assert s.count(a)==1
s=s.replace(a,r'''#ifndef DIMER_INDEX_CONTROL
 IntervalIndex fast;fast.reset(f);
#endif
 for(int tick=0;frames?tick<frames:cpu()<end;++tick){
   double phase=frames?tick/double(frames):clamp((cpu()-t0)/(end-t0),0.,1.);''')
a='++checked;if(!permits(f,q))continue;++legal;evaluate(f,q);';assert s.count(a)==1
s=s.replace(a,r'''++checked;
#ifdef DIMER_INDEX_CONTROL
      if(!permits(f,q))continue;
#else
      if(!fast.permitted(f,q))continue;
#endif
      ++legal;evaluate(f,q);''')
a='apply(f,q);++adopted;';assert s.count(a)==1
s=s.replace(a,r'''apply(f,q);++adopted;
#ifndef DIMER_INDEX_CONTROL
      fast.reset(f);
#endif''')
dst=base.replace(ref,s);p.joinpath('DimerIndex-live.cpp').write_text(dst)
raw=base.split('namespace DimerEngine {',1)[0]
p.joinpath('DimerIndex-replay.cpp').write_text(raw+s+r'''
int main(){read();Plan root;for(int i=1;i<=n;++i)root.a[i]=Input::read();root.assess();
 int off=Input::read(),width=Input::read(),mode=Input::read(),steps=Input::read();Plan q;
 lists(Q+n*85000.);for(int i=0;i<65536;++i)logt[i]=log((i+.5)/65536.);
 if(!DimerEngine::solve(q,root,off,width,mode,cpu()+1.7,steps))q=root;
 fprintf(stderr,"DINDEX try %d allowed %d accepted %d record %d gain %0.9f cpu %.8f\n",DimerEngine::checked,DimerEngine::legal,
 DimerEngine::adopted,DimerEngine::increases,DimerEngine::peak,DimerEngine::elapsed);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);}
''')
p.joinpath('DimerIndex-scope.cpp').write_text(raw+s+r'''
int main(){read();Plan a;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int off=Input::read(),w=Input::read();
 DimerEngine::Bowl f{};if(!DimerEngine::setup(f,a,off,w))return 2;DimerEngine::rebuild(f,1,f.t);DimerEngine::IntervalIndex fast;fast.reset(f);
 for(int i=0;i<f.t-1;++i)for(int j=i+1;j<f.t;++j)for(int k=j;k<f.t;++k)for(int l=k+1;l<=f.t;++l){
   DimerEngine::Patch q{i,j,k,l};bool ok=fast.permitted(f,q);if(ok!=DimerEngine::permits(f,q))return 3;
   printf("%d %d %d %d %d",i,j,k,l,ok);
   if(ok){DimerEngine::evaluate(f,q);auto z=f;DimerEngine::apply(z,q);printf(" %lld %d %d",z.C,z.G,z.R);}
   puts("");
 }
}
''')
