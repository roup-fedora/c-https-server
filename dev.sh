#!/usr/bin/env bash
set -euo pipefail

# Always run from the project root, no matter where you invoke the script from
cd "$(dirname "$0")"

JOBS=$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)

usage() {
    cat <<EOF
Usage: ./dev.sh <command>

Commands:
  build       Configure + build Debug (default) and run ./build/shell
  run         Build Debug and run ./build/shell
  test        Build Debug and run ctest (with --output-on-failure)
  asan        Build with ASan/UBSan and run ./build-asan/shell
  test-asan   Build with ASan/UBSan and run ctest
  release     Configure + build Release (-O3)
  clean       Remove build directories
  all         build + test
EOF
}

cmd="${1:-build}"

case "$cmd" in
    build|run)
        cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
        cmake --build build -j "$JOBS"
        ./build/tcp-server
        ;;
    test)
        cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
        cmake --build build -j "$JOBS"
        ctest --test-dir build --output-on-failure
        ;;
    asan)
        cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=ASan
        cmake --build build-asan -j "$JOBS"
        ./build-asan/tcp-server
        ;;
    test-asan)
        cmake -S . -B build-asan -DCMAKE_BUILD_TYPE=ASan
        cmake --build build-asan -j "$JOBS"
        ctest --test-dir build-asan --output-on-failure
        ;;
    release)
        cmake -S . -B build-rel -DCMAKE_BUILD_TYPE=Release
        cmake --build build-rel -j "$JOBS"
        ;;
    clean)
        rm -rf build build-asan build-rel
        ;;
    all)
        cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
        cmake --build build -j "$JOBS"
        ctest --test-dir build --output-on-failure
        ;;
    *)
        usage
        exit 1
        ;;
esac
