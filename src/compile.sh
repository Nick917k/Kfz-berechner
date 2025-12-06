#!/usr/bin/env bash

set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ROOT_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"
BIN_DIR="${ROOT_DIR}/bin"
TEST_DIR="${ROOT_DIR}/tests"
SRC_FILES=("${SCRIPT_DIR}"/*.cpp)
CXXFLAGS=(-std=c++17 -Wall -Wextra -Wpedantic -O2)

mkdir -p "${BIN_DIR}"

strip_artifact() {
    local strip_tool=$1
    local binary=$2

    if command -v "${strip_tool}" >/dev/null 2>&1; then
        "${strip_tool}" "${binary}" || true
    fi
}

build_target() {
    local compiler=$1
    local output=$2
    local strip_tool=$3
    shift 3

    if ! command -v "${compiler}" >/dev/null 2>&1; then
        echo ">> Ueberspringe ${output} (Compiler ${compiler} nicht gefunden)"
        return
    fi

    echo ">> Baue ${output} mit ${compiler}"
    if "${compiler}" "${CXXFLAGS[@]}" "$@" "${SRC_FILES[@]}" -o "${output}"; then
        strip_artifact "${strip_tool}" "${output}"
        echo ">> Fertig: ${output}"
    else
        echo ">> Fehler beim Bauen von ${output}" >&2
    fi
}

build_and_run_tests() {
    local compiler=g++
    local test_source="${TEST_DIR}/BremsenTests.cpp"
    local output="${BIN_DIR}/bremsen_tests"

    if ! command -v "${compiler}" >/dev/null 2>&1; then
        echo ">> Ueberspringe Tests (Compiler ${compiler} nicht gefunden)"
        return
    fi

    if [[ ! -f "${test_source}" ]]; then
        echo ">> Ueberspringe Tests (Quelldatei ${test_source} fehlt)"
        return
    fi

    echo ">> Baue Tests mit ${compiler}"
    "${compiler}" "${CXXFLAGS[@]}" -I "${SCRIPT_DIR}" "${test_source}" "${SCRIPT_DIR}/Bremsen.cpp" "${SCRIPT_DIR}/Motor.cpp" "${SCRIPT_DIR}/Elektro.cpp" "${SCRIPT_DIR}/ConsoleIO.cpp" -o "${output}"

    echo ">> Fuehre Tests aus"
    "${output}"
    echo ">> Tests erfolgreich abgeschlossen"
}

build_target g++ "${BIN_DIR}/berechner_linux64" strip
build_and_run_tests
build_target g++ "${BIN_DIR}/berechner_linux32" strip -m32
build_target x86_64-w64-mingw32-g++ "${BIN_DIR}/berechner_win64.exe" x86_64-w64-mingw32-strip -static
build_target i686-w64-mingw32-g++ "${BIN_DIR}/berechner_win32.exe" i686-w64-mingw32-strip -static
