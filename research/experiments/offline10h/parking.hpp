// T88. Maximum translation ranges over all subintervals of a feasible root.
// k=0 keeps the order; k=1 allows all internal permutations; k=2 fixes endpoints.
namespace ShiftBox{
using namespace Junction;
struct Interval{int l,r;
    bool has(int v)const{return l<=v&&v<=r;}
    Interval meet(Interval t)const{return {max(l,t.l),min(r,t.r)};}
    int width()const{return r-l+1;}
};
Interval boxes[3][N][N];
int left0[N],right0[N];
struct Available{
    using U=uint64_t;
    U w[8],all;
    void reset(){all=255;for(auto &v:w)v=~U(0);}
    int last(int q){
        int d=q>>6,i=q&63;
        U b=w[d]&(~U(0)>>(63-i));
        if(!b){
            U u=all&((U(1)<<d)-1);
            assert(u);d=63-__builtin_clzll(u);b=w[d];
        }
        int p=63-__builtin_clzll(b);
        w[d]^=U(1)<<p;
        if(!w[d])all^=U(1)<<d;
        return d*64+p;
    }
};
void make(){
    for(int i=1;i<=n;i++){
        left0[i]=lo[root[i]];right0[i]=hi[root[i]];
        for(int a:pre0[i])left0[i]=max(left0[i],left0[a]+1);
    }
    for(int i=n;i;i--)for(int a:pre0[i])right0[a]=min(right0[a],right0[i]-1);
    for(int i=0;i<=n;i++)for(int k=0;k<3;k++)boxes[k][i][i]={-n,n};
    for(int a=0;a<n;a++){
        int upper=n+1;Available av;av.reset();
        for(int b=a+1;b<=n;b++){
            int t=av.last(right0[b]-1)+1;upper=min(upper,t);
            boxes[1][a][b].r=upper-a-1;
            boxes[0][a][b]=boxes[0][a][b-1].meet({left0[b]-b,right0[b]-b});
        }
    }
    for(int b=n;b>0;b--){
        int first=0;Available av;av.reset();
        for(int a=b-1;a>=0;a--){
            int t=n-av.last(n-left0[a+1]);first=max(first,t);
            boxes[1][a][b].l=first-b;
        }
    }
    for(int a=0;a<n;a++)for(int b=a+1;b<=n;b++){
        auto p=boxes[0][a][a+1].meet(boxes[0][b-1][b]);
        if(b-a>1)p=p.meet(boxes[1][a+1][b-1]);
        boxes[2][a][b]=p;
        assert(boxes[1][a][b].meet(p).width()==p.width());
        assert(boxes[0][a][b].meet(p).width()==boxes[0][a][b].width());
        assert(boxes[0][a][b].has(0));
    }
}
// A new interval I=(a,c] is realized by a single outer rotation at b, with
// both endpoints of each exchanged part kept and any internally legal order.
Interval pairRange(int a,int b,int c,int model){
    Interval A=boxes[model][a][b],B=boxes[model][b][c];
    return Interval{A.l-(c-b),A.r-(c-b)}.meet({B.l+(b-a),B.r+(b-a)});
}
}
