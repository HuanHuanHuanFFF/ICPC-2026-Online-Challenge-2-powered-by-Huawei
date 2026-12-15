"""Offline integration checks for the two installed KDA-HMZ runtimes (see README)."""
import argparse
import asyncio
from datetime import timedelta
import json
from pathlib import Path
import subprocess
import tempfile

from hmz.flows import Budget, OutputTokensExceeded
from hmz.runtime.flowing.fakes import FakeAgentDriver, FakeEnvDriver, run_fake

from flame_duel import duel_evaluator, loopback


ROLES = ('first_chaser', 'second_chaser')
BUILD = Path(__file__).resolve().parents[2] / 'build' / 'cf2291'


def flow(home, name):
    return str(Path.home() / home / 'flowverses' / 'official' / 'installed' / name)


def actors(reply):
    return {role: FakeAgentDriver(name=role, reply=reply) for role in ROLES}


async def ordinary(work):
    seen = []
    handoff = work / 'handoff'

    def reply(prompt, *, session, **kwargs):
        assert session.turns == 1 and session.id not in seen
        seen.append(session.id)
        with handoff.open('a') as log:
            log.write('AB'[ROLES.index(session.driver.name)])
        return 'done'

    for resume, expected in ((False, 'ABA'), (True, 'ABABAB')):
        try:
            await run_fake(flow('.hmz', 'flame_chase'), 'fixture', agents=actors(reply),
                           local=FakeEnvDriver(workdir=work), journal=work / 'journal',
                           resume=resume, budget=Budget(output_tokens=3))
        except OutputTokensExceeded:
            assert handoff.read_text() == expected
        else:
            raise AssertionError('Expected an output budget stop')
    print('flame_chase: ABA | BAB, six fresh mock sessions, budget and resume OK')


async def fixed(work):
    # Two valid constant outputs and one invalid output. No contest solver is loaded.
    a, b, invalid = [f'#include <cstdio>\nint main(){{puts("{x}");}}\n'.encode()
                     for x in ('2 1', '1 2', '2 2')]
    root = Path(tempfile.mkdtemp(prefix='flame-smoke-', dir=BUILD))
    print('Fixture reports:', root.name, flush=True)
    baseline, case = root / 'base.cpp', root / 'toy.in'
    baseline.write_bytes(b)
    case.write_text('2 1 10\n1 0 1 1\n1 0 1 1\n0 10\n40 0\n0 0\n0 0\n0\n1 2\n1 2\n')
    evaluate = duel_evaluator(baseline=baseline, scorer=BUILD / 'score.exe', cases=case,
                              reports=root / 'duels', sources=[a, b, invalid])
    (work / 'submit.sh').write_text('cp -- candidate.cpp "$1"\n')
    shared = work / '.fixed-interrupt'
    candidate = work / 'candidate.cpp'
    controller = root / 'controller'

    def request(command, success=True):
        run = subprocess.run(['python3', shared / 'submit.py', command], cwd=work,
                             capture_output=True, timeout=25, text=True)
        assert run.returncode == (0 if success else 1), (run.stdout, run.stderr)
        return json.loads(run.stdout)

    async def reply(prompt, *, session, **kwargs):
        role = ROLES.index(session.driver.name)
        assert session.turns == 1
        if 'Exploration is closed.' in prompt:
            ballot = json.loads((shared / 'review/ballot.json').read_text())
            assert role == 0 and len(ballot['candidates']) == 2
            assert all('score' not in r for r in ballot['candidates'])
            assert request('submit', False)['error']
            (shared / 'review/nomination.json').write_text('{"nominate":"1"}')
            return 'done'
        if not candidate.exists():
            assert role == 0
            candidate.write_bytes(invalid)
            assert request('validate')['valid']
            assert request('submit', False)['record']['report']['trial_failures'] == 4
            assert request('status')['accepted'] == 0
            candidate.write_bytes(a)
        elif candidate.read_bytes() == a:
            assert role == 1 and request('submit')['duplicate']
            assert request('status')['accepted'] == 0
            candidate.write_bytes(b)
        else:
            await asyncio.Event().wait()  # The exploration deadline must end this turn.
        assert request('submit')['accepted']
        await asyncio.Event().wait()  # Let the actual k=1 gate interrupt the session.

    with loopback(evaluate) as url:
        result = await run_fake(
            flow('.hmz-0.2.2', 'flame_chasoid:fixed_interrupt'), 'fixture',
            local=FakeEnvDriver(workdir=work), agents=actors(reply),
            budget=Budget(duration=timedelta(seconds=35)),
            params=dict(evaluator_url=url, run_dir=str(controller),
                        max_valid_submissions_per_session=1, active_time_limit_seconds=30,
                        review_reserve_seconds=12, review_turn_seconds=2,
                        cleanup_reserve_seconds=2, finalize_reserve_seconds=7,
                        poll_seconds=0.05, rest_seconds=0))
    turns = json.loads((controller / 'turns.json').read_text())
    ledger = [json.loads(line) for line in (controller / 'ledger.jsonl').read_text().splitlines()]
    assert [(t['actor'], t['accepted'], t['reason']) for t in turns] == [
        (0, 1, 'submission_cap'), (1, 1, 'submission_cap'), (0, 0, 'deadline')]
    assert result['status'] == 'complete' and result['accepted'] == 2
    assert result['selected_submission_id'] == '1' and len(ledger) == 3
    assert ledger[0]['score'] == ledger[2]['score'] > ledger[1]['score'] == 0
    assert ledger[0]['artifact_sha256'] == ledger[2]['artifact_sha256']
    assert not (shared / 'route.json').exists()
    print('fixed_interrupt: rejected invalid and duplicate; two k=1 handoffs, deadline, '
          'blind ballot and re-score OK')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('mode', choices=['ordinary', 'fixed'])
    args = parser.parse_args()
    if not __debug__:
        parser.error('These checks require Python assertions')
    with tempfile.TemporaryDirectory(prefix='chaser-') as scratch:
        check = ordinary if args.mode == 'ordinary' else fixed
        asyncio.run(check(Path(scratch)))
