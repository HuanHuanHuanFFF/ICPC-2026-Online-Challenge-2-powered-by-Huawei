"""Out-of-sample interaction and transfer checks for the V18 + V19 union.
Assign strata before evaluating any solution. Cases come from three generators.
The migration set compares with V19 (no V18 branches); the interaction set
compares directly with V17 on both single-policy and mixed-policy problems."""
from probe import root
from forest import gen
from cases import generate
from landscape import write
import sys,json

sets={
    'migration':[
        (gen,['fir','cedar','willow','oak','spruce','pine']),
        (generate,['chainmix','interlace','wide','nodag']),
        (write,['runway','braid60','density','braid6'])],
    'interaction':[
        (gen,['ash','larch','elm','beech']),
        (generate,['gates','scatter','cloud','corridor']),
        (write,['scattercost','saddle','braid24','runway'])],
}
if __name__=='__main__':
    label,mode,seed=sys.argv[1:]
    bank=root/label
    bank.mkdir()
    records=[]
    for method,tags in sets[mode]:
        for tag in tags:
            records.append(method(tag,int(seed)+len(records),bank) if method!=gen
                           else gen(bank,tag,int(seed)+len(records)))
    (bank/'bank.json').write_text(json.dumps(records,indent=2))
    print(label,mode,len(records))
