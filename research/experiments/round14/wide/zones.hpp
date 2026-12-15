namespace Zones {
constexpr int D=24;
double weight[N],alpha[N],slope0[N],gap[N][D],axis[D];
float center[N],future[N][N];
bool setup;
struct Constraint {int x,y; double price;};
void initialize() {
    // 取 w=O+5P，自由序的最优次序按 O/w 升序。
    // λ(u,v) 对违反“u 的结束时间不晚于 v 的开始时间”收费。
    // 坐标上升得到经 DAG 修正的斜率。被修正的先后间距仍在真实费用中。
    vector<Constraint> edge;
    int a[N];
    double total=0;
    for(int i=1;i<=n;i++) {
        total+=(weight[i]=O[i]+5.*P[i]); alpha[i]=O[i]/weight[i]; a[i]=i;
        for(int v:out[i]) edge.push_back({i,v,0});
    }
    for(int r=0;r<100;r++) {
        double change=0;
        for(auto &[x,y,p]:edge) {
            double d=max(-p,(alpha[x]-alpha[y])/(1./weight[x]+1./weight[y]));
            alpha[x]-=d/weight[x]; alpha[y]+=d/weight[y]; p+=d;
            change+=abs(d);
        }
        if(change<1e-5) break;
    }
    sort(a+1,a+n+1,[](int i,int j){return alpha[i]<alpha[j];});
    // F 在任务 i 对应的基准区间上取斜率 alpha[i]。将这一段直线延长为 f_i，
    // 每个任务真实占用区间上 (F-f_i)/5 的积分给出它的错位费。候选表只采中点。
    double t=0,sum=0,F[D]={};
    for(int k=0;k<D;k++) axis[k]=total*(k+.5)/D;
    for(int j=1;j<=n;j++) {
        int i=a[j];
        slope0[i]=sum-t*alpha[i];
        for(int k=0;k<D;k++) F[k]=max(F[k],slope0[i]+alpha[i]*axis[k]);
        sum+=weight[i]*alpha[i]; t+=weight[i];
    }
    for(int i=1;i<=n;i++) for(int k=0;k<D;k++)
        gap[i][k]=max(0.,F[k]-slope0[i]-alpha[i]*axis[k])*weight[i]*.2;
    setup=true;
}
struct Lane { int j; float p; };
struct alignas(32) Zone {float a[D];};
Zone leftIn[N],rightOut[N],prior[N],front[N],rear[N];
Lane lanes[N][N];
int count[N];
void assign(const Route& t,float w[N][N],float *row,float *col) {
    if(!setup) initialize();
    float temp=.089f;
    for(int i=0;i<=n;i++) row[i]=col[i]=neg;
    for(int i=0;i<=n;i++) for(int j=0;j<=n;j++) if(w[i][j]>neg/2) {
        w[i][j]/=scale;
        row[i]=max(row[i],w[i][j]); col[j]=max(col[j],w[i][j]);
    }
    for(int i=0;i<=n;i++) {
        count[i]=0;
        float low=1e8;
        center[i]=(t.pos[i]-.5f)/n;
        int l=1,h=n;
        for(int x:in[i]) l=max(l,t.pos[x]+1);
        for(int x:out[i]) h=min(h,t.pos[x]-1);
        for(int k=0;k<D;k++) {
            float v=(k+.5f)/D,p=v*n+.5f,d=abs(v-center[i]);
            float b=max({0.f,l-p,p-h})/n;
            float fee=gap[i][k]*slope;
            if(i) fee+=d*d*4.f+b*(wide?9.f:17.f)+
                max({0.f,L[i]-p,p-H[i]})/n*23.f;
            prior[i].a[k]=fee;
            low=min(low,fee);
        }
        for(int k=0;k<D;k++) {
            float x=expf(max(-20.f,(low-prior[i].a[k])/temp));
            prior[i].a[k]=x;
            leftIn[i].a[k]=rightOut[i].a[k]=sqrtf(x);
        }
        for(int j=0;j<=n;j++) if(w[i][j]>neg/2) {
            float x=(w[i][j]-.5f*(row[i]+col[j]))/temp;
            if(x>=-12) lanes[i][count[i]++]={j,expf(x)};
        }
    }
    // 每点出流和入流分别为 1，且两端必须在同一个位置区间会合。
    // 在每个区间内做独立指派，再沿任务方向平衡各区间的出入流量。
    for(int r=0;r<15;r++) {
        memset(front,0,sizeof front); memset(rear,0,sizeof rear);
        for(int i=0;i<=n;i++) for(int s=0;s<count[i];s++) {
            auto [j,p]=lanes[i][s];
            for(int k=0;k<D;k++) {
                rear[i].a[k]+=p*leftIn[j].a[k];
                front[j].a[k]+=p*rightOut[i].a[k];
            }
        }
        for(int i=0;i<=n;i++) {
            float z=0,a[D];
            for(int k=0;k<D;k++) {
                a[k]=sqrtf(prior[i].a[k]*max(1e-15f,front[i].a[k])*max(1e-15f,rear[i].a[k]));
                z+=a[k];
            }
            for(int k=0;k<D;k++) {
                float r=a[k]/z;
                float u=r/max(1e-15f,front[i].a[k]),v=r/max(1e-15f,rear[i].a[k]);
                leftIn[i].a[k]=sqrtf(min(1e9f,u)*leftIn[i].a[k]);
                rightOut[i].a[k]=sqrtf(min(1e9f,v)*rightOut[i].a[k]);
            }
        }
    }
    for(int i=0;i<=n;i++) {
        for(int j=0;j<=n;j++) if(w[i][j]>neg/2) {
            float dot=0;
            for(int k=0;k<D;k++) dot+=rightOut[i].a[k]*leftIn[j].a[k];
            float z=w[i][j]-.5f*(row[i]+col[j])+temp*logf(max(1e-18f,dot));
            float d=abs(t.pos[i]-t.pos[j]+1);
            if(!i) d=t.pos[j]-1;
            if(!j) d=n-t.pos[i];
            w[i][j]=z-(wide?.0015f:.0038f)*d;
        }
    }
    for(int i=0;i<=n;i++) {
        float u=0,v=0;
        for(int k=0;k<D;k++) {
            u+=rightOut[i].a[k]*rightOut[i].a[k];
            v+=leftIn[i].a[k]*leftIn[i].a[k];
        }
        row[i]=.5f*row[i]-.5f*temp*logf(max(1e-18f,u));
        col[i]=.5f*col[i]-.5f*temp*logf(max(1e-18f,v));
    }
}
}
