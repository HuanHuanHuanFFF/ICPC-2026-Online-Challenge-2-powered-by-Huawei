unsigned int dice=3487922311U;
int rollPair(int x){dice^=dice<<13;dice^=dice>>17;dice^=dice<<5;return (int)((uint64_t(dice)*x)>>32);}
bool in(Plan& p,const char* arg){
  FILE *f=fopen(arg,"r");if(!f)return false;
  bool ok=true;
  for(int i=1;i<=n;++i)if(fscanf(f,"%d",p.a+i)!=1){ok=false;break;}
  fclose(f);if(!ok||!Alt::ok(p))return false;
  p.assess();return p.c<=B;
}
void randPair(const Plan& a,const Plan& b,int cap,double stop){
  int an[N],bn[N],seq[N],s[N],out[N],d=0;
  for(int i=0;i<=n;++i){
    an[a.a[i]]=i<n?a.a[i+1]:0;bn[b.a[i]]=i<n?b.a[i+1]:0;
  }
  for(int i=0;i<=n;++i)if(an[i]!=bn[i])seq[d++]=i;
  if(d<4)return;
  for(int t=0;t<cap&&cpu()<stop;++t){
    const int q=min(d,3+rollPair(min(d-2,Alt::maxWord-2)));
    copy_n(an,n+1,s);
    for(int j=0;j<q;++j){
      swap(seq[j],seq[j+rollPair(d-j)]);out[j]=an[seq[j]];
    }
    for(int j=q-1;j>0;--j)swap(out[j],out[rollPair(j+1)]);
    for(int j=0;j<q;++j)s[seq[j]]=out[j];
    ++Alt::words;Alt::evaluate(s,stop);
  }
}
int main(int argc,char** argv){
  if(argc!=4)return 1;
  read();Plan a,b;if(!in(a,argv[1])||!in(b,argv[2]))return 2;
  best=a.value()>=b.value()?a:b;bestVal=best.value();
  const double t=cpu();
  const int cap=atoi(argv[3]);
  if(cap<0){
    Alt::combine(a,b,t+.035);Alt::combine(b,a,t+.070);
  }else if(cap){
    randPair(a,b,(cap+1)/2,t+.035);randPair(b,a,cap/2,t+.070);
  }
  Alt::spent=cpu()-t;Alt::report();
  for(int i=1;i<=n;++i)printf("%d%c",best.a[i]," \n"[i==n]);
  return 0;
}
