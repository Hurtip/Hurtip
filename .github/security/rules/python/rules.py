# Static analysis fixtures.
# Never execute this file.

import os
import subprocess
import requests
import shutil


def test_process():
    # ruleid: hurtip-sec-008-python-process
    subprocess.run(["echo", "test"])

    # ok: hurtip-sec-008-python-process
    print("Hurtip")


def test_dynamic_code():
    # ruleid: hurtip-sec-009-python-dynamic-code
    eval("1 + 1")

    # ruleid: hurtip-sec-009-python-dynamic-code
    exec("value = 1")

    # ok: hurtip-sec-009-python-dynamic-code
    value = 1 + 1


def test_network():
    # ruleid: hurtip-sec-010-python-network
    requests.get("https://example.com")

    # ok: hurtip-sec-010-python-network
    url = "https://example.com"


def test_environment():
    # ruleid: hurtip-sec-011-python-environment
    os.getenv("HURTIP_TEST")

    # ruleid: hurtip-sec-011-python-environment
    os.environ["HURTIP_TEST"]

    # ok: hurtip-sec-011-python-environment
    value = "HURTIP_TEST"


def test_file_deletion():
    # ruleid: hurtip-sec-012-python-file-deletion
    os.remove("test.txt")

    # ruleid: hurtip-sec-012-python-file-deletion
    shutil.rmtree("test-directory")

    # ok: hurtip-sec-012-python-file-deletion
    os.path.exists("test.txt")
