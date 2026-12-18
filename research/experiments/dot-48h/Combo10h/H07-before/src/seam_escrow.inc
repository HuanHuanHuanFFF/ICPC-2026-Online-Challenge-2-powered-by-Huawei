namespace SeamEscrow {
int steps,turns,leftSize,rightSize,joint,withDebt,improved,newBest,valid;
double paid,maxWin;
bool verify(const Plan& a){
 if(a.c>B)return false;bitset<N> s;
 for(int i=1;i<=n;++i){int x=a.a[i];if(x<1||x>n||s[x]||V[x].l>i||V[x].r<i||(anc[x]&~s).any())return false;s.set(x);}return true;
}
double score(ll c,int g,int r){return (g==0&&n>1?-60.:log((double)max(1,g)))-c*invB-.000002*r;}
bool descend(Plan& out,const Plan& seed,int k,int mode,double end){
 const double start=cpu();if(k<2||n-k-2<2||end-start<.006||!verify(seed))return false;
 cur=seed;reset();Plan alt=seed;double top=seed.value();
 for(int wave=0;cpu()<end;++wave){
   Move l[25]={},r[25]={};int q=1,p=1;
   for(int i=0;i<155&&(q<24||p<24);++i){
      Move v;if(!suggest(v,pick(12)))continue;
      const bool a=v.d<=k,b=v.a>=k+2;
      if((!a&&!b)||(a&&q>=24)||(b&&p>=24)||!v.ok())continue;
      v.eval();if(a)l[q++]=v;else r[p++]=v;
   }
   leftSize+=q-1;rightSize+=p-1;++turns;
   int i0=-1,j0=-1;double best=-1e80;bool strict=wave%7!=6;
   for(int i=0;i<q;++i)for(int j=0;j<p;++j){
      if((!i&&!j)||(!(mode&1)&&i&&j))continue;
      const ll c=cur.c+l[i].dc+r[j].dc;if(c>B)continue;
      ++steps;const auto d=l[i].dx+r[j].dx;
      double v=score(c,cur.g+d.g,cur.e+d.e);
      if(!strict)v+=.0007*logt[rng()&65535];
      if(v>best){best=v;i0=i;j0=j;}
   }
   if(i0<0)continue;
   const double prev=cur.value();const ll c=cur.c;
   if(strict&&best<=prev+1.e-13)continue;
   if(!strict&&best<prev-.00068)continue;
   if(i0&&j0){++joint;withDebt+=c+l[i0].dc>B||c+r[j0].dc>B;}
   if(i0)l[i0].apply();if(j0)r[j0].apply();
   const double v=cur.value();if(v>prev+1.e-13)++improved;
   if(v>top+1.e-13){alt=cur;top=v;++newBest;}
 }
 out=alt;out.assess();paid+=cpu()-start;
 const bool safe=out.c==alt.c&&out.g==alt.g&&out.e==alt.e&&out.a[k+1]==seed.a[k+1]&&out.a[k+2]==seed.a[k+2]&&verify(out);
 if(!safe){out=seed;return false;}
 ++valid;maxWin=max(maxWin,top-seed.value());return top>seed.value()+1.e-13;
}
}
