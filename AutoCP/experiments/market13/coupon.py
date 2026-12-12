from make import *
from log import branch
def coupon(t):
    t=patch(t,'int blocked[N], epoch;','int blocked[N], epoch;\nint marketMode;')
    t=patch(t,'int choose(int l,int r) {',file('coupons.hpp')+'\nint choose(int l,int r) {')
    t=patch(t,'    Lease old[N];','    Lease old[N];\n    Bids ask;',2)
    t=patch(t,'        int period=2*n;', '        if(marketMode)ask.price(0,n,old);\n        int period=2*n;')
    t=patch(t,'            for(int j=0;j<=n;++j)old[j].set(strength);','''            for(int j=0;j<=n;++j)old[j].set(strength);
            if(marketMode)ask.set(strength);''')
    t=patch(t,'        for(int j=0;j<=n;++j)old[j].set(0);','''        for(int j=0;j<=n;++j)old[j].set(0);
        if(marketMode)ask.set(0);''')
    t=patch(t,'        int length=span*(broad?7:10),peak=0,num=0;', '''        if(marketMode)ask.price(l,r,old);
        int length=span*(broad?7:10),peak=0,num=0;''')
    t=patch(t,'            for(int j=l;j<=r;++j)old[j].set(factor*max(0.,1-1.6*t));','''            for(int j=l;j<=r;++j)old[j].set(factor*max(0.,1-1.6*t));
            if(marketMode)ask.set(factor*max(0.,1-1.6*t));''')
    t=patch(t,'        for(int j=l;j<=r;++j)old[j].set(0);','''        for(int j=l;j<=r;++j)old[j].set(0);
        if(marketMode)ask.set(0);''')
    return t

if __name__=='__main__':
    dev('coupon',coupon(code()))
    branch('coupon','coupon','01',.78,[0,1,2,3,4],cases[2:10])
