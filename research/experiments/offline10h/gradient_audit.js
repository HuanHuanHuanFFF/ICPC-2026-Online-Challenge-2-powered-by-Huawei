// Literal true fees with fixed shape. Contrasts are old and new cut arrays.
'use strict';
function run(seed=170941){
let R=n=>{seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed%n}
let ok=0,absent=0
for(let i=0;i<600;i++){
 let n=4+R(23),P=[0],O=[0],range=[0];for(let j=1;j<=n;j++){P.push(P.at(-1)+R(100)+1);O.push(O.at(-1)+R(500));range.push(j)}
 let k=3+R(Math.min(n-2,8)),ord=range.slice(0,k+1)
 for(let a=k-1;a>1;a--){let b=R(a)+1;[ord[a],ord[b]]=[ord[b],ord[a]]}
 function draw(){let m=range.slice(0);for(let a=n;a>0;a--){let b=R(a+1);[m[a],m[b]]=[m[b],m[a]]}return m.slice(0,k).sort((a,b)=>a-b)}
 let X=draw(),Y=draw(),K=X.map(()=>X.map(()=>0)),v=X.map(()=>0)
 for(let t=0;t<k;t++){
  let a=ord[t],b=ord[t+1]-1
  for(let j=0;j<k;j++)K[a][j]+=v[j];v[a]++;
  for(let j=0;j<k;j++)K[b][j]-=v[j];v[b]--;
 }
 for(let j=0;j<k;j++)K[j][j]++;
 function fee(c){let old=0;for(let h=1;h<=n;h++)old+=(P[h]-P[h-1])*O[h-1];let pts=[0,...c,n],z=0,u=0
 for(let a of ord)for(let j=pts[a]+1;j<=pts[a+1];j++){z+=u*(P[j]-P[j-1]);u+=O[j]-O[j-1]}return z-old}
 let c0=0,g=0,h=0;
 for(let u=0;u<k;u++)for(let z=0;z<k;z++){
 let i=X[u],j=X[z],di=P[Y[u]]-P[i],ei=O[Y[u]]-O[i],dj=O[Y[z]]-O[j]
 if(Math.abs(K[u][z])>1||K[u][z]!==-K[z][u])throw Error('non skew')
 c0+=P[i]*O[j]*K[u][z];g+=K[u][z]*(di*O[j]-ei*P[j]);h+=di*dj*K[u][z];
 }
 if(c0!==fee(X)||c0+g+h!==fee(Y))throw Error(JSON.stringify({n,k,ord,X,Y,K,c0,g,h,check:fee(Y)}))
 ok++;if(!h)absent++;
}
return {ok,absent}}
const check=run()
if(check.ok!==600||check.absent!==130)throw Error('coefficient check')
console.log(check)
