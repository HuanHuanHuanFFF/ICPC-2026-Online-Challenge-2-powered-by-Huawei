// CF2291A | https://codeforces.com/contest/2291/problem/A | v21_perfrs
// Rust 2024. Exact integer cost and milli-units. Interval propagation, greedy
// feasible starts, paired rotations, equal length exchanges, ejection chains.
// O(n^2 + m) memory apart from the small 2^n minimum-cost fallback (n<=20).
// The neighbourhood search runs until the time budget is exhausted.
use std::io::{self, Read};
use std::time::Instant;
use std::cmp::{max,min};
const N:usize=504;
const NEG:f64=-1e100;
const SEED:u64=0x7fe32b81491a35d9;
#[derive(Clone,Copy,Default)]
struct Edge { g:i32, r:i32 }
struct Input{
    n:usize, b:i64, fixed:i64, base:i32, len:[i64;N], price:[i64;N],
    lo:[usize;N],hi:[usize;N], pred:Vec<Vec<usize>>,succ:Vec<Vec<usize>>,
    arc:Vec<[Edge;N]>, sigma:f64
}
fn read()->Input{
    let mut buf=String::new();
    io::stdin().read_to_string(&mut buf).unwrap();
    let mut tokens=buf.split_ascii_whitespace();
    let mut num=|decimal:bool|->i64{
        let mut x=0;let mut s=1000;let mut dot=false;
        for c in tokens.next().unwrap().bytes(){
            if c==b'.'{dot=true;continue}
            x=x*10+(c-b'0') as i64;
            if dot{s/=10}
        }
        if decimal{x*s}else{x}
    };
    let n=num(false) as usize;
    let initial=num(false);
    let mut a=Input{n,b:num(false),fixed:0,base:0,len:[0;N],price:[0;N],
        lo:[0;N],hi:[0;N],pred:vec![vec![];n+1],succ:vec![vec![];n+1],
        arc:vec![[Edge::default();N];n+1],sigma:1.0};
    for i in 1..=n{
        a.base+=num(true) as i32;
        a.len[i]=num(false);a.price[i]=num(false);
        a.fixed+=initial*a.price[i]+num(false)*a.len[i];
    }
    for i in 1..=n{for j in 1..=n{a.arc[i][j].g=num(true) as i32}}
    for i in 1..=n{for j in 1..=n{a.arc[i][j].r=num(true) as i32}}
    for _ in 0..num(false){
        let x=num(false) as usize; let y=num(false) as usize;
        a.pred[y].push(x);a.succ[x].push(y);
    }
    for i in 1..=n{a.lo[i]=num(false) as usize;a.hi[i]=num(false) as usize;}
    a
}
#[derive(Clone,Copy)]
struct Route{a:[u16;N],c:i64,g:i32,r:i32}
impl Route{
    fn empty()->Self{Self{a:[0;N],c:i64::MAX,g:0,r:0}}
    fn at(&self,i:usize)->usize {self.a[i] as usize}
    fn val(&self,b:i64)->f64{
        if self.g==0{return -1e50}
        (self.g as f64).ln() - self.c as f64/b as f64 - 2e-6*self.r as f64
    }
    fn measure(&mut self,p:&Input)->bool{
        let mut seen=[false;N];
        self.c=p.fixed;self.g=p.base;self.r=0;
        let mut z=0;
        for i in 1..=p.n{
            let x=self.at(i);
            if x==0||x>p.n||seen[x]||i<p.lo[x]||i>p.hi[x]||p.pred[x].iter().any(|&y|!seen[y]){return false}
            seen[x]=true;
            self.c+=z*p.price[x];z+=p.len[x];
            let e=p.arc[self.at(i-1)][x]; self.g+=e.g;self.r+=e.r;
        }
        true
    }
}
struct Records{best:Route,cheap:Route,top:f64}
impl Records{
    fn add(&mut self,s:&Route,p:&Input){
        if s.c<self.cheap.c{self.cheap=*s}
        if s.c<=p.b{
            let z=s.val(p.b);
            if z>self.top{self.top=z;self.best=*s}
        }
    }
}
struct Random(u64);
impl Random{
    #[inline(always)]
    fn pick(&mut self,r:usize)->usize{
        self.0 ^= self.0<<7;self.0 ^= self.0>>9;
        (((self.0>>32)*r as u64)>>32) as usize
    }
    fn unit(&mut self)->f64{(self.pick(1<<24) as f64+0.5)/16777216.0}
}
impl Input{
    fn tighten(&mut self){
        let n=self.n;
        let mut in_deg=[0;N];let mut order=Vec::with_capacity(n);
        for i in 1..=n{in_deg[i]=self.pred[i].len();if in_deg[i]==0{order.push(i)}}
        for i in 0..n{
            for &y in &self.succ[order[i]]{in_deg[y]-=1;if in_deg[y]==0{order.push(y)}}
        }
        for rev in [false,true]{
            let mut reach=vec![[0u64;8];n+1];
            for &x in &order{
                for &y in if rev{&self.succ[x]}else{&self.pred[x]}{
                    for k in 0..8{reach[x][k]|=reach[y][k]}
                    reach[x][y/64]|=1<<(y%64);
                }
                let mut l=vec![];
                for y in 1..=n{
                    if reach[x][y/64]>>(y%64)&1!=0{l.push(if rev{n+1-self.hi[y]}else{self.lo[y]})}
                }
                l.sort_unstable();
                let t=l.iter().fold(1,|i,&v|max(v,i)+1);
                if rev{self.hi[x]=min(self.hi[x],n+1-t)}else{self.lo[x]=max(self.lo[x],t)}
            }
            order.reverse();
        }
        let q=(self.base as f64+80000.*(n-1) as f64).max(1.);
        let (mut sum,mut sq,mut k)=(0.,0.,0.);
        for i in 1..=n{for j in 1..=n{
            if i==j||self.lo[i]>=self.hi[j]||self.hi[i]+1<self.lo[j]{continue}
            let e=self.arc[i][j];
            let v=e.g as f64-2e-6*q*e.r as f64;sum+=v;sq+=v*v;k+=1.;
        }}
        if k>0.{self.sigma=(sq/k-(sum/k).powi(2)).max(1.).sqrt()}
    }
    fn start(&self,rev:bool,mode:i32,rng:&mut Random)->Option<Route>{
        let n=self.n;
        let mut s=Route::empty();
        let (mut rel,mut end,mut cnt,mut deg)=([0;N],[0;N],[0i32;N],[0;N]);
        for i in 1..=n{
            rel[i]=if rev{n+1-self.hi[i]}else{self.lo[i]};
            end[i]=if rev{n+1-self.lo[i]}else{self.hi[i]};
            cnt[end[i]]+=1;
            deg[i]=if rev{self.succ[i].len()}else{self.pred[i].len()};
        }
        let q=(self.base as f64+80000.*(n-1) as f64).max(1.);
        let mut last=0;
        for t in 1..=n{
            let mut stop=t;let mut free=0;
            while stop<=n{free+=1-cnt[stop];if free==0{break}stop+=1}
            let (mut best,mut key)=(0,NEG);
            for i in 1..=n{
                if deg[i]!=0||rel[i]>t||end[i]>stop{continue}
                let r=self.len[i] as f64/self.price[i] as f64;
                let ratio=(if rev{1.}else{-1.})*r/(5.+r);
                let e=if rev{self.arc[i][last]}else{self.arc[last][i]};
                let w=e.g as f64-2e-6*q*e.r as f64;
                let z=match mode{
                    0=>ratio,1=>-(end[i] as f64),2=>if rev{i as f64}else{-(i as f64)},
                    3=>w,4=>w+1.8*self.sigma*ratio,_=>ratio+rng.unit()*0.04
                };
                if z>key||(z==key&&end[i]<end[best]){best=i;key=z}
            }
            if best==0{return None}
            s.a[if rev{n+1-t}else{t}]=best as u16;
            last=best;cnt[end[best]]-=1;deg[best]=N;
            for &y in if rev{&self.pred[best]}else{&self.succ[best]}{deg[y]-=1}
        }
        if s.measure(self){Some(s)}else{None}
    }
    fn small(&self,t:usize,mask:u32,s:&mut Route,best:&mut Records){
        if t>self.n{if s.measure(self){best.add(s,self)}return}
        for i in 1..=self.n{
            if mask>>i&1!=0||self.lo[i]>t||self.hi[i]<t||self.pred[i].iter().any(|y|mask>>y&1==0){continue}
            s.a[t]=i as u16;
            self.small(t+1,mask|(1<<i),s,best)
        }
    }
    fn cheapest(&self,rec:&mut Records){
        let n=self.n;let full=(1usize<<n)-1;
        let mut dp=vec![i64::MAX;full+1];let mut out=vec![0i64;full+1];let mut choice=vec![0u16;full+1];
        let mut need=[0usize;N];for i in 1..=n{for &j in &self.pred[i]{need[i]|=1<<(j-1)}}
        dp[0]=self.fixed;
        for m in 0..full{
            if dp[m]>self.b{continue}
            let t=m.count_ones() as usize+1;let mut bits=m^full;
            while bits!=0{
                let i=bits.trailing_zeros() as usize+1;bits&=bits-1;
                if self.lo[i]>t||t>self.hi[i]||need[i]&m!=need[i]{continue}
                let to=m|(1<<(i-1));let c=dp[m]+out[m]*self.price[i];
                if c<dp[to]{dp[to]=c;out[to]=out[m]+self.len[i];choice[to]=i as u16}
            }
        }
        if dp[full]>self.b{return}
        let mut s=Route::empty();let mut mask=full;
        for t in (1..=n).rev(){s.a[t]=choice[mask];mask^=1<<(s.a[t]-1)}
        if s.measure(self){rec.add(&s,self)}
    }
}

#[derive(Clone)]
struct Map {at:[usize;N], o:[i64;N], p:[i64;N]}
impl Map{
    fn index(s:&Route,p:&Input)->Self{
        let mut z=Map{at:[0;N],o:[0;N],p:[0;N]};
        z.refresh(s,p,1,p.n);z
    }
    fn refresh(&mut self,s:&Route,p:&Input,l:usize,r:usize){
        for i in l..=r{
            let x=s.at(i);self.at[x]=i;
            self.o[i]=self.o[i-1]+p.len[x];self.p[i]=self.p[i-1]+p.price[x];
        }
    }
    #[inline(always)]
    fn turn(&self,i:usize,j:usize,k:usize)->i64{
        (self.o[k]-self.o[j])*(self.p[j]-self.p[i])-(self.p[k]-self.p[j])*(self.o[j]-self.o[i])
    }
}
#[derive(Default,Clone,Copy)]
struct Arm{cut:usize,outer:usize,x:usize,w:f32}
struct Prices{
    tab:Vec<[f32;N]>, credit:Vec<[f32;N]>, jit:Vec<f32>, beta:f32, quality:i32
}
impl Prices{
    fn new(p:&Input,s:&Route)->Self{
        let mut z=Prices{tab:vec![[0.;N];p.n+1],credit:vec![[0.;N];p.n+1],
            jit:(0..32768).map(|i|(-(-((i as f64+0.5)/32768.).ln()).ln()) as f32).collect(),beta:0.,quality:0};
        z.update(p,s);z
    }
    fn update(&mut self,p:&Input,s:&Route){
        self.quality=max(s.g,1);
        let risk=self.quality as f32*2e-9;
        self.beta=(0.001*self.quality as f64/p.b as f64) as f32;
        let mut row=[-1e30f32;N];let mut col=row;
        for i in 0..=p.n{for j in 0..=p.n{
            let e=p.arc[i][j];
            let q=0.001*e.g as f32-risk*e.r as f32;
            self.tab[i][j]=q;
            if i==j||i!=0&&j!=0&&(p.lo[i]>=p.hi[j]||p.hi[i]+1<p.lo[j]){continue}
            row[i]=row[i].max(q);col[j]=col[j].max(q);
        }}
        for i in 0..=p.n{for j in 0..=p.n{
            self.credit[i][j]=(0.5*(row[i]+col[j])-self.tab[i][j]).max(0.);
        }}
    }
    // A rotation on either side of the central boundary keeps the opposite
    // side untouched. Feasibility depends on the two arms separately.
    fn half<const LEFT:bool>(&self,p:&Input,s:&Route,m:&Map,t:usize,r:usize,cap:usize,
                              heat:f32,rng:&mut Random,out:&mut [Arm;N])->usize{
        let at=|j|if LEFT{t+1-j}else{t+j};
        let arc=|i,j|if LEFT{self.tab[s.at(at(j))][s.at(at(i))]}else{self.tab[s.at(at(i))][s.at(at(j))]};
        let span=r.min(if LEFT{t}else{p.n-t});
        let mut room=span;let mut scan=0;
        let mut blocker=[0u16;N];
        let mut size=1;
        out[0]=Arm{cut:t,outer:t,x:s.at(at(1)),w:heat*self.jit[rng.pick(32768)]};
        for u in 1..span.min(cap+1){
            let j=at(u);let x=s.at(j);
            room=room.min(if LEFT{j-p.lo[x]}else{p.hi[x]-j});
            if room==0{break}
            let split=if LEFT{t-u}else{t+u};
            let o=m.o[split]-m.o[t];let h=m.p[split]-m.p[t];
            let mut take=0;let mut best=-1e30;
            for k in u+1..=span.min(u+room){
                let i=at(k);let v=s.at(i);
                if if LEFT{i+u>p.hi[v]}else{i-u<p.lo[v]}{break}
                if k>scan{
                    let mut b=k;
                    if LEFT{
                        for &y in &p.succ[v]{if m.at[y]<=t{b=b.min(t+1-m.at[y])}}
                    }else{
                        for &y in &p.pred[v]{if m.at[y]>t{b=b.min(m.at[y]-t)}}
                    }
                    blocker[k]=b as u16;scan=k;
                }
                if blocker[k] as usize<=u{break}
                let end=if LEFT{i-1}else{i};
                let cost=o*(m.p[end]-m.p[split])-h*(m.o[end]-m.o[split]);
                let dc=if LEFT{cost}else{-cost};
                let z=arc(k,1)+arc(u,k+1)-arc(k,k+1)-self.beta*dc as f32+heat*self.jit[rng.pick(32768)];
                if z>best{best=z;take=k}
            }
            if take!=0{
                out[size]=Arm{cut:split,outer:if LEFT{t-take}else{t+take},x:s.at(at(u+1)),w:best-arc(u,u+1)};
                size+=1;
            }
        }
        size
    }
    fn twin(&self,p:&Input,s:&mut Route,m:&mut Map,heat:f32,rng:&mut Random,
            arms:&mut [[Arm;N];2])->bool{
        let t=1+rng.pick(p.n-1);let v=rng.pick(20);
        let r=match v{0..=4=>5,5..=10=>11,11..=15=>22,16..=18=>40,_=>85};
        let cap=if v>=16&&rng.pick(2)!=0{5}else{r};
        if p.lo[s.at(t)]==t&&p.hi[s.at(t+1)]==t+1{return false}
        let na=self.half::<true>(p,s,m,t,r,cap,heat,rng,&mut arms[0]);
        let nb=self.half::<false>(p,s,m,t,r,cap,heat,rng,&mut arms[1]);
        if na+nb==2{return false}
        let mut top=-1e30;let mut au=arms[0][0];let mut av=arms[1][0];
        for u in &arms[0][..na]{let row=&self.tab[u.x];for v in &arms[1][..nb]{
            let z=u.w+v.w+row[v.x];if z>top{top=z;au=*u;av=*v}
        }}
        let (b,l,c,h)=(au.cut,au.outer,av.cut,av.outer);
        if b==t&&c==t{return false}
        let dc=m.turn(l,b,t)+m.turn(t,c,h);
        if s.c+dc>p.b{return false}
        let (mut g,mut r)=(0,0);
        let mut diff=|a,z,x,y|{
            let old=p.arc[s.at(a)][s.at(z)];let new=p.arc[s.at(x)][s.at(y)];
            g+=new.g-old.g;r+=new.r-old.r;
        };
        diff(t,t+1,b,c+1);
        if b<t{diff(l,l+1,l,b+1);diff(b,b+1,t,l+1)}
        if c>t{diff(c,c+1,c,h+1);diff(h,h+1,h,t+1)}
        if b<t{s.a[l+1..=t].rotate_left(b-l)}
        if c>t{s.a[t+1..=h].rotate_left(c-t)}
        s.c+=dc;s.g+=g;s.r+=r;
        m.refresh(s,p,l+1,h);
        verify(p,s,m);true
    }
}
#[inline(always)]
fn verify(_p:&Input,_s:&Route,_m:&Map){
    #[cfg(debug_assertions)]{
        let mut x=*_s;assert!(x.measure(_p));
        assert_eq!((x.c,x.r,x.g),(_s.c,_s.r,_s.g));
        let y=Map::index(&x,_p);
        assert!(_m.at==y.at&&_m.o==y.o&&_m.p==y.p);
    }
}
// Adjacent rotations and equal-width exchanges. No scalar approximation
// is used to update the current route or check its budget.
#[derive(Clone,Copy,Default)]
struct Move {l:usize,b:usize,c:usize,h:usize,dc:i64,dg:i32,dr:i32}
impl Move{
    #[inline]
    fn make(p:&Input,s:&Route,m:&Map,l:usize,b:usize,c:usize,h:usize)->Self{
        let (oa,pa)=(m.o[b]-m.o[l],m.p[b]-m.p[l]);
        let (ob,pb)=(m.o[h]-m.o[c],m.p[h]-m.p[c]);
        let (om,pm)=(m.o[c]-m.o[b],m.p[c]-m.p[b]);
        let dc=ob*(pa+pm)-pb*(oa+om)+om*pa-pm*oa;
        let (mut dg,mut dr)=(0,0);
        let mut diff=|i,j,k,u|{
            let e=p.arc[s.at(k)][s.at(u)];let f=p.arc[s.at(i)][s.at(j)];
            dg+=e.g-f.g;dr+=e.r-f.r;
        };
        diff(l,l+1,l,c+1);diff(h,h+1,b,h+1);
        if b==c{diff(b,b+1,h,l+1)}
        else{diff(b,b+1,h,b+1);diff(c,c+1,c,l+1)}
        Self{l,b,c,h,dc,dg,dr}
    }
    fn legal(&self,p:&Input,s:&Route,m:&Map)->bool{
        let Self{l,b,c,h,..}=*self;
        debug_assert!(l<b&&b<=c&&c<h&&h<=p.n&&(b==c||b-l==h-c));
        if p.hi[s.at(b)]<h||p.lo[s.at(c+1)]>l+1{return false}
        for i in l+1..=b{
            let x=s.at(i);
            if i+h-b>p.hi[x]||p.succ[x].iter().any(|&v|m.at[v]>b&&m.at[v]<=h){return false}
        }
        for i in c+1..=h{
            let x=s.at(i);
            if i+l-c<p.lo[x]||(b<c&&p.pred[x].iter().any(|&v|m.at[v]>l&&m.at[v]<=c)){return false}
        }
        true
    }
    fn apply(&self,p:&Input,s:&mut Route,m:&mut Map){
        let Self{l,b,c,h,dc,dg,dr}=*self;
        if b==c{s.a[l+1..=h].rotate_left(b-l)}
        else{for j in 1..=b-l{s.a.swap(l+j,c+j)}}
        s.c+=dc;s.g+=dg;s.r+=dr;m.refresh(s,p,l+1,h);verify(p,s,m)
    }
}

// Cost-first repair also works if the only useful exchange crosses fixed jobs.
fn proposal(p:&Input,s:&Route,r:&mut Random)->(usize,usize,usize,usize){
    let a=1+r.pick(p.n);
    let spread=match r.pick(5){0=>5,1=>25,_=>p.n};
    let l=max(p.lo[s.at(a)],a.saturating_sub(spread));let h=min(p.hi[s.at(a)],a+spread);
    let b=if l<h{let x=l+r.pick(h-l);if x>=a{x+1}else{x}}else{1+r.pick(p.n)};
    let u=min(a,b)-1;let v=max(a,b);
    if v<=u+1{return (0,1,1,2)}
    match r.pick(9){
        0..=2=>(u,u+1,v-1,v),
        3..=4=>{let mid=if a<b{u+1}else{v-1};(u,mid,mid,v)},
        5..=6=>{let mid=u+1+r.pick(v-u-1);(u,mid,mid,v)},
        _=>{let d=1+r.pick(5.min((v-u)/2));(u,u+d,v-d,v)}
    }
}
fn repair(p:&Input,rec:&mut Records,rng:&mut Random,start:Instant,limit:f64){
    if rec.cheap.c==i64::MAX{return}
    let mut it=0;
    while start.elapsed().as_secs_f64()<limit{
        let mut s=if it%3==0{rec.cheap}else{p.start(it%2==0,5,rng).unwrap_or(rec.cheap)};
        let mut m=Map::index(&s,p);
        let mut scale=0.;
        for i in 1..p.n{scale+=m.turn(i-1,i,i+1).abs() as f64}
        let heat=scale.max(1.)/p.n as f64*if it%2==0{5.}else{1.};
        let begin=start.elapsed().as_secs_f64();
        let end=(begin+0.12).min(limit);
        loop{
            let now=start.elapsed().as_secs_f64();
            if now>=end{break}
            let temp=heat*(-6.*(now-begin)/(end-begin)).exp();
            for _ in 0..256{
                let (a,b,c,h)=proposal(p,&s,rng);
                let mv=Move::make(p,&s,&m,a,b,c,h);
                if mv.dc>0&&mv.dc as f64> -temp*rng.unit().ln(){continue}
                if mv.legal(p,&s,&m){
                    mv.apply(p,&mut s,&mut m);
                    rec.add(&s,p);if s.c<=p.b{return}
                }
            }
        }
        it+=1;
    }
}
impl Prices{
    fn pivot(&self,s:&Route,n:usize,rng:&mut Random)->usize{
        let cost=|i|self.credit[s.at(i)][s.at(i+1)];
        let mut h=rng.pick(n+1);
        for _ in 0..rng.pick(7){
            let j=rng.pick(n+1);
            if cost(j)>cost(h){h=j}
        }
        h
    }
    // A step fixes one bad seam. The worst new seam becomes the next
    // pivot. Never close a chain into an over-budget state.
    fn chain(&self,p:&Input,s:&mut Route,m:&mut Map,rng:&mut Random,
             rec:&mut Records,mut h:usize,heat:f32,depth:usize,bridges:bool){
        let saved=*s;let start=s.val(p.b);
        let unit=(p.sigma*0.001).clamp(0.35,40.) as f32;
        let threshold=-(heat*unit) as f64*(-rng.unit().ln());
        let mut previous=[(0,0);3];
        let mut best=*s;let mut top=NEG;
        for step in 0..depth{
            let low=if step==0{rng.pick(7)}else{rng.pick(4)};
            let rad=match low{0=>29,1=>16,_=>9};
            let mut chosen=Move::default();let mut rank=-1e30f32;let mut next=0;
            let mut close=Move::default();let mut close_gain=-1e30f32;
            let discount=0.72+0.03*rng.pick(10) as f32;
            let mut cursor=rng.pick(32768);
            let mut inspect=|a:usize,b:usize,c:usize,d:usize|{
                if p.hi[s.at(b)]<d||p.lo[s.at(c+1)]>a+1{return}
                let z=Move::make(p,s,m,a,b,c,d);
                if s.c+z.dc>p.b{return}
                let delta=z.dg as f32*0.001-z.dr as f32*(self.quality as f32*2e-9)-z.dc as f32*self.beta;
                let e0=(s.at(a),s.at(c+1));let e1=(s.at(b),s.at(d+1));
                let e2=if b==c{(s.at(d),s.at(a+1))}else{(s.at(c),s.at(a+1))};
                let mut worst=self.credit[e0.0][e0.1];let mut root=a;
                let v=self.credit[e1.0][e1.1];
                if v>worst{worst=v;root=d}
                let v=self.credit[e2.0][e2.1];
                if v>worst{worst=v;root=if b==c{a+d-b}else{c}}
                if b!=c{
                    let v=self.credit[s.at(d)][s.at(b+1)];
                    if v>worst{worst=v;root=b}
                }
                let priority=delta+discount*worst+unit*(0.038+heat*0.16)*self.jit[cursor&32767];
                cursor+=1;
                if delta<=close_gain&&priority<=rank{return}
                if !z.legal(p,s,m){return}
                if delta>close_gain{close_gain=delta;close=z}
                if priority>rank&&(step==0||!previous.iter().any(|v|*v==e0||*v==e1||*v==e2)){
                    rank=priority;chosen=z;next=root;
                }
            };
            for a in h.saturating_sub(rad)..h{
                for d in h+1..=p.n.min(h+rad){inspect(a,h,h,d)}
            }
            for a in h.saturating_sub(rad*2)..h{
                for b in a+1..h{if h-b<=rad&&b-a<=rad{inspect(a,b,b,h)}}
            }
            for d in h+2..=p.n.min(h+rad*2){
                for b in h+1..d{if b-h<=rad&&d-b<=rad{inspect(h,b,b,d)}}
            }
            if bridges||low==0{
                let range=if bridges&&low<=1{p.n}else{rad*3};
                let cap=if bridges{3}else{1};
                for k in 1..=cap{
                    for a in [h,h.checked_sub(k).unwrap_or(p.n)]{
                        if a+k>p.n{continue}
                        for c in a.saturating_sub(range)..=min(p.n-k,a+range){
                            if c>a+k{inspect(a,a+k,c,c+k)}
                            if a>c+k{inspect(c,c+k,a,a+k)}
                        }
                    }
                }
            }
            if close.h==0{break}
            if close_gain as f64+((s.val(p.b)-start)*self.quality as f64*0.001)>0.||
               step+1==depth||chosen.h==0{
                close.apply(p,s,m);rec.add(s,p);
                let gain=(s.val(p.b)-start)*self.quality as f64*0.001;
                if gain>top{best=*s;top=gain}
                break
            }
            previous=[chosen.l,chosen.b,chosen.h].map(|i|(s.at(i),s.at(i+1)));
            chosen.apply(p,s,m);rec.add(s,p);
            let gain=(s.val(p.b)-start)*self.quality as f64*0.001;
            if gain>top{best=*s;top=gain}
            if gain>0.{break}
            h=next;
        }
        *s=if top>threshold{best}else{saved};
        m.refresh(s,p,1,p.n);
    }
}
fn search(p:&Input,rec:&mut Records,rng:&mut Random,start:Instant,limit:f64){
    let begin=start.elapsed().as_secs_f64();
    let pins=(1..=p.n).filter(|&x|p.lo[x]==p.hi[x]).count();
    if pins==p.n||begin>=limit{return}
    let mut s=rec.best;
    let mut m=Map::index(&s,p);
    let mut tab=Prices::new(p,&s);
    let mut arms=[[Arm::default();N];2];
    let openness=(1..=p.n).map(|x|p.hi[x]-p.lo[x]).sum::<usize>() as f64/(p.n*p.n) as f64;
    let share=if pins>0{0.61}else{0.45};
    let mut offset=0.;let (mut hits,mut samples)=(0,0);
    let mut iteration=0;
    while start.elapsed().as_secs_f64()<limit{
        let u=(start.elapsed().as_secs_f64()-begin)/(limit-begin);
        if u>=share{break}
        let t=u/share;
        if (s.g-tab.quality).abs() as f64>0.009*s.g.max(1) as f64{tab.update(p,&s)}
        if samples>=4096{
            let target=(0.28+0.20*openness)*(-3.8*t).exp();
            offset=(offset*0.975+((target*samples as f64/(hits as f64+0.1)).ln()*0.11).clamp(-0.11,0.11)).clamp(-1.3,1.);
            samples=0;hits=0;
        }
        let heat=12.5*(-1.9*t+offset).exp() as f32;
        for _ in 0..96{
            if tab.twin(p,&mut s,&mut m,heat,rng,&mut arms){rec.add(&s,p);hits+=1}
        }
        samples+=96;
        let temp=(0.53*(-2.3*t).exp()*p.sigma).max(0.01);
        for _ in 0..(if pins>0{768}else{72}){
            let (l,b,c,h)=proposal(p,&s,rng);
            let z=Move::make(p,&s,&m,l,b,c,h);
            if s.c+z.dc>p.b{continue}
            let gain=z.dg as f64-s.g as f64*(2e-6*z.dr as f64+z.dc as f64/p.b as f64);
            if gain<0.&&gain<temp*rng.unit().ln(){continue}
            if z.legal(p,&s,&m){z.apply(p,&mut s,&mut m);rec.add(&s,p)}
        }
        if iteration%2==0{
            let h=tab.pivot(&s,p.n,rng);
            tab.chain(p,&mut s,&mut m,rng,rec,h,(temp/p.sigma) as f32,4+(6.*t) as usize,pins>0);
        }
        iteration+=1;
    }
    let mut it=0;
    while start.elapsed().as_secs_f64()<limit{
        if it%192==0{
            s=rec.best;m.refresh(&s,p,1,p.n);
            if it%1536==0{tab.update(p,&s)}
        }
        let heat=0.235f32*(-2.3*(it%192) as f32/192.).exp();
        let h=tab.pivot(&s,p.n,rng);
        tab.chain(p,&mut s,&mut m,rng,rec,h,heat,8+it%11,pins>0);
        it+=1;
    }
}
#[cfg(not(perf_cross))]
fn main(){
    let start=Instant::now();
    let mut p=read();
    let mut rec=Records{best:Route::empty(),cheap:Route::empty(),top:NEG};
    #[cfg(not(perf_lab))]
    let (mut rng,limit)=(Random(SEED),4.38f64.min(1.5+0.035*p.n as f64));
    #[cfg(perf_lab)]
    let (mut rng,limit)=(Random(std::env::args().nth(1).unwrap().parse().unwrap()),std::env::args().nth(2).unwrap().parse::<f64>().unwrap()*0.001);
    if p.n<=10{p.small(1,0,&mut Route::empty(),&mut rec)}
    else{
        p.tighten();
        for mode in 0..5{for rev in [false,true]{
            if let Some(s)=p.start(rev,mode,&mut rng){rec.add(&s,&p)}
        }}
        if rec.best.c>p.b&&p.n<=20{p.cheapest(&mut rec)}
        if rec.best.c>p.b{repair(&p,&mut rec,&mut rng,start,limit)}
        if rec.best.c<=p.b{
            let old=rec.best;
            search(&p,&mut rec,&mut rng,start,limit);
            let mut check=rec.best;
            if !check.measure(&p)||check.c>p.b||check.val(p.b)<old.val(p.b){rec.best=old}
        }
    }
    let out=if rec.best.c<=p.b{rec.best}else{rec.cheap};
    for i in 1..=p.n{print!("{} ",out.at(i))}
    println!();
}
