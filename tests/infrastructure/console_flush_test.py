import queue
import subprocess
import sys
import threading


TIMEOUT = 5


def verify_flush(program, source, mode):
    expected = {
        "write": b"Ready",
        "read": b"Name: ",
    }[mode]

    process = subprocess.Popen(
        [program, source],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE,
    )

    results = queue.Queue()

    def read_output():
        try:
            results.put(process.stdout.read(len(expected)))
        except Exception as error:
            results.put(error)

    reader = threading.Thread(
        target=read_output,
        daemon=True,
    )

    reader.start()

    try:
        try:
            output = results.get(timeout=TIMEOUT)
        except queue.Empty:
            raise RuntimeError(
                "Timed out waiting for immediate output"
            )

        if isinstance(output, Exception):
            raise output

        if output != expected:
            raise RuntimeError(
                f"Expected {expected!r}, received {output!r}"
            )

        if process.poll() is not None:
            raise RuntimeError(
                "Process terminated before flush verification"
            )

        reader.join(timeout=TIMEOUT)

        if mode == "read":
            stdout, stderr = process.communicate(
                input=b"Hurtip\n",
                timeout=TIMEOUT,
            )

            stdout = stdout.replace(b"\r\n", b"\n")

            if process.returncode != 0:
                raise RuntimeError(
                    f"Read execution failed: {stderr!r}"
                )

            if stdout != b"Hello, Hurtip\n":
                raise RuntimeError(
                    f"Unexpected final output: {stdout!r}"
                )

        print(f"[PASS] {mode}: immediate output verified")

    finally:
        if process.poll() is None:
            process.kill()

        process.wait(timeout=TIMEOUT)
        reader.join(timeout=TIMEOUT)

        process.stdin.close()
        process.stdout.close()
        process.stderr.close()


def main():
    if len(sys.argv) != 4:
        raise SystemExit(
            "Usage: console_flush_test.py PROGRAM SOURCE MODE"
        )

    program, source, mode = sys.argv[1:]

    if mode not in ("read", "write"):
        raise SystemExit(f"Invalid test mode: {mode}")

    try:
        verify_flush(program, source, mode)
    except Exception as error:
        print(f"[FAIL] {mode}: {error}", file=sys.stderr)
        return 1

    return 0


if __name__ == "__main__":
    sys.exit(main())
