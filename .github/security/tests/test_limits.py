"""Regression tests for snapshot resource limits."""

import tempfile
import unittest

from pathlib import Path
from unittest.mock import patch

from scanner import repository


class ResourceLimitTests(unittest.TestCase):

    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory(
            prefix="hurtip-limits-test-"
        )

        self.addCleanup(self.temporary.cleanup)

        self.root = Path(self.temporary.name)
        self.repository = self.root / "repository"
        self.destination = self.root / "snapshot"

        self.repository.mkdir()
        self.destination.mkdir()

        repository.git(
            self.repository,
            "init",
            "-q",
        )

    def write(self, name, content):
        path = self.repository / name

        path.parent.mkdir(
            parents=True,
            exist_ok=True,
        )

        path.write_bytes(content)

        repository.git(
            self.repository,
            "add",
            "--",
            name,
        )

    def snapshot(self):
        return repository.snapshot(
            self.repository,
            self.destination,
        )

    def blob_reads(self, process):
        return [
            call
            for call in process.call_args_list
            if call.args[1:3] == ("cat-file", "blob")
        ]

    def test_file_below_limit(self):
        self.write("src/safe.cpp", b"1234")

        with patch.object(
            repository,
            "MAX_FILE_BYTES",
            5,
        ):
            targets = self.snapshot()

        self.assertEqual(
            targets["cpp"],
            ["src/safe.cpp"],
        )

        self.assertEqual(
            (self.destination / "src/safe.cpp").read_bytes(),
            b"1234",
        )

    def test_file_at_limit(self):
        self.write("src/safe.cpp", b"12345")

        with patch.object(
            repository,
            "MAX_FILE_BYTES",
            5,
        ):
            targets = self.snapshot()

        self.assertEqual(
            targets["cpp"],
            ["src/safe.cpp"],
        )

    def test_file_above_limit(self):
        self.write("src/large.cpp", b"123456")

        with patch.object(
            repository,
            "MAX_FILE_BYTES",
            5,
        ):
            with patch.object(
                repository,
                "git",
                wraps=repository.git,
            ) as process:

                with self.assertRaisesRegex(
                    RuntimeError,
                    "File size exceeds limit",
                ):
                    self.snapshot()

                self.assertEqual(
                    self.blob_reads(process),
                    [],
                )

        self.assertFalse(
            (self.destination / "src/large.cpp").exists()
        )

    def test_snapshot_at_limit(self):
        self.write("src/a.cpp", b"1234")
        self.write("src/b.cpp", b"5678")

        with patch.object(
            repository,
            "MAX_SNAPSHOT_BYTES",
            8,
        ):
            targets = self.snapshot()

        self.assertEqual(
            len(targets["cpp"]),
            2,
        )

    def test_snapshot_above_limit(self):
        self.write("src/a.cpp", b"1234")
        self.write("src/b.cpp", b"5678")

        with patch.object(
            repository,
            "MAX_SNAPSHOT_BYTES",
            7,
        ):
            with patch.object(
                repository,
                "git",
                wraps=repository.git,
            ) as process:

                with self.assertRaisesRegex(
                    RuntimeError,
                    "Snapshot size exceeds limit",
                ):
                    self.snapshot()

                self.assertEqual(
                    len(self.blob_reads(process)),
                    1,
                )

        self.assertFalse(
            (self.destination / "src/b.cpp").exists()
        )

    def test_file_count_at_limit(self):
        self.write("src/a.cpp", b"1234")
        self.write("src/b.cpp", b"5678")

        with patch.object(
            repository,
            "MAX_SCANNABLE_FILES",
            2,
        ):
            targets = self.snapshot()

        self.assertEqual(
            len(targets["cpp"]),
            2,
        )

    def test_file_count_above_limit(self):
        self.write("src/a.cpp", b"1234")
        self.write("src/b.cpp", b"5678")

        with patch.object(
            repository,
            "MAX_SCANNABLE_FILES",
            1,
        ):
            with patch.object(
                repository,
                "git",
                wraps=repository.git,
            ) as process:

                with self.assertRaisesRegex(
                    RuntimeError,
                    "Scannable file count exceeds limit",
                ):
                    self.snapshot()

                self.assertEqual(
                    len(self.blob_reads(process)),
                    1,
                )

        self.assertFalse(
            (self.destination / "src/b.cpp").exists()
        )

    def test_object_size_mismatch(self):
        self.write("src/safe.cpp", b"1234")

        original_git = repository.git

        def inconsistent_git(repo, *arguments):
            if arguments[:2] == ("cat-file", "-s"):
                return b"3\n"

            return original_git(repo, *arguments)

        with patch.object(
            repository,
            "git",
            side_effect=inconsistent_git,
        ):
            with self.assertRaisesRegex(
                RuntimeError,
                "Object size mismatch",
            ):
                self.snapshot()

        self.assertFalse(
            (self.destination / "src/safe.cpp").exists()
        )


if __name__ == "__main__":
    unittest.main(verbosity=2)
