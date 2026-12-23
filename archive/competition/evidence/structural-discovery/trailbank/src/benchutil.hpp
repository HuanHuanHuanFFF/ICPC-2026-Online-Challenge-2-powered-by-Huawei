#pragma once
#include "TrailPrice.hpp"
namespace tb {
struct Prefix{int n;vector<vector<int>>inc,low;vector<double>t;Prefix(int n,const std::string&f):n(n){std::ifstream s(f,std::ios::binary);if(!s)throw std::runtime_error("prefix file");
 for(;;){double time;s.read((char*)&time,8);if(!s){if(s.gcount())throw std::runtime_error("truncated prefix");break;}vector<int>a(n+1),b(n+1);
 s.read((char*)(a.data()+1),4*n);s.read((char*)(b.data()+1),4*n);if(!s)throw std::runtime_error("truncated prefix");
 for(auto*p:{&a,&b}){vector<int>q=*p;std::sort(q.begin(),q.end());for(int i=0;i<=n;i++)if(q[i]!=i)throw std::runtime_error("bad permutation");}
 if(!t.empty()&&t.back()>time)throw std::runtime_error("time order"); t.push_back(time);inc.push_back(std::move(a));low.push_back(std::move(b));}
 if(t.empty())throw std::runtime_error("empty prefix");}template<int K>void fill(trailhist::Collector<K>&c)const{c.init(n);for(size_t z=0;z<t.size();z++)c.observe(inc[z].data(),low[z].data());}
};
}
