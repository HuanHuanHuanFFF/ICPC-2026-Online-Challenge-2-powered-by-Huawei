from frame import *

def layers():
    windows,edges=rails()
    markers=labels()
    req=[0]*501
    for i,j in edges:req[j]|=1<<i
    known={(0,0,15):0}
    length=[1]
    for p in range(1,501):
        active=0
        due=0
        for t,(a,b) in enumerate(windows):
            if a<=p<=b: active|=1<<t
            if b==p: due|=1<<t
        fit=[0]*501
        for k,w in enumerate(markers):fit[w[p-1]]|=1<<k
        new={}
        later=[]
        trans=[]
        for (mask,prev,ok),index in known.items():
            forced=due&~mask
            if forced&(forced-1):continue
            nxt=(forced or active)&~mask
            while nxt:
                bit=nxt&-nxt
                nxt-=bit
                x=bit.bit_length()-1
                if req[x]&~mask:continue
                node=(mask|bit,x,ok&fit[x])
                price,out=at(x)
                if node not in new:
                    new[node]=len(later)
                    later.append(length[index]+out)
                trans.append((index,new[node],prev,x,price*length[index]+out))
        yield len(known),len(new),trans,tuple(new) if p==500 else ()
        known=new
        length=later

if __name__=="__main__":
    stat=[]
    for a,b,steps,end in layers():stat.append((b,len(steps)))
    print(sum(x for x,_ in stat),sum(x for _,x in stat),max(stat))
