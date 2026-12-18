from pathlib import Path
p=Path('src')
a=(p/'OrthogonalIdeal-live.cpp').read_text()
k=a.index('namespace OrthogonalIdeal {')
a=a[:k]+(p/'ideal_interleave.inc').read_text()+a[k:]
old='''    Plan w;bool ok;
    {
       Window retain(S,p);
       ok=TeeterRoot::run(w,2,1+used%3,min(end,cpu()+.027));
       if(ok&&prefix(w,p)!=S)ok=false;
    }'''
assert a.count(old)==1
a=a.replace(old,r'''    Plan w;bool ok=IdealInterleave::run(w,a,S,p,min(end,cpu()+.0075));
    if(!ok&&cpu()+.007<end){
       Window retain(S,p);
       ok=TeeterRoot::run(w,2,1+used%3,min(end,cpu()+.018));
       if(ok&&prefix(w,p)!=S)ok=false;
    }''')
stats=r'''
fprintf(stderr,"IDEALINTERLEAVE attempts %d decoded %d dp %d geometry %d candidates %d feasible %d timecut %d discord %d cpu %.8f\n",IdealInterleave::attempts,IdealInterleave::decoded,IdealInterleave::states,IdealInterleave::geometric,IdealInterleave::shards,IdealInterleave::minFeasible,IdealInterleave::timeCut,IdealInterleave::disc,IdealInterleave::elapsed);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stats)
(p/'IdealInterleave-live.cpp').write_text(a)
r=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 int p=Input::read();IdealInterleave::Bit z;
 for(int i=0;i<p;++i)z.set(Input::read());if(!IdealInterleave::run(out,a,z,p,cpu()+.5))out=a;
'''+stats+r'''
 for(int i=1;i<=n;++i)printf("%d%c",out.a[i]," \n"[i==n]);
}
'''
(p/'IdealInterleave-replay.cpp').write_text(r)
