 shoulder::emit("root",root);int mode=atoi(argv[2]),depth=getenv("RIVET_STEPS")?atoi(getenv("RIVET_STEPS")):3,frac=getenv("RIVET_PERMILLE")?atoi(getenv("RIVET_PERMILLE")):180;
 for(int j=1;j<n;j++)pristineNext[root.a[j]]=root.a[j+1];ab seed=root;int actual=0;vector<pair<int,int>>target;for(int round=0;round<depth;round++){
  if(mode==0)break;shoulder::offer(seed,1e80);auto p=shoulder::tripick;ab next{};if(!shoulder::make(seed,p,next))break;int prev=genCount;
  for(int j=0;j<3;j++)if(p.ax[j]&&genHold[p.ax[j]]==0){genHold[p.ax[j]]=p.ay[j];target.emplace_back(p.ax[j],p.ay[j]);++genCount;}
  if(genCount==prev||rivetAlive(next,genHold)!=genCount)return 6;seed=next;++actual;
 }
 shoulder::emit("child",seed);int originalNext[N]{},childNext[N]{},pos[N]{};for(int j=1;j<n;j++){originalNext[root.a[j]]=root.a[j+1];childNext[seed.a[j]]=seed.a[j+1];pos[seed.a[j]]=j;}int shortages=0;int matched=0;long long grossDiff=0;
 if(mode>=2){cur=ah=am=seed;ag=seed.value();reset();for(int t=0;t<=n;t++)aO[cur.a[t]]=W[cur.a[t]][cur.a[t+1]];bq::a=bq::iX{};dt::aU=seed;dt::cp=true;}
 if(mode>=3)for(auto [x,y]:target){int xx=x,yy=y;if(mode>=4){ll best=LLONG_MAX;int v=0;for(int t=1;t<n;t++){int u=seed.a[t],z=seed.a[t+1];if(genHold[u]==z||rivetNext[u]||(mode==4?originalNext[u]!=z:originalNext[u]==z))continue;ll d=ll(abs(E[x][y].g-E[u][z].g))+ll(abs(E[x][y].e-E[u][z].e))*20+ll(abs(pos[x]-t))*20;
   if(d<best){best=d;v=u;}}if(!v){++shortages;continue;}xx=v;yy=childNext[v];grossDiff+=best;++matched;}rivetNext[xx]=yy;++rivetCount;}
 stopAt=scWork*frac/1000;shoulder::emit("start",ah);scReplay=true;fX(4.52);scReplay=false;ab remained=bq::dz(ah);shoulder::emit("lane",remained);const ab& out=remained.c<=B&&remained.value()>root.value()?remained:root;shoulder::emit("final",out);for(int j=1;j<=n;j++)printf("%d%c",out.a[j]," \n"[j==n]);
 fprintf(stderr,"RIVET mode=%d steps=%d depth=%d targets=%d protected=%d matching=%d missing=%d distance=%lld lockChecks=%lld minAlive=%d misses=%lld reject=%lld targetLane=%d targetFinal=%d protectedLane=%d protectedFinal=%d oldfallback=%d work=%lld\n",mode,actual,depth,genCount,rivetCount,matched,shortages,grossDiff,lockChecks,lockChecks?lockMin:-1,lockMiss,lockRejected,rivetAlive(remained,genHold),rivetAlive(out,genHold),rivetAlive(remained,rivetNext),rivetAlive(out,rivetNext),&out==&root,aC);
 for(auto [x,y]:target)fprintf(stderr,"TARGET %d %d\n",x,y);for(int x=1;x<=n;x++)if(rivetNext[x])fprintf(stderr,"PROTECTED %d %d\n",x,rivetNext[x]);return scWork==aC?0:5;}
