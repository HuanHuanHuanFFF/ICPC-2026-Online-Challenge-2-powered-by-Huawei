"""Create separately measured conditioning branch without changing the proved balanced cut."""
from pathlib import Path
p=Path('src')
a=(p/'CycleCut-live.cpp').read_text()
start=a.index('bool one(Plan&out,const Plan&a,const Plan&b,const CycleFrontier::Graph&g,')
end=a.index('bool run(Plan&out,const Plan&a,const Plan&b,double end){',start)
b=a[start:end]
b=b.replace('bool one(','int conditioned(',1).replace('double end,bool gonly){','double end,bool gonly,const int* fixed,int& conflict){',1)
b=b.replace('if(!m||cpu()+.0007>=end)return false;++rounds;','if(!m||cpu()+.0007>=end)return 0;++rounds;conflict=-1;')
b=b.replace(',link(y,i,0)','').replace(',link(i,y,0)','')
i=b.index(' for(int i=0;i<m;++i)for(const auto& q:g.row[i])')
b=b[:i]+r'''
 int flag[N];copy(fixed,fixed+m,flag);
 for(int x=0;x<m;++x)if(fixed[x]>=0){
    for(int y=0;y<m;++y)if(fixed[x]?implication[x][y]:implication[y][x]){
       if(flag[y]>=0&&flag[y]!=fixed[x])return -2;
       flag[y]=fixed[x];
    }
 }
 for(auto [x,y]:force)if(flag[x]<0&&flag[y]<0)link(x,y,0);
'''+b[i:]
s='if(!w)continue;'
assert count if (count:=b.count(s)) else False
b=b.replace(s,s+r'''
   if(flag[i]>=0&&flag[j]>=0)continue;
   if(flag[i]>=0){if(flag[i])u[j]+=w;continue;}
   if(flag[j]>=0){if(flag[j])u[i]+=w;continue;}
''',1)
b=b.replace('if(side[i]<0){','if(flag[i]<0&&side[i]<0){',1)
b=b.replace('else if(side[y]!=motive){++bad;return false;}','else if(side[y]!=motive){++bad;conflict=signs[x].size()>=signs[y].size()?x:y;return -1;}')
b=b.replace('for(int i=0;i<m;++i)terminal[i]=-2*u[i]*(1-2*side[i]);','for(int i=0;i<m;++i)if(flag[i]<0)terminal[i]=-2*u[i]*(1-2*side[i]);')
b=b.replace('for(auto [x,y]:force){if(side[x]!=side[y])return false;if(side[x])swap(x,y);net.add(x,y,inf);}','for(auto [x,y]:force)if(flag[x]<0&&flag[y]<0){if(side[x]!=side[y])return 0;if(side[x])swap(x,y);net.add(x,y,inf);}')
b=b.replace('for(int i=0;i<m;++i)if(terminal[i]>0)','for(int i=0;i<m;++i)if(flag[i]>=0)continue;else if(terminal[i]>0)')
b=b.replace('if((net.cut[h]>=0)^side[h])out.a[i]=b.a[i];','if(flag[h]>=0?flag[h]:((net.cut[h]>=0)^side[h]))out.a[i]=b.a[i];')
b=b.replace('return true;', 'return 1;').replace('return false;', 'return 0;')
b+=r'''
int splitTries,splitSolved,splitFail,splitTime,level,splitImproved;
bool decompose(Plan&out,const Plan&a,const Plan&b,const CycleFrontier::Graph&g,int k,int d,int G,double end,bool gonly,int depth,bool requireBudget){
 double start=cpu();int fixed[N];fill(fixed,fixed+g.m,-1);
 V128 merit=-(V128(1)<<115);double target=max(a.value(),b.value());
 bool seen=false,certain=true;
 auto rec=[&](auto&&self,int left)->void{
    if(cpu()+.0007>=end){++splitTime;certain=false;return;}
    Plan q;int conflict;int kind=conditioned(q,a,b,g,k,d,G,end,gonly,fixed,conflict);
    if(kind==1){
       const auto obj=value({q.c,q.g,q.e},k,d,G,gonly);
       if(requireBudget){
          if(q.c<=B&&q.value()>target+1.e-13)target=q.value(),out=q,seen=true;
       }else if(obj>merit)merit=obj,out=q,seen=true;
       return;
    }
    if(kind==-2)return;
    if(kind!= -1||left<=0||conflict<0){certain=false;return;}
    ++splitTries;level=max(level,depth-left+1);
    for(int z=0;z<2;++z){fixed[conflict]=z;self(self,left-1);}
    fixed[conflict]=-1;
 };
 rec(rec,depth);
 splitSolved+=certain;splitFail+=!certain;
 if(requireBudget){splitImproved+=seen;return seen;}
 return seen&&certain;
}
'''
a=a[:end]+b+a[end:]
x='''    if(!one(q,a,b,g,K0[j],D0[j],G,min(end,cpu()+.005),false))continue;'''
assert a.count(x)==1
a=a.replace(x,r'''
    if(!one(q,a,b,g,K0[j],D0[j],G,min(end,cpu()+.0035),false)){
       if(j>1||!decompose(q,a,b,g,K0[j],D0[j],G,min(end,cpu()+.007),false,2,true))continue;
    }
''')
stat=r'''
fprintf(stderr,"GAUGE branches %d fullyCovered %d incomplete %d expired %d maxDepth %d improve %d\n",CycleMincut::splitTries,CycleMincut::splitSolved,CycleMincut::splitFail,CycleMincut::splitTime,CycleMincut::level,CycleMincut::splitImproved);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stat)
(p/'CycleGauge-live.cpp').write_text(a)
r=a.split('int main(){',1)[0]+r'''
int main(){
 read();Plan a,b,q;for(int i=1;i<=n;++i)a.a[i]=Input::read();for(int i=1;i<=n;++i)b.a[i]=Input::read();
 int mode=Input::read(),depth=Input::read();a.assess();b.assess();
 CycleFrontier::Graph g{};
 const bool accept=CycleFrontier::form(g,a,b,cpu()+.15)&&CycleMincut::decompose(q,a,b,g,mode?mode:1,1,max(1,max(a.g,b.g)),cpu()+.6,mode==0,depth,false);
 if(!accept)q=a.value()>b.value()?a:b;
'''+stat+r'''
 fprintf(stderr,"CYCLECUT exactScalar %d receipt %lld\n",accept,q.c);
 for(int i=1;i<=n;++i)printf("%d%c",q.a[i]," \n"[i==n]);
}
'''
(p/'CycleGauge-replay.cpp').write_text(r)
