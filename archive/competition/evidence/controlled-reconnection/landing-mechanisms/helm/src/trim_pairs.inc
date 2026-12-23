
namespace TrimPairs {
int left[8],right[8],used=0,mode=1,oldGap[8];double one=0.;
void set(const Plan&old,const Plan&x){int r[N],t[N];for(int i=1;i<=n;i++){r[old.a[i]]=i;t[x.a[i]]=i;}vector<pair<ll,pair<int,int>>> v;for(int i=1;i<n;i++)for(int j=i+1;j<=n;j++){int a=x.a[i],b=x.a[j];if(r[a]<r[b])continue;ll d=ll(V[b].o)*V[a].p-ll(V[a].o)*V[b].p;v.push_back({-d,{a,b}});}if(v.empty())return;sort(v.begin(),v.end());
 for(int u=0;u<int(v.size())&&used<8;u++){int h=u<4?u:4+(u-4)*(int(v.size())-4)/max(1,min(4,int(v.size())-4));if(h>=int(v.size()))break;auto z=v[h].second;int a=z.first,b=z.second;oldGap[used]=t[b]-t[a];left[used]=a;right[used++]=b;}
 if(mode==2){int cnt=0;for(int q=0;q<used;q++){int g=oldGap[q];for(int i=1;i+g<=n;i++){int k=1+((i-1+t[left[q]])%(n-g));int a=x.a[k],b=x.a[k+g];if(r[a]>=r[b])continue;bool repeated=false;for(int j=0;j<cnt;j++)repeated|=a==left[j]&&b==right[j];if(repeated)continue;left[cnt]=a;right[cnt++]=b;break;}}used=cnt;}}
double bonus(){if(!one)return 0.;int ct=0;for(int i=0;i<used;i++)ct+=ix[left[i]]<ix[right[i]];return one*ct;}
void stage(double ph){one=(mode&&used&&ph<.16)?edgeScale*.72/(price*used):0.;}
}
