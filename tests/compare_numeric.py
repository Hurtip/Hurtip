import math
import sys


def compare(actual, expected):
    actual_lines = actual.splitlines()
    expected_lines = expected.splitlines()

    if len(actual_lines) != len(expected_lines):
        print("Output line count mismatch.")
        return False

    for index, (a, e) in enumerate(
        zip(actual_lines, expected_lines), start=1
    ):
        if a == e:
            continue

        try:
            matches = math.isclose(
                float(a),
                float(e),
                rel_tol=1e-12,
                abs_tol=1e-12,
            )
        except ValueError:
            matches = False

        if not matches:
            print(f"Mismatch at line {index}:")
            print(f"Expected: {e}")
            print(f"Actual:   {a}")
            return False

    return True


if __name__ == "__main__":
    sys.exit(0 if compare(sys.argv[1], sys.argv[2]) else 1)