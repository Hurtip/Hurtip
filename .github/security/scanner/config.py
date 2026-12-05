"""Central configuration for the Hurtip security scanner."""

import sys

from pathlib import Path


SECURITY_DIR = Path(__file__).resolve().parent.parent
RULES_DIR = SECURITY_DIR / "rules"
DEPENDENCIES_DIR = SECURITY_DIR / "dependencies"

EXPECTED_VERSION = "1.188.0"

SEMGREP = Path(sys.executable).parent / "semgrep"

RULES = {
    "cpp": (
        "rules/cpp/rules.yml",
        "rules/cpp/rules.cpp",
    ),
    "python": (
        "rules/python/rules.yml",
        "rules/python/rules.py",
    ),
    "cmake": (
        "rules/cmake/rules.yml",
        "rules/cmake/rules.cmake",
    ),
    "actions": (
        "rules/actions/rules.yml",
        "rules/actions/rules.yaml",
    ),
}

CPP_EXTENSIONS = {
    ".c",
    ".cc",
    ".cpp",
    ".cxx",
    ".h",
    ".hh",
    ".hpp",
    ".hxx",
}

FIXTURES = {
    f".github/security/{fixture}"
    for _, fixture in RULES.values()
}


# Process execution limits (seconds).
VERSION_TIMEOUT = 15
GIT_TIMEOUT = 30
RULE_VALIDATION_TIMEOUT = 60
RULE_TEST_TIMEOUT = 60
SCAN_TIMEOUT = 120


# Snapshot resource limits.
MAX_FILE_BYTES = 5 * 1024 * 1024
MAX_SNAPSHOT_BYTES = 100 * 1024 * 1024
MAX_SCANNABLE_FILES = 5000


# Semgrep execution resource limits.
SEMGREP_JOBS = 2
SEMGREP_MAX_MEMORY_MIB = 1024
SEMGREP_RULE_TIMEOUT = 10
SEMGREP_TIMEOUT_THRESHOLD = 1

# Repository resource limits.
MAX_TRACKED_FILES = 10000
