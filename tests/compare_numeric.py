import math
import sys


def compare_values(actual, expected):
    try:
        actual_value = float(actual)
        expected_value = float(expected)
    except ValueError:
        return actual == expected

    # NaN representations may differ across platforms.
    if math.isnan(actual_value) or math.isnan(expected_value):
        return math.isnan(actual_value) and math.isnan(expected_value)

    # Infinity must preserve its sign.
    if math.isinf(actual_value) or math.isinf(expected_value):
        return actual_value == expected_value

    # Zero must not be considered equal to a nonzero value.
    # Preserve the distinction between positive and negative zero.
    if actual_value == 0.0 or expected_value == 0.0:
        return (
            actual_value == expected_value
            and math.copysign(1.0, actual_value)
            == math.copysign(1.0, expected_value)
        )

    # Relative tolerance preserves comparisons across magnitudes,
    # including very small and subnormal values.
    return math.isclose(
        actual_value,
        expected_value,
        rel_tol=1e-12,
        abs_tol=0.0,
    )


def compare(actual, expected):
    actual_lines = actual.splitlines()
    expected_lines = expected.splitlines()

    if len(actual_lines) != len(expected_lines):
        print("Output line count mismatch.")
        return False

    for index, (a, e) in enumerate(
        zip(actual_lines, expected_lines), start=1
    ):
        if not compare_values(a, e):
            print(f"Mismatch at line {index}:")
            print(f"Expected: {e}")
            print(f"Actual:   {a}")
            return False

    return True


if __name__ == "__main__":
    sys.exit(0 if compare(sys.argv[1], sys.argv[2]) else 1)
