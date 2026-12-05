"""Entry point for the Hurtip security scanner."""

import sys
import tempfile

from pathlib import Path

from .environment import (
    validate_environment,
    validate_rules,
)

from .repository import snapshot
from .engine import scan_category
from .report import generate_report


def main():
    repository = Path(
        sys.argv[1] if len(sys.argv) > 1 else "."
    ).resolve()

    validate_environment()
    validate_rules()

    findings = []

    with tempfile.TemporaryDirectory(
        prefix="hurtip-audit-"
    ) as temporary:

        directory = Path(temporary)

        # Do not inherit untrusted ignore rules.
        (directory / ".semgrepignore").write_text(
            "# Trusted audit snapshot\n"
        )

        targets = snapshot(
            repository,
            directory,
        )

        for category, files in targets.items():
            findings.extend(
                scan_category(
                    directory,
                    category,
                    files,
                )
            )

    return generate_report(findings)


if __name__ == "__main__":
    try:
        sys.exit(main())

    except Exception as error:
        print(
            f"AUDIT FAILURE: {error}",
            file=sys.stderr,
        )

        sys.exit(2)
