// Input triples are small, independent of clock tapes. Certify by reversing both starting sides.
int main(){
    string c,previous;int id,N;
    while(cin>>c>>id>>N){
        if(c!=previous){read(c);previous=c;}
        assert(n==N);int p[505]={},m[505]={},q[505]={};
        for(int i=1;i<=n;i++)cin>>p[i];
        for(int i=1;i<=n;i++)cin>>m[i];
        for(int i=1;i<=n;i++)cin>>q[i];
        auto a=inspect(p),b=inspect(m),r=inspect(q);
        assert(a.c<=B&&b.c<=B&&r.c<=B&&!single(n,p,q)&&single(n,p,m)&&single(n,m,q));
        auto price=[&](int x,int y){
            auto e=h[x][y];return Wide(B)*(500000LL*e.g-1LL*b.g*e.e);
        };
        auto f=[&](Value x){
            return Wide(B)*(500000LL*(x.g-Q)-1LL*b.g*x.e)-Wide(500000)*b.g*(x.c-C0);
        };
        vector<vector<int>> denied;
        for(int it=0;it<3;it++){
            auto z=it?twolayer::center<true>(n,q,p,v,500000LL*b.g,price,denied)
                     :twolayer::center(n,q,p,v,500000LL*b.g,price);
            assert(z.ok&&z.value>=f(b));
            cout<<c<<' '<<id<<' '<<it<<' ';write128(z.value-f(b));
            if(z.value==f(b)||z.order.empty()){cout<<'\n';break;}
            auto x=z.order.data();Value w=inspect(x);
            assert(single(n,p,x)&&single(n,x,q)&&f(w)==z.value);
            for(int i=1;i<=n;i++)cout<<' '<<x[i];
            cout<<'\n';denied.push_back(std::move(z.order));
        }
    }
}
