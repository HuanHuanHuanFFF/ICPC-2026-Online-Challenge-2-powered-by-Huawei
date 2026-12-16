void pass(State& z,Arc& e,bool forward){
    int x=e.x,y=e.y,k=forward?y:x;
    if(z.pos[x]+1==z.pos[y])return;
    if(z.pos[x]<z.pos[y]&&e.F[z.pos[y]-1]==e.F[z.pos[x]])return;
    I d[N],del[N];
    if(style==2)z.penalties(k,d);
    else for(int s=1;s<=m;s++)d[s]=(s<z.l[k]||s>z.r[k])?INF:a[k][s]-z.U[k]-z.V0[s];
    I w=INF;bool change=false;
    for(int i=0;i<=m;i++){
        int j=forward?m-i:i;
        I f=forward?e.F[j]:-e.F[j];
        if(i)w=min(w,f+d[j+int(forward)]);
        del[j]=(forward?1:-1)*min(4000000000LL,w-f);
        change|=del[j]!=0;
    }
    if(!change)return;
    for(int j=0;j<=m;j++)e.F[j]+=del[j];
    for(int i:{x,y}){
        z.col[z.pos[i]]=0;z.U[i]=INF;
        for(int j=z.l[i];j<=z.r[i];j++){
            a[i][j]+=i==x?del[j]:-del[j-1];
            z.U[i]=min(z.U[i],a[i][j]-z.V0[j]);
        }
    }
    if(!z.advance(x)||!z.advance(y))abort();
    I previous=lower;
    lower=value(z);
    assert(lower>=previous);
    candidate(z);++calls;
}
void steps(State& z){
    before=lower;
    for(auto& e:edges){
        e.F.resize(m+1);
        for(int j=0;j<=m;j++)e.F[j]=e.val*j;
    }
    if(!style)return;
    for(int p=0;p<10;p++){
        I b=lower;
        for(auto& e:edges){
            if(calls>=240||cpu()>=end||cheap.c<=goal||cheap.c<=lower)return;
            pass(z,e,!(p&1));
        }
        if(p%2&&lower==b&&p>=5)return;
    }
}
