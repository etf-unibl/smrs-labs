#!/usr/bin/env bash
# check.sh - run the lab checks locally, exactly as CI does. Run it in the dev container
# before you push or tag:
#   bash tools/check.sh              everything: all builds, all lab tests
#   SMRS_LAB=lab03 bash tools/check.sh   all builds, but only the tests/checks of lab 3
# CI sets SMRS_LAB from the branch or tag name (lab03/work, lab03-submit -> lab03), so a pull
# request for one lab is not blocked by unfinished work in another lab.
set -euo pipefail
cd "$(dirname "$0")/.."

LAB="${SMRS_LAB:-}"
step() { printf '\n\033[1;34m== %s\033[0m\n' "$*"; }
has_preset() { cmake --list-presets 2>/dev/null | grep -q "\"$1\""; }
wants() { [ -z "$LAB" ] || [ "$LAB" = "$1" ]; }   # run checks of lab $1?

[ -n "$LAB" ] && echo "checks restricted to $LAB (builds still cover all labs)"

step "Firmware labs (Arm cross build)"
cmake --preset target >/dev/null
cmake --build --preset target

if [ -f lab03-dev-environment/tools/repro_check.sh ] && wants lab03; then
  step "Lab 3: reproducible build"
  if [ "$LAB" = lab03 ]; then
    bash lab03-dev-environment/tools/repro_check.sh            # required for lab 3 branches
  else
    bash lab03-dev-environment/tools/repro_check.sh | tail -1 || echo "(not reproducible yet - see Lab 3, Task 3)"
  fi
fi

if has_preset target-riscv; then
  step "Firmware labs (RISC-V cross build)"
  cmake --preset target-riscv >/dev/null
  cmake --build --preset target-riscv
  if command -v renode-test >/dev/null 2>&1 && wants lab02; then
    step "Lab 2: Renode (Robot Framework tests)"
    cmake --build --preset target-riscv --target lab02-renode-test
  fi
  if [ -d lab07-safety-analysis ] && command -v renode-test >/dev/null 2>&1 && wants lab07; then
    step "Lab 7: fault-injection campaign in Renode"
    cmake --build --preset target-riscv --target lab07-fault-injection
  fi
fi

if has_preset host-debug; then
  step "Host labs (unit tests)"
  if [ -n "$LAB" ]; then   # coverage: only the tests and sources of this lab
    cmake --preset host-debug -DSMRS_COVERAGE_TESTS="^${LAB}_"           -DSMRS_COVERAGE_FILTER="$PWD/${LAB}-[^/]*/src/.*" -DSMRS_MISRA_FILTER="/${LAB}-" >/dev/null
  else
    cmake --preset host-debug -DSMRS_COVERAGE_TESTS="." -DSMRS_COVERAGE_FILTER="$PWD/(.*/)?src/.*"           -DSMRS_MISRA_FILTER="" >/dev/null
  fi
  cmake --build --preset host-debug
  if [ -n "$LAB" ]; then
    ctest --preset host-debug --no-tests=ignore -R "^${LAB}_"
  else
    ctest --preset host-debug --no-tests=ignore
  fi
fi

printf '\n\033[1;32mAll checks passed.\033[0m\n'
