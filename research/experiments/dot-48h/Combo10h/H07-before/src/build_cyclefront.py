from pathlib import Path

p=Path('src')
core=p.joinpath('cycle_front.inc').read_text()
s=p.joinpath('AL262-Quay.reference.cpp').read_text().split('int main(){',1)[0]+core
p.joinpath('CycleFront-replay.cpp').write_text(s+r'''
int main(){read();Plan a,b;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();for(int i=1;i<=n;++i)b.a[i]=Input::read();b.assess();
 int time=Input::read(),cap=Input::read();Plan v;bool r=CycleFront::run(v,a,b,11,cap,cpu()+.001*time);
 fprintf(stderr,"CYCLEFRONT win %d cycles %d width %d layers %d live %d items %d badDAG %d badCost %d used %d cpu %.7f\n",r,CycleFront::cycles,
 CycleFront::width,CycleFront::completed,CycleFront::topLive,CycleFront::items,CycleFront::badDAG,CycleFront::badCost,CycleFront::bestCount,CycleFront::paid);
 if(r)for(int i=1;i<=n;++i)printf("%d%c",v.a[i]," \n"[i==n]);
}
''')
s=p.joinpath('GalleryQuay-live.cpp').read_text();i=s.index('namespace Gallery {')
s=s[:i]+core+s[i:]
a='''   if(SparsePareto::solve(q,best,d.a,min(end-.04,start+.005),14,24)){
     ++complete;
     if(q.value()>bestVal+1.e-13){'''
assert s.count(a)==1
s=s.replace(a,r'''   bool found=SparsePareto::solve(q,best,d.a,min(end-.058,start+.005),14,24);
   complete+=found;
   if(cpu()+.0029<start+.011&&end-cpu()>.10){
      Plan r;
      if(CycleFront::run(r,best,d.a,7,12,min(end-.058,start+.011))&&(!found||r.value()>q.value()+1.e-13)){q=r;found=true;}
   }
   if(found){
     if(q.value()>bestVal+1.e-13){''')
s=s.replace('Gallery::report();',r'''Gallery::report();fprintf(stderr,"CYCLEFRONT lastCycles %d lastWidth %d picked %d ended %d items %d time %.7f\n",CycleFront::cycles,CycleFront::width,CycleFront::bestCount,CycleFront::completed,CycleFront::items,CycleFront::paid);''')
p.joinpath('CycleFront-live.cpp').write_text(s)
