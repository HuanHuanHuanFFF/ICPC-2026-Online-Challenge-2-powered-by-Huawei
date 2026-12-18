from pathlib import Path
import re
p=Path('src');a=(p/'AffineLease-live.cpp').read_text()
needle='vector<int> group(const Plan&a,const Cursor&C,int pass){'
assert a.count(needle)==1
a=a.replace(needle,(p/'affine_escrow.inc').read_text()+needle)
needle='''    int sol[WIDE],prev[WIDE];
    for(int f=1;f<=5&&cpu()+.0006<stop;++f){'''
assert a.count(needle)==1
a=a.replace(needle,r'''    array<int,WIDE> sol{},prev{};vector<array<int,WIDE>> gallery;
    for(int j=0;j<p.nK;++j)sol[j]=j;
    gallery.push_back(sol);
    auto remember=[&](){
       if(find(gallery.begin(),gallery.end(),sol)==gallery.end())gallery.push_back(sol);
    };
    for(int f=1;f<=5&&cpu()+.0006<stop;++f){''')
a=a.replace('p.linear(sol,max(1,a.g),mode,stop)','p.linear(sol.data(),max(1,a.g),mode,stop)')
a=a.replace('Plan q;++complete;','Plan q;++complete;remember();')
a=a.replace('p.candidate(q,a,sol)','p.candidate(q,a,sol.data())')
a=a.replace('''copy(sol,sol+p.nK,prev);
          if(p.linear(sol,max(1,a.g),mode,stop,prev)&&p.candidate(q,a,sol.data())){
             ++legal;
             if(q.value()>topP.value()+1.e-13)topP=q;
          }''',r'''prev=sol;
          if(p.linear(sol.data(),max(1,a.g),mode,stop,prev.data())){
             remember();
             if(p.candidate(q,a,sol.data())){ ++legal;
                if(q.value()>topP.value()+1.e-13)topP=q;
             }
          }''')
needle='''    }
 }
 seconds+=cpu()-begin;'''
assert a.count(needle)==1 and 'copy(sol' not in a
a=a.replace(needle,r'''    }
    int visited=0;
    for(size_t j=0;j<gallery.size()&&visited<13&&cpu()+.0007<stop;++j){
       for(size_t i=j+1;i<gallery.size()&&visited<13&&cpu()+.0007<stop;++i){
          const double now=cpu();Plan q;++visited;
          if(mix(q,a,p,gallery[j],gallery[i],min(stop,now+.0035),topP.value())){
#ifndef ESCROW_HOLD
             if(q.value()>topP.value()+1.e-13)topP=q;
#endif
          }
       }
    }
 }
 seconds+=cpu()-begin;''')
a=a.replace('#ifdef TRACE_CWEIR',r'''#ifdef TRACE_CWEIR
fprintf(stderr,"AFFINE_ESCROW pairs %d credited %d features %d withOver %d bothOver %d examined %d aboveParents %d lift %.8f\n",
 AffineLease::paired,AffineLease::fitted,AffineLease::circleMax,AffineLease::overparents,AffineLease::bothOver,
 AffineLease::profiles,AffineLease::bridgeWins,AffineLease::mixLift);''')
a=a.replace('min(LIMIT-.45,cpu()+.033)','min(LIMIT-.45,cpu()+.041)')
(p/'AffineEscrow-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'AffineEscrow-clean.cpp').write_text(b)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;
for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
int k=Input::read(),mode=Input::read();bool yes=false;ll L=0,U=0;
if(k>0){
 vector<int>P(k);for(int&i:P)i=Input::read();
 AffineLease::Cursor cur0(a);AffineLease::Problem t;
 if(t.make(a,cur0,P)){
    array<int,AffineLease::WIDE> one{},two{};
    if(mode){for(int i=0;i<k;++i)one[i]=Input::read();for(int i=0;i<k;++i)two[i]=Input::read();}
    else if(!t.linear(one.data(),max(1,a.g),0,cpu()+.12)||!t.linear(two.data(),max(1,a.g),1,cpu()+.12))return 2;
    yes=AffineLease::mix(out,a,t,one,two,cpu()+.25,-1e90);
 }
}else yes=AffineLease::run(out,a,cpu()+.15);
const auto&use=yes?out:a;
for(int i=1;i<=n;++i)printf("%d%c",use.a[i]," \n"[i==n]);
fprintf(stderr,"AFFINEPAIR %d %d %d %d %d %d %d\n",yes,AffineLease::fitted,AffineLease::circleMax,
 AffineLease::overparents,AffineLease::bothOver,AffineLease::profiles,AffineLease::bridgeWins);
}
'''
(p/'AffineEscrow-replay.cpp').write_text(r)
