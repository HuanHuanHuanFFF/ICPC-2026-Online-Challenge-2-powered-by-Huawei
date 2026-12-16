"""P1 and later AL262 variants. No original source file is overwritten."""
def one(s,a,b):
    if s.count(a)!=1:raise ValueError((a,s.count(a)))
    return s.replace(a,b)
def swap_det(s):
    return one(s,'''ll dc=ll(po[j]-po[i])*(pp[i]-pp[i-1])-ll(po[i]-po[i-1])*(pp[j]-pp[i])
+ll(po[j]-po[j-1])*(pp[j-1]-pp[i])-ll(po[j-1]-po[i])*(pp[j]-pp[j-1]);''',
    'll dc=ll(po[j]-po[i])*(pp[j-1]-pp[i-1])-ll(pp[j]-pp[i])*(po[j-1]-po[i-1]);')
def hot(s):
    for f in ['tryIt','doSwap']:
        s=one(s,'template<bool reverse>inline void '+f,'template<bool reverse>[[gnu::always_inline]]inline void '+f)
    return s
def cold(s):
    s=one(s,'template<bool reverse>inline void tryIt',r'''
[[gnu::noinline]]void audit(double h,int a,int b,int c,int d,int x,int y,int z,int t,int w){
    if(active)h+=add(a,b,c,d,x,y,z,t);
    if(h>second)offer(h,a,b,c,d,b==c?w==x?a:w==y?d:a+d-b:w==x?a:w==y?b:w==z?c:d);
}
template<bool reverse>inline void tryIt''')
    s=one(s,'if(active&&h>second-extra)h+=add(a,b,b,d,x,y,z);\nif(h>second)offer(h,a,b,b,d,weak==x?a:weak==y?d:a+d-b);',
             'if(h>second-extra)audit(h,a,b,b,d,x,y,z,0,weak);')
    s=one(s,'if(active&&h>second-extra)h+=add(i-1,i,j-1,j,x,y,z,t);\nif(h>second)offer(h,i-1,i,j-1,j,weak==x?i-1:weak==y?i:weak==z?j-1:j);',
             'if(h>second-extra)audit(h,i-1,i,j-1,j,x,y,z,t,weak);')
    return s
def modify(s,name):
    if name.startswith('X'):return paired(s,name[1:])
    if name.startswith('Y'):return paired(s,name[1:],True)
    if name=='Z':return s
    if name=='I':return hot(swap_det(one(s,'inline double add(int a,','[[gnu::noinline]]double add(int a,')))
    if name=='J':return hot(cold(swap_det(s)))
    if name=='K':return swap_det(s)
    if name=='M':return hot(cold(swap_det(masked(s))))
    if name=='L':return hot(delayed(swap_det(s)))
    if name=='N':return hot(delayed(swap_det(s),False))
    if name=='O':return hot(tighter(cold(swap_det(s))))
    if name=='D':return lazy(s)
    if name=='H':return hashset(s)
    if name=='E':return entry(hashset(s))
    if name=='G':return middle(entry(hashset(s)))
    if name=='F':return fuse(s)
    if name=='C':return hashset(modify(s,'T'))
    if name=='A':return hashset(modify(s,'S'))
    if name=='Q':return middle(entry(modify(s,'C')))
    if name=='U':return fuse(modify(s,'C'))
    if name=='W':return hashset(modify(s,'R'))
    if name=='R':return tighter(modify(s,'M'))
    if name=='S':return sharpen(modify(s,'M'))
    if name=='T':return little(modify(s,'M'))
    if name=='V':return gate2(modify(s,'R'))
    raise ValueError(name)

def masked(s):
    return one(s,'if(m==a)a+=r*S;else if(m==b)b+=r*S;else if(m==c)c+=r*S;else d+=r*S;return slot;',
        'if((a==m)+(b==m)+(c==m)+(d==m)>1)return -1;r*=S;'
        'a+=m==a?r:0;b+=m==b?r:0;c+=m==c?r:0;d+=m==d?r:0;return slot;')
def delayed(s,both=True):
    s=one(s,'template<bool reverse>inline void tryIt',r'''
[[gnu::noinline]]void quote(double h,int a,int b,int c,int d,int x,int y,int z,int t,int w,int r){
    if(r){
        h-=Ledger::toll[Ledger::age(r)]*edgeScale;r*=Ledger::S;
        x+=x< -Ledger::S/2?r:0;y+=y< -Ledger::S/2?r:0;
        z+=z< -Ledger::S/2?r:0;t+=t< -Ledger::S/2?r:0;
    }
    if(active&&h>second-extra)h+=add(a,b,c,d,x,y,z,t);
    if(h>second)offer(h,a,b,c,d,b==c?w==x?a:w==y?d:a+d-b:w==x?a:w==y?b:w==z?c:d);
}
template<bool reverse>inline void tryIt''')
    gate=r'''if(v< -Ledger::S/2)return;
int r=w< -Ledger::S/2?Ledger::code(w):0;
if(r&&!Ledger::balance[Ledger::age(r)])return;
int weak=min(v,w+r*Ledger::S);
'''
    if both:
        a=s.index('int weak=min(x,min(y,z)),paid=-1;')
        b=s.index('ll dc=',a)
        s=s[:a]+'int u=min(x,y),w=min(u,z),v=min(max(x,y),max(u,z));'+gate+s[b:]
        s=one(s,'double h=x+y+z-Ck(a)','double h=x+y+z+r*Ledger::S-Ck(a)')
        a=s.index('if(paid>=0)h-=Ledger::toll')
        b=s.index('}template<bool reverse>inline void doSwap',a)
        s=s[:a]+'if(h>second-extra)quote(h,a,b,b,d,x,y,z,0,weak,r);'+s[b:]
    a=s.index('int weak=min(min(x,y),min(z,t)),paid=-1;')
    b=s.index('ll dc=',a)
    s=s[:a]+'int u=min(x,y),l=min(z,t),w=min(u,l),v=min(max(u,l),min(max(x,y),max(z,t)));'+gate+s[b:]
    s=one(s,'double h=x+y+z+t-Ck(i-1)','double h=x+y+z+t+r*Ledger::S-Ck(i-1)')
    a=s.index('if(paid>=0)h-=Ledger::toll',s.index('inline void doSwap'))
    b=s.index('}\ntemplate<int side>inline int flank',a)
    s=s[:a]+'if(h>second-extra)quote(h,i-1,i,j-1,j,x,y,z,t,weak,r);'+s[b:]
    return s
def tighter(s):
    s=one(s,'[[gnu::noinline]]void audit',r'''
double envelope(int w)const{
   int a=clamp(-w,0,250000);
   return beta*(max(0,g[0]-a)+discount*clamp(max(g[1],a)-low,0.,cap))+.01;
}
[[gnu::noinline]]void audit''')
    return s.replace('if(h>second-extra)audit','if(h>second-extra&&h>second-envelope(weak))audit')


def lazy(s):
    a=s.index('for(int b=x+1;b<n;++b){cap=min(cap,sr[b]);')
    b=s.index('for(int a=x-1;a>=0;--a){cap=min(cap,sr[a+1]);',a)
    return s[:a]+r'''
int hz[N],v=x+1;
for(int b=x+1;b<n;++b){cap=min(cap,sr[b]);if(!cap)break;int end=min(b+min(cap,limit[b-x]),n);
for(int d=b+1;d<=end;++d){
 if(d>v){
  int h=sl[d];for(int u:V[p[d]].pre)if(ix[u]>x)h=min(h,ix[u]-x-1);
  v=d;hz[d]=h;
 }
 if(hz[d]<b-x)break;tryIt<false>(x,b,d);
}}
cap=n;v=x-1;
for(int b=x-1;b>0;--b){cap=min(cap,sl[b+1]);if(!cap)break;int beg=max(b-min(cap,limit[x-b]),0);
for(int a=b-1;a>=beg;--a){
 if(a<v){
  int h=sr[a+1];for(int u:V[p[a+1]].suc)if(ix[u]<=x)h=min(h,x-ix[u]);
  v=a;hz[a]=h;
 }
 if(hz[a]<x-b)break;tryIt<true>(a,b,x);
}}
cap=n;
'''+s[b:]
def hashset_init(s):
    return one(s,'int wk[N][N];void initW(){','''uint64_t fin[N],fout[N];
int wk[N][N];void initW(){
for(int x=1;x<=n;++x)for(int y:V[x].suc){fin[y]|=1ull<<(x&63);fout[x]|=1ull<<(y&63);}
''')
def hashset(s):
    s=hashset_init(s)
    s=one(s,'for(int b=x+1;b<n;++b){cap=min(cap,sr[b]);','uint64_t mask=0;for(int b=x+1;b<n;++b){mask|=1ull<<(p[b]&63);cap=min(cap,sr[b]);')
    s=one(s,'for(int b=x-1;b>0;--b){cap=min(cap,sl[b+1]);','mask=0;for(int b=x-1;b>0;--b){mask|=1ull<<(p[b+1]&63);cap=min(cap,sl[b+1]);')
    s=one(s,'for(int j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b)','if(mask&fin[p[d]])for(int j:V[p[d]].pre)if(ix[j]>x&&ix[j]<=b)')
    s=one(s,'for(int j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x)','if(mask&fout[p[a+1]])for(int j:V[p[a+1]].suc)if(ix[j]>b&&ix[j]<=x)')
    return s


def paired(s,v,blocks=False):
    from pathlib import Path
    code=Path(__file__).with_name('blocks.hpp' if blocks else 'paired.hpp').read_text()
    structs=[];calls=['case 0:call<Repair>(r);break;']
    for i,name in enumerate(v,1):
        t=modify(s,name);a=t.index('struct Repair {');b=t.index('int widthChord=',a)
        z=t[a:b].replace('struct Repair {','struct Repair'+name+' {')
        if t[t.index('inline int lift('):t.index('struct Entry{int *where')] != s[s.index('inline int lift('):s.index('struct Entry{int *where')]:
            fn=t[t.index('inline int lift('):t.index('struct Entry{int *where')]
            z='namespace Ledger{'+fn.replace('int lift(','int lift'+name+'(')+'}\n'+z.replace('Ledger::lift(','Ledger::lift'+name+'(')
        structs.append(z)
        calls.append('case '+str(i)+':call<Repair'+name+'>(r);break;')
    code=code.replace('VARIANT_COUNT',str(len(v)+1)).replace('VARIANT_CALLS','\n'.join(calls))
    if any('uint64_t fin[N]' in modify(s,x) for x in v):s=hashset_init(s)
    s='#include <chrono>\n'+s.replace('pick(span(','pick(::span(')
    s=one(s,'int widthChord=',('\n'.join(structs)+'\n'+code+'\nint widthChord='))
    s=one(s,'r.prepare(wait,k+2<depth,k);r.scan();','r.prepare(wait,k+2<depth,k);Twin::compare(r);')
    return one(s,'auto& res=feasible?best:cheap;','auto& res=feasible?best:cheap;Twin::finish();')


def sharpen(s):
    return one(s,'''if(active)h+=add(a,b,c,d,x,y,z,t);
    if(h>second)offer(h,a,b,c,d,''',r'''if(active){
        int j=min(x,y),k=min(z,t);
        int u=clamp(-w,0,250000),v=clamp(-min(max(j,k),min(max(x,y),max(z,t))),0,250000);
        int p=max({v,min(g[0],u),g[1]});
        double u0=h+beta*(max(0,g[0]-u)+discount*clamp(p-low,0.,cap));
        if(u0<=second)return;
        auto hit=[&](int j){return a==j||b==j||c==j||d==j;};
        if(hit(f[0])||hit(f[1]))h+=add(a,b,c,d,x,y,z,t);else h=u0;
    }
    if(h>second)offer(h,a,b,c,d,''')
def little(s):
    return one(s,'''if(active)h+=add(a,b,c,d,x,y,z,t);
    if(h>second)offer(h,a,b,c,d,''',r'''if(active){
        if(h<=second-beta*(max(0,g[0]-clamp(-w,0,250000))+discount*cap)-.01)return;
        h+=add(a,b,c,d,x,y,z,t);
    }
    if(h>second)offer(h,a,b,c,d,''')
def gate2(s):
    s=one(s,'if(active)h+=add(a,b,c,d,x,y,z,t);','if(active&&h>second-envelope(w))h+=add(a,b,c,d,x,y,z,t);')
    return s.replace('if(h>second-extra&&h>second-envelope(weak))audit','if(h>second-extra)audit')


def entry(s):
    s=one(s,'if(le(p[b+1])>x+1)continue;','if(sl[b+1]<b-x||((mask&fin[p[b+1]])&&le(p[b+1])>x+1))continue;')
    s=one(s,'if(ri(p[b])<x)continue;','if(sr[b]<x-b||((mask&fout[p[b]])&&ri(p[b])<x))continue;')
    return s
def middle(s):
    s=one(s,'for(int a=x-1;a>=0;--a){cap=min(cap,sr[a+1]);','for(int a=x-1;a>=max(0,x-sl[x+1]);--a){cap=min(cap,sr[a+1]);')
    return one(s,'if(sl[d]<x-a)break;tryIt<false>(a,x,d);','if(sl[d]<x-a){cap=d-x-1;break;}tryIt<false>(a,x,d);')
def fuse(s):
    s=one(s,'f.floor[t]=flat=min(flat,left);','flat=min(flat,left);if(side>0)f.floor[t]=flat;')
    s=one(s,'''f.next[t]=next;if(f.ok[t])next=t;follow[t]=take;if(in[t])take=t;}f.next[0]=next;for(int t=last-1;t>=1;--t){
if(block[t+1]<t)''','''if(side>0){f.next[t]=next;if(f.ok[t])next=t;}int prev=take;follow[t]=take;if(in[t])take=t;if(t==last)continue;
if(block[t+1]<t)''')
    s=one(s,'}}return count;}\ninline void filtered(', '}}if(side>0)f.next[0]=next;return count;}\ninline void filtered(')
    return s.replace('for(int u=follow[t];u<=end;', 'for(int u=prev;u<=end;')
