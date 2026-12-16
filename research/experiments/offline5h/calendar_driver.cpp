int main(int argc,char**argv){
    read();cheap.c=1LL<<62;construct(0.);
    Trim::run();cur=cheap;reset();
    lists(Q+n*85000.);
    cur.g=Q+(n-1)*85000;
    initW();Cal::setup();Cal::fit();
    static unsigned char ok[N][N];
    for(int i=1;i<=n;i++)for(int k=0;k<topK[i];k++)ok[i][nbr[i][k]]=1;
    FILE *f=fopen(argv[1],"wb");if(!f)return 2;
    fwrite(&ES,8,1,f);
    for(int i=1;i<=n;i++)fwrite(Cal::prob[i]+1,8,n,f);
    for(int i=1;i<=n;i++)fwrite(W[i]+1,4,n,f);
    for(int i=1;i<=n;i++)fwrite(ok[i]+1,1,n,f);
    fwrite(cheap.a+1,4,n,f);
    if(fclose(f))return 2;
    fprintf(stderr,"%.6f\n",cpu());
}
