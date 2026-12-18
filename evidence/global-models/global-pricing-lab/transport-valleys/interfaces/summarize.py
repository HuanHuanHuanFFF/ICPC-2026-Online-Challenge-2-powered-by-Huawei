from spectrum import here
import json,gzip,statistics
from fractions import Fraction
med=statistics.median
for ph in('F24','early','late'):
 f=here/(ph+'-results.json.gz')
 if not f.exists():continue
 rr=[x for x in json.load(gzip.open(f))['rows']if x['N']];arr=lambda key:[key(r)for r in rr];y=lambda r,k:int(r[k]);new=lambda r:int(r['local']['new_mixed_twosteps']);tot=lambda r:int(r['local']['all_physical_twosteps_through_common']);dt=lambda r:r['longest_missing_steps_with_boundary'][0]
 print(ph,len(rr),'central any',sum(x>0 for x in arr(lambda r:y(r,'central_half_words'))),sum(x>0 for x in arr(lambda r:y(r,'central_tenth_words'))),'gapsmed,max',med(arr(dt)),max(arr(dt)),med(arr(lambda r:dt(r)/r['N'])),'rankcover,subset',med(arr(lambda r:r['shared_progress_levels']/(r['N']+1))),med(arr(lambda r:r['subset_sum_levels']/(r['N']+1))),'twosteps n/total/genuine',sum(x>0 for x in arr(tot)),sum(x>0 for x in arr(new)),sum(arr(new)),sum(arr(tot)),med(arr(lambda r:float(Fraction(new(r),max(1,tot(r)))))))
 print('spectra unusual',[(r['ref'],r['N'],r['shared_words'],r['shared_progress_levels'],dt(r),new(r),tot(r))for r in sorted(rr,key=lambda r:dt(r)/r['N'],reverse=True)[:3]])
