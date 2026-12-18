from pathlib import Path
import sys

p=Path('src')
core=p.joinpath('slot_trellis.inc').read_text()
extra='--extras' in sys.argv
if not extra:
 a=core.index('void neighborPorts(');b=core.index('bool dominates(',a)
 core=core[:a]+core[b:]
 core=core.replace(' if(mutant&&cpu()+.0042<end)neighborPorts(f,base,w,mutant,min(end-.0028,cpu()+.0025));\n','')
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('SlotPorts-replay.cpp'if extra else 'SlotTrellis-replay.cpp').write_text(s+r'''
int main(){read();Plan a,b,c;
 for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 for(int i=1;i<=n;++i)b.a[i]=Input::read();b.assess();
 for(int i=1;i<=n;++i)c.a[i]=Input::read();c.assess();
 int w=Input::read(),cap=Input::read(),time=Input::read(),ports=Input::read();
 Plan v;bool ok=SlotTrellis::run(v,a,b,c,w,cap,cpu()+.001*time,ports);
 fprintf(stderr,"SLOTS win %d width %d added %d declined %d seeds %d expanded %d optimalSink %d ports %d total %.8f\n",ok,SlotTrellis::width,
 SlotTrellis::softEdges,SlotTrellis::ignored,SlotTrellis::contexts,SlotTrellis::expanded,SlotTrellis::completed,SlotTrellis::countExtra,SlotTrellis::paid);
 if(ok)for(int i=1;i<=n;++i)printf("%d%c",v.a[i]," \n"[i==n]);
}
''')
s=p.joinpath('GalleryQuay-live.cpp').read_text();i=s.index('namespace Gallery {')
s=s[:i]+core+s[i:]
a='''   if(SparsePareto::solve(q,best,d.a,min(end-.04,start+.005),14,24)){
     ++complete;
     if(q.value()>bestVal+1.e-13){'''
assert s.count(a)==1
s=s.replace(a,r'''   bool found=SparsePareto::solve(q,best,d.a,min(end-.062,start+.0049),14,24);
   complete+=found;
   int id=-1;double quality=-1e60;
   for(int j=0;j<min(13,kept);++j)if(j!=bestp&&deck[j].v>bestVal-.034&&now-deck[j].t<1.24){
     int added=0;const auto& z=deck[j].a;
     for(int t=1;t<=n;++t)added+=z.a[t]!=best.a[t]&&z.a[t]!=d.a.a[t];
     if(added<4||added>max(80,n/3))continue;
     const double merit=deck[j].v+.00013*min(36,added);
     if(merit>quality)quality=merit,id=j;
   }
   if(id>=0&&cpu()+.0049<start+.0148&&end-cpu()>.102){
      Plan r;if(SlotTrellis::run(r,best,d.a,deck[id].a,10,10,min(end-.062,start+.0148))&&(!found||r.value()>q.value()+1.e-13)){q=r;found=true;}
   }
   if(found){
     if(q.value()>bestVal+1.e-13){''')
s=s.replace('Gallery::report();',r'''Gallery::report();fprintf(stderr,"SLOTS width %d added %d declined %d ctx %d expanded %d accepted %d time %.7f\n",SlotTrellis::width,SlotTrellis::softEdges,SlotTrellis::ignored,SlotTrellis::contexts,SlotTrellis::expanded,SlotTrellis::accepts,SlotTrellis::paid);''')
if extra:
 s=s.replace('if(id>=0&&cpu()+.0049<start+.0148','if(cpu()+.0059<start+.0168')
 s=s.replace('d.a,deck[id].a,10,10,min(end-.062,start+.0148)','d.a,id<0?d.a:deck[id].a,10,10,min(end-.062,start+.0168),attempts%3==1?1:0')
p.joinpath('SlotPorts-live.cpp'if extra else 'SlotTrellis-live.cpp').write_text(s)
