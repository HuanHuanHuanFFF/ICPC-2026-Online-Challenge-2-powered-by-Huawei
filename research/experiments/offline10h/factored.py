"""T42. Factor the old (slot,subset,row) table without changing a finite fee."""
from lab import *
import publish,lattice_release
def patch(s,depth=8,guard=True,check=False,compact=True):
    assert 2<=depth<=10
    s=one(s,'K=6;',f'K={depth};')
    s=one(s,'vector<I> weight,w[CAP],tail[CAP];','vector<I> weight,w[CAP],tail[CAP],change;')
    a=s.index('inline I* column(');b=s.index('bool find(',a)
    s=s[:a]+r'''
    inline I* plane(int q){return weight.data()+size_t(__builtin_popcount(unsigned(q/width))*width+q%width)*width;}
    inline I* column(int q){
        static I tmp[N];
        I *a=plane(q),*b=change.data()+q/width*width;
        for(int i=1;i<=m;i++)tmp[i]=min(F,a[i]+b[i]);
        return tmp;
    }
    '''+s[b:]
    s=one(s,'weight.assign(size_t(nstate)*width,F);',r'''weight.assign(size_t(r+1)*width*width,2*F);change.assign(nstate,2*F);''')
    x='for(int k=0;k<=m;k++){'
    s=one(s,x,r'''
        for(int i=1;i<=m;i++){
            int x=id[i];bool ok=true;
            for(int d=0;d<r;d++)if((s>>d&1)?pre[z[d]][x]:pre[x][z[d]])ok=false;
            if(ok)change[s*width+i]=prefix*V[x].p+suffix*V[x].o;
        }
        '''+x)
    a=s.index('if(k==m)continue;');b=s.index('constant=cheap.c;',a)
    new=r'''
            if(k==m)continue;
            if(!(s&(s+1))){
                I *b=plane(q);
                for(int i=1;i<=m;i++){
                    int x=id[i];
                    if(V[x].l<=slot[j]&&slot[j]<=V[x].r)b[i]=(m-k-1)*h[x]+L[j]*V[x].p+R[j]*V[x].o;
                }
            }
            ASSERT_TABLE
        }
    }
    '''
    audit=r'''
        I *out=column(q);
        for(int i=1;i<=m;i++){
            int x=id[i];bool ok=V[x].l<=slot[j]&&slot[j]<=V[x].r;
            for(int d=0;d<r&&ok;d++)if((s>>d&1)?pre[z[d]][x]:pre[x][z[d]])ok=false;
            I c=ok?(m-k-1)*h[x]+(L[j]+prefix)*V[x].p+(R[j]+suffix)*V[x].o:F;
            if(c!=out[i])abort();++lookups;
        }
    ''' if check else ''
    s=s[:a]+new.replace('ASSERT_TABLE',audit)+s[b:]
    if 'vector<I>().swap(weight);' in s:
        s=one(s,'vector<I>().swap(weight);','vector<I>().swap(change);vector<I>().swap(weight);')
    a=s.index('I* b=column(q);I t=Never;');b=s.index('w[d][q]=t;',a)
    s=s[:a]+r'''
        I *b=plane(q),*z=change.data()+q/width*width;I t=Never;
        for(int i=1;i<=m;i++)t=min(t,min(F,b[i]+z[i])-u[i]);
    '''+s[b:]
    if guard:
        tag='for(int i=2;i<=K&&!ok;i++)ok=find(0,i);'
        s=one(s,tag,r'''
            int saved[N],oldn=num,cutset=0;
            copy_n(all,num+1,saved);
            vector<int> fail;
            while(cutset<=K&&!field(0,fail)){
                cutset++;
                for(int x:fail){
                    int i=1;while(i<=num&&all[i]!=x)++i;
                    if(i<=num)all[i]=all[num--];
                }
            }
            num=oldn;copy_n(saved,num+1,all);
            if(cutset>K)return;
            for(int i=max(2,cutset);i<=K&&!ok;i++)ok=find(0,i);
        ''')
    if check:
        s=one(s,'namespace Lattice {','namespace Lattice {\nlong long lookups=0;')
    return lattice_release.trim(s.encode()).decode() if compact else s
def integrate(parent='V209',**kw):
    origin=lattice_release.header()
    s=publish.full(parent).decode();assert s.count(origin)==1
    return one(s,origin,patch(origin,**kw))
def full(v):
    parent={'V211':'V209','V212':'V210'}[v]
    return integrate(parent).encode()
def inspect_bytes():
    from atlas import atlas
    for v in ['V211','V212']:
        raw=full(v);data=atlas(raw)
        print(v,'raw',len(raw),'lf',len(data),'crlf',publish.size(data),build.sha(data),flush=True)
        assert publish.hash_tokens(publish.release.expanded(data))==publish.hash_tokens(publish.release.expanded(raw))
if __name__=='__main__':
    inspect_bytes()
