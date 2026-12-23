const top=(a,k)=>[...a].sort((x,y)=>y-x).slice(0,k).reduce((x,y)=>x+y,0);
function rent(O,p,l,h,L,R,paid=()=>false){
 const T=[],U=[],V=[],n=O.length;
 for(let x=0;x<n;x++){if(L<=l[x]&&h[x]<=R)T.push(x);else if(L<=l[x])U.push(x);else if(h[x]<=R)V.push(x);}
 const s=R-L+1-T.length;if(s<0)throw Error('infeasible original geometry');
 const d=(a,b)=>paid(a,b)?0:Math.max(0,O[a]*p[b]-O[b]*p[a]);
 const A=U.map(u=>T.reduce((z,x)=>z+d(x,u),0)),B=V.map(v=>T.reduce((z,x)=>z+d(v,x),0)),E=U.map(u=>V.map(v=>d(v,u)));
 const pool=top(A,A.length)+top(B,B.length)+E.reduce((z,r)=>z+r.reduce((x,y)=>x+y,0),0);
 let refund=0;
 for(let a=0;a<=Math.min(s,A.length);a++){
  const b=Math.min(s-a,B.length);let q=0;
  if(!a||!b)q=top(A,a)+top(B,b);
  else if(a===1)for(let i=0;i<A.length;i++)q=Math.max(q,A[i]+top(B.map((z,j)=>z+E[i][j]),b));
  else if(b===1)for(let j=0;j<B.length;j++)q=Math.max(q,B[j]+top(A.map((z,i)=>z+E[i][j]),a));
  else q=Math.min(top(A.map((z,i)=>z+top(E[i],b)),a)+top(B,b),top(B.map((z,j)=>z+top(A.map((_,i)=>E[i][j]),a)),b)+top(A,a));
  refund=Math.max(refund,q);
 }
 return {s,T,U,V,pool,refund,lower:pool-refund};
}
const M=249,n=500,L=249,R=250,p=Array(n).fill(1),O=Array(n).fill(0),l=Array(n).fill(0),h=Array(n).fill(n-1);
for(let i=0;i<M;i++){O[i]=100;h[i]=R;} l[M]=L;h[M]=R;for(let i=M+1;i<=2*M;i++)l[i]=L;
const r=rent(O,p,l,h,L,R),w=[n-1,...Array.from({length:M-1},(_,i)=>i),M,M-1,...Array.from({length:M},(_,i)=>M+1+i)];
let C0=n+100*M,C=C0,prefix=0;for(let i=0;i<n;i++){const x=w[i];if(l[x]>i||i>h[x])throw Error('window');C+=prefix;prefix+=O[x];}
let smith=C0+M*(M-1)/2*100;
if(new Set(w).size!==n||smith+r.lower!==C||C!==9337900)throw Error('n500 check');
console.log(JSON.stringify({smith,pairOnly:smith+100*M*M,truth:C,slack:r.s,debit:r.pool,refund:r.refund}));
