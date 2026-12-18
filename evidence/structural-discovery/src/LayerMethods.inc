 vector<pair<int,int>> guide,red;bool factored=false;
 void circuit(){
  // Directed tail walk in the *original* raw graph, not a later record:
  // if c_i is the tail, the open arc targets old successor of c_{i+1}.
  // Closes into a row permutation, not necessarily a physical route.
  int k=3+pick0(7),C[12],length=1;bool marked[N]{};C[0]=p.a[focusA];marked[C[0]]=true;
  for(int j=1;j<k;++j){double mx=-1e99;int best=-1,x=C[j-1];for(int z=0;z<38;++z){
    int mid=(z&1)?focusA:focusB;int at=z%7?std::clamp(mid+int(pick0(33))-16,0,n):pick0(n+1);int y=p.a[at];
    if(marked[y]||!allowed(x,old[y]))continue;
    double g=val(x,old[y])-.55*val(x,old[x])-.45*val(y,old[y])+pick0(23000);
    if(j+1==k){if(!allowed(y,old[C[0]]))g-=55000;g+=.75*(val(y,old[C[0]])-val(y,old[y]));}
    if(g>mx)mx=g,best=y;}
   if(best<0)break;C[length++]=best;marked[best]=true;}
  if(length<3)return;for(int i=0;i<length;++i)cv[C[i]]=old[C[(i+1)%length]],touch(C[i]);remap();
 }
 bool factor(int phase){
  guide.clear();red.clear();if(phase%7==0){copy_n(old,n+1,cv);circuit();}
  int sigma[N],seen[N]{};for(int x=0;x<=n;++x)sigma[x]=back[cv[x]];
  std::vector<std::vector<int>> cycles;for(int x=0;x<=n;++x)if(!seen[x]&&sigma[x]!=x){
   vector<int> z;int y=x;do{z.push_back(y);seen[y]=1;y=sigma[y];}while(y!=x);if(z.size()>1)cycles.push_back(std::move(z));}
  // Chosen seed tuple is independent of any future endpoint. A huge group is
  // kept only if it fits BOTH finite dictionaries; never silently truncate it.
  copy_n(old,n+1,cv);
  for(auto& z:cycles){int m=int(z.size());if(m/2+(int)guide.size()>37||m/2+(int)red.size()>37)continue;
   int c0=pick0(m),c1=c0;double high=-1e100;
   for(int at=0;at<min(m,9);++at){int f=(c0+at)%m;double key=0;for(int j=0;j<m;++j){
     int x=z[j],y=z[(f+1-j+m)%m];key+=val(x,old[y])-(allowed(x,old[y])?0.:34000.);
     key-=100.*sqrt(abs(pos[x]-pos[y]));}
    key+=pick0(3500);if(key>high)high=key,c1=f;}
   for(int j=0;j<m;++j){int x=z[j],y=z[(c1+1-j+m)%m],b=z[(c1-j+m)%m];
    cv[x]=old[y];if(x<y)red.emplace_back(x,y);if(x<b)guide.emplace_back(x,b);}
  }
  remap();return !guide.empty()||!red.empty();
 }
 void flip(const vector<Offer>& op,ptU take){
  int h[N];iota(h,h+n+1,0);for(ptU z=take;z;z&=z-1){int j=__builtin_ctzll(z);swap(h[op[j].x],h[op[j].y]);}
  for(int x=0;x<=n;++x)cv[x]=old[h[x]];remap();guide.clear();
  for(auto [x,y]:red)guide.emplace_back(h[x],h[y]);
 }
