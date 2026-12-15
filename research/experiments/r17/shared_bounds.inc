  inline void bounds(int b) {
    if(!(ready[b]&2)) {
      int x=t.a[b],y=t.a[b+1],l=L[y]-1,r=H[x];
      for(int z:in[y]) l=max(l,t.pos[z]);
      for(int z:out[x]) r=min(r,t.pos[z]-1);
      lo[b]=l; hi[b]=r;
      ready[b]|=2;
    }
  }
  inline bool possible(int a,int b,int c) {
    bounds(b);
    return a>=lo[b] && c<=hi[b];
  }
  // For a nominated wing
  template<bool rev> int wing(int *v,int k) {
    List& p=rev?backTo[t.a[h+1]]:go[t.a[h]];
    pair<float,int> q[K];
    int last=0;
    for(int j=0;j<p.size;j++) {
      int x=p.to[j],i=rev?t.pos[x]:cut(x);
      if(i==h) continue;
      Side &a=use(i);
      float d=(rev?a.from:a.to)-a.prev*.68f+.0018f*abs(i-h)+.01f*j;
      q[last++]={d,i};
    }
    k=min(k,last);
    if(last>k) nth_element(q,q+k,q+last);
    for(int i=0;i<k;i++) v[i]=q[i].second;
    return k;
  }
  // Mirror the incoming loop. p is the fixed cut and q is the variable
  // cut in normalized coordinates. The original bounds remain in ready[].
  template<bool rev> inline void emitAt(int p,int q){
    int i=rev?n-q:p,j=rev?n-p:q;
    triangle<false>(i,j,use(i),use(j));
  }
  template<bool rev> inline void fixedWing(int x,int *rhs,int nr){
    int h0=rev?n-h:h,p=rev?n-x:x;
    List& adj=rev?backTo[t.a[x+1]]:go[t.a[x]];
    int k=min(9,adj.size),step=1+hot;
    auto other=[&](int i){int y=adj.to[i];return rev?n-t.pos[y]:cut(y);};
    if(p<h0){
      // Only p < q < h0 is admissible. Neither cut clears the radius otherwise.
      if(h0-p<=radius)return;
      auto inner=[&](int q){
        if(m*3>=n && !possible(rev?h:p,rev?n-q:q,rev?x:h)){
          indexNoise+=step;return;
        }
        emitAt<rev>(p,q);
      };
      if(!rev)for(int a=0;a<nr;a++){
        int q=rhs[a];if(p<q && q<h0)inner(q);
      }
      for(int a=0;a<k;a++){int q=other(a);if(p<q && q<h0)inner(q);}
      // All radii in the solver are >=7. Both offset candidates lie strictly inside.
      for(int z=1;z<=5;z++){inner(p+z);inner(h0-z);}
      return;
    }
    // Exterior wing: q < h0 or q > p. All q share one of two middle cuts.
    int last=p-h0>radius?h0-1:h0-radius-1;
    int first=max(p+1,h0+radius+1);
    int low=0,high=n;
    if(m*3>=n){
      if(last>=0){
        bounds(h);
        low=rev?(x>=lo[h]?n-hi[h]:n+1):(x<=hi[h]?lo[h]:n+1);
      }
      if(first<=n){
        bounds(x);
        high=rev?(h<=hi[x]?n-lo[x]:-1):(h>=lo[x]?hi[x]:-1);
      }
    }
    auto outer=[&](int q){
      if(q<=last){if(q<low){indexNoise+=step;return;}}
      else if(q>=first){if(q>high){indexNoise+=step;return;}}
      else return;
      emitAt<rev>(p,q);
    };
    if(!rev)for(int a=0;a<nr;a++)outer(rhs[a]);
    for(int a=0;a<k;a++)outer(other(a));
    int head=max(1,first-p),end=min(5,n-p);
    int left=p-h0>radius?min(5,h0):0;
    int goodR=min(end,high-p),goodL=min(left,h0-low);
    int stop=max(goodL,goodR);
    int debt=max(0,end-head+1)+left;
    for(int z=1;z<=stop;z++){
      if(head<=z && z<=end){
        if(z<=goodR)emitAt<rev>(p,p+z);else indexNoise+=step;
        --debt;
      }
      if(z<=left){
        if(z<=goodL)emitAt<rev>(p,h0-z);else indexNoise+=step;
        --debt;
      }
    }
    indexNoise+=debt*step;
  }
  void remote(){
    int l[K],r[K],k=active?5:7;
    int nl=wing<false>(l,k),nr=wing<true>(r,k);
    for(int a=0;a<nl;a++)fixedWing<false>(l[a],r,nr);
    for(int b=0;b<nr;b++)fixedWing<true>(r[b],nullptr,0);
  }


