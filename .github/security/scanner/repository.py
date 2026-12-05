"""Git repository inspection and isolated snapshots."""

import os
import subprocess

from collections import Counter
from pathlib import PurePosixPath

from .config import (
    CPP_EXTENSIONS,
    FIXTURES,
    RULES,
    GIT_TIMEOUT,
    MAX_FILE_BYTES,
    MAX_SNAPSHOT_BYTES,
    MAX_SCANNABLE_FILES,
    MAX_TRACKED_FILES,
)


def git(repository, *arguments):
    return subprocess.check_output(
        [
            "git",
            "-C",
            str(repository),
            *arguments,
        ],
        timeout=GIT_TIMEOUT,
    )


def classify(path):
    suffix = path.suffix.lower()

    if suffix in CPP_EXTENSIONS:
        return "cpp"

    if suffix == ".py":
        return "python"

    if (
        suffix == ".cmake"
        or path.name == "CMakeLists.txt"
    ):
        return "cmake"

    if (
        path.parent == PurePosixPath(".github/workflows")
        and suffix in {".yml", ".yaml"}
    ):
        return "actions"

    return None


def snapshot(repository, destination):
    entries = git(
        repository,
        "ls-files",
        "--stage",
        "-z",
    )

    entry_count = entries.count(b"\0")

    if entry_count > MAX_TRACKED_FILES:
        raise RuntimeError(
            f"Tracked entry count exceeds limit: "
            f"{entry_count} > {MAX_TRACKED_FILES}"
        )

    targets = {
        category: []
        for category in RULES
    }

    excluded = Counter()
    total = 0
    scannable_count = 0
    snapshot_bytes = 0

    for entry in entries.split(b"\0"):
        if not entry:
            continue

        metadata, raw_path = entry.split(b"\t", 1)

        mode, object_id, stage = (
            metadata.decode().split()
        )

        name = os.fsdecode(raw_path)
        path = PurePosixPath(name)

        total += 1

        if stage != "0":
            raise RuntimeError(
                f"Unmerged index entry: {name!r}"
            )

        if mode not in {"100644", "100755"}:
            raise RuntimeError(
                f"Unsupported Git file mode "
                f"{mode}: {name!r}"
            )

        if (
            path.is_absolute()
            or ".." in path.parts
            or ".git" in path.parts
        ):
            raise RuntimeError(
                f"Unsafe path: {name!r}"
            )

        if name in FIXTURES:
            excluded["rule fixtures"] += 1
            continue

        category = classify(path)

        if category is None:
            excluded[
                path.suffix or "(no extension)"
            ] += 1

            continue

        scannable_count += 1

        if scannable_count > MAX_SCANNABLE_FILES:
            raise RuntimeError(
                f"Scannable file count exceeds limit: "
                f"{MAX_SCANNABLE_FILES}"
            )

        size = int(
            git(
                repository,
                "cat-file",
                "-s",
                object_id,
            ).strip()
        )

        if size < 0:
            raise RuntimeError(
                f"Invalid object size: {name!r}"
            )

        if size > MAX_FILE_BYTES:
            raise RuntimeError(
                f"File size exceeds limit: {name!r} "
                f"({size} > {MAX_FILE_BYTES} bytes)"
            )

        snapshot_bytes += size

        if snapshot_bytes > MAX_SNAPSHOT_BYTES:
            raise RuntimeError(
                f"Snapshot size exceeds limit: "
                f"{snapshot_bytes} > "
                f"{MAX_SNAPSHOT_BYTES} bytes"
            )

        output = destination.joinpath(
            *path.parts
        )

        output.parent.mkdir(
            parents=True,
            exist_ok=True,
        )

        content = git(
            repository,
            "cat-file",
            "blob",
            object_id,
        )

        if len(content) != size:
            raise RuntimeError(
                f"Object size mismatch: {name!r}"
            )

        output.write_bytes(content)

        targets[category].append(name)

    print(f"\nTracked files: {total}")
    print(f"Scannable files: {scannable_count}")
    print(f"Snapshot bytes: {snapshot_bytes}")

    for category, files in targets.items():
        print(f"{category}: {len(files)}")

    print("\nFiles outside current rule coverage:")

    for extension, count in sorted(
        excluded.items()
    ):
        print(f"  {extension}: {count}")

    return targets
