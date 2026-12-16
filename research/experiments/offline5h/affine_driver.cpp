// Use the parent's structural construction. No witness is read.
int main(){
    read();
    cheap.c=1LL<<62;
    construct(0.);
    if(!Affine::solve(cpu()+1.8)){
        puts("reject");return 0;
    }
    using namespace Affine;
    printf("ok %lld %d\n",cur.c,len);
    for(int i=1;i<=n;i++)printf("%d%c",cur.a[i],i==n?'\n':' ');
    for(int j=1;j<=len;j++)
        printf("%d %d %lld %lld %lld\n",id[j],slot[j],h[j],U[j],D[j]);
}
