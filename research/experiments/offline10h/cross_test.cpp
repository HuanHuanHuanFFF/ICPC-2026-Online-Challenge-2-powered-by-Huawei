#include <random>
#include <chrono>
namespace ProbeLock{
void micro(){
    mt19937 gen(40719353);
    auto draw=[&](int k){return int(gen()%k);};
    puts("n,t,all,legal,profitable,reported,admitted,max_err");
    for(n=5;n<=23;n++)for(int trial=0;trial<25;trial++){
        Q=1111*n;Cbase=1;
        best=Plan{};iota(best.a+1,best.a+n+1,1);shuffle(best.a+1,best.a+n+1,gen);
        for(int i=1;i<=n;i++){
            int x=best.a[i];desc[x].reset();anc[x].reset();V[x]={};
            V[x].o=draw(50001);V[x].p=draw(10000)+1;
            if(trial%3==0){
                V[x].l=1;V[x].r=n;if(draw(5)==0)V[x].l=V[x].r=i;
            }else if(trial%3==1){
                V[x].l=1+draw(i);V[x].r=i+draw(n-i+1);
            }else{
                V[x].l=draw(8)?1:i;V[x].r=draw(8)?n:i;
            }
            for(int j=1;j<i;j++)if(draw(23)<trial%5){
                int y=best.a[j];
                V[x].pre.push_back(y);V[y].suc.push_back(x);
                anc[x]|=anc[y];anc[x].set(y);
            }
            for(int j=1;j<=n;j++)E[x][j]={draw(100001),draw(1001)};
        }
        for(int i=n;i>=1;i--){
            int x=best.a[i];for(int y:V[x].suc)desc[x]|=desc[y],desc[x].set(y);
        }
        best.assess();B=trial%2?best.c:best.c*2;invB=1./B;bestVal=best.value();feasible=true;
        Plan root=best;LIMIT=1.e15;LockPair::finish();
        int all=0,legal=0,positive=0;double maximum=.0001;
        for(int i=1;i<=n;i++)for(int j=i+2;j<=n;j++){
            for(int r=i+1;r<=n;r++)if(r!=j-1&&r!=j)
            for(int s=0;s<=j-2;s++)if(s!=i-1&&s!=i&&r!=s){
                ++all;Plan z;
                auto check=[&](int A,int B){
                    int count=0,where[N];
                    for(int t=0;t<=n;t++){
                        if(t&&!(A&&t==i)&&!(B&&t==j))z.a[++count]=root.a[t];
                        if(A&&t==r)z.a[++count]=root.a[i];
                        if(B&&t==s)z.a[++count]=root.a[j];
                    }
                    assert(count==n);
                    for(int t=1;t<=n;t++){
                        int x=z.a[t];where[x]=t;
                        if(t<V[x].l||t>V[x].r)return -1;
                    }
                    for(int x=1;x<=n;x++)for(int y:V[x].pre)if(where[y]>where[x])return 0;
                    return 1;
                };
                if(check(1,0)!=-1&&check(0,1)!=-1)continue;
                if(check(1,1)!=1)continue;
                ++legal;z.assess();
                double p=z.g-root.g-root.g*(.000002*(z.e-root.e)+(z.c-root.c)*invB);
                maximum=max(maximum,p);positive+=p>.0001;
            }
        }
        double err=abs(maximum-report);
        assert(err<.00001);
        printf("%d,%d,%d,%d,%d,%d,%d,%.12g\n",n,trial,all,legal,positive,int(report>.0001),int(root.value()<best.value()),err);
    }
}
void roots(){
    read();auto f=fopen(getenv("CROSS_ROOT"),"r");int h;
    assert(f&&fscanf(f,"%d",&h)==1);
    for(int i=0;i<h;i++){
        for(int j=1;j<=n;j++)assert(fscanf(f,"%d",&best.a[j])==1);
        best.assess();bestVal=best.value();feasible=true;
        LIMIT=1.e15;auto start=chrono::steady_clock::now();
        LockPair::finish();
        ll ns=chrono::duration_cast<chrono::nanoseconds>(chrono::steady_clock::now()-start).count();
        printf("%d %lld %.12g %.16g",i,ns,report,bestVal);
        for(int j=1;j<=n;j++)printf(" %d",best.a[j]);
        puts("");
    }
    fclose(f);
}
}
int main(){
    if(getenv("CROSS_ROOT"))ProbeLock::roots();else ProbeLock::micro();
}
