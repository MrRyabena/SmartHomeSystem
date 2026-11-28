#!/usr/bin/env bash

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

cmake -S "${SCRIPT_DIR}/tests/compile_check" \
-B "${SCRIPT_DIR}/tests/build" -DSHS_CMF_UNUSE_SHS_SETTINGS=ON

cmake --build "${SCRIPT_DIR}/tests/build"
