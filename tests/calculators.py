"""Integration checks against the compiled calculators. Run with make check."""

import subprocess
import sys
import unittest
from pathlib import Path

BIN = Path(sys.argv.pop(1) if len(sys.argv) > 1 else "build/bin").resolve()
PROJECT = "central-projection-calculator"
MATRIX = "central-projection-matrix-calculator"
INVERSE = "inverse-matrix-calculator"
MULTIPLY = "quaternion-multiplication"
# Project from (0,0,1) onto z = 0.
SETUP = "0 0 1 1  0 0 1 0 "


class Calculators(unittest.TestCase):
    def execute(self, name, data="", args=(), invalid=False):
        result = subprocess.run(
            [BIN / name, *args], input=data, text=True, capture_output=True, timeout=5
        )
        self.assertEqual(result.returncode, 1 if invalid else 0, (name, data, result))
        if invalid:
            self.assertTrue(result.stderr.strip(), (name, data))
        return result.stdout

    def rows(self, name, data):
        lines = self.execute(name, data).splitlines()
        return [
            [float(x) for x in line.strip("[] ").replace(",", " ").split()]
            for line in lines if line.startswith("[")
        ]

    def test_projection_matrix(self):
        self.assertEqual(self.rows(MATRIX, SETUP), [
            [1, 0, 0, 0], [0, 1, 0, 0], [0, 0, 0, 0], [0, 0, -1, 1]
        ])

    def test_finite_and_infinite_points(self):
        self.assertEqual(self.rows(PROJECT, SETUP + "2 4 -1 1"), [[2, 4, 0, 2]])
        self.assertEqual(self.rows(PROJECT, SETUP + "2 4 1 1"), [[2, 4, 0, 0]])
        self.assertEqual(self.rows(PROJECT, SETUP + "2 4 0 1"), [[2, 4, 0, 1]])

    def test_undefined_projection(self):
        for data in (SETUP + "0 0 2 2", SETUP + "0 0 0 0", "1 1e-12 0 1 1 1 0 0 1 1e-12 0 1"):
            self.execute(PROJECT, data, invalid=True)
        for tool in (PROJECT, MATRIX):
            for data in ("0 0 0 1 0 0 1 0", "0 0 0 0 0 0 1 0", "1 0 0 1 0 0 0 0"):
                self.execute(tool, data, invalid=True)

    def test_inverse_with_pivot_and_rescaling(self):
        self.assertEqual(self.rows(INVERSE, "2 0 2 1 3"), [[-1.5, 1], [0.5, 0]])
        self.assertEqual(self.rows(INVERSE, "2 1e-12 0 0 1e12"), [[1e12, 0], [0, 1e-12]])

    def test_inverse_does_not_silently_drop_nonzero_entries(self):
        # The true off-diagonal entry is -1e-3000. Row normalization in
        # the upper case and elimination in the lower case need 1e-6000.
        for data in ("2 1e3000 1e-3000 0 1e-3000", "2 1e3000 0 1e-3000 1e-3000"):
            output = self.execute(INVERSE, data, invalid=True)
            self.assertNotIn("Inverse Matrix", output)
        self.assertEqual(self.rows(INVERSE, "2 1e100 1e-100 0 1e-100"),
                         [[1e-100, -1e-100], [0, 1e100]])
        self.assertEqual(self.rows(INVERSE, "2 1e100 0 1e-100 1e-100"),
                         [[1e-100, 0], [-1e-100, 1e100]])

    def test_bad_dimensions_and_singular_matrices(self):
        for data in ("0", "-1", "1.5", "1025", "2 1 2 2 4", "1 0"):
            self.execute(INVERSE, data, invalid=True)

    def test_incomplete_or_malformed_input(self):
        for tool, prefix in ((PROJECT, SETUP + "1 2 3 "), (MATRIX, "1 2 3 1 0 0 1 "), (INVERSE, "1 ")):
            for bad in ("", "4x", "nan", "inf"):
                self.execute(tool, prefix + bad, invalid=True)

    def test_hamilton_product(self):
        self.assertIn("q1 * q2 = -60 + 12i + 30j + 24k", self.execute(MULTIPLY))
        i = ["0", "1", "0", "0"]
        j = ["0", "0", "1", "0"]
        self.assertIn("q1 * q2 = 0 + 0i + 0j + 1k", self.execute(MULTIPLY, args=i + j))
        self.assertIn("q1 * q2 = 0 + 0i + 0j - 1k", self.execute(MULTIPLY, args=j + i))

    def test_projection_underflow_does_not_invent_a_point_at_infinity(self):
        # The input lies on z=0 with nonzero t. Its projection must stay finite.
        # If t shrinks to zero when multiplied, require a rescale instead.
        self.execute(PROJECT, "0 0 1e-3000 1e-3000  0 0 1 0  1 0 0 1e-3000", invalid=True)
        self.execute(MATRIX, "1e-3000 0 1 1  0 1e-3000 1 0", invalid=True)

    def test_bad_quaternion(self):
        for args in (["1"], ["0"] * 7 + ["1x"], ["1e308"] * 8):
            self.execute(MULTIPLY, args=args, invalid=True)

    def test_underflow_is_not_an_exact_zero(self):
        self.execute(PROJECT, SETUP + "2 4 1e-99999 1", invalid=True)
        self.assertEqual(self.rows(PROJECT, SETUP + "2 4 0e-9 1"), [[2, 4, 0, 1]])
        scalar = ["1e-200", "0", "0", "0"]
        self.execute(MULTIPLY, args=scalar + scalar, invalid=True)
        self.execute(MULTIPLY, args=scalar + ["1e-400", "0", "0", "0"], invalid=True)
        self.assertIn("q1 * q2 = 0 + 0i + 0j + 0k",
                      self.execute(MULTIPLY, args=scalar + ["0"] * 4))


if __name__ == "__main__":
    unittest.main()
