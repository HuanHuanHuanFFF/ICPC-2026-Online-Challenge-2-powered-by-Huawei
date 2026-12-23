"""Run with python3 tools/test-search.py after rebuilding the catalog."""
import runpy
from pathlib import Path

api = runpy.run_path(str(Path(__file__).with_name('find-research.py')))
queries = {
    'poset-facet-gap|facet-bounds': [
        'Bhandari Theorem 10 counterexample', '10.1007/s00026-025-00776-9',
        'Gap Between the Number of Facets of the Two Poset Polytopes',
        'arXiv:2405.17646', 'facet gap', '定理 10 反例', '极大反链',
        'maximal antichain', 'order polytope chain polytope', 'poset polytopes counterexample',
        'Theorem 10','Bhandari','论文错误', 'facet bounds', '偏序 反例'],
    'analog-category': ['acat(C120)', 'cyclic group analog category', 'Knudsen Weinberger'],
    'local-projections|local-marginals': ['63 64 65 125', '局部投影 同步障碍'],
    'projection-width|synchronized-moves': ['projection width Hamming', '同步步幅 锐界'],
    'monotone-calibration': ['monotone calibration', '单调校准 排名反转'],
    'rounding-cell': ['binary64 rounding collision', '浮点数 舍入碰撞'],
    'supported-points': ['weighted sum Pareto', '正线性标量化'],
    'lifting-invariant-planes': ['2-adic invariant planes'],
    'ablation-baseline': ['baseline drift'],
    'formal/README': ['Lean 4 mathlib'],
}
failures = []
for paths,group in queries.items():
    for q in group:
        top = [r['path'] for r in api['search'](q)[:3]]
        if not any(k in path for k in paths.split('|') for path in top):
            failures.append((q, top))
assert not failures, failures
assert not api['search']('10.1007/s00026-025-00776-0')
assert any('10.1007/s00026-025-00776-9' in r['primary_evidence']
           for r in api['search']('Bhandari'))
print(sum(map(len, queries.values())), 'positive queries in top 3, DOI negative control and evidence link passed')
