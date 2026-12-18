namespace CutFaceAxis {
using Set=bitset<N>;
using I=__int128_t;
struct Face{bool fit=false,ok=false,gap=false;int min=-1,max=-1,heavy=0;Set a,b,answer;};
int flowCount,exactCount,falseGap,limited,missing,changed;
double paid;
Face read(const Causeway::Shape&s,ll num,ll den,int want,double end){
 Face z;if(den<=0||cpu()>=end)return z;
 const int m=s.job.size(),src=m,sink=m+1;
 vector<tuple<int,int,ll>> e;I total=0;
 auto edge=[&](int a,int b,I w){if(w>0){total+=w;if(total<(1LL<<54))e.emplace_back(a,b,ll(w));}};
 for(int i=0;i<m;++i){
    I w=I(s.unary[i])*den+num;if(w>=0)edge(i,sink,w);else edge(src,i,-w);
    for(int j=0;j<m;++j)if(i!=j)edge(i,j,I(s.cap[i][j])*den);
 }
 if(total>=(1LL<<54))return z;
 const ll high=ll(total)+1;BlockCut::D d;d.sz=m+2;d.source=src;d.sink=sink;d.end=end;
 for(auto [a,b,c]:e)d.add(a,b,c);
 for(int i=0;i<m;++i)for(int j=0;j<m;++j)if(anc[s.job[i]][s.job[j]])d.add(i,j,high);
 const ll f=d.flow();++flowCount;if(f<0||f>=high)return z;
 vector<vector<int>> g(m+2),r(m+2);for(int i=0;i<m+2;++i)for(const auto& a:d.g[i])if(a.c)g[i].push_back(a.t),r[a.t].push_back(i);
 vector<int> q{sink};vector<unsigned char> ff(m+2);ff[sink]=1;
 for(size_t i=0;i<q.size();++i)for(int y:r[q[i]])if(!ff[y])ff[y]=1,q.push_back(y);
 z.min=0;z.max=0;z.a=z.b=s.req;
 for(int i=0;i<m;++i){if(d.lev[i]>=0)z.a.set(s.job[i]),++z.min;if(!ff[i])z.b.set(s.job[i]),++z.max;}
 z.ok=true;
 if(z.min==want||z.max==want){z.fit=true;z.answer=z.min==want?z.a:z.b;return z;}
 if(want<z.min||want>z.max||cpu()+.001>=end)return z;
 vector<char> counted(m+2,1);counted[m]=counted[m+1]=0;
 auto ret=MinCutFace104::find(g,counted,src,sink,want,8);z.heavy=ret.heavy;
 if(ret.status==MinCutFace104::Status::found){z.fit=true;z.answer=s.req;for(int i=0;i<m;++i)if(ret.sourceSide[i])z.answer.set(s.job[i]);}
 else if(ret.status==MinCutFace104::Status::impossible){z.gap=true;++falseGap;}
 else ++limited;
 return z;
}
vector<Set> shortlist(const Causeway::Shape&s,int rounds,double end){
 const double start=cpu();int l=0,h=s.job.size(),want=s.q;Set a=s.req,b=s.req;
 for(int x:s.job)b.set(x);
 if(!want||want==h)return {want?b:a};
 ll L=Causeway::value(s,a,false),U=Causeway::value(s,b,false);
 for(int i=0;i<rounds&&cpu()<end&&h>l;++i){
    if(want==l||want==h){++exactCount;paid+=cpu()-start;return {want==l?a:b};}
    ll dev=L-U,num=h-l,d=gcd(abs(dev),num);if(d)dev/=d,num/=d;
    auto f=read(s,dev,num,want,end);if(!f.ok)break;
    if(f.fit){++exactCount;paid+=cpu()-start;return {f.answer};}
    if(f.max<want&&f.max>l){l=f.max;a=f.b;L=Causeway::value(s,a,false);++changed;}
    else if(f.min>want&&f.min<h){h=f.min;b=f.a;U=Causeway::value(s,b,false);++changed;}
    else if(f.min<=want&&f.max>=want){l=f.min;h=f.max;a=f.a;b=f.b;break;}
    else break;
 }
 ++missing;
 vector<Set> out;Set a0,b0;
 if(Causeway::fill(s,a,b,true,a0,end))out.push_back(a0);
 if(Causeway::fill(s,a,b,false,b0,end)&&(out.empty()||b0!=out[0]))out.push_back(b0);
 paid+=cpu()-start;return out;
}
}
