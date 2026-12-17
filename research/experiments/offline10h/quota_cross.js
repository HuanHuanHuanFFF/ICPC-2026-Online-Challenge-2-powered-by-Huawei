// Independent direct cofactor test, comparing counts of all tours with
// bucket pair counts induced by ALL permutations of heads for n<=7.
'use strict';
function run(){
function fact(n){return n>1?n*fact(n-1):1}
function ch(n,k){return fact(n)/(fact(k)*fact(n-k))}
function det(M){if(!M.length)return 1;let t=0;for(let j=0;j<M.length;j++)if(M[0][j])t+=(-1)**j*M[0][j]*det(M.slice(1).map(r=>r.filter((_,i)=>j!==i)));return t}
let all=n=>Array.from({length:n},(_,i)=>i);
function estimate(n,w,m){
 let k=m.length,d=m.map(u=>u.reduce((x,y)=>x+y,0)),A=1,C=1,den=1,W=[],V=[],T=[],l=[];
 for(let a=0;a<k;a++){
 let s=d[a],u=m[a][a];A*=ch(Math.min(w,n+1-w*a),s);for(let b=0;b<k;b++)if(a!=b)den*=fact(m[a][b]);
 if(u==s){let t=(-1)**s;for(let y=0;y<s;y++)t+=(-1)**y*ch(s,y)*fact(s-y-1);C*=t;continue}
 let p=0,q=0;for(let y=0;y<=u;y++){let z=(-1)**y*ch(s,y)*fact(s-y-1)**2/fact(u-y);p+=z;q+=z*y}
 l.push(a);W.push(p);V.push(q);T.push(s*p-q);
 }
 if(l.length==0)return A*C
 let small=[T];
 for(let i=1;i<l.length;i++){
 let a=l[i],s=0,row=[];
 for(let j=l.length-1;j>=0;j--){let b=l[j];row[j]=s*T[j]-m[a][b]*W[j]+(i===j?V[j]:0);s+=(i===j?d[a]:0)-m[a][b]}
 small.push(row)
 }
 return A*C*Math.abs(det(small))/den
}
let tests=0,zero=0;
for(let n=1;n<=7;n++)for(let w of [2,3,4,6]){
 let k=Math.ceil((n+1)/w),h=new Map()
 function next(p,S){
 if(S.length){for(let v of S)next(p.concat([v]),S.filter(t=>v!==t));return}
 let m=all(k).map(()=>all(k).fill(0));p.forEach((z,i)=>{if(z!==i)m[Math.floor(i/w)][Math.floor(z/w)]++})
 let i=0,t=0;do{i=(p[i]+1)%(n+1);t++}while(i!==0)
 let key=m.join(',');if(!h.has(key))h.set(key,{m,c:0});if(t===n+1)h.get(key).c++;
 }
 next([],all(n+1));for(let {m,c} of h.values()){
 let v=estimate(n,w,m);if(v!==c)throw Error(JSON.stringify({n,w,m,c,v}));tests++;zero+=+(!c)
 }
}
return {tests,zero}}
const tally=run()
if(tally.tests!==2362||tally.zero!==853)throw Error('census')
console.log(tally)
