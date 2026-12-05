"""Static analysis engine and coverage verification."""

import json
import subprocess
import sys

from .config import (
    RULES,
    SECURITY_DIR,
    SEMGREP,
    SCAN_TIMEOUT,
    MAX_FILE_BYTES,
    SEMGREP_JOBS,
    SEMGREP_MAX_MEMORY_MIB,
    SEMGREP_RULE_TIMEOUT,
    SEMGREP_TIMEOUT_THRESHOLD,
)


def scan_category(directory, category, files):
    if not files:
        return []

    config = SECURITY_DIR / RULES[category][0]

    command = [
        str(SEMGREP),
        "scan",
        "--config", str(config),
        "--metrics=off",
        "--disable-version-check",
        "--disable-nosem",
        "--no-rewrite-rule-ids",
        "--no-git-ignore",
        f"--max-target-bytes={MAX_FILE_BYTES}",
        f"--jobs={SEMGREP_JOBS}",
        f"--max-memory={SEMGREP_MAX_MEMORY_MIB}",
        f"--timeout={SEMGREP_RULE_TIMEOUT}",
        f"--timeout-threshold={SEMGREP_TIMEOUT_THRESHOLD}",
        "--strict",
        "--json",
        "--",
        *files,
    ]

    result = subprocess.run(
        command,
        cwd=directory,
        capture_output=True,
        timeout=SCAN_TIMEOUT,
        text=True,
    )

    if result.returncode != 0:
        print(
            result.stderr,
            file=sys.stderr,
        )

        raise RuntimeError(
            f"Scanner failed for {category}: "
            f"exit {result.returncode}"
        )

    report = json.loads(result.stdout)

    if report.get("errors"):
        raise RuntimeError(
            f"Analysis errors in {category}: "
            f"{report['errors']}"
        )

    if report.get("skipped_rules"):
        raise RuntimeError(
            f"Rules skipped in {category}"
        )

    scanned = set(
        report["paths"]["scanned"]
    )

    expected = set(files)

    missing = expected - scanned
    unexpected = scanned - expected

    if missing or unexpected:
        raise RuntimeError(
            f"Coverage mismatch in {category}: "
            f"missing={sorted(missing)!r}, "
            f"unexpected={sorted(unexpected)!r}"
        )

    print(
        f"Coverage verified: "
        f"{category} ({len(scanned)} files)"
    )

    return report["results"]
