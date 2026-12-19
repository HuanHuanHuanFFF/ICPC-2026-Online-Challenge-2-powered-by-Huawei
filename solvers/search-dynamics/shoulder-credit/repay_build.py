# Source assembly, shared by explicit-pay release and deterministic paid controls.
from pathlib import Path
H=Path(__file__).resolve().parent
def build(inc):
 a='static PermPick pairpick,tripick;';assert inc.count(a)==1;inc=inc.replace(a,a+'''\nstatic PermPick station,banked[18];static int banksize;static void keep(const PermPick& a){if(!a.names)return;int t=banksize;if(t==18&&a.quality<=banked[17].quality)return;for(int i=0;i<banksize;i++)if(banked[i].names==a.names&&!memcmp(banked[i].at,a.at,9*sizeof(int))&&!memcmp(banked[i].job,a.job,a.names*sizeof(int)))return;if(t==18)--t;else ++banksize;while(t&&banked[t-1].quality<a.quality){banked[t]=banked[t-1];--t;}banked[t]=a;}\n''');inc=inc.replace('if(f<=tripick.quality&&(!pinned||f<=pairpick.quality))return;', 'if(f<=tripick.quality&&(!pinned||f<=pairpick.quality)&&f<=station.quality)return;');inc=inc.replace('if(pinned&&f>pairpick.quality)pairpick=p;', 'if(f>station.quality)station=p;if(pinned&&f>pairpick.quality)pairpick=p;');inc=inc.replace('++to[j];++done;', '++to[j];++done;station=PermPick{};');marker='   ++sites;\n#endif\n  }\n }\n}';assert inc.count(marker)==1;inc=inc.replace(marker,'   ++sites;\n#endif\n  }keep(station);\n }\n}');i=inc.index('static void entry(');j=inc.index('static const ab& finish(',i);inc=inc[:i]+(H/'repay.inc').read_text()+'''
static void entry(double end){if(n<8||!ak||cpu()+.045>=end)return;
#ifdef SHOULDER_DIAGNOSTIC
 init=ah;emit("root",init);if(!arm)return;double start=clock()*(1./CLOCKS_PER_SEC);
#endif
 combined(ah,min(end-.02,cpu()+.152));
#ifdef SHOULDER_DIAGNOSTIC
 spend=clock()*(1./CLOCKS_PER_SEC)-start;seed=arm==2?controlWord:compoundWord;emit("child",seed);if(arm==1)return;
#else
 seed=compoundWord;
#endif
 if(seed.value()<=ah.value()+1e-13)return;
#ifdef SHOULDER_DIAGNOSTIC
 ++adopted;
#endif
 cur=seed;retain();reset();for(int t=0;t<=n;t++)aO[cur.a[t]]=W[cur.a[t]][cur.a[t+1]];}
'''+inc[j:]
 inc=inc.replace('lifted=%d\\n','lifted=%d branches=%d replays=%d single=%d compare=%d exacterr=%d geomRepair=%lld affordRepair=%lld countedRepair=%lld near=%.12f isolated=%.12f compound=%.12f control=%.12f overall=%.12f\\n').replace('liftFree,attemptedLift);emit', 'liftFree,attemptedLift,branches,repruns,spendsingle,novel,paiderr,geomRep,affordRep,testedRep,nearBest,aloneBest,madeBest,controlVal,compoundVal);emit')
 return inc
def append(s):
 a=s.index('shoulder::init=root;shoulder::emit("root",root);');b=s.index('shoulder::emit("start",ah);',a);return s[:a]+'''shoulder::init=root;shoulder::emit("root",root);if(shoulder::arm){shoulder::combined(root,1e80);ab child=shoulder::arm==2?shoulder::controlWord:shoulder::compoundWord;shoulder::emit("child",child);if(shoulder::arm>=2&&child.value()>root.value()+1e-13){cur=ah=child;ag=child.value();++shoulder::adopted;}}\n '''+s[b:]
