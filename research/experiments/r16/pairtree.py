"""V114 tree with exact V44.3 pair insertion as an eligible state transition, not a separate kick."""
from prepare import r,a,source
s=source(114).read_text(encoding='utf8')
def sub(old,new):
    global s
    assert s.count(old)==1,old
    s=s.replace(old,new)
sub('if(!(j&7) && seconds()>=end)return;','if(!(j&7) && seconds()>=end)break; // 退出之前保留降费路径。')
sub('    inline ll charge(const Route& t) const {',r'''    // a<0 表示从 -a、b 抽取两个互不相邻的任务，依次接到原切口 c。
    // 各算一次单项移动，最后修正两者间重复计费的那一项。
    inline ll charge(const Route& t) const {
        if(a<0){
            int i=-a,j=b,x=t.a[i],y=t.a[j];
            auto unit=[&](int u,int z){
                return 1LL*(t.u[c]-t.u[u])*P[z]-1LL*(t.v[c]-t.v[u])*O[z];
            };
            ll fix=1LL*O[x]*P[y]-1LL*O[y]*P[x];
            return unit(i,x)+unit(j,y)+fix*(1+(i<j)-(c<j)-(c>=i));
        }''')
sub('    bool ok(const Route& t) const {',r'''    bool ok(const Route& t) const {
        if(a<0){
            int i=-a,j=b,x=t.a[i],y=t.a[j],q=c+1-(c>=i)-(c>=j);
            auto pos=[&](int z){
                if(z==x)return q;
                if(z==y)return q+1;
                int k=t.pos[z];
                return k-(k>i)-(k>j)+2*(k>c);
            };
            if(q<L[x]||q>H[x]||q+1<L[y]||q+1>H[y])return false;
            for(int z:in[x])if(pos(z)>=q)return false;
            for(int z:out[x])if(pos(z)<=q)return false;
            for(int z:in[y])if(pos(z)>=q+1)return false;
            for(int z:out[y])if(pos(z)<=q+1)return false;
            if(openWindows<n)for(int k=min({i,j,c+1});k<=max({i,j,c});k++){
                int z=t.a[k],u=pos(z);
                if(u<L[z]||u>H[z])return false;
            }
            return true;
        }''')
sub('        f(a,c);f(b,d);f(d,b==c?a:b);',r'''        if(a<0){
            int i=-a,j=b;
            f(i-1,i);f(j-1,j);f(c,i-1);f(i,j-1);f(j,c);
            return;
        }
        f(a,c);f(b,d);f(d,b==c?a:b);''')
sub('        if(b==c)rotate(t.a+a+1,t.a+b+1,t.a+d+1);',r'''        if(a<0){
            int temp[N],k=0,i=-a,j=b;
            for(int h=0;h<=n;h++){
                if(h && h!=i && h!=j)temp[++k]=t.a[h];
                if(h==c)temp[++k]=t.a[i],temp[++k]=t.a[j];
            }
            memcpy(t.a+1,temp+1,n*sizeof(int));t.rebuild(1,n);
#ifdef CHECK
            if(k!=n||!legal(t))abort();
#endif
            return;
        }
        if(b==c)rotate(t.a+a+1,t.a+b+1,t.a+d+1);''')
sub('int undoX[4*Limit],undoY[4*Limit]','int undoX[5*Limit],undoY[5*Limit]')
sub('    void enumerate() {',r'''    // 三、四、五条新边在同一棵树中竞争。双点拼接也能从内部状态发起或交给下一层修复。
    void join(){
        auto test=[&](int x,int y){
            if(!x || !y)return;
            int i=t.pos[x],j=t.pos[y];
            if(abs(i-j)<2)return;
            auto place=[&](int k){
                if(k==i||k==j||k+1==i||k+1==j)return;
                int q=k+1-(k>=i)-(k>=j);
                if(q<L[x]||q>H[x]||q+1<L[y]||q+1>H[y])return;
                Move m{-i,j,k,0};
                float gain=state.gain-float(m.charge(t)*price),worst=NEG;
                int port=0;unsigned undo=0;
                m.arcs([&](int a,int b){
                    int u=t.a[a],v=t.a[b+1];
                    float fee=loss[u][v];
                    if(fee>worst)worst=fee,port=u;
                    gain+=old(a)-fee;
                    undo|=removed[u][v];
                });
                float close=gain+(hot?heat*gumbel():0);
                float key=gain+credit*max(0.f,worst)+amp*gumbel();
                if(close<=answer.key && key<=threshold)return;
                undo&=mask;
                if(undo && (gain<=.00001f || close<=answer.key))return;
                if(!m.ok(t))return;
#ifdef CHECK
                Route check=t;m.play(check);
#endif
                if(close>answer.key)winner=active,answer={m,close,gain,0},threshold=-NEG;
                if(!undo && key>threshold)store(m,key,gain,port);
            };
            for(int u=0;u<min(go[y].size,7);u++){
                int v=go[y].to[u];place(v?t.pos[v]-1:n);
            }
            for(int u=0;u<min(backTo[x].size,7);u++)place(t.pos[backTo[x].to[u]]);
        };
        int x=t.a[h],y=t.a[h+1];
        for(int i=0;i<min(10,go[x].size);i++)test(x,go[x].to[i]);
        for(int i=0;i<min(10,backTo[y].size);i++)test(backTo[y].to[i],y);
    }
    void enumerate() {''')
sub('        if(band) {','''        if(!repair && !hot && !pick(active?18:8))join();
        if(band) {''')
file=r/'main/Five.cpp'
file.write_text(s,encoding='utf8',newline='\n')
print(len(file.read_bytes()))

