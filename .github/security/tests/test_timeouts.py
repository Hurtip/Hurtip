"""Regression tests for process execution limits."""

import subprocess
import unittest

from pathlib import Path
from unittest.mock import patch

from scanner import engine
from scanner import environment
from scanner import repository
from scanner import __main__ as entrypoint

from scanner.config import (
    VERSION_TIMEOUT,
    GIT_TIMEOUT,
    RULE_VALIDATION_TIMEOUT,
    RULE_TEST_TIMEOUT,
    SCAN_TIMEOUT,
)


class TimeoutTests(unittest.TestCase):

    def test_version_timeout(self):
        with patch.object(
            environment.subprocess,
            "check_output",
            side_effect=subprocess.TimeoutExpired(
                "semgrep", VERSION_TIMEOUT
            ),
        ) as process:

            with self.assertRaises(subprocess.TimeoutExpired):
                environment.validate_environment()

            self.assertEqual(
                process.call_args.kwargs["timeout"],
                VERSION_TIMEOUT,
            )

    def test_git_timeout(self):
        with patch.object(
            repository.subprocess,
            "check_output",
            side_effect=subprocess.TimeoutExpired(
                "git", GIT_TIMEOUT
            ),
        ) as process:

            with self.assertRaises(subprocess.TimeoutExpired):
                repository.git(Path("."), "ls-files")

            self.assertEqual(
                process.call_args.kwargs["timeout"],
                GIT_TIMEOUT,
            )

    def test_rule_validation_timeout(self):
        with patch.object(
            environment.subprocess,
            "run",
            side_effect=subprocess.TimeoutExpired(
                "semgrep", RULE_VALIDATION_TIMEOUT
            ),
        ) as process:

            with self.assertRaises(subprocess.TimeoutExpired):
                environment.validate_rules()

            self.assertEqual(
                process.call_args.kwargs["timeout"],
                RULE_VALIDATION_TIMEOUT,
            )

    def test_rule_test_timeout(self):
        with patch.object(
            environment.subprocess,
            "run",
            side_effect=[
                subprocess.CompletedProcess([], 0),
                subprocess.TimeoutExpired(
                    "semgrep", RULE_TEST_TIMEOUT
                ),
            ],
        ) as process:

            with self.assertRaises(subprocess.TimeoutExpired):
                environment.validate_rules()

            self.assertEqual(process.call_count, 2)

            self.assertEqual(
                process.call_args.kwargs["timeout"],
                RULE_TEST_TIMEOUT,
            )

    def test_scan_timeout(self):
        with patch.object(
            engine.subprocess,
            "run",
            side_effect=subprocess.TimeoutExpired(
                "semgrep", SCAN_TIMEOUT
            ),
        ) as process:

            with self.assertRaises(subprocess.TimeoutExpired):
                engine.scan_category(
                    Path("."),
                    "cpp",
                    ["src/main.cpp"],
                )

            self.assertEqual(
                process.call_args.kwargs["timeout"],
                SCAN_TIMEOUT,
            )

    def test_audit_stops_on_timeout(self):
        with patch.object(
            entrypoint,
            "validate_environment",
            side_effect=subprocess.TimeoutExpired(
                "semgrep", VERSION_TIMEOUT
            ),
        ):
            with patch.object(
                entrypoint,
                "validate_rules",
            ) as validate:

                with self.assertRaises(subprocess.TimeoutExpired):
                    entrypoint.main()

                validate.assert_not_called()


if __name__ == "__main__":
    unittest.main(verbosity=2)
