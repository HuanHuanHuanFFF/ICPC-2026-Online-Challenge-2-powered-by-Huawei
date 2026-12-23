from pathlib import Path
h=Path(__file__).resolve().parent;s=(h/'TwinVacancy.cpp').read_text()
decl=r'''
struct Credit {array<int,5> id;ll dc;int dg,dr;long double price=-1e99L;};
static Credit localBest[2][3];static int K=12;static long long overTan[2],overReal[2],movedBoth[2];
struct LessCredit{bool operator()(const Credit&a,const Credit&b)const{return a.price!=b.price?a.price>b.price:a.id<b.id;}};
static priority_queue<Credit,vector<Credit>,LessCredit> reservoir[2][3];
static void settle(){for(int l=0;l<2;l++)for(int k=0;k<3;k++){auto& v=localBest[l][k];if(v.price>-1e98L){auto& q=reservoir[l][k];if(q.size()<K)q.push(v);else if(LessCredit{}(v,q.top())){q.pop();q.push(v);}v=Credit{};}}}
static void over(int x,int y,int g,int h,ll dc,int dg,int dr,Z tang,int collision){if(tang<=0||rg+dg<=0)return;++overTan[collision];long double f=log1pl((long double)dg/rg)-(long double)dc/B-(long double)dr/500000;if(f<=0)return;++overReal[collision];int px=at[x]-1-(at[y]<at[x]),py=at[y]-1-(at[x]<at[y]);if(g==px||h==py)return;++movedBoth[collision];long double credit=(long double)(rc+dc-B)/B;for(int k=0;k<3;k++){long double price=f-credit*(k==0?0.:k==1?2.:8.);auto& z=localBest[collision][k];if(price>z.price)z={{origI,origJ,x,g,h},dc,dg,dr,price};}}
'''
s=s.replace('void consider(',decl+'\nvoid consider(').replace('if(!ok)return;++z.aff;','if(!ok){over(x,y,g,h,cost-rc,dg,dr,tang,merged);return;}++z.aff;').replace('if(minC[k]>limit){g+=BS;continue;}','').replace('runOrder(y,x,origJ,origI);}', 'runOrder(y,x,origJ,origI);settle();}')
p=s.index(' cout<<"ROOT "');s=s[:p]+r'''
 for(int l=0;l<2;l++){cout<<"CREDIT "<<l<<' '<<overTan[l]<<' '<<overReal[l]<<' '<<movedBoth[l]<<'\n';map<array<int,5>,pair<int,Credit>> out;for(int k=0;k<3;k++){auto& q=reservoir[l][k];while(!q.empty()){auto v=q.top();q.pop();auto& a=out[v.id];a.first|=1<<k;a.second=v;}}for(auto& [key,c]:out){cout<<"E "<<l<<' '<<c.first;for(int t:key)cout<<' '<<t;cout<<' '<<c.second.dc<<' '<<c.second.dg<<' '<<c.second.dr<<'\n';}}
'''+s[p:];(h/'TwinCredit.cpp').write_text(s)
v=(h/'BarrierPairScanner.cpp').read_text();ia=v.index('struct Ranked ');ib=v.index('int main(int argc',ia);io=v.index(' for(int i=1;i<=n;i++){int q;',ib);ie=v.index('return main_finish(',io);read=v[io:ie];boot='''int main(int argc,char**argv){if(argc!=3)return 2;ios::sync_with_stdio(false);cin.tie(nullptr);if(!(cin>>n>>L0>>B)||n<1||n>500)return 2;string v;'''+read
end=r'''
 if(!cin)return 3;ifstream fi(argv[1]);vector<int>saved(n),cur(n);for(int& z:saved)if(!(fi>>z))return 3;if(prepare(saved)||rootC>B||rootG<=0)return 4;ll oc=rootC;int og=rootG,orr=rootR;Wide fG=Wide(B)*500000,fC=Wide(og)*500000,fR=Wide(B)*og;ifstream sc(argv[2]);int id;long long nlines=0;
 while(sc>>id){for(int&z:cur)if(!(sc>>z))return 3;if(prepare(cur)||cur==saved)return 4;ll dc0=rootC-oc;int dg0=rootG-og,dr0=rootR-orr;long long geom=0,legal=0,tangent=0;long double best[3]{};Move p[3];walk([&](int a,int b,int c,int d,ll dc,int dg,int dr){++geom;if(rootC+dc>B)return;++legal;dc+=dc0;dg+=dg0;dr+=dr0;if(og+dg<=0||Wide(dg)*fG-Wide(dc)*fC-Wide(dr)*fR<=0)return;++tangent;long double v=value(oc+dc,og+dg,orr+dr,oc,og,orr);bool single=b==c&&(b-a==1||d-c==1);for(int k=0;k<3;k++){if((k==0&&!single)||(k==1&&b!=c)||v<=best[k])continue;best[k]=v;p[k]={a,b,c,d,dc,dg,dr};}});
 cout<<"R "<<id<<' '<<geom<<' '<<legal<<' '<<tangent;for(int k=0;k<3;k++)cout<<' '<<p[k].a<<' '<<p[k].b<<' '<<p[k].c<<' '<<p[k].d<<' '<<p[k].dc<<' '<<p[k].dg<<' '<<p[k].dr;cout<<'\n';++nlines;}
 cout<<"P "<<nlines<<'\n';}
'''
(h/'TwinCreditRepay.cpp').write_text(v[:ia]+boot+end)
