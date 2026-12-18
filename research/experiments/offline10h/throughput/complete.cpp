int main(){
    string c;int id,n0;
    while(cin>>c>>id>>n0){
        read(c);assert(n==n0);
        int p[505]={},q[505]={};
        for(int i=1;i<=n;i++)cin>>p[i];
        for(int i=1;i<=n;i++)cin>>q[i];
        auto seed=inspect(p);int price=seed.g;
        for(int it=0;it<4;it++){
            auto edge=[&](int x,int y){
                auto r=h[x][y];
                return Wide(B)*(500000LL*r.g-1LL*price*r.e);
            };
            auto obj=[&](Value x){
                return Wide(B)*(500000LL*(x.g-Q)-1LL*price*x.e)-Wide(500000)*price*(x.c-C0);
            };
            auto z=twolayer::center(n,it%2?q:p,it%2?p:q,v,500000LL*price,edge);
            assert(z.ok&&!z.order.empty());
            auto x=z.order.data();
            assert(single(n,p,x)&&single(n,x,q));
            auto next=inspect(x);assert(next.c<=B&&obj(next)==z.value);
            cout<<c<<' '<<id<<' '<<it<<' '<<price<<' ';
            write128(z.value-obj(seed));
            for(int i=1;i<=n;i++)cout<<' '<<x[i];
            cout<<'\n';
            if(it&&z.value==obj(seed))break;
            seed=next;price=next.g;
        }
    }
}
