"""Optimizations confined to the live route, branch queue and rollback."""
from lab import one,layout

def reduce(s,narrow=True,restore=True):
    # descend is single-threaded and nonrecursive. All reads are from
    # entries [0,count), populated in the current expansion.
    s=one(s,'Pending live[4*maxNodes];','static Pending live[4*maxNodes];')
    s=one(s,'double initial=cur.value(),cutoff=', 'double initial=tilted?0:cur.value(),cutoff=')
    if restore:
        # Node ids are in topological order. Walk the newer end of the
        # path to a common ancestor. Only positions in these moves differ.
        s=one(s,'int count=0,l=n+1,r=0;', '''int count=0,current=0;
    auto restore=[&](int target){
        if(target==current)return;
        int a=current,b=target,l=n+1,r=0;
        while(a!=b){
            if(a<b)swap(a,b);
            auto &v=tree[a];
            l=min(l,v.edit.p+1);r=max(r,v.edit.r);
            a=v.parent;
        }
        cur=tree[target].s;
        refresh(l,r);
        current=target;
    };''')
        s=one(s,'''        if(from!=at) {
            cur=tree[from].s;
            refresh(l,r);
        }
        if(!m.apply()) break;
        l=min(l,m.p+1);r=max(r,m.r);''','''        restore(from);
        if(!m.apply()) break;
        current=at+1;''')
        s=one(s,'''        cur=tree[tail].s;
        refresh(l,r);''','''        restore(tail);''')
        s=one(s,'''    cur=tree[0].s;
    refresh(l,r);''','''    restore(0);''')
    if narrow:
        s=layout(s)
        s=one(s,'int tmp[N];\n    int *p = copy','unsigned short tmp[N];\n    auto *p = copy')
        s=one(s,'int temp[N];\n        int *b=copy','unsigned short temp[N];\n        auto *b=copy')
        s=one(s,'_mm256_loadu_si256((const __m256i*)(a+q))','_mm256_cvtepu16_epi32(_mm_loadu_si128((const __m128i*)(a+q)))')
        s=one(s,'_mm256_loadu_si256((const __m256i*)(a+q+1))','_mm256_cvtepu16_epi32(_mm_loadu_si128((const __m128i*)(a+q+1)))')
    return s
