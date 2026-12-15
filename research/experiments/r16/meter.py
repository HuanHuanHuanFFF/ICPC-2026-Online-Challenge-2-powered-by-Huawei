"""Read the authenticated weekly meter, publish a short lease for the six research controllers."""
import asyncio, json, time, sys, datetime, shutil
from pathlib import Path
from openai_codex import AsyncCodex
from openai_codex.generated.v2_all import GetAccountRateLimitsResponse
root=Path('build/cf2291/r16').resolve()
deadline=1797301248
async def check():
    async with asyncio.timeout(40),AsyncCodex() as api:
        x=await api._client.request('account/rateLimits/read',None,response_model=GetAccountRateLimitsResponse)
        w=x.rate_limits.primary
        if not w or w.window_duration_mins!=10080 or w.resets_at!=1797852319: raise ValueError('weekly')
        return w.used_percent
async def loop():
    tick=-1
    while True:
        now=time.time()
        end=now>=deadline or (root/'STOP').exists()
        try:
            used=await check()
            data=dict(at=round(now),used=used,remaining=100-used,weekly=True,local=datetime.datetime.now().isoformat(timespec='seconds'))
            if used>=54 or min(shutil.disk_usage(d).free for d in ['D:\\','E:\\'])<2**30: end=True
            data['run']=not end
            slot=int((now-deadline+21600)//1800)
            if slot>tick:
                tick=slot
                data['half_hour']=slot
                if slot and slot%2==0: data['forecast_end_remaining']=round(84-(used-16)*21600/(now+21600-deadline),2)
            (root/'q.tmp').write_text(json.dumps(data))
            (root/'q.tmp').replace(root/'quota.json')
            with (root/'usage.jsonl').open('a') as out:print(json.dumps(data),file=out)
        except Exception as e:
            print(datetime.datetime.now(),type(e).__name__,str(e)[:100],flush=True)
        if end:
            (root/'STOP').touch()
            return
        await asyncio.sleep(max(1,min(85,deadline-time.time(),1800-(time.time()-deadline)%1800)))
asyncio.run(loop())
