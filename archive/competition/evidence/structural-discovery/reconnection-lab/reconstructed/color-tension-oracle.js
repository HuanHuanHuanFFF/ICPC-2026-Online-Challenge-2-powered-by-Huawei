// Rebuilt from the post-reset V8 experiment. Not a pre-reset source file.
function experiment(seed=17588162,total=520){
 let state=seed;
 const r=n=>{state=(Math.imul(state,1664525)+1013904223)>>>0;return (state>>>8)%n;};
 const ck=(x,s)=>{if(!x)throw Error(s)};
 const shuffle=a=>{for(let i=a.length-1;i>0;i--){let j=r(i+1);[a[i],a[j]]=[a[j],a[i]]}return a};
 const det=([o,p],[u,v])=>o*v-u*p;
 const potentials=(n,edges)=>{
   let d=Array(n).fill(0);
   for(let k=0;k<n;k++){
     let change=false;
     for(let e of edges)if(d[e.v]>d[e.u]+e.c){d[e.v]=d[e.u]+e.c;change=true}
     if(!change){let a=d[0];return d.map(x=>x-a)}
   }
   return null;
 };
 function optimize(n,hard,soft,supply,q0){
   let D=supply.slice(),cap=1+D.reduce((a,b)=>a+Math.abs(b),0)+soft.reduce((a,e)=>a+e.k,0);
   let E=hard.map(e=>({...e,k:cap})).concat(soft),N=n+2,S=n,T=n+1;
   let adj=Array.from({length:N},()=>[]),col=[];
   function add(a,b,k,p){
     let e={to:b,cap:k,price:p,idx:adj[b].length},z={to:a,cap:0,price:-p,idx:adj[a].length};
     adj[a].push(e);adj[b].push(z);return e;
   }
   let earlySat=0;
   for(let e of E){
     let red=e.c+q0[e.u]-q0[e.v],x=red<0?e.k:0;
     if(x){ck(e.k<cap,"hard negative before flow");++earlySat;D[e.u]-=x;D[e.v]+=x}
     let q=x?add(e.v,e.u,e.k,-red):add(e.u,e.v,e.k,red);
     col.push([e,q,x]);
   }
   let d0=0;
   for(let a=0;a<n;a++){
     if(D[a]>0){add(S,a,D[a],0);d0+=D[a]}
     if(D[a]<0)add(a,T,-D[a],0);
   }
   let sent=0,iterations=0,phi=Array(N).fill(0);
   while(sent<d0){
     let P=Array(N).fill(null),dist=Array(N).fill(Infinity),used=Array(N).fill(false);dist[S]=0;
     for(let j=0;j<N;j++){
       let a=-1;for(let i=0;i<N;i++)if(!used[i]&&(a<0||dist[i]<dist[a]))a=i;
       if(a<0||!isFinite(dist[a]))break;
       used[a]=true;
       for(let q of adj[a])if(q.cap){
         let e=q.price+phi[a]-phi[q.to];ck(e>=0,"negative reduced cost");
         if(dist[q.to]>dist[a]+e){dist[q.to]=dist[a]+e;P[q.to]=[a,q]}
       }
     }
     ck(isFinite(dist[T]),"transshipment infeasible despite primal valid");
     for(let a=0;a<N;a++)if(isFinite(dist[a]))phi[a]+=dist[a];
     let need=d0-sent;
     for(let q=T;q!==S;q=P[q][0])need=Math.min(need,P[q][1].cap);
     for(let q=T;q!==S;q=P[q][0]){let [a,e]=P[q];e.cap-=need;adj[e.to][e.idx].cap+=need}
     sent+=need;++iterations;
   }
   let rel=[],dual=0,active=0;
   for(let [e,o,x] of col){
     let f=x?o.cap:e.k-o.cap;dual+=e.c*f;
     if(f<e.k)rel.push({u:e.u,v:e.v,c:e.c});
     if(f>0)rel.push({u:e.v,v:e.u,c:-e.c});
     if(e.k<cap&&f>0)++active;
   }
   let dist=potentials(n,rel);ck(dist,"negative cycle at optimum");
   let primal=dist.reduce((a,x,i)=>a+x*supply[i],0);
   for(let e of soft)primal+=e.k*Math.max(0,dist[e.v]-dist[e.u]-e.c);
   ck(primal===-dual,"duality");
   return {q:dist,primal,dual,earlySat,iterations,active};
 }
 let raw=0,ok=0,multi=0,negCycles=0,softActive=0,aug=0,exactMoney=0,winnersParentBetter=0,feasibleMoneyOnly=0;
 for(let k=0;k<total;k++){
   let n=5+r(4),ids=Array.from({length:n},(_,i)=>i);
   let a=ids.slice(),b=shuffle(ids.slice()),index=b.map((_,i)=>b.indexOf(i)+1);
   let L=[],H=[],col=[];
   for(let u of ids){L[u]=Math.min(u+1,index[u]);H[u]=Math.max(u+1,index[u]);col[u]=L[u]===H[u]?0:u+1<index[u]?1:2}
   let ao=[0],bo=[0],F=[0],fixed=[-1];
   for(let t=1;t<=n;t++){
     ao[t]=ao[t-1]+(col[a[t-1]]===1);bo[t]=bo[t-1]+(col[b[t-1]]===1);
     fixed[t]=col[a[t-1]]===0?a[t-1]:-1;F[t]=F[t-1]+(fixed[t]<0);
   }
   let arcs=[],pred=Array(n).fill(0);
   for(let u=0;u<n;u++)for(let v=u+1;v<n;v++)if(index[u]<index[v]&&r(5)===0){arcs.push([u,v]);pred[v]|=1<<u}
   if(k%5===1||k%5===2){let u=r(n),t=L[u]+r(H[u]-L[u]+1);L[u]=H[u]=t}
   for(let [u,v] of arcs)L[v]=Math.max(L[v],L[u]+1);
   for(let j=arcs.length-1;j>=0;j--){let[u,v]=arcs[j];H[u]=Math.min(H[u],H[v]-1)}
   if(L.some((l,j)=>l>H[j]))continue;
   let hard=[];
   const add=(u,v,c)=>hard.push({u,v,c});
   let qlo=ao.map((v,t)=>k%4===0?Math.floor((v+bo[t])/2):bo[t]);
   let qhi=ao.map((v,t)=>k%4===0?Math.ceil((v+bo[t])/2):v);
   for(let t=0;t<=n;t++){add(0,t,qhi[t]);add(t,0,-qlo[t])}
   for(let l=1;l<=n;l++)for(let z=l;z<=n;z++){
     let red=0,blue=0;
     for(let x of ids)if(L[x]>=l&&H[x]<=z){red+=col[x]===1;blue+=col[x]===2}
     add(l-1,z,F[z]-F[l-1]-blue);add(z,l-1,-red);
   }
   let q0=potentials(n+1,hard),rr=[r(20),1+r(17)],bb=[r(20),1+r(17)];
   let moments=ids.map(x=>col[x]===1?rr:col[x]===2?bb:[r(40),1+r(24)]);
   let gamma=[[],[],[]];gamma[1][1]=r(260)-100;gamma[2][2]=r(260)-100;
   gamma[2][1]=r(260)-100;gamma[1][2]=gamma[1][1]+gamma[2][2]-gamma[2][1]-r(180);
   let jump=ids.map(x=>Array.from({length:n},()=>r(260)-100));
   const price=(x,y)=>col[x]&&col[y]?gamma[col[x]][col[y]]:jump[x][y];
   const bill=(w)=>{let c=51,z=0,s=0;for(let i=0;i<n;i++){let x=w[i];c+=z*moments[x][1];z+=moments[x][0];if(i)s+=price(w[i-1],x)}return [c,s]};
   let best=Infinity,bestC=Infinity,nw=0,idx=[],q=[0];
   const D=(t,mask)=>{
     if(t>n){let [C,G]=bill(idx);best=Math.min(best,2*(C+G));bestC=Math.min(bestC,C);++nw;return}
     for(let x of ids)if(!(mask>>x&1)&&L[x]<=t&&t<=H[x]&&!(pred[x]&~mask)){
       let d=q[t-1]+(col[x]===1);if(d<qlo[t]||d>qhi[t])continue;
       idx[t-1]=x;q[t]=d;D(t+1,mask|(1<<x));
     }
   };
   D(1,0);raw+=nw;
   ck(Boolean(q0)===Boolean(nw),"geometry coverage");
   if(!q0)continue;
   const w=Array(n+1).fill(0),soft=[];
   let kappa=2*det(rr,bb);
   const diff=(l,h,v)=>{w[h]+=v;w[l]-=v};
   for(let i=1;i<=n;i++){
     if(fixed[i]<0)diff(i-1,i,-kappa*F[i-1]);
     else w[i-1]+=2*(det(rr,moments[fixed[i]])-det(bb,moments[fixed[i]]));
   }
   w[0]-=w.reduce((a,b)=>a+b,0);
   let fee0=optimize(n+1,hard,[],w,q0);
   const emit=(q)=>{
     let P=[],u=0;
     for(let t=1;t<=n;t++){
       let x=fixed[t];
       if(x<0){
         let c=q[t]>q[t-1]?1:2,r0=-1;
         for(let j of ids)if(col[j]===c&&!(u>>j&1)&&L[j]<=t&&(r0<0||H[j]<H[r0]))r0=j;
         ck(r0>=0&&H[r0]>=t,"color interval EDF");x=r0;
       }
       ck(!(u>>x&1)&&!(pred[x]&~u)&&L[x]<=t&&t<=H[x],"true readiness/date");P.push(x);u|=1<<x;
     }
     return P;
   };
   ck(bill(emit(fee0.q))[0]===bestC,"true original cheapest fee");++exactMoney;
   for(let t=1;t<n;t++){
     let x=fixed[t],y=fixed[t+1];
     if(x<0&&y<0){
       let a=2*gamma[2][2],b=gamma[2][1]+gamma[1][2],c=2*gamma[1][1],v=c+a-2*b;
       let d=gamma[2][1]-gamma[1][2];
       diff(t-1,t+1,b-a);diff(t,t+1,d);diff(t-1,t,-d);
       if(v)soft.push({u:t-1,v:t+1,c:1,k:v});
     }else if(x>=0&&y<0){
       let t0=ids.find(z=>col[z]===1),t1=ids.find(z=>col[z]===2);
       if(t0!==undefined&&t1!==undefined)diff(t,t+1,2*(price(x,t0)-price(x,t1)));
       for(let z of ids)if(col[z])jump[x][z]=jump[x][ids.find(j=>col[j]===col[z])];
     }else if(x<0&&y>=0){
       let t0=ids.find(z=>col[z]===1),t1=ids.find(z=>col[z]===2);
       if(t0!==undefined&&t1!==undefined)diff(t-1,t,2*(price(t0,y)-price(t1,y)));
       for(let z of ids)if(col[z])jump[z][y]=jump[ids.find(j=>col[j]===col[z])][y];
     }
   }
   w[0]-=w.reduce((a,b)=>a+b,0);
   let rawOld=nw;best=Infinity;nw=0;D(1,0);ck(nw===rawOld,"did not change geometry");
   let out=optimize(n+1,hard,soft,w,q0);
   let f0=bill(emit(out.q)),f1=bill(a),f2=bill(b),z0=2*(f0[0]+f0[1]);
   ck(z0===best,"true fee+convex adjacent objective");ck(f0[0]>=bestC,"objective not cheaper than optimum fee");
   negCycles+=out.earlySat;softActive+=out.active;aug+=out.iterations;multi+=nw>1;
   winnersParentBetter+=z0<2*Math.min(f1[0]+f1[1],f2[0]+f2[1]);
   feasibleMoneyOnly+=f0[0]!==bestC;++ok;
 }
 return {seed,trials:total,geometryOnlyOrders:raw,positiveDomains:ok,nontrivialDomains:multi,earlySaturatedSoftArcs:negCycles,softArcsUsed:softActive,
         augmentations:aug,exactPureMoneyComparisons:exactMoney,betterThanEarlierBoth:winnersParentBetter,selectedCostAboveMinFee:feasibleMoneyOnly};
}
console.log(JSON.stringify(experiment(17588162,520)));
