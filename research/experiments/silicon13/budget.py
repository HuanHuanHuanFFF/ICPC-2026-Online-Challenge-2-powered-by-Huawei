"""Collapse the last-vertex index only in cost minimization."""
from lab import *
def compress(s):
    # The set picked is known from (layer,mask), so the cumulative length
    # is fixed. No adjacency term depends on h until feasibility is found.
    for a,b in [
        ('states = (1 << (2 * d)) * w;', 'stride=costOnly?1:w,states = (1 << (2 * d)) * stride;'),
        ('dp[initial * w + d] = 0;', 'dp[initial * stride + (costOnly?0:d)] = 0;'),
        ('for (int h = 0; h < w; ++h) {\n                int k = l - 1 + h;', 'if(!costOnly)for (int h = 0; h < w; ++h) {\n                int k = l - 1 + h;'),
        ('int to = ((m | (1 << t)) >> 1) * w + t;', 'int to = ((m | (1 << t)) >> 1) * stride + (costOnly?0:t);'),
        ('for (int h = 0; h < w; ++h) {\n                    double v = dp[m * w + h]', 'for (int h = 0; h < stride; ++h) {\n                    double v = dp[m * stride + h]'),
        ('ndp[to] = top - prefix * prices[t];\n                parent[i * states + to] = (unsigned char)from;',
         '''top-=prefix*prices[t];
                if(top>ndp[to]){
                    ndp[to]=top;
                    parent[i*states+to]=costOnly?t:from;
                }'''),
        ('for (int j = 1; j < w; ++j)\n        if (dp[m * w + j] > dp[m * w + h]) h = j;',
         'for(int j=1;j<stride;++j) if(dp[m*stride+j]>dp[m*stride+h])h=j;'),
        ('if (dp[m * w + h] <= -INF / 2)', 'if(dp[m*stride+h]<=-INF/2)'),
        ('int prev = parent[i * states + m * w + h];','int prev=parent[i*states+m*stride+h];\n        if(costOnly){h=prev;prev=0;}')]:
        s=one(s,a,b)
    return s
def defer(s):
    # Score cut edges only after a cost-only proposal passes all tests.
    a=s.index('    change(a[l - 1], a[l], a[l - 1], a[k]);')
    b=s.index('    double delta = -dc / softBudget;',a)
    cuts=s[a:b]
    s=s[:a]+'    auto edges=[&]{\n'+cuts+'    };\n'+s[b:]
    s=one(s,'    if (!costOnly) {\n        if (dg)', '    if (!costOnly) {\n        edges();\n        if (dg)')
    s=one(s,'    unsigned short tmp[N];','    if(costOnly)edges();\n    unsigned short tmp[N];')
    return s
def fast(s):return defer(compress(s))
def checklab():
    src=fast(variant('perfcore'))
    src=src[:src.index('int main()')]+r'''
int main(int argc,char **argv){
  readInput();
  seed=strtoull(argv[1],nullptr,10);
  prepare();
  timeLimit=100000.;
  for(int j=0;j<5;++j)for(bool b:{true,false})construct(b,j);
  for(int d:{3,4,5,6}){
    Route init=cheapest;
    double t=elapsed();
    for(int i=0;i<3;i++)bandDP(init,d,true);
    double dt=elapsed()-t;
    if(!rescue13::valid(cur))abort();
    Route re=cur;re.measure();
    if(cur.cost!=re.cost||cur.cost>init.cost)abort();
    uint64_t sig=0;for(int x:cur.a)sig=sig*13331+x;
    cout<<d<<" "<<dt<<" "<<cur.cost<<" "<<sig<<"\n";
  }
}
'''
    ref=variant('perfcore').split('int main()')[0]+src[src.index('int main('):]
    with cf.ThreadPoolExecutor(2) as pool:
        list(pool.map(lambda item:build(item[1],item[0]),[('bandref',ref),('bandslim',src)]))
    with (here/'band.csv').open('x',newline='') as f:
        w=csv.writer(f);w.writerow('graph radius sec_orig sec_slim cost hash_orig hash_slim'.split())
        for j,g in enumerate(bank('screen')+[root/'rescue13'/('tight-bench0-'+k+'.in') for k in ('mix','cluster')]):
            pairs={}
            for tag in (['bandref','bandslim'] if j%2 else ['bandslim','bandref']):
                pairs[tag]=sp.check_output([d/(tag+'.exe'),'213'],input=g.read_bytes(),timeout=25).decode().splitlines()
            for a,b in zip(pairs['bandref'],pairs['bandslim']):
                k,t,c,s=a.split();k2,t2,c2,s2=b.split()
                assert k==k2 and c==c2,(g,c,c2)
                w.writerow([g.stem,k,t,t2,c,s,s2]);f.flush()
            print(g.stem,flush=True)
if __name__=='__main__':checklab()

