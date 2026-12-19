"""Generate one diagnostic entry by reusing the verified domain kernels without modifying either source."""
from pathlib import Path
import hashlib,sys
H=Path(__file__).parent
base=(H/'anchor.cpp').read_text();survey=(H/'all_arcs.cpp').read_text()
assert hashlib.sha256(base.encode()).hexdigest()=='c7098372a20b4b969e25efa8d9e080486dcae6c4402368a90e78ab1435d385ad'
assert hashlib.sha256(survey.encode()).hexdigest()=='9d7d9664003936a4da3b07a602a88f2f0fb9fd01007821b15a33e8c4b45a0452'
s=base[base.index(' Opt optimize('):base.index(' void run(string dest)')]
s=s.replace('Opt optimize(int u,int v,const vector<int>&freeNames,int fee=1)', 'Opt multi(const vector<int>&w1,const vector<int>&w2,const vector<int>&freeNames,int fee=1)')
s=s.replace('if(freeNames.size()>4||u==v)return out;', 'if(freeNames.size()>2)return out;')
s=s.replace('vector<vector<int>>tok={{u,v}};', 'vector<vector<int>>tok={w1,w2};')
s=s.replace('W=n-2-freeNames.size()', 'W=n-int(w1.size()+w2.size()+freeNames.size())')
s=s.replace('for(auto&t:tok)units.push_back(make(t));', 'for(auto&t:tok)units.push_back(make(t));units[1].req|=1;')
tail=(H/'bundle-tail.cpp').read_text().replace('//KERNEL_INSERT',s);Path(sys.argv[1]).write_text(survey[:survey.rindex('\nint main(')]+'\n'+tail)
