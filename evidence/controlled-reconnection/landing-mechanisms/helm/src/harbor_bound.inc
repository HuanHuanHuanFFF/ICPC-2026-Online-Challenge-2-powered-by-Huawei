// Exact integer sufficient condition on only the currently enumerated two menus.
// For a given opposite endpoint and g range, log(U/V) >= (U-V)/U at all U,V>0.
// Fees include every changed order pair, not only the common cut seam.
struct Domain{int p,lo,hi;ll cmin,cmax;};
static int comparisons=0,matched=0,diffPort=0,tradeG=0,overrideC=0;
void harbor(vector<Way>&opts,const vector<Way>&other,const Plan&r,int cut,int side,int mode,double stop){
 if(opts.size()<2||other.empty()||cpu()+.00014>=stop)return;const int l0=r.a[cut],r0=r.a[cut+1];int at[N];fill_n(at,N,-1);vector<Domain>dom;
 for(auto&w:other){auto&v=w.x;if(at[v.lbl]<0){at[v.lbl]=int(dom.size());dom.push_back({v.lbl,v.g,v.g,v.c,v.c});}else{auto&t=dom[at[v.lbl]];t.lo=min(t.lo,v.g);t.hi=max(t.hi,v.g);t.cmin=min(t.cmin,v.c);t.cmax=max(t.cmax,v.c);}}
 auto adjusted=[&](int x,int y){if(side)swap(x,y);return E[x][y]+E[l0][r0]-E[x][r0]-E[l0][y];};
 auto doms=[&](const Way&wa,const Way&wb){if(((++comparisons)&15)==0&&cpu()+.00010>=stop)return false;const auto&p=wa.x,&q=wb.x;if(mode==1&&p.lbl!=q.lbl)return false;bool valid=false;
 for(const auto&o:dom){if(r.c+q.c+o.cmin>B)continue;if(p.c>q.c&&r.c+p.c+o.cmax>B)return false;
 Edge cx=adjusted(p.lbl,o.p),cy=adjusted(q.lbl,o.p);int gd=p.g+cx.g-q.g-cy.g;int b0=r.g+p.g+cx.g;
 if(b0+o.lo<=0||r.g+q.g+cy.g+o.lo<=0)return false;int g=gd>=0?b0+o.hi:b0+o.lo;
 I w=wa.wt-wb.wt+I(B)*(cx.e-cy.e);if(I(500000)*B*gd<w*g)return false;valid=true;}
 if(valid){matched++;diffPort+=p.lbl!=q.lbl;tradeG+=p.g<q.g;overrideC+=p.c>q.c;}return valid;
 };
 sort(opts.begin(),opts.end(),[](const Way&a,const Way&b){return a.score!=b.score?a.score>b.score:a.x.c!=b.x.c?a.x.c<b.x.c:a.at!=b.at?a.at<b.at:a.x.t<b.x.t;});vector<Way>left;left.reserve(opts.size());
 for(int ix=0;ix<int(opts.size());ix++){const Way&x=opts[ix];if(cpu()+.00014>=stop){left.insert(left.end(),opts.begin()+ix,opts.end());break;}bool blocked=false;for(auto&z:left)if(doms(z,x)){blocked=true;break;}if(blocked)continue;
 left.erase(remove_if(left.begin(),left.end(),[&](const Way&z){return doms(x,z);}),left.end());left.push_back(x);}opts.swap(left);
}
