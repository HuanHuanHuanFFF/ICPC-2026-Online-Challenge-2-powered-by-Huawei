"""Identical seed-only test instrumentation for all compared whole-program arms."""
from pathlib import Path
import hashlib,json
P=Path('release_prep/h10-holdout-sources');P.mkdir(exist_ok=True)
sources={'Flex':'CycleWeirFlex','Companion':'CompanionIncubate','Corridor':'CorridorWeave','Taxed':'TaxedFrontier'}
data={}
for kind,stem in sources.items():
    f=Path(f'src/{stem}-live.cpp');txt=f.read_text()
    at='int main(){read();'
    # All live variants use the same entry point.
    assert txt.count(at)==1,(kind,txt.count(at))
    s=txt.replace(at,'int main(){const char* inputSeed=getenv("H10_SEED"); if(inputSeed)seed=strtoull(inputSeed,nullptr,10); read();')
    g=P/(kind+'.cpp');g.write_text(s)
    data[kind]=dict(parent=str(f),source_sha256=hashlib.sha256(f.read_bytes()).hexdigest(),
                   test_source_sha256=hashlib.sha256(g.read_bytes()).hexdigest())
(P/'provenance.json').write_text(json.dumps(data,indent=2)+'\n')
