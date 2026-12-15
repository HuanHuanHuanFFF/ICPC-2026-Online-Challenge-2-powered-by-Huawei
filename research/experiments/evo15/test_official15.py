"""Offline tests for CF feedback and exact candidate matching."""
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest, json
from official15 import read_receipt, merge


class ReceiptTests(unittest.TestCase):
    def test_higher_official_score_beats_a_higher_local_result(self):
        import sys
        from concurrent.futures import ThreadPoolExecutor
        import time
        sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'evox'))
        from native import evolve
        from skydiscover.optimize.llm.base import LLMResponse
        from test_native import TOY

        class Provider:
            count=0
            async def generate(self, system_message, messages, **kw):
                if messages[0]['content']=='ping':
                    return LLMResponse(text='PONG')
                if 'TWO separate' in system_message:
                    return LLMResponse(text='### EXPLORATION\nExplore.\n### EXPLOITATION\nRefine.')
                self.count+=1
                answer='2 1' if self.count==1 else '1 2'
                code='#include <cstdio>\nint main(){puts("'+answer+'");}'
                return LLMResponse(text='```cpp\n'+code+'\n```')

        with TemporaryDirectory() as tmp, ThreadPoolExecutor(1) as pool:
            root=Path(tmp)/'test'
            case=Path(tmp)/'toy.in'
            case.write_text(TOY)
            from threading import Event
            done=Event()
            def respond():
                seen=set()
                end=time.monotonic()+60
                while not done.is_set() and time.monotonic()<end:
                    pending=root/'awaiting.json'
                    try:
                        task=json.loads(pending.read_bytes())
                    except (FileNotFoundError,json.JSONDecodeError):
                        time.sleep(.1)
                        continue
                    sha=task['sha256']
                    if sha in seen:
                        time.sleep(.1)
                        continue
                    seen.add(sha)
                    dest=root/'receipts'/(sha+'.json')
                    row=dict(sha256=sha,contest=2291,problem='A',account='HuanF',
                             submission=len(seen),verdict='PARTIAL',official=11*len(seen))
                    part=dest.with_suffix('.part')
                    part.write_text(json.dumps(row))
                    part.rename(dest)
                if not done.is_set():
                    (root/'receipts'/'STOP').touch()
                return seen
            responder=pool.submit(respond)
            try:
                result=evolve(root,[case],'Order two tasks.',Provider(),
                              iterations=2,switch=10,cf_feedback=True)
            finally:
                done.set()
            seen=responder.result()
            self.assertEqual(result.metrics['combined_score'],22)
            self.assertLess(result.metrics['full'],10)
            self.assertEqual(len(seen),2)
            self.assertEqual(len((root/'official.jsonl').read_text().splitlines()),3)

    def test_native_official_mode_is_opt_in(self):
        import sys
        sys.path.insert(0, str(Path(__file__).resolve().parents[1]/'evox'))
        from native import parse_args
        self.assertFalse(parse_args(['--probe']).cf_feedback)
        self.assertTrue(parse_args(['--run','--cf-feedback']).cf_feedback)
        for profile in ['fast','light']:
            args=parse_args(['--run','--cf-feedback','--profile',profile])
            self.assertEqual(args.profile,profile)

    def test_not_a_local_fallback(self):
        with TemporaryDirectory() as tmp:
            folder=Path(tmp)
            with self.assertRaises(FileNotFoundError):
                read_receipt(folder/'missing.json','a'*64)
            f=folder/'receipt.json'
            base=dict(sha256='a'*64,contest=2291,problem='A',account='HuanF',
                      submission=402162257,verdict='PARTIAL',official=889.107)
            for key,value in (('sha256','b'*64),('contest',1),('problem','B'),
                              ('account','other'),('verdict','TESTING'),('official',-1)):
                f.write_text(json.dumps(base|{key:value}))
                with self.assertRaises(ValueError):
                    read_receipt(f,base['sha256'])
            f.write_text(json.dumps(base))
            receipt=read_receipt(f,'a'*64)
            local=dict(full=435.278,validity=1,combined_score=435.278,failures=0)
            ranked=merge(local,receipt)
            self.assertEqual(ranked['combined_score'],889.107)
            self.assertEqual(local['combined_score'],435.278)
            self.assertEqual(ranked['full'],435.278)
            self.assertEqual(merge(local|{'validity':0,'combined_score':0},None)['combined_score'],0)


if __name__=='__main__':
    unittest.main()
