// Independent enumeration of T91, using actual arrays for the three full permutations.
'use strict';
function test(){
let seed=73318; function rnd(x){seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed%x}
let count=0,ok=0,both=0,diff=0;
for(let trial=0;trial<120;trial++){
let n=7+rnd(9),I=Array.from({length:n},(_,i)=>i+1),R=I.map(t=>t+rnd(n+1-t)),L=I.map(t=>1+rnd(t)),edges=I.flatMap(t=>I.filter(j=>j>t&&!rnd(15)).map(j=>[t,j]));
R.unshift(0);L.unshift(0)
let left=k=>k-L[k],right=k=>R[k]-k,alpha=(i,u)=>I.find(t=>t>i&&left(t)<u)??n+1,beta=(i,u)=>I.filter(t=>t<=i&&right(t)<u).at(-1)??0;
for(let a=0;a<n;a++)for(let b=a+1;b<n;b++)for(let c=b+1;c<n;c++)for(let d=c+1;d<=n;d++){
let A=I.slice(a,b),B=I.slice(c,d),p=b-a,q=d-c,RA=Math.min(...A.map(right)),LB=Math.min(...B.map(left));
let xy=edges.some(([i,j])=>A.includes(i)&&B.includes(j)),D=Math.min(n+1,...edges.filter(([i,j])=>A.includes(i)&&j>b).map(h=>h[1])),P=Math.max(0,...edges.filter(([i,j])=>i<=c&&B.includes(j)).map(h=>h[0]))
let AB=alpha(b,p),AD=alpha(d,p),BA=beta(a,q),BC=beta(c,q),H=alpha(b,p-q),J=beta(c,q-p);
for(let r=b+1;r<=n;r++)if(r<c||r>d)for(let s=0;s<c;s++)if((s<a||s>b)&&r!==s){
let valid=!xy&&r<D&&s>=P&&s>=BA&&r<AD&&s<AB&&r>=BC&&r<=b+RA-q*+(r<d)&&s>=c-LB+p*+(s>a)&&(p<=q||H>c||r<H)&&(q<=p||J<=b||s>=J)&&(r>=AB||s<BC);
function one(x,y){
let pos=Array(n+1),m=0;
for(let i=0;i<=n;i++){
 if(i&&!(x&&a<i&&i<=b)&&!(y&&c<i&&i<=d))pos[i]=++m;
 if(x&&r==i)for(let j of A)pos[j]=++m;
 if(y&&s==i)for(let j of B)pos[j]=++m;
}
return I.every(t=>L[t]<=pos[t]&&pos[t]<=R[t])&&(!(x&&y)||edges.every(([i,j])=>pos[i]<pos[j]))
}
let x=one(true,false),y=one(false,true),expected=(!x||!y)&&one(true,true);count++;if(valid!==expected)throw Error(JSON.stringify({n,a,b,c,d,r,s,valid,expected,L,R,edges}));if(valid){ok++;both+=+(!x&&!y);diff+=+(p!==q)}
}
}
}
return {count,ok,both,diff}}
const result = test()
if(result.count !== 1224870 || result.ok !== 2609 || result.both !== 373 || result.diff !== 1111)throw Error('inconsistent reference enumeration')
console.log(result)
