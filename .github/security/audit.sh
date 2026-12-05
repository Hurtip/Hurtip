#!/usr/bin/env bash

set -euo pipefail

SECURITY_DIR="$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)"

PYTHON="${HURTIP_SECURITY_PYTHON:-python3}"

REPOSITORY="${1:-$(git rev-parse --show-toplevel)}"

REPOSITORY="$(cd -- "$REPOSITORY" && pwd)"

cd "$SECURITY_DIR"

exec "$PYTHON" -E -s -m scanner "$REPOSITORY"
