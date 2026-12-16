// Independent oracle. Rotate literal vectors, then permute each physical interval.
// No precomputed windows, seam offers, determinant or crossing test are used.
namespace Triad {
L compared,combinations,passes,sequenceCount,positiveCount;
int kind;
struct Best0{int begin,end;H gain;};
vector<Best0> plainPositive;
inline H literal(const int *a){
    int g=Q,r=0,m=0;L cost=C0;
    for(int i=1;i<=n;i++){
        int y=a[i];if(lo[y]>i||hi[y]<i)return -INF;
        for(int k:pred[y])if(find(a+1,a+i,k)==a+i)return -INF;
        cost+=L(m)*P[y];m+=O[y];g+=S[a[i-1]][y];r+=R[a[i-1]][y];
    }
    ++passes;return H(cap)*(500000LL*(g-d)-L(d)*(r-r0))-H(500000)*d*(cost-c0);
}
void verify(const Move& z){
    int a=z.a,b=z.b,c=z.c;
    ++compared;
    int X=b-a,Y=c-b;
    int p=0,q=0;
    while(p<band&&2*(p+1)<X)++p;
    while(q<band&&2*(q+1)<Y)++q;
    int lm=min(a,band),rm=min(n-c,band);
    int place[]={a-lm,a+Y-q,c-p};
    int span[]={lm+q,p+q,p+rm};
    int data[N];copy(root,root+n+1,data);
    rotate(data+a+1,data+b+1,data+c+1);
    H peak=-INF;
    auto go=[&](auto&& self,int j,int change)->void {
        if(j==3){
            ++combinations;
            H v=literal(data);
            peak=max(peak,v);
            return;
        }
        int idx[6],tmp[6];
        for(int k=0;k<span[j];k++)idx[k]=k,tmp[k]=data[place[j]+1+k];
        bool non=false;
        do{
            if(change+int(non)>kind)break;
            for(int k=0;k<span[j];k++)data[place[j]+1+k]=tmp[idx[k]];
            self(self,j+1,change+int(non));non=true;
        }while(next_permutation(idx,idx+span[j]));
        for(int k=0;k<span[j];k++)data[place[j]+1+k]=tmp[k];
    };
    go(go,0,0);
    if(peak!=z.w){
        fprintf(stderr,"mismatch n=%d r=%d limit=%d triple=%d,%d,%d expected %.16g got %.16g\n",n,band,kind,a,b,c,double(peak),double(z.w));
        abort();
    }
    if(peak>0){
        plainPositive.push_back({max(1,a+1-lm),min(n,c+rm),peak});
        positiveCount++;
    }
    if(z.w>-INF){
        copy(root,root+n+1,data);Triad::apply(z,data);assert(literal(data)==peak);--passes;
    }
}
H pack_all(int x){
    sequenceCount++;
    H best=0;
    for(auto &v:plainPositive)if(v.begin>x+1)best=max(best,v.gain+pack_all(v.end));
    return best;
}
void check_many(H value){
    // Start before the first legal start of 1.
    assert(pack_all(-1)==value);
}
void reset0(int mode){
    kind=mode;plainPositive.clear();
    compared=combinations=passes=sequenceCount=positiveCount=0;
}
}
