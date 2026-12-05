"""Regression tests for the Hurtip security audit."""

import subprocess
import sys
import tempfile
import unittest

from pathlib import Path


SECURITY_DIR = Path(__file__).resolve().parent.parent
AUDIT_MODULE = "scanner"


class AuditTests(unittest.TestCase):

    def setUp(self):
        self.temporary = tempfile.TemporaryDirectory(
            prefix="hurtip-audit-test-"
        )

        self.addCleanup(self.temporary.cleanup)

        self.repository = Path(self.temporary.name)

        self.git("init", "-q")

        self.write(
            "src/safe.cpp",
            "int main() { return 0; }\n",
        )

    def git(self, *arguments):
        subprocess.run(
            ["git", "-C", str(self.repository), *arguments],
            check=True,
            capture_output=True,
            timeout=30,
        )

    def write(self, name, content):
        path = self.repository / name

        path.parent.mkdir(
            parents=True,
            exist_ok=True,
        )

        path.write_text(content)

        self.git("add", "--", name)

    def unsafe(self, name="src/unsafe.cpp", comment=""):
        self.write(
            name,
            "#include <cstdlib>\n"
            "int main() {\n"
            f'    return std::system("echo test"); {comment}\n'
            "}\n",
        )

    def audit(self, expected_code, expected_message):
        result = subprocess.run(
            [
                sys.executable,
                "-E",
                "-s",
                "-m",
                AUDIT_MODULE,
                str(self.repository),
            ],
            capture_output=True,
            text=True,
            timeout=300,
            cwd=SECURITY_DIR,
        )

        output = result.stdout + result.stderr

        self.assertEqual(
            result.returncode,
            expected_code,
            output,
        )

        self.assertIn(
            expected_message,
            output,
        )

    def test_safe_code(self):
        self.audit(
            0,
            "AUDIT PASSED",
        )

    def test_forbidden_operation(self):
        self.unsafe()

        self.audit(
            1,
            "hurtip-sec-001-command-execution",
        )

    def test_untrusted_ignore_files(self):
        self.unsafe()

        self.write(
            ".gitignore",
            "src/unsafe.cpp\n",
        )

        self.write(
            ".semgrepignore",
            "src/unsafe.cpp\n",
        )

        self.audit(
            1,
            "hurtip-sec-001-command-execution",
        )

    def test_symbolic_link(self):
        link = self.repository / "src/link.cpp"

        link.symlink_to("safe.cpp")

        self.git("add", "--", "src/link.cpp")

        self.audit(
            2,
            "Unsupported Git file mode 120000",
        )

    def test_nosem_suppression(self):
        self.unsafe(comment="// nosemgrep")

        self.audit(
            1,
            "hurtip-sec-001-command-execution",
        )

    def test_new_directory(self):
        self.unsafe(
            "new-component/unsafe.cpp"
        )

        self.audit(
            1,
            "hurtip-sec-001-command-execution",
        )


if __name__ == "__main__":
    unittest.main(verbosity=2)
