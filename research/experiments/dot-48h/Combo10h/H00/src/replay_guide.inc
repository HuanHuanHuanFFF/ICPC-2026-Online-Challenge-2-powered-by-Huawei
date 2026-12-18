int main(int argc,char** argv){
  if(argc!=2)return 3;
  read();FILE* f=fopen(argv[1],"r");if(!f)return 4;
  Plan root;for(int i=1;i<=n;++i)if(fscanf(f,"%d",root.a+i)!=1)return 1;
  if(!Alt::ok(root))return 6;
  root.assess();if(root.c>B)return 7;
  if(!Alt::Guide::setup(root,cpu()+10.))return 8;
  int cases=0,grew=0,checked=0;
  while(true){
    auto& k=Alt::Guide::k;
    if(fscanf(f,"%d",&k)!=1)break;
    if(k<3||k>n)return 9;
    auto& t=Alt::Guide::basecut;
    auto& q=Alt::Guide::seq;
    for(int i=0;i<=k;++i)if(fscanf(f,"%d",&t[i])!=1)return 10;
    for(int i=0;i<k;++i)if(fscanf(f,"%d",&q[i])!=1)return 11;
    if(t[0]||t[k]!=n)return 12;
    int take[N]={};
    for(int i=0;i<k;++i)if(t[i+1]<=t[i]||q[i]<0||q[i]>=k||take[q[i]]++)return 13;
    Plan p;int j=0;
    for(int i=0;i<k;++i)for(int s=t[q[i]]+1;s<=t[q[i]+1];++s)p.a[++j]=root.a[s];
    if(j!=n)return 16;
    p.assess();auto w=Alt::Guide::measure(root,t);
    if((w.arc==0&&w.win==0)!=Alt::ok(p)||abs(w.value-p.value())>1e-10||w.over!=max(0LL,p.c-B)){
      fprintf(stderr,"exact shape shape metric mismatch case %d: out raw %.15lf vs %.15lf; c excessive %lld vs %lld\n",cases,p.value(),w.value,max(0LL,p.c-B),w.over);return 17;
    }
    if(p.c<=B&&Alt::ok(p)&&p.value()>root.value())best=p;else best=root;
    bestVal=best.value();
    grew+=Alt::Guide::fit(root,cpu()+.025);
    if(best.c>B||!Alt::ok(best))return 18;
    ++cases;checked+=w.arc==0&&w.win==0&&w.over==0;
    printf("%d %.13lf %.13lf %d %d %lld\n",cases,p.value(),bestVal,w.arc,w.win,w.over);
  }
  fclose(f);
  fprintf(stderr,"shape_cases %d seed_legal %d grew %d evaluations %lld exact %lld\n",cases,checked,grew,Alt::Guide::checked,Alt::Guide::exacts);
  return !cases;
}
