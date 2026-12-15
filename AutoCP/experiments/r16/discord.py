"""R16 Q4. An artificial parent splits a long interval into two order-preserving subsequences."""
from prepare import a,r,source
def build():
    src=source('44.3').read_text(encoding='utf8')
    def sub(old,new):
        nonlocal src
        assert src.count(old)==1,old
        src=src.replace(old,new)
    # The second parent is used only for precedence. It need not obey windows. Blocks and final order do.
    beg=src.index('void blend(double deadline)')
    end=src.index('\n}\n}',beg)
    body=src[beg:end].replace('cur.pos','guide.pos').replace('cur.a','guide.a')
    src=src[:beg]+body+src[end:]
    sub('void blend(double deadline) {',r"""
// 从一个准入价格较好的新接缝 x->y 反推偏序。窗口在实际 DP 中逐块检查。
// 参考次序仅限定共同先后，不必先成为可行解，两条稳定子序列允许广泛交错。
bool witness(Route &q){
    int x=0,y=0;
    float high=neg;
    for(int rep=0;rep<24;rep++){
        int i=1+pick(n),u=best.a[i];
        if(!go[u].size)continue;
        int k=pick(min(8,go[u].size)),v=go[u].to[k];
        if(!v || u==v || best.a[i+1]==v || cur.a[cur.pos[u]+1]==v)continue;
        int j=best.pos[v];
        if(abs(j-i)<3 || abs(j-i)>174 || before[u][v] || (after[u]&before[v]).any())continue;
        float merit=original[u][best.a[i+1]]+original[best.a[j-1]][v]-original[u][v]+.21f*gumbel();
        if(merit>high)high=merit,x=u,y=v;
    }
    if(!x)return false;
    int l=min(best.pos[x],best.pos[y]),r=max(best.pos[x],best.pos[y]);
    Set left=before[x]|before[y],right=after[x]|after[y];
    left.reset(x);left.reset(y);right.reset(x);right.reset(y);
    if((left&right).any())return false;
    int mid=l+pick(r-l);
    // 反向扫描，选入左侧的任务连同其祖先一起移动。昂贵任务留给右侧。
    // 于是两个锚点外的每一条原始依赖在新序中依然成立。
    bool density=pick(3)!=0;
    for(int i=r-1;i>l;--i){
        int z=best.a[i];
        if(left[z] || right[z])continue;
        bool early=1LL*O[z]*(P[x]+P[y])<1LL*P[z]*(O[x]+O[y]);
        if(density ? early : i<=mid){
            left|=before[z]; left.set(z);
        }
    }
    q=best;
    int j=l;
    for(int i=l+1;i<r;i++)if(left[best.a[i]])q.a[j++]=best.a[i];
    q.a[j++]=x;q.a[j++]=y;
    for(int i=l+1;i<r;i++)if(!left[best.a[i]])q.a[j++]=best.a[i];
    for(int i=l;i<=r;i++)q.pos[q.a[i]]=i;
    return true;
}
void blend(double deadline,bool synthetic=false) {
    Route other;
    if(synthetic && !witness(other))return;
    const Route& guide=synthetic?other:cur;
#ifdef TRACE_PORTAL
    if(synthetic){
        for(int i=1;i<=n;i++)for(int j:out[i])assert(guide.pos[i]<guide.pos[j]);
        fprintf(stderr,"probe\n");
    }
#endif""")
    sub('    if(p==n && r.c<=B && r.value()>record && legal(r)) keep(r);',r"""#ifdef TRACE_PORTAL
    if(synthetic){
        assert(p==n);
        fprintf(stderr,"closed %d %d %d %.9g\n",m,size,int(r.c<=B && legal(r)),r.value()-record);
    }
#endif
    if(p==n && r.c<=B && r.value()>record && legal(r)) keep(r);""")
    sub('if(!hot && f>.39 && cur.c<=B && legal(best) && legal(cur)) Ideal::blend(end);',"""if(!hot && f>.39 && cur.c<=B && legal(best) && legal(cur)) Ideal::blend(end);
        if((epoch&1) && f>.095 && record>0 && seconds()<end) Ideal::blend(end,true);""")
    file=r/'main/Discord.cpp'
    file.write_text(src,encoding='utf8',newline='\n')
    print(file,len(file.read_bytes()))
if __name__=='__main__':build()
