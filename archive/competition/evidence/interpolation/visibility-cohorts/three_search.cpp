// Finite check on three explicit signed-weight cohorts, no instance input.
#include <algorithm>
#include <array>
#include <cassert>
#include <iostream>
#include <numeric>
#include <set>
#include <vector>
using namespace std;
using Point=array<int,3>;
int dist(Point a,Point b){
    return abs(a[0]-b[0])+abs(a[1]-b[1])+abs(a[2]-b[2]);
}
int radius(const vector<Point>& C){
    vector<int> costs(C.size(),1000);
    costs[0]=0;
    while(true){
        int i=min_element(costs.begin(),costs.end())-costs.begin();
        assert(costs[i]<1000);
        if(i+1==(int)C.size())return costs[i];
        for(int j=0;j<(int)C.size();j++)if(costs[j]!=2000)
            costs[j]=min(costs[j],max(costs[i],dist(C[i],C[j])));
        costs[i]=2000;
    }
}
struct Box{
    int width;
    Point low,high;
};
bool hit(Box q,Point p){
    for(int j=0;j<3;j++)if(p[j]<q.low[j]||p[j]>q.high[j])return false;
    return true;
}
int main(){
    for(int k=3;k<=15;k++){
        int seen=0,large=0,strict=0;
        for(int a=1;a<=k-2;a++)for(int b=a;b<k-a;b++){
            int c=k-a-b;
            Point full{a,b,c};
            vector<Point> all;
            for(int i=0;i<=a;i++)for(int j=0;j<=b;j++)for(int h=0;h<=c;h++)
                all.push_back({i,j,h});
            vector<Box> boxes;
            for(auto u:all)for(auto v:all){
                if(u[0]>v[0]||u[1]>v[1]||u[2]>v[2])continue;
                if(u==all.front()||v==full)continue;
                boxes.push_back({k-dist(u,v),u,v});
            }
            sort(boxes.begin(),boxes.end(),[](auto x,auto y){return x.width<y.width;});
            set<vector<Point>> tested;
            for(int h=1;h<=9;h++)for(int j=1;j<=9;j++)for(int l=1;l<=9;l++){
                if(gcd(h,gcd(j,l))!=1)continue;
                int end=a*h+b*j-c*l;
                for(int tolerance=0;tolerance<=1;tolerance++){
                    vector<Point> C;
                    for(auto p:all){
                        int v=p[0]*h+p[1]*j-p[2]*l;
                        if(v>=min(0,end)-tolerance && v<=max(0,end)+tolerance) C.push_back(p);
                    }
                    if(!tested.insert(C).second)continue;
                    seen++;
                    int r=radius(C);
                    if(r==1)continue;
                    large++;
                    int d=k;
                    for(auto box:boxes){
                        if(none_of(C.begin(),C.end(),[&](Point p){return hit(box,p);})){
                            d=box.width-1;
                            break;
                        }
                    }
                    if(r+2*d>k+2){
                        cout<<"fail "<<k<<" size "<<a<<" "<<b<<" "<<c<<" weights "<<h<<" "<<j
                            <<" -"<<l<<" tol "<<tolerance<<" r "<<r<<" d "<<d<<endl;
                        return 1;
                    }
                    strict+=r+2*d==k+2;
                }
            }
        }
        cout<<"k "<<k<<" distinct "<<seen<<" disconnected "<<large<<" tight "<<strict<<endl;
    }
}
