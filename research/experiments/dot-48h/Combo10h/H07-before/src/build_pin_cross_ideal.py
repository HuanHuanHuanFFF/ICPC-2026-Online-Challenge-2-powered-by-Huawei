"""Probe exact fixed-position barriers without reading target identities or cuts."""
from pathlib import Path
p=Path('src')
a=(p/'StableStart-live.cpp').read_text()
a=a.replace('int scans,tested,corridors,strict,gateFails,branches,combined,lower,unseenAfter,bestShift;',r'''int scans,tested,corridors,strict,gateFails,branches,combined,lower,unseenAfter,bestShift;
int pinOffers,pinTrials,pinCandidates,pinSelection,keptPinSet;''')
r=''' constexpr double band[]={.19,.28,.39,.46,.54,.61,.72,.80};
 for(double f:band){
    int p=clamp(lround(f*n),1L,long(n-1));'''
assert a.count(r)==1
a=a.replace(r,r''' bool pin[N]={};
 vector<int> cuts;
 constexpr double band[]={.19,.28,.39,.46,.54,.61,.72,.80};
 for(double f:band)cuts.push_back(clamp(lround(f*n),1L,long(n-1)));
 vector<pair<int,int>> doors;
 for(int i=1;i<=n;++i)if(V[i].l==V[i].r&&V[i].l>1&&V[i].l<n){
    int k=V[i].l-1,u=0,v=0;
    for(int t=1;t<=k;++t)u+=V[a.a[t]].r>k+1;
    for(int t=k+2;t<=n;++t)v+=V[a.a[t]].l<=k;
    if(u&&v)doors.emplace_back(-min(u,v),k);
 }
 sort(doors.begin(),doors.end());pinOffers+=doors.size();
 for(int j=0;j<min<int>(5,doors.size());++j){
    int k=doors[j].second;pin[k]=true;cuts.push_back(k);
 }
 sort(cuts.begin(),cuts.end());cuts.erase(unique(cuts.begin(),cuts.end()),cuts.end());
 for(int p:cuts){''')
a=a.replace('if(!policy)v+=.034*(p-V[x].l);',r'''if(!policy)v+=.034*(p-V[x].l);
#ifndef PIN_CROSS_MEASURE
       if(pin[p])v+=1.75;
#endif''')
a=a.replace('++was[0][p];++used;++tested;if(isNew)++strict;', '++was[0][p];++used;++tested;if(isNew)++strict;if(pin[p])++pinTrials;')
a=a.replace('++corridors;bestShift=max(bestShift,shifts);','++corridors;bestShift=max(bestShift,shifts);if(pin[p])++pinCandidates;')
a=a.replace('if(keep.slot){out=keep;return true;}return false;', 'if(keep.slot){out=keep;pinSelection+=pin[keep.slot];return true;}return false;')
a=a.replace('peakWarm=max(peakWarm,b.value()-donor.value());',r'''
 if(s.slot+1<=n&&V[a.a[s.slot+1]].l==s.slot+1&&V[a.a[s.slot+1]].r==s.slot+1&&prefix(b,s.slot)!=prefix(a,s.slot))++keptPinSet;
 peakWarm=max(peakWarm,b.value()-donor.value());''')
stats=r'''
fprintf(stderr,"PINCROSS offers %d tried %d made %d selected %d retained %d\n",OrthogonalIdeal::pinOffers,OrthogonalIdeal::pinTrials,OrthogonalIdeal::pinCandidates,OrthogonalIdeal::pinSelection,OrthogonalIdeal::keptPinSet);
'''
a=a.replace('#ifdef TRACE_CWEIR','#ifdef TRACE_CWEIR'+stats)
(p/'PinCrossIdeal-live.cpp').write_text(a)
r=a.split('int main(){',1)[0]+r'''
int main(){read();Plan a,out;for(int i=1;i<=n;++i)a.a[i]=Input::read();a.assess();
 OrthogonalIdeal::Seed q;const bool ok=OrthogonalIdeal::draw(q,a,a,a,cpu()+.22,0);out=ok?q.p:a;
'''+stats+r'''
 fprintf(stderr,"PINCROSS pick %d %d %d\n",q.slot,q.task,q.shift);
 for(int i=1;i<=n;++i)printf("%d%c",out.a[i]," \n"[i==n]);
}
'''
(p/'PinCrossIdeal-replay.cpp').write_text(r)
