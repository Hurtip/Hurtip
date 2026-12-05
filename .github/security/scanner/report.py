"""Security findings and audit reporting."""

from collections import Counter


def generate_report(findings):
    counts = Counter()

    print("\n===== SECURITY FINDINGS =====")

    for finding in findings:
        severity = finding["extra"]["severity"]

        if severity not in {"ERROR", "WARNING", "INFO"}:
            raise RuntimeError(
                f"Unknown finding severity: {severity!r}"
            )

        counts[severity] += 1

        print(
            f"[{severity}] "
            f"{finding['check_id']} "
            f"{finding['path']!r}:"
            f"{finding['start']['line']}"
        )

    print("\n===== AUDIT SUMMARY =====")

    print(f"ERROR: {counts['ERROR']}")
    print(f"WARNING: {counts['WARNING']}")
    print(f"INFO: {counts['INFO']}")

    if counts["ERROR"]:
        print(
            "AUDIT FAILED: blocking findings detected."
        )

        return 1

    print("AUDIT PASSED: no ERROR findings.")

    return 0
