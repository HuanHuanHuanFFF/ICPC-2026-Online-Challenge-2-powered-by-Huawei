int main(int argc,char** argv){
  read();if(argc<2)return 2;
  FILE* f=fopen(argv[1],"r");if(!f)return 3;
  Plan a;for(int i=1;i<=n;++i)if(fscanf(f,"%d",a.a+i)!=1)return 4;
  fclose(f);if(!Alt::ok(a))return 5;
  a.assess();if(a.c>B)return 6;
  cur=best=a;bestVal=a.value();reset();
  lists(Q+n*85000.);initW();const double t0=cpu();
  Alt::Guide::open(a,t0+(argc>2?atof(argv[2]):.040));
  Alt::spent=cpu()-t0;Alt::report();
  for(int i=1;i<=n;++i)printf("%d%c",best.a[i]," \n"[i==n]);
  return 0;
}
