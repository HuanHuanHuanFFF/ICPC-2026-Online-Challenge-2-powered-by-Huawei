const examples=[
 {W:[[0,2],[0,6],[1,2],[0,5],[0,6],[2,6],[1,6],[0,7]],D:[[0,5],[0,6],[1,7],[3,4]],F:[[6,2],[5,3]],P:[0,1,4,7],I:[0,4]},
 {W:[[0,4],[0,4],[0,2],[3,5],[3,5],[0,5]],D:[[2,5]],F:[[0,3],[4,4]],P:[1,2,5],I:[1,5],cost:[1,2,1]}
];
const ck=(v,s)=>{if(!v)throw Error(s)};
function test({W,D,F,P,I,cost=P.map(()=>1)}){
 const n=W.length, jobs=W.map((_,i)=>i);ck(W.every(([l,h],i)=>l<=i&&i<=h)&&D.every(([x,y])=>x<y),'old legal');
 const A=jobs.map(i=>jobs.map(j=>i===j?0:-10000));for(const [i,j] of D)A[i][j]=1;
 for(const k of jobs)for(const i of jobs)for(const j of jobs)A[i][j]=Math.max(A[i][j],A[i][k]+A[k][j]);
 const at=m=>jobs.map(i=>{const live=P.map((x,j)=>[x,j]).filter(([x,j])=>!(m>>j&1));return [
 Math.max(...jobs.map(j=>W[j][0]+A[j][i]),...F.map(([j,k])=>k+A[j][i]),...live.map(([j])=>j+A[j][i])),
 Math.min(...jobs.map(j=>W[j][1]-A[i][j]),...F.map(([j,k])=>k-A[i][j]),...live.map(([j])=>j-A[i][j])) ];});
 const all=(1<<P.length)-1, base=at(all), old=at(0),[l,h]=I, S=jobs.filter(x=>old[x][0]>=l&&old[x][1]<=h),delta=S.length-(h-l+1);
 const edge=(x,side)=>P.reduce((m,y,j)=>m|((side?y-A[x][y]<=h:y+A[y][x]>=l)?1<<j:0),0);
 const bundle=S.map(x=>[base[x][0]<l?edge(x,0):-1,base[x][1]>h?edge(x,1):-1]);
 const opened=m=>P.filter((_,i)=>m>>i&1), price=m=>cost.reduce((x,y,i)=>x+(m>>i&1)*y,0);
 function feasible(z){let bit=0;for(const t of jobs){let p=-1;for(const i of jobs)if(!(bit>>i&1)&&z[i][0]<=t&&(p<0||z[i][1]<z[p][1]))p=i;if(p<0||z[p][1]<t)return false;bit|=1<<p;}return true;}
 let cut=-1,whole=-1;for(let m=0;m<=all;m++){
  const z=at(m), esc=bundle.filter(([a,b])=>(a>=0&&(a&m)===a)||(b>=0&&(b&m)===b)).length;
  ck(z.filter(([x,y])=>x>=l&&y<=h).length===S.length-esc,'stationary Hall bundle');
  if(esc>=delta&&(cut<0||price(m)<price(cut)))cut=m;
  if(feasible(z)&&(whole<0||price(m)<price(whole)))whole=m;
 }
 ck(feasible(base)&&cut>=0&&whole>=0,'known F geometry');
 return {n,I,delta,S,bundle,cut:opened(cut),whole:opened(whole),wholePrice:price(whole)};
}
const z=examples.map(test);ck(z[0].delta===2&&z[0].cut.join()=='4','eight-task coalition');ck(z[1].cut.join()=='1'&&z[1].whole.join()=='2,5','strict weighted local/global');console.log(JSON.stringify(z));
