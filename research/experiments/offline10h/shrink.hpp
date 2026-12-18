// Every common arc belongs to a singleton assignment component.
// Split at 0 so neither a forced start nor a forced end can wrap the billing period.
int m,countP[N],countO[N],tailOf[N],first[N],bonus,risk0;
I fixed0;
void shrink(){
    m=0;bonus=risk0=0;fixed0=C0;
    for(int x=0;x<=n;x++){
        if(!A[x]||(x&&A[x]==B[x]))continue;
        int y=A[x],u=y;
        int o=0,p=0;
        first[++m]=y;
        for(;;){
            fixed0+=I(o)*P[u];p+=P[u];o+=O[u];
            if(A[u]!=B[u]||!A[u])break;
            bonus+=S[u][A[u]];risk0+=R[u][A[u]];u=A[u];
        }
        countO[y]=o;countP[y]=p;tailOf[y]=u;
    }
}
void unpack(){
    int r=0;
    for(int j=1;j<=m;j++){
        int y=order[j];
        while(true){
            answer[++r]=y;
            if(y==tailOf[order[j]])break;
            y=A[y];
        }
    }
    assert(r==n);
}
