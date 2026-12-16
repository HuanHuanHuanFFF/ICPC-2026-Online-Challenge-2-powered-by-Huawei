from piecewise import *
ledger=r'''if(Latch::arm>=3){
    int olda=0,oldb=n,marked=0;
    for(int t=0;t<=n;t++){
        int left=origin.a[t],right=origin.a[t+1];
        int a=left?ix[left]:0;
        bool tx=left==u,ty=right==cur.a[r.pivot+1];
        if(tx)oldb=right?ix[right]-1:n;
        if(ty)olda=a;
        if(cur.a[a+1]==right||(Latch::arm==5&&!tx&&!ty))continue;
        int&value=W[left][right];
        assert(value>-Ledger::S/2);
        if(marked<4*(k+1)){
            book.mark(value,-Ledger::S*(k+1));++marked;
        }
    }
    if(Latch::arm>=4){
        int x[3]={olda,oldb,r.pivot};sort(x,x+3);
        if(x[0]<x[1]&&x[1]<x[2]){
            trail[k].a=x[0];trail[k].b=trail[k].c=x[0]+x[2]-x[1];trail[k].d=x[2];
        }
    }
}
'''
def build(label='c34',period=4):
    s=(out/'live-c33.cpp').read_text()
    s=first(s,'if(arm==4)period=4;',f'period={period};')
    s=first(s,'1.,arm==3);','1.,0);')
    s=first(s,'if(arm==1||arm==5&&z.value()<=cur.value()+1.e-14)return -1;','if(arm==1)return -1;')
    s=first(s,'cur=z;reset();r.pivot=ix[u];','cur=z;reset();r.pivot=ix[u];'+ledger)
    s=first(s,'void mark(int& x,int d){a[used++]', 'void mark(int& x,int d){assert(used<512);a[used++]')
    compiler(s,'live-'+label)
if __name__=='__main__':build(period=int(sys.argv[1]) if len(sys.argv)>1 else 4)
