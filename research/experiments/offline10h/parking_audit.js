// T88. Direct backtracking, no prefix or deadline greedy selection in the oracle.
'use strict';
function run(){
let seed=771621;const pick=n=>(seed=(Math.imul(seed,1664525)+1013904223)>>>0)%n;
let tests=0,valid=0,inn=0
for(let n=2;n<=8;n++){
 let A=Array.from({length:n},(_,i)=>i+1)
 for(let z=0;z<20;z++){
 let L=A.map(x=>x-pick(x)),R=A.map(x=>x+pick(n+1-x))
 L.unshift(0); R.unshift(0)
 let arcs=[]
 for(let i=1;i<=n;i++)for(let j=i+1;j<=n;j++)if(pick(5)==0){arcs.push([i,j]);L[j]=Math.max(L[j],1+L[i])}
 for(let [i,j] of [...arcs].reverse())R[i]=Math.min(R[i],R[j]-1)
 for(let a=0;a<n;a++)for(let b=a+1;b<=n;b++){let s=A.slice(a,b),left=s.map(x=>L[x]).sort((a,b)=>a-b),right=s.map(x=>R[x]).sort((a,b)=>a-b)
 let lo=Math.max(...left.map((v,j)=>v-a-j-1)),hi=Math.min(...right.map((v,j)=>v-a-j-1))
 for(let h=-a;h<=n-b;h++){
   function dfs(unseen,next){if(!unseen.length)return true;for(let i of unseen)if(L[i]<=next&&next<=R[i]&&!arcs.some(([p,q])=>q===i&&unseen.includes(p))&&dfs(unseen.filter(x=>x!==i),next+1))return true;return false}
   tests++;let ok=dfs(s,a+h+1); if(ok!==(lo<=h&&h<=hi))throw Error(JSON.stringify({s,L,R,arcs,h}));if(ok){valid++;if(s.some(x=>x+h<L[x]||x+h>R[x]))inn++}
 }}}}return {tests,valid,inn}}
const sample=run()
if(sample.tests!==10780||sample.valid!==5212||sample.inn!==600)throw Error('count mismatch')
console.log(sample)
