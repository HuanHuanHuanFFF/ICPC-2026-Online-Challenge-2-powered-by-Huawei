"""Layer a safe weighted-inversion displacement bound on top of SmithFence."""
from pathlib import Path
import re
p=Path('src');a=(p/'SmithFence-live.cpp').read_text()
a=a.replace('int checked,forced,tightened,edfValid,scored,exactSeen,cycleBad,dropped,seeded;','int checked,forced,tightened,edfValid,scored,exactSeen,cycleBad,dropped,seeded,rankTight;')
needle='''    for(int i=0;i<n;++i){
       if(!(i&31)&&cpu()>=deadline)return false;
       int x=smith[i];
       for(int j=i+1;j<n;++j){
          int y=smith[j];ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
          if(!anc[x][y]&&V[y].r>=V[x].l&&d>slack){forced+=!pre0[y][x];arc(x,y);}
       }
    }
    if(!same&&forced<n/7)return false;'''
assert a.count(needle)==1
a=a.replace(needle,r'''    int pivot[N]={};vector<ll> early[N],late[N];
    for(int i=0;i<n;++i)pivot[smith[i]]=i+1;
    for(int i=0;i<n;++i){
       if(!(i&31)&&cpu()>=deadline)return false;
       int x=smith[i];
       for(int j=i+1;j<n;++j){
          int y=smith[j];ll d=ll(V[y].o)*V[x].p-ll(V[x].o)*V[y].p;
          if(anc[x][y]||V[y].r<V[x].l){++pivot[x];--pivot[y];continue;}
          if(d>slack){forced+=!pre0[y][x];arc(x,y);}
          else{ late[x].push_back(d);early[y].push_back(d); }
       }
    }
    auto room=[&](vector<ll>& pool){
       sort(pool.begin(),pool.end());ll v=0;int k=0;
       for(ll d:pool){v+=d;if(v>slack)break;++k;}
       return k;
    };
    for(int x=1;x<=n;++x){
       if(!(x&31)&&cpu()>=deadline)return false;
       const int l0=pivot[x]-room(early[x]),r0=pivot[x]+room(late[x]);
       rankTight+=l0>l[x]||r0<r[x];l[x]=max(l[x],l0);r[x]=min(r[x],r0);
       if(l[x]>r[x])return false;
    }
    if(!same&&forced<n/7&&rankTight<n/8)return false;''')
a=a.replace('forced %d tightened %d edf','forced %d rankTight %d tightened %d edf')
a=a.replace('SmithFence::exactSeen,SmithFence::forced,SmithFence::tightened','SmithFence::exactSeen,SmithFence::forced,SmithFence::rankTight,SmithFence::tightened')
a=a.replace('cpu()+.026','cpu()+.037')
(p/'SmithRank-live.cpp').write_text(a)
b,c=re.subn(r'^#ifdef TRACE_CWEIR\n.*?^#endif\n','',a,flags=re.M|re.S);assert c==1
(p/'SmithRank-clean.cpp').write_text(b)
