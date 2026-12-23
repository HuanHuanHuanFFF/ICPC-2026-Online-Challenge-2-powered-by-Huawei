from pathlib import Path
H=Path(__file__).resolve().parent
def build(inc):
 # Include required-link state only in this regime. Changed timing of the other frozen releases is not part of their source identity.
 inc=inc.replace('struct Lift {','static int forceLinks=7;static PermPick perRing;static int reportRing=0;\nstruct Lift {')
 inc=inc.replace('const ab* ref;int gap[3]', 'int arc[6],inverseArc[6],label[6]{};const ab* ref;int gap[3]')
 inc=inc.replace('bool pinned){','int met){');inc=inc.replace('if(g==2&&used==63){','if(g==2&&used==63){bool pinned=met==7;if((met&forceLinks)!=forceLinks)return;');
 inc=inc.replace('&&(!pinned||f<=pairpick.quality))return;', '&&(!pinned||f<=pairpick.quality)&&f<=perRing.quality)return;')
 inc=inc.replace('p.testPin=pinned;', 'p.testPin=__builtin_popcount((unsigned)met);')
 inc=inc.replace('if(pinned&&f>pairpick.quality)', 'if(f>perRing.quality)perRing=p;if(pinned&&f>pairpick.quality)')
 inc=inc.replace('if(g<2){int delta=', 'bool owes=lastunit>=0&&label[lastunit]&&(forceLinks&label[lastunit]);if(g<2&&!owes){int delta=')
 inc=inc.replace('risk+e.e,pinned);}}', 'risk+e.e,met);}}')
 inc=inc.replace('if(!(host[j]&(1<<g))', 'if(owes&&j!=arc[lastunit])continue;if((j&1)&&(forceLinks&label[inverseArc[j]])&&lastunit!=inverseArc[j])continue;if(!(host[j]&(1<<g))')
 inc=inc.replace('pinned||(lastunit==srcA&&j==srcB)', 'met|(lastunit>=0&&label[lastunit]&&arc[lastunit]==j?label[lastunit]:0)')
 inc=inc.replace('if(span!=1&&total==6)return;', 'arc[srcA]=srcB;arc[srcB-1]=2*third+1;arc[2*third]=srcA+1;for(int j=0;j<6;j+=2)inverseArc[arc[j]]=j;label[srcA]=1;label[srcB-1]=2;label[2*third]=4;if(span!=1&&total==6)return;')
 start=inc.index('static void offer(');end=inc.index('static bool make(',start);ring=(H/'triad_offer.inc').read_text().replace('static int spanMode=1,forceLinks=7;','').replace('static PermPick perRing;static bool reportRing=false;static int bestFlux=0;', '').replace('static void ringOffer(', 'static void offer(');inc=inc[:start]+ring+inc[end:]
 # Avoid starving fallback two-contact enumeration: preload 24 static fronts before the costly full pass.
 inc=inc.replace('if(!(i&15)&&cpu()>=end)break;', 'if(!(i&15)&&cpu()>=stagecut)break;').replace('int count=0;\n for(int i=0;', 'int count=0;double stagecut=end>1e30?end:cpu()+.58*max(0.,end-cpu());\n for(int i=0;')
 inc=inc.replace('lifted=%d\\n','lifted=%d rings=%d fullTried=%d partialTried=%d fullFeasible=%d partialFeasible=%d unmarkedFull=%d unmarkedPartial=%d plusFull=%d plusPartial=%d unseenAll=%.12f unseenTwo=%.12f\\n').replace('liftFree,attemptedLift);emit', 'liftFree,attemptedLift,ringCount,forcedSites,partialSites,foundTriple,foundPartial,unseenTriple,unseenPartial,positiveTriple,positivePartial,unseen,untreated);emit');return inc
