"""Independent checks of the two price identities on arbitrary directed weights."""
from itertools import combinations, permutations
from random import Random

def audit(seed=36):
    rand=Random(seed)
    count=tri=exact=0
    for _ in range(24):
        n=7
        # The dummy terminal is 0. y indexes incumbent cuts (head after y).
        w=[[rand.randrange(-500,500) for y in range(n)] for x in range(n)]
        row=list(map(max,w))
        col=list(map(max,zip(*w)))
        d=[[row[x]+col[y]-2*w[x][y] for y in range(n)] for x in range(n)]
        price=sorted([d[i][i] for i in range(n)],reverse=True)
        for k in range(1,n+1):
            a=sum(price[:k])
            b=min(k*z+sum(max(0,x-z) for x in price) for z in price)
            assert a==b
            exact+=1
            for cuts in combinations(range(n),k):
                for y in permutations(cuts):
                    delta=2*sum(w[x][v]-w[x][x] for x,v in zip(cuts,y))
                    assert delta<=sum(d[i][i] for i in cuts)<=a
                    count+=1
        for h,i,j in permutations(range(n),3):
            gain=2*(w[h][i]+w[i][j]+w[j][h]-w[h][h]-w[i][i]-w[j][j])
            assert gain+d[i][j]==d[h][h]+d[i][i]-d[h][i]+d[j][j]-d[j][h]
            tri+=1
    print('threshold',exact,'reconnections',count,'triangle prices',tri)
if __name__=='__main__':audit()
