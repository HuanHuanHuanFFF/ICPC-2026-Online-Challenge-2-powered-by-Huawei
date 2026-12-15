// The slots [l,r] must all be occupied by jobs whose entire window is inside.
// O(n^2) time, O(n) space. The caller already handles single fixed slots.
bool internalHall(){
    int bucket[N]{},link[N],count[N]{};
    for(int i=1;i<=n;++i){
        link[i]=bucket[lo[i]];bucket[lo[i]]=i;
    }
    for(int a=n;a>=2;--a){
        for(int i=bucket[a];i;i=link[i])++count[hi[i]];
        int num=count[a];
        for(int b=a+1;b<n;++b){
            num+=count[b];
            if(num==b-a+1)return true;
        }
    }
    return false;
}
