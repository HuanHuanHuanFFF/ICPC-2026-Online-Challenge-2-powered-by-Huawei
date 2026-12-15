import asyncio,time,json,threading,traceback,shutil,datetime
from gate import root as r, Gate,ledger
from openai_codex import AsyncCodex
from openai_codex.generated.v2_all import GetAccountRateLimitsResponse
def serve(f,l):
    g=Gate(r,l)
    try:
        g.enter()
        while f.exists():
            g.check()
            f.with_suffix('.go').touch()
            time.sleep(.45)
    except Exception as ex:
        print(l,str(ex),flush=True)
        (f.parent/'STOP').touch()
    finally:
        f.with_suffix('.go').unlink(missing_ok=True)
        g.leave()
def broker():
    seen=set()
    while not (r/'STOP').exists():
        for l in 'ABCD':
            w=r/'work'/l
            for f in w.glob('want-*'):
                if f.name[5:].isalnum() and f not in seen:
                    seen.add(f)
                    threading.Thread(target=serve,args=(f,l)).start()
        time.sleep(.5)
    for l in 'ABCD':(r/'work'/l/'STOP').touch()
async def meter():
    file=r/'usage.jsonl'
    last=json.loads(file.read_bytes().splitlines()[-1]) if file.exists() else dict(window=1797890544,used=28,cost=0,at=time.time(),tick=-1,start=time.time())
    while not (r/'STOP').exists():
        try:
            async with asyncio.timeout(35),AsyncCodex() as api:
                x=await api._client.request('account/rateLimits/read',None,response_model=GetAccountRateLimitsResponse)
                w=x.rate_limits.primary
                assert w.window_duration_mins==10080 and w.resets_at
                u=w.used_percent
                same=abs(w.resets_at-last['window'])<120
                cost=last['cost']+(max(0,u-last['used']) if same else u+2)
                now=time.time()
                active,live=ledger()
                total=sum(active.values())
                tick=int((now-last['start'])//1800)
                end=u>=54 or cost>=39 or min(shutil.disk_usage(d).free for d in ['D:/','E:/'])<2**30 or min(active.values())>=9000
                q=dict(at=now,local=datetime.datetime.now().isoformat(timespec='seconds'),start=last['start'],tick=tick,window=w.resets_at,used=max(u,last['used']) if same else u,cost=cost,run=not end,active={k:round(v,2) for k,v in active.items()},live=live)
                if tick>last['tick']:
                    q['half_hour']=tick
                    if tick and tick%2==0 and total:q['forecast_cost']=round(cost*54000/total,2)
                    print(q,flush=True)
                (r/'tmp.q').write_text(json.dumps(q))
                (r/'tmp.q').replace(r/'quota.json')
                with file.open('a') as f:print(json.dumps(q),file=f)
                last=q
                if end:(r/'STOP').touch();break
        except Exception as ex:
            print(type(ex).__name__,str(ex)[:180],flush=True)
            if time.time()-last['at']>145:(r/'STOP').touch();break
        for _ in range(45):
            if (r/'STOP').exists() or int((time.time()-last['start'])//1800)>last['tick']:break
            await asyncio.sleep(1)
threading.Thread(target=broker).start()
asyncio.run(meter())
