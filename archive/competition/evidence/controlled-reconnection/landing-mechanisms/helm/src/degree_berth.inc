 // Fixed h starts an oriented traversal of the opposite half (reverse actual arcs for a fixed last).
 // Degree inequalities are bounds on this same membership; use incoming AND outgoing,
 // with one terminal vertex not charged. Endpoints absent from true possible continuations need not be tested.
 struct Twin{int val[2],id[2];Twin(){val[0]=val[1]=100001;id[0]=id[1]=-1;}void add(int v,int k){if(v<val[0]){val[1]=val[0];id[1]=id[0];val[0]=v;id[0]=k;}else if(v<val[1]){val[1]=v;id[1]=k;}}int get(int skip)const{return val[skip==id[0]];}};
 Twin incLo[N],incHi[N],outLo[N],outHi[N];bool lastOK[N]{},nextOK[N]{};
 int start=s?h:l,finish=s?l:h,second=start+(s?-1:1);
 for(int i=l;i<=h;i++){int x=r.a[i];lastOK[x]=V[x].l<=finish&&finish<=V[x].r;nextOK[x]=V[x].l<=second&&second<=V[x].r;
 for(int j=l;j<=h;j++)if(i!=j){int y=r.a[j],a=s?y:x,b=s?x:y;if(s?anc[x][y]:anc[y][x])lastOK[x]=false;
 if(anc[a][b]||(desc[a]&anc[b]).any())continue;int lo=max({l,V[a].l,V[b].l-1}),hi=min({h-1,V[a].r,V[b].r-1});if(lo>hi)continue;int g=E[a][b].g;
 incLo[y].add(g,x);incHi[y].add(-g,x);outLo[x].add(g,y);outHi[x].add(-g,y);}}
 vector<End> tighten;for(auto t:ends){int x=t.id;ll im=0,iM=0,om=0,oM=0,maxSkip=-1,minSkip=100001;int missing=0;bool ok=true;
 for(int i=l;i<=h&&ok;i++){int v=r.a[i];if(v!=x){int skip=nextOK[v]?-2:x,vmin=incLo[v].get(skip),vv=incHi[v].get(skip);if(vmin>100000||vv>100000){ok=false;break;}im+=vmin;iM-=vv;}
 int vmin=outLo[v].get(x),neg=outHi[v].get(x);if(vmin>100000||neg>100000){++missing;if(v==x||!lastOK[v])ok=false;continue;}int vmax=-neg;om+=vmin;oM+=vmax;if(v!=x&&lastOK[v]){maxSkip=max<ll>(maxSkip,vmin);minSkip=min<ll>(minSkip,vmax);}}
 if(!ok||missing>1||(!missing&&maxSkip<0))continue;if(!missing){om-=maxSkip;oM-=minSkip;}t.lo=max(t.lo,max(im,om));t.hi=min(t.hi,min(iM,oM));if(t.lo<=t.hi)tighten.push_back(t);}
 ends.swap(tighten);
