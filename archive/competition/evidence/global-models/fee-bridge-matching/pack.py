from pathlib import Path
import gzip,json,sys
root=Path(sys.argv[1]);out=Path(sys.argv[2]);res={}
rows=[json.loads(f.read_text()) for f in sorted(root.rglob('*.json')) if f.name.startswith('dev-')]
if not rows:raise Exception('no rows to pack')
rows.sort(key=lambda x:(x['case'],x['equal_word_width'],x['grid_phase']))
raw=''.join(json.dumps(r,sort_keys=True,separators=(',',':'))+'\n' for r in rows).encode();out.write_bytes(gzip.compress(raw,compresslevel=9,mtime=0))
for tag,ls in [('all',rows),('positive',[a for a in rows if a['modes']['all']['gain']>0])]:
 res[tag]={'rows':len(ls),**{k:sum(x[k] for x in ls) for k in ('disjoint_pairs_in_pool','contact_generated_unique','no_contact_not_cert_pruned','pool','positive_singles')},
            **{k:sum(x['modes']['all'][k] for x in ls) for k in ('proposed','geom','paid','D_unlocked','positive_tangent_after_feasibility','positive_proposals')}}
print(json.dumps(res,sort_keys=True))
