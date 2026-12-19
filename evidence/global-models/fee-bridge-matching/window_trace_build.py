from pathlib import Path
import hashlib,json,sys
s=Path(sys.argv[1]).read_bytes();assert hashlib.sha256(s).hexdigest()=='4369083e601347c580df73e42ed4941310d8cb178702ff9295328e2a0ad72d63';src=s.decode()
K=[100000,101000,105000,125000,150000,200000,500000];a='static bool pcReplayActive=false;';assert src.count(a)==1;src=src.replace(a,'static void cfWindowObserve(long long);'+a);b='if(pcReplayActive&&aC>=pcReplayLimit)return;++aC;';assert src.count(b)==2;src=src.replace(b,'if(pcReplayActive&&aC>=pcReplayLimit)return;if(pcReplayActive&&('+'||'.join('aC=='+str(x)+'LL'for x in K)+'))cfWindowObserve(aC);++aC;')
a='int main(int argc,char**argv){';assert src.count(a)==1;src=src.replace(a,'static void cfWindowObserve(long long t){static long long seen=-1;if(seen==t)return;seen=t;char a[64],b[64];snprintf(a,sizeof(a),"k%llda",t);snprintf(b,sizeof(b),"k%llds",t);contact::dump(a,ah);contact::dump(b,bq::dz(ah));}\n'+a)
Path(sys.argv[2]).write_text(src);print(json.dumps(dict(source_sha256=hashlib.sha256(s).hexdigest(),instrumentation_sha256=hashlib.sha256(src.encode()).hexdigest(),observations=K)))
