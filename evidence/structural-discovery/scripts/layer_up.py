from pathlib import Path
root=Path(__file__).resolve().parents[1];p=root/'src/ForestBridge.inc';s=(root/'src/ForestBridge-v1.inc').read_text()
def rep(a,b):
 global s
 assert s.count(a)==1,(a,s.count(a));s=s.replace(a,b)
rep('int sweepMode=0;','int sweepMode=0,layers=2;')
rep(' struct Ranked{',(root/'src/LayerMethods.inc').read_text()+'\n struct Ranked{')
rep('vector<Offer> ret;bool used[N]{};int want=8+pick0(14);','vector<Offer> ret;bool used[N]{};for(auto [x,y]:guide){used[x]=used[y]=true;ret.push_back({x,y,wt(x,y)});}int want=std::min<int>(48,ret.size()+8+pick0(14));')
rep('t.init(phase+trial++);auto o=t.pool();Basis b;', '''int idx=phase+trial++;t.init(idx);t.guide.clear();bool two=layers>=2&&t.factor(idx);
  for(int side=0;side<1+int(two);++side){auto o=t.pool();Basis b;double keyBest=-1e100;vector<Offer> basisBest;ptU maskBest=0;''')
rep('ptU mask=w.choices;','''ptU mask=w.choices;
    if(two&&side==0){double rank=0;
      if(w.kind)rank=-1e9-w.total*.2e5-w.R+w.L;
      else{q.assess();rank=q.c>B?-1e8-double(q.c-B)*invB*1e5:q.value();}
      if(rank>keyBest){keyBest=rank;basisBest=o;maskBest=h.mask;}}''')
rep('if(!expanded)break;\n  }\n }','if(!expanded)break;\n  }\n  if(!two||side||keyBest<-1e90)break;t.flip(basisBest,maskBest);\n  }\n }')
p.write_text(s)
