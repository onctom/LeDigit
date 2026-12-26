#!/usr/bin/env bash
#
# Configures and builds LeDigit on Linux.
#
#   ./Scripts/build-linux.sh            # release build (VST3 + Standalone + tests)
#   ./Scripts/build-linux.sh linux-ninja
#
set -euo pipefail

preset="${1:-linux-ninja}"
root="$(cd "$(dirname "${BASH_SOURCE[0]}")/.." && pwd)"
cd "$root"

if [[ -z "${JUCE_DIR:-}" && -d "$HOME/JUCE" ]]; then
    export JUCE_DIR="$HOME/JUCE"
fi

echo "==> Configuring preset '$preset' (JUCE_DIR=${JUCE_DIR:-FetchContent})"
cmake --preset "$preset"

echo "==> Building"
cmake --build --preset "$preset" --parallel

if [[ "$preset" == "linux-ninja" ]]; then
    echo "==> Running tests"
    ctest --preset "$preset" --output-on-failure
fi

echo "==> Done. Artefacts live in build/linux/LeDigit_artefacts/"
