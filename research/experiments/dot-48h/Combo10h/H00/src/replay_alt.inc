void reset_best(Plan a){
  a.assess();
  best=a;bestVal=best.value();
  Alt::checks=Alt::legal2=Alt::strict=0;
}
void brute(const int* s,Plan start){
  int p[N],q[N],k=0,l=0,seen[N]={};
  int x=0;
  do{seen[x]=1;p[k++]=x;x=s[x];}while(x);
  if(k==n+1){
    Plan a;copy_n(p,k,a.a);Alt::take(a);return;
  }
  int found=0;while(seen[found])++found;x=found;
  do{seen[x]=1;q[l++]=x;x=s[x];}while(x!=found);
  if(k+l!=n+1)return;
  for(int t=0;t<l;++t)for(int j=1;j<=k;++j){
    Plan a;
    copy_n(p,j,a.a);
    for(int z=0;z<l;++z)a.a[j+z]=q[(t+z)%l];
    copy_n(p+j,k-j,a.a+j+l);Alt::take(a);
  }
}
int main(int argc,char** argv){
  read();
  if(argc!=2)return 2;
  FILE *f=fopen(argv[1],"r");if(!f)return 3;
  Plan base;for(int i=1;i<=n;++i)if(fscanf(f,"%d",base.a+i)!=1)return 4;
  base.assess();if(!Alt::ok(base)||base.c>B)return 5;
  int cases=0,gains=0;
  while(true){
    int p[N];if(fscanf(f,"%d",p)!=1)break;
    for(int i=1;i<=n;++i)if(fscanf(f,"%d",p+i)!=1)return 6;
    int seen[N]={};for(int i=0;i<=n;++i)if(p[i]<0||p[i]>n||seen[p[i]]++)return 7;
    reset_best(base);
    brute(p,base);const double v=bestVal;
    reset_best(base);
    Alt::evaluate(p,cpu()+10.);
    if(abs(bestVal-v)>1.e-10||!Alt::ok(best)||best.c>B){
      fprintf(stderr,"optional 2-cycle oracle mismatch at %d exact %0.15lf direct %0.15lf\n",cases,bestVal,v);
      return 8;
    }
    ++cases;gains+=Alt::strict>0;
  }
  fclose(f);
  printf("cases=%d gained=%d\n",cases,gains);
  return !cases;
}
