"""Environment and security rule validation."""

import subprocess

from .config import (
    EXPECTED_VERSION,
    RULES,
    SECURITY_DIR,
    SEMGREP,
    VERSION_TIMEOUT,
    RULE_VALIDATION_TIMEOUT,
    RULE_TEST_TIMEOUT,
)


def validate_environment():
    version = subprocess.check_output(
        [str(SEMGREP), "--version"],
        text=True,
        timeout=VERSION_TIMEOUT,
    ).strip()

    if version != EXPECTED_VERSION:
        raise RuntimeError(
            f"Unexpected Semgrep version: {version}"
        )

    print(f"Semgrep version: {version}")


def validate_rules():
    for category, (config, fixture) in RULES.items():
        config_path = SECURITY_DIR / config
        fixture_path = SECURITY_DIR / fixture

        print(
            f"\nTesting {category} rules",
            flush=True,
        )

        subprocess.run(
            [
                str(SEMGREP),
                "scan",
                "--validate",
                "--config", config_path.name,
                "--metrics=off",
                "--disable-version-check",
            ],
            cwd=config_path.parent,
            check=True,
            timeout=RULE_VALIDATION_TIMEOUT,
        )

        subprocess.run(
            [
                str(SEMGREP),
                "scan",
                "--test",
                "--config", config_path.name,
                "--metrics=off",
                "--disable-version-check",
                fixture_path.name,
            ],
            cwd=config_path.parent,
            check=True,
            timeout=RULE_TEST_TIMEOUT,
        )
