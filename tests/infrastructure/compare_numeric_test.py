import sys
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1]))

from compare_numeric import compare_values


class NumericComparatorTest(unittest.TestCase):
    def test_nan(self):
        self.assertTrue(compare_values("nan", "-nan"))
        self.assertFalse(compare_values("nan", "0"))

    def test_infinity(self):
        self.assertTrue(compare_values("inf", "inf"))
        self.assertFalse(compare_values("inf", "-inf"))

    def test_signed_zero(self):
        self.assertFalse(compare_values("0", "-0"))
        self.assertTrue(compare_values("0", "0"))

    def test_zero_and_nonzero(self):
        self.assertFalse(compare_values("0", "1e-308"))
        self.assertFalse(compare_values("0", "5e-200"))
        self.assertFalse(
            compare_values("0", "4.9406564584124654e-324")
        )
        self.assertFalse(compare_values("1e-15", "0"))

    def test_small_values(self):
        self.assertFalse(compare_values("-1e-100", "1e-100"))
        self.assertFalse(compare_values("1e-308", "2e-308"))

    def test_relative_tolerance(self):
        self.assertTrue(
            compare_values("3.0000000000000004", "3")
        )
        self.assertTrue(
            compare_values("9.9999999999999991e-309", "1e-308")
        )
        self.assertTrue(
            compare_values("4.9999999999999999e-200", "5e-200")
        )

    def test_text(self):
        self.assertTrue(compare_values("hello", "hello"))
        self.assertFalse(compare_values("hello", "world"))


if __name__ == "__main__":
    unittest.main(verbosity=2)
