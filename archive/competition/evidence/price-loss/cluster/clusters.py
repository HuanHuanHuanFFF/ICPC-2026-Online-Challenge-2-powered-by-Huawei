"""All distances use the n-1 actual directed internal adjacencies of a stored word."""

from array import array
from collections import defaultdict
from itertools import combinations


def components(distance,cut):
    roots=list(range(len(distance)))
    def find(i):
        while roots[i]!=i:
            roots[i]=roots[roots[i]]
            i=roots[i]
        return i
    for j,counts in enumerate(distance):
        for i,d in enumerate(counts):
            if i>=j:
                break
            if d<=cut:
                a,b=find(i),find(j)
                if a!=b:
                    roots[max(a,b)]=min(a,b)
    groups=defaultdict(list)
    for i in range(len(distance)):
        groups[find(i)].append(i)
    return list(groups.values())


def signature(rows):
    groups=defaultdict(list)
    for i,row in enumerate(rows):
        groups[row].append(i)
    return list(groups.values())


class Geometry:
    def __init__(self,g):
        self.n=g.n
        self.d=[array('H',[0])*g.n for _ in range(g.n)]
        for i,j in combinations(range(g.n),2):
            self.d[i][j]=self.d[j][i]=g.distance(i,j)
        self.dmax=g.tasks-1
        self.cut={'1pct':self.dmax//100,'5pct':self.dmax//20,'10pct':self.dmax//10,'two':2}
        self.blocks={k:components(self.d,c) for k,c in self.cut.items()}
        self.blocks['read']=signature(zip(g.h,g.d))
        self.group=[None]*g.n
        for c,L in enumerate(self.blocks['5pct']):
            for x in L:
                self.group[x]=c
        self.stars=[]
        for x in sorted(range(g.n),key=g.ids.__getitem__):
            if all(self.d[x][j]>self.cut['5pct'] for j in self.stars):
                self.stars.append(x)

    def describe(self):
        sets=self.blocks['5pct']
        count=direct=through=0
        maximum=0
        for L in sets:
            count+=int(len(L)>1)
            for i,j in combinations(L,2):
                maximum=max(maximum,self.d[i][j])
                if self.d[i][j]<=self.cut['5pct']:
                    direct+=1
                else:
                    through+=1
        assert maximum<=self.dmax
        return dict(size={k:len(v) for k,v in self.blocks.items()},stars=len(self.stars),
                    largest=max(map(len,sets)),multi=count,links=direct,chained=through,
                    diameter=maximum,edge_count=self.dmax)
