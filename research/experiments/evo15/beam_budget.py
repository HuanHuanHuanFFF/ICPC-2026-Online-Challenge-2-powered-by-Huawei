"""Produce comparable single-pass variants of V81 and V84. Only the future valuation changes."""
import sys
from pathlib import Path
sys.path.append(str(Path(__file__).resolve().parents[1]))
from cf_versions import source_name
folder=Path(sys.argv[1])
folder.mkdir()
for v in ('81','84'):
    src=(Path(__file__).resolve().parents[2]/'solvers'/source_name(v)).read_text(encoding='utf8')
    # Stop the comparison rather than hiding an unfinished beam pass.
    assert 'rep<500' in src
    src=src.replace('rep<500','rep<1')
    src=src.replace('            build(W,weight,noise,false);', '''            bool ok=build(W,weight,noise,false);
            fprintf(stderr,"%d %lld %lld %lld %lld %.3f\\n",int(ok),evaluated,kept,sets,distinct,elapsed());''')
    src=src.replace('bool build(int width', 'long long evaluated,kept,sets,distinct;\nbool build(int width')
    src=src.replace('                ll lb=s.cost+s.regret[j];','                if(!first)++evaluated;\n                ll lb=s.cost+s.regret[j];')
    src=src.replace('        swap(a,b);','''        if(!first){
            kept+=count;
            for(int i=0;i<count;i++){
                bool group=false,pair=false;
                for(int j=0;j<i;j++)if(b[i].hash==b[j].hash){
                    group=true;
                    pair|=b[i].seq[k]==b[j].seq[k];
                }
                sets+=!group;distinct+=!pair;
            }
        }
        swap(a,b);''')
    (folder/(v+'.cpp')).write_text(src,encoding='utf8',newline='\n')
