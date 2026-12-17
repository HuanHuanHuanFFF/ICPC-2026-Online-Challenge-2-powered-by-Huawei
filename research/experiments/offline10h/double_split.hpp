// T81. One relocation can cross mandatory predecessors or successors only if
// the other relocates all of those jobs in the same direction and farther.
struct Issue{int i,lo,hi;Bid x;};
int indexPair[N][N];
bitset<N> later[N];
inline void join(Block A,Block B,const Bid &x,const Bid &y,L D,H g){
    int r=x.r,s=y.r;
    if(s==r||!target(s,A)||!target(r,B))return;
    out.alive++;
    int z=(r>s)-(r>B.b)-(s<A.a);assert(z>=-1&&z<=1);
    L dc=z*D;
    if(g<=H(500000)*d*dc)return;
    out.pass++;
    L c=c0+x.cost+y.cost+dc;
    if(c>cap||!legal(A,r,B,s))return;
    out.admit++;
    double t=score(c,d+x.g+y.g,r0+x.e+y.e);
    if(t<=score(c0,d,r0)+1.e-11)return;
    out.pos++;out.joint+=x.gain<=0&&y.gain<=0;
    out.coupled+=dc!=0;out.neither+=g<=0;
    if(t>out.best){
        out.best=t;out.kind=z;
        int v[6]={A.a,A.b,B.a,B.b,r,s};copy_n(v,6,out.c);
    }
}
vector<Block> contracts(int lim){
    vector<Block> block;vector<vector<Bid>> book;
    vector<Issue> forced;
    for(int i=1;i<=n;i++)later[i].reset();
    for(int i=n;i>=1;i--)for(int v:pre0[i]){later[v]|=later[i];later[v].set(i);}
    for(int a=0;a<n;a++){
        bitset<N> right,left;
        for(int b=a+1;b<=min(n,a+lim);b++){
            Block x{a,b,sumP[b]-sumP[a],sumO[b]-sumO[a],lowerB[a][b],upperB[a][b]};
            int id=indexPair[a][b]=block.size();
            block.push_back(x);auto &row=book.emplace_back();
            right|=later[b];for(int j=1;j<=a;j++)if(later[j][b])left.set(j);
            out.potential+=n-(b-a);
            for(int dir:{1,-1}){
                int lo=n+1,hi=0;
                for(int r=dir==1?b+1:a-1;r>=0&&r<=n;r+=dir){
                    int u=dir==1?r:r+1;
                    if(dir==1?right[u]:left[u]){lo=min(lo,u);hi=max(hi,u);}
                    if(hi-lo>=lim)break;
                    int t=shift(x,r);
                    if(t+lim<x.from||t-lim>x.to)continue;
                    if(!hi)row.push_back(offer(x,r));
                    else forced.push_back({id,lo,hi,offer(x,r)});
                    out.moves++;
                }
            }
            sort(row.begin(),row.end(),[](const Bid &a,const Bid &b){return a.gain>b.gain;});
        }
    }
    for(int i=0;i<int(block.size());i++){
        auto A=block[i];const auto &p=book[i];
        for(int j=i+1;j<int(block.size());j++){
            auto B=block[j];if(B.a<=A.b)continue;
            const auto &q=book[j];
            L available=n+1-(len(A)+len(B)+2);
            out.all+=available*(available-1);out.pairs++;
            if(p.empty()||q.empty()){out.skip++;continue;}
            L D=area(A,B);H margin=H(500000)*d*abs(D);
            if(p[0].gain+q[0].gain+margin<=0){out.skip++;continue;}
            for(auto &x:p){
                if(x.gain+q[0].gain+margin<=0)break;
                int r=x.r;if(!target(r,B))continue;
                for(auto &y:q){
                    H g=x.gain+y.gain;if(g+margin<=0)break;
                    join(A,B,x,y,D,g);
                }
            }
        }
    }
    for(auto &entry:forced){
        auto &[i,lo,hi,x]=entry;
        int r=x.r;auto A=block[i];bool f=r>A.b;
        int low=f?A.b+1:r+1,high=f?r-1:A.a-1;
        for(int c=max(low,hi-lim);c<lo;c++)for(int e=hi;e<=min(high,c+lim);e++){
            int j=indexPair[c][e];const auto &q=book[j];if(q.empty())continue;
            auto B=block[j];
            int t=f?r-A.b-len(B):r-A.a+len(B);
            if(!within(A,t))continue;
            L D=f?area(A,B):area(B,A);
            // Both pieces shift in the same direction with the original order retained.
            // In both directions exactly one of the individual relocations reverses the pair.
            H threshold=-H(500000)*d*D-x.gain;
            for(auto &y:q){
                if(y.gain<=threshold)break;
                if(f){if(y.r>r)join(A,B,x,y,D,x.gain+y.gain);}
                else if(y.r<r)join(B,A,y,x,D,x.gain+y.gain);
            }
        }
    }
    return block;
}
