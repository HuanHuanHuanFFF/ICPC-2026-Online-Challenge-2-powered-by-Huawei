"""Read-only replay. Do not run with python -O as the checks use assertions."""

from json import loads
from math import isclose
from pathlib import Path
from random import Random
from collections import Counter

import check_cut
import check_geometry
import check_words
import finite
import verify_large


def compare(saved, new):
    if isinstance(saved, dict):
        assert saved.keys() == new.keys()
        for key in saved:
            compare(saved[key], new[key])
    elif isinstance(saved, list):
        assert len(saved) == len(new)
        for pair in zip(saved, new):
            compare(*pair)
    elif isinstance(saved, float):
        assert isclose(saved, new, rel_tol=2e-13, abs_tol=1e-25), (saved, new)
    else:
        assert saved == new, (saved, new)


def read(name):
    return loads(Path(__file__).with_name(name).read_text(encoding='utf-8'))


if __name__ == '__main__':
    if not __debug__:
        raise RuntimeError('Checks require Python assertions')
    print('single', check_words.single())
    print('repeated', check_words.repeated())
    rng = Random(20261220)
    print('geometry', dict(sum((check_geometry.case(rng, i) for i in range(180)), Counter())))
    print('hard_cut', check_geometry.hard_cut())
    cut = check_cut.tests()
    compare(read('cut.json'), cut)
    print('finite_bounds', dict(rows=len(cut), partial=sum(x['partial'] for x in cut)))
    saved = read('finite.json')
    compare(saved, finite.data())
    print('finite.json', 'matched')
    print('repeated_480', dict(rows=sum(len(x['rows']) for x in saved['windows']),
                               max_conditional_points_error=max(map(verify_large.check, saved['windows']))))
