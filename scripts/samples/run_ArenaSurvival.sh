#!/usr/bin/env bash

set -euo pipefail

PROJECT_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"

cd "$PROJECT_ROOT"

cmake --preset samples
cmake --build --preset samples
./build/samples/samples/ArenaSurvival/ArenaSurvival
