"""Checks for native/paired endpoint diagnostics, without model calls."""
import math
from pathlib import Path
from tempfile import TemporaryDirectory
import unittest
from endpoints15 import movement, compare, summary


class Accounting(unittest.TestCase):
    def test_movement(self):
        self.assertEqual(movement([1], [1]), (0, 0, 0))
        self.assertEqual(movement([1, 2, 3], [1, 2, 3]), (0, 0, 0))
        self.assertEqual(movement([1, 2, 3], [3, 2, 1]), (1, 1, 1))
        self.assertEqual(movement([1, 2, 3], [2, 1, 3]), (1, 1/3, .5))

    def test_accounting_and_failures(self):
        with TemporaryDirectory() as tmp:
            case = Path(tmp) / "two.in"
            case.write_text("2 1 10\n1 1 1 1\n1 0 2 1\n0 10\n40 0\n0 .1\n.2 0\n0\n1 2\n1 2\n")
            a = 100 * 12 / 102 * math.exp(-.6 - .0002)
            b = 100 * 42 / 102 * math.exp(-.4 - .0004)
            row = compare(case, ("valid", a, [1, 2]), ("valid", b, [2, 1]))
            self.assertAlmostEqual(row['delta'], b-a)
            self.assertAlmostEqual(row['quality']+row['cost']+row['risk'], b-a)
            self.assertGreater(row['cost'], 0)
            self.assertLess(row['risk'], 0)
            same = compare(case, ("valid", a, [1, 2]), ("valid", a, [1, 2]))
            self.assertEqual(same['quality'], 0)
            failed = compare(case, ("valid", a, [1, 2]), ("invalid", 0, []))
            self.assertEqual(failed['delta'], -a)
            self.assertIsNone(failed['quality'])
            failed['case'] = 'failed'
            stats = summary([row, same, failed])
            self.assertEqual((stats['wins'],stats['ties'],stats['losses']), (1,0,1))
            self.assertAlmostEqual(stats['without_best'], -a)
            self.assertAlmostEqual(stats['total'], (b-a)/2 - a)
            with self.assertRaises(ValueError):
                compare(case, ("valid", a, [1, 2]), ("valid", b, [1, 2]))


if __name__ == '__main__':
    unittest.main()
