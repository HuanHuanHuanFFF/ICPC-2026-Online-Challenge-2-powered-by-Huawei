// A proposal x->y removes the current predecessor link in y's column.
// Prefer a large residual difference, emulating an auction step on ports
// before paying the exact determinant at the selected third cut.
int orderPolicy;
template<bool rev>
inline int selectPorts(int pivot,int degree,int *list) {
    const auto &a=cur.a;
    int x=rev?a[pivot+1]:a[pivot],z=rev?a[pivot]:a[pivot+1];
    const auto &cand=rev?goodPrev[x]:goodNext[x];
    if(!orderPolicy){
        int k=0;
        for(int y:cand)if(y!=z){
            list[k++]=y;
            if(k==degree)break;
        }
        return k;
    }
    float cost[16];
    int k=0;
    int c=0;
    int half=orderPolicy==6?degree/2:0;
    int nlook=orderPolicy==7?8:orderPolicy==8?36:18;
    for(int y:cand){
        if(y==z)continue;
        if(++c>nlook)break;
        int q=pos[y]-int(!rev),old=rev?a[q+1]:a[q];
        auto link=rev?tab[y][x]:tab[x][y];
        auto current=rev?tab[y][old]:tab[old][y];
        if(link.credit<0)continue;
        if(k<half){list[k++]=y;continue;}
        // A distance penalty is useful if both endpoints are stuck near
        // their present slots by time windows.
        int shift=abs(pivot-q);
        float key=current.credit-link.credit;
        if(orderPolicy==2)key=link.value-current.value;
        if(orderPolicy==3)key-=.009f*shift;
        if(orderPolicy==4||orderPolicy==8)key-=.0024f*shift;
        if(orderPolicy==5)key-=.3f*link.credit;
        key+=.13f*float(globalSearch::gumbel[rnd(16384)]);
        if(k==degree && key<=cost[k-1])continue;
        int j=min(k,degree-1);
        while(j>half && cost[j-1]<key){
            cost[j]=cost[j-1];list[j]=list[j-1];--j;
        }
        list[j]=y;cost[j]=key;
        k=min(degree,k+1);
    }
    return k;
}
