"""Cross-check weekly readbacks during the observed window mismatch. No charge, reset, or login operations."""
import asyncio,json,time,datetime
from pathlib import Path
from openai_codex import AsyncCodex
from openai_codex.generated.v2_all import GetAccountRateLimitsResponse
root=Path('build/cf2291/r16')
end=1797301248
async def main():
    while time.time()<end and not (root/'STOP').exists() and not (root/'STOP-window').exists():
        try:
            async with asyncio.timeout(38),AsyncCodex() as c:
                res=await c._client.request('account/rateLimits/read',None,response_model=GetAccountRateLimitsResponse)
                w=res.rate_limits.primary
            assert w and w.window_duration_mins==10080
            now=time.time()
            if w.resets_at not in (1797852319,1797890544):raise RuntimeError(('different week',w.resets_at,w.used_percent))
            prev=[json.loads(x) for x in (root/'usage.jsonl').read_text().splitlines() if x.strip()]
            # Keep both observed windows' peaks. If the old window resumes, do not erase any other usage.
            extra=max([0]+[x.get('observed',0) for x in prev if x.get('window')==1797890544])
            prior=max([22]+[x.get('observed',x['used']) for x in prev if x.get('window',1797852319)==1797852319])
            if w.resets_at==1797852319:prior=max(prior,w.used_percent)
            else:extra=max(extra,w.used_percent)
            used=max(prior+extra,24+extra)
            row=dict(at=round(now),window=w.resets_at,observed=w.used_percent,prior_peak=prior,alternate_peak=extra,reserveAdjustment=used-w.used_percent,used=used,remaining=100-used,weekly=True,local=datetime.datetime.now().isoformat(timespec='seconds'),run=used<54 and now<end)
            if not row['run']:(root/'STOP').touch()
            (root/'qalt.tmp').write_text(json.dumps(row))
            (root/'qalt.tmp').replace(root/'quota.json')
            with (root/'usage.jsonl').open('a') as f:print(json.dumps(row),file=f)
            print(row['local'],w.resets_at,w.used_percent,used,flush=True)
        except Exception as exc:print(type(exc).__name__,str(exc)[:105],flush=True)
        await asyncio.sleep(max(2,min(end-time.time(),65,1800-(time.time()-end)%1800)))
asyncio.run(main())
