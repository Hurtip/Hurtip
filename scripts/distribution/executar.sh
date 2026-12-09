#!/usr/bin/env bash

set -e

cd -- "$(dirname -- "$0")"

exec ./hurtip "${1:-hello.hurtip}"