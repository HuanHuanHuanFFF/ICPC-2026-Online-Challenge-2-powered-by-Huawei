"""Build surgical V21 derivatives, keeping unchanged code in the original file."""
from lab import one
def transpose(s):
    # The beam touches two entire columns of fee for every child.
    s=one(s,'ll fee[N][N], lower;', 'll fee[N][N],colFee[N][N], lower;')
    s=one(s,'    vector<Walk> layer(width), next(width);','''    for(int x=0;x<=n;++x)for(int y=0;y<=n;++y)colFee[x][y]=fee[y][x];
    vector<Walk> layer(width), next(width);''')
    return one(s,'fee[h][u] - fee[h][x]','colFee[u][h] - colFee[x][h]')
def unsort(s):
    # The infeasibility phase consumes both lists before priceArcs(), so it
    # still gets the original order. Otherwise the second sort supersedes it.
    a=s.index('    for (int x = 1; x <= n; ++x) {\n        sort(goodNext')
    b=s.index('    count = max(1, count);',a)
    sort=s[a:b]
    return one(s[:a]+s[b:],'    if (best.cost > budget) bandDP(cheapest, 5, true);','''    if(best.cost>budget) {
    double base=qsum+80000.0*(n-1);
    auto weight=[base](int x,int y){return edge[x][y].gain/base-2e-6*edge[x][y].risk;};
'''+sort+'''    bandDP(cheapest, 5, true);
    }''')
def simd(s):
    # Exact old successor comparison: 8 lanes at a time. Tails are scalar.
    s=one(s,'#include <bits/stdc++.h>', '#include <bits/stdc++.h>\n#include <immintrin.h>')
    s=one(s,'void orbit(double until,int width) {','''__attribute__((target("avx2"),noinline))
int changes(const int* old,int* changed){
    int q=0,num=0;
    const auto *a=cur.a.data();
    for(;q+7<=n;q+=8){
        auto keys=_mm256_loadu_si256((const __m256i*)(a+q));
        auto x=_mm256_i32gather_epi32(old,keys,4);
        auto y=_mm256_loadu_si256((const __m256i*)(a+q+1));
        unsigned bits=255u^unsigned(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpeq_epi32(x,y))));
        for(;bits;bits&=bits-1) changed[num++]=q+__builtin_ctz(bits);
    }
    for(;q<=n;q++)if(old[a[q]]!=a[q+1])changed[num++]=q;
    return num;
}
void orbit(double until,int width) {
    const bool avx=__builtin_cpu_supports("avx2");''')
    s=one(s,'                num=0;\n                for(int q=0;q<=n;++q)','''                if(avx) {num=changes(old,changed);continue;}
                num=0;
                for(int q=0;q<=n;++q)''')
    # Arcs receive only a heuristic shadow price. No fast-math. Vectorize
    # over four side-by-side destinations. Float inputs, double accumulation.
    a=s.index('    for(int it=0;it<10;++it){',s.index('void rescale(int style)'))
    b=s.index('    for(int x=0;x<=n;++x){\n        row[x]=mx[x]',a)
    s=s[:a]+'''    if(__builtin_cpu_supports("avx2"))balance(a,row,col);
    else '''+s[a:].lstrip()
    return one(s,'void rescale(int style){','''__attribute__((target("avx2"),noinline))
void balance(float a[][N],double *row,double *col){
    int m=(n+1)&~3;
    for(int it=0;it<10;++it){
        double next[N]{};
        for(int x=0;x<=n;++x){
            __m256d v=_mm256_setzero_pd();
            for(int y=0;y<m;y+=4)
                v=_mm256_add_pd(v,_mm256_mul_pd(_mm256_cvtps_pd(_mm_loadu_ps(a[x]+y)),_mm256_loadu_pd(col+y)));
            double t[4];_mm256_storeu_pd(t,v);
            double sum=(t[0]+t[1])+(t[2]+t[3]);
            for(int y=m;y<=n;++y)sum+=a[x][y]*col[y];
            row[x]=1./max(1.e-28,sum);
            v=_mm256_set1_pd(row[x]);
            for(int y=0;y<m;y+=4)
                _mm256_storeu_pd(next+y,_mm256_add_pd(_mm256_loadu_pd(next+y),_mm256_mul_pd(_mm256_cvtps_pd(_mm_loadu_ps(a[x]+y)),v)));
            for(int y=m;y<=n;++y)next[y]+=a[x][y]*row[x];
        }
        for(int y=0;y<=n;++y)col[y]=1./max(1.e-28,next[y]);
    }
}
void rescale(int style){''')
def change(s,name):
    if name=='perftune':
        s=one(s,'int target=36;', 'int target=width?57:36;')
        s=one(s,'timeLimit = min(4.20, 0.40 + 0.034 * n);','timeLimit = min(4.60, 2.25 + 0.035 * n);')
        name='perfisa'
    s='#pragma GCC optimize("O3")\n'+s
    if name in ('sum','dispatch','perfisa','final'):s=simd(s)
    if name in ('fast','dispatch','perfisa','final'):s=transpose(s)
    if name in ('fast','perfisa','final'):s=unsort(s)
    return s


