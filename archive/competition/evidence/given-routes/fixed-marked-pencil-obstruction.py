#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""同一对原表的两种意义：即便忘记两型的基底，实名坐标仍不能对齐

补充 fixed-two-native-alternating-pencils.py 的第4项。前文已证两份原始500名表的有序
交替型对在有理数域上同时合同；还用两份纯型的三名全零计数排除了带坐标超平面的
有序合同。留下了一种可能：忘记质量、风险这两个有序基向量，只保留它们张成的
二维子空间，再允许两图用任意不同的 GL₂(C) 重新取基，是否就能连同实名坐标超平面
一起同构？本补充用固定原件给出否定答案。没有计算或输出任务重排、换基或具体方向。

把全部500个原坐标超平面视作未排序集合。每保留三名 {i,j,k}，令其余497个坐标为
零，就在原499维零和空间中得到一个二维平面 V_{ijk}。每个原交替型在二维空间上只
有一个独立数值。以 e_i−e_k、e_j−e_k 为基，这两个数是 a、b，分别等于各原表有向差
D 的 D_ij+D_jk+D_ki。原始两图各20,708,500个三名平面中，a,b 同时为零的都严格是0；
所以每一平面在整个形式射影直线上恰有1个方向使其限制恒零。不同平面可以落在同
一方向。这些零条件共涉及的不同方向数不是两图共同的秩或抽样，而是：
  • 01-chain-braid：17,707,984；
  • 03-fee-front：17,699,081；两数差8,903。
从取基无关的定义看，任何保留超平面集合的线性同构都置换这些三名平面；二维型空间
的换基则在条件的射影直线上诱导双射，这个基数不能变化。即便两种改变同时允许，
仍不可能把两张“带原坐标的无基型平面”变成同一个对象。反之去掉原坐标标记后，
此前的同时合同仍然成立，两种说法无冲突。不是关于未见图、图上可行序或分数的结论。

独立交叉检验不靠以上两个大基数：同一个方向上最多落多少原三名平面，同样也是
基底无关不变量。两图准确是11,251与11,257；以下Python程序只是全量计数。整数 b
非零时原件上 |b|≤3000，小于素数65521；相同有理数 a/b 必落在相同模素数桶，即使
不同有理数碰撞也只会使上界变宽。实测所有这些桶的最大容量分别只有405和391。
另一个方向精确计 b=0 的项（a=b=0 已逐项排除），显然给出上述真实最大。这条相异
证书不靠有理分数排序；第一条又不靠模数或最大项。两边皆不给第一条数以估计代替。

复核仅接受与旧原SHA相同的两份输入；运行
 python3 -B fixed-marked-pencil-obstruction.py /path/to/01-chain-braid.in /path/to/03-fee-front.in
需 Python、NumPy 与 C++17。输入来源与数学对象指向主文，不重造原数据。两项检查不
读取任何完整任务排列，不求对应任务、变换或分量身份，不拟合、筛选或评价候选解。
"""
from pathlib import Path
from hashlib import sha256
import math, subprocess, sys, tempfile
from functools import lru_cache
import numpy as np
TAB={
'01-chain-braid.in':('dae122be38535ce5a38d085c01e5b078f748394d889912394a2430c93e2cefba',17707984,11251,405),
'03-fee-front.in':('6bc0b4146fcdb4a310ff9c4211dee4f29ffc804b15c6f18457012874accf4dd8',17699081,11257,391)}
P=65521
@lru_cache(None)
def milli(w):
 u,_,v=w.partition(b'.');assert len(v)<=3
 return int(u)*1000+int((v+b'000')[:3])
def bound(path):
 raw=path.read_bytes();assert sha256(raw).hexdigest()==TAB[path.name][0]
 lines=raw.splitlines();n=int(lines[0].split()[0]); assert n==500
 tab=[]
 for k in (0,1):
  A=np.asarray([[milli(w) for w in s.split()] for s in lines[1+n+k*n:1+2*n+k*n]],dtype=np.int64)
  assert A.shape==(n,n);tab.append(A-A.T)
 S,R=tab; hist=np.zeros(P,dtype=np.int64); outside=0;common=0
 inv=np.array([0]+[pow(i,-1,P) for i in range(1,P)],dtype=np.int64)
 for i in range(n):
  ix=np.triu_indices(n-i-1,1)
  a=(S[i,i+1:,None]+S[i+1:,i+1:]-S[i,None,i+1:])[ix]
  b=(R[i,i+1:,None]+R[i+1:,i+1:]-R[i,None,i+1:])[ix]
  assert np.all(np.abs(b)<=3000);nz=(b!=0)
  outside+=int(np.count_nonzero(~nz));common+=int(np.count_nonzero(~nz & (a==0)))
  np.add.at(hist,a[nz]*inv[b[nz]%P]%P,1)
 assert common==0 and outside+sum(hist)==math.comb(500,3)
 assert (outside,int(max(hist)))==TAB[path.name][2:]
 return outside,int(max(hist))
CC=r"""
#include <vector>
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <fstream>
#include <numeric>
#include <stdexcept>
using namespace std;
static int T[2][500][500];
int dec(string s){int p=0,q=0,den=100;bool frac=false;for(char c:s){
 if(c=='.'){frac=true;continue;}if(c<'0'||c>'9')throw runtime_error("digit");
 if(!frac)p=10*p+(c-'0');else{if(!den)throw runtime_error("precision");q+=(c-'0')*den;den/=10;}}
 return 1000*p+q;}
int main(int argc,char **argv){
 if(argc!=2)return 2;ifstream f(argv[1]);string line;getline(f,line);
 istringstream h(line);int n;h>>n;if(n!=500)return 3;
 for(int i=0;i<n;i++)getline(f,line);
 for(auto &M:T){for(auto &row:M){getline(f,line);istringstream in(line);
  for(int &v:row){string w;if(!(in>>w))return 4;v=dec(w);}string extra;if(in>>extra)return 5;}
  for(int i=0;i<n;i++){M[i][i]=0;for(int j=i+1;j<n;j++){int d=M[i][j]-M[j][i];M[i][j]=d;M[j][i]=-d;}}}
 vector<uint32_t> keys; keys.reserve(20708500);long long common=0;
 for(int i=0;i<n;i++)for(int j=i+1;j<n;j++)for(int k=j+1;k<n;k++){
  int a=T[0][i][j]+T[0][j][k]+T[0][k][i],b=T[1][i][j]+T[1][j][k]+T[1][k][i];
  if(!a&&!b){common++;continue;}if(abs(a)>300000||abs(b)>3000)return 6;
  if(!b)a=1;else{int h=gcd(a,b);if(b<0)h=-h;a/=h;b/=h;}
  keys.push_back(uint32_t(a+300000)*4096U+uint32_t(b));
 }
 sort(keys.begin(),keys.end());unsigned num=0,mx=0;
 for(size_t u=0,v;u<keys.size();u=v){v=u+1;while(v<keys.size()&&keys[v]==keys[u])++v;num++;mx=max(mx,unsigned(v-u));}
 cout<<common<<" "<<keys.size()<<" "<<num<<" "<<mx<<"\n";}
"""
def main():
 if not __debug__:raise SystemExit('Run without -O')
 paths=list(map(Path,sys.argv[1:]))
 if len(paths)!=2 or {p.name for p in paths}!=set(TAB):raise SystemExit('supply both named inputs')
 assert all(P%d for d in range(2,math.isqrt(P)+1))
 with tempfile.TemporaryDirectory() as td:
  cc=Path(td)/'tri.cpp';exe=Path(td)/'tri';cc.write_text(CC)
  subprocess.run(['g++','-std=c++17','-O3',str(cc),'-o',str(exe)],check=True)
  for path in paths:
   mx,boundary=bound(path)
   r=subprocess.run([str(exe),str(path)],capture_output=True,text=True,check=True)
   assert tuple(map(int,r.stdout.split()))==(0,math.comb(500,3),TAB[path.name][1],mx)
   print(path.name,'triples',math.comb(500,3),'distinct directions',TAB[path.name][1],
         'max fibres',mx,'other modular fibre upper bound',boundary,flush=True)
if __name__=='__main__':main()
