from pathlib import Path
import re
p=Path('src');a=(p/'MacroAffine-live.cpp').read_text()
needle='bool run(Plan&out,const Plan&a,double stop){\n if(n<24'
assert a.count(needle)==1
a=a.replace(needle,'}\n'+(p/'forced_projection.inc').read_text()+'\nnamespace MacroAffine {\n'+needle)
needle='''       }
    }
 }
 paid+=cpu()-start;'''
assert a.count(needle)==1
a=a.replace(needle,r'''       }
       if(cpu()+.00062<stop){
          Plan mix;double now=cpu();
          if(ForcedProjection::run(mix,a,x,min(stop,now+.0045),top.value())){
#ifndef FORCED_HOLD
             top=mix;
#endif
          }
       }
    }
 }
 paid+=cpu()-start;''')
a=a.replace('min(LIMIT-.45,cpu()+.048)','min(LIMIT-.45,cpu()+.066)')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"FORCED_PROJECTION atlases %d arcs %d reachable %d affordable %d exact %d gains %d over %d maxCycle %d gain %.8f\n",
 ForcedProjection::atlases,ForcedProjection::arcs,ForcedProjection::reached,ForcedProjection::allowed,ForcedProjection::considered,
 ForcedProjection::won,ForcedProjection::over,ForcedProjection::largest,ForcedProjection::peak);''')
(p/'ForcedProjection-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
i=b.index('vector<int> group(const Plan&a,const Cursor&C,int pass)');j=b.index('namespace MacroAffine {',i);b=b[:i]+'}\n'+b[j:]
(p/'ForcedProjection-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
int k=Input::read(),len=Input::read(),mode=Input::read(),u=Input::read(),j=Input::read();bool ok=false;double loss=0.;int size=0;
if(k){
 vector<int> slots(k);for(int&q:slots)q=Input::read();
 AffineLease::Cursor C(a);auto raw=MacroAffine::extract(a,len,C);vector<MacroAffine::Slab> m;
 for(int q:slots)for(auto&p:raw)if(p.p==q){m.push_back(p);break;}
 MacroAffine::Lease x;int perm[MacroAffine::K];
 if(x.make(a,m)&&int(m.size())==k){
    if(mode==9)ok=ForcedProjection::run(out,a,x,cpu()+.16,a.value());
    else{
       ForcedProjection::Atlas z;
       if(z.init(x.h,mode,max(1,a.g),cpu()+.16)){
          ok=z.force(u,j,perm,loss,size)&&x.dispatch(out,a,perm,false);
       }
    }
 }
}else ok=MacroAffine::run(out,a,cpu()+.17);
const auto&q=ok?out:a;for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
fprintf(stderr,"FORCECASE %d %d %.8f %d %d %d\n",ok,size,loss,ForcedProjection::considered,ForcedProjection::won,ForcedProjection::over);
}
'''
(p/'ForcedProjection-replay.cpp').write_text(r)
