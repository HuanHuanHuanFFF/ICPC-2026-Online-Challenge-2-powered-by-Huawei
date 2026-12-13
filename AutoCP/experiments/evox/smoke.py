"""Run real EvoX + local official scorer on a two-node problem with scripted answers."""
from relay import BASE, BLOCKS, PairedScore, Relay, discover, split, workdir, write


# 显式标识被新策略挑中的父代，验证迁移后确实走过一次 sample()。
STRATEGY = """
from skydiscover.optimize.search.evox.database.initial_search_strategy import (
    EvolvedProgram, EvolvedProgramDatabase as Seed)

class EvolvedProgramDatabase(Seed):
    def sample(self, num_context_programs=4, **kwargs):
        parent = max(self.programs.values(), key=lambda p: p.iteration_found)
        others = [p for p in self.programs.values() if p.id != parent.id]
        return {'latest-after-switch': parent}, {'earlier': others[:num_context_programs]}
"""


def main():
    source = BASE.read_text(encoding='utf-8')
    for key in BLOCKS:
        parts = split(source, key)
        assert ''.join(parts) == source and 0 < len(parts[1]) <= 60000

    root = workdir()
    case = root / 'toy.in'
    write(case, '2 1 10\n1 0 1 1\n1 0 1 1\n0 10\n40 0\n0 0\n0 0\n0\n1 2\n1 2\n')
    parts = ('#include <cstdio>\nint main() {\n', 'puts("1 2");', '\n}\n')
    score = PairedScore(root, parts, [case], 2)
    replies = {
        '001.cpp': 'puts("2 1");',
        '002.cpp': 'std::puts("2 1");',
        '003.py': STRATEGY,
        '004.cpp': 'puts("2 2");',  # 非法排列不能成为候选。
        '005.cpp': 'std::puts("1 2");',
    }
    relay = Relay(root, 5, replies.__getitem__)
    result = discover(score, relay, 'toy', 4, 1)
    assert relay.requests == list(replies)
    assert 'latest-after-switch' in (root / '004.cpp.md').read_text(encoding='utf-8')
    assert [r['validity'] for r in score.evaluations] == [1, 1, 1, 0, 1, 1]
    assert result.initial_score == 100 and result.best_score > 100
    assert result.metrics['test_combined_score'] == result.best_score
    print('OK: four modules, real strategy switch, illegal output rejected, winner replayed.')


if __name__ == '__main__':
    main()
