#!/bin/sh
# Standalone POSIX verification build script generated from this repository's build tables.
set -eu
TARGET='devildice'; PRIMARY_KIT_VAR='PSYQ_4_1'
CONFIG_DIR='config/devildice'
BUILD_MODE='kit-libraries'
NEEDS_DOS=1
NEEDS_DIRECT_CC=0
NEEDS_GNU_AS=0
NEEDS_EXTERNAL_TOOLS=0
NATIVE_OVERRIDE_VARS='CPP_CYGNUS_2_7_2_970404 CC1_CYGNUS_2_7_2_970404'
HAS_ASSETS=0; HAS_STATED=0; HAS_UNIT_RECIPES=0; COMMONS_ORDER=''
NATIVE_BUILD_DRIVER=1
usage() {
    cat <<'EOF'
Usage: sh build.sh [--build-dir DIR] [--report DIR] [-j|--jobs N] [PROGRAM...]
Kits (psyq-4.1): PSYQ_4_1, PSYQ_4_3 | PSYQ_ROOTS / PSYQ_ROOTS_LINES
Native open-source compiler overrides (optional; host binary, skips period .exe SHA-256): CPP_CYGNUS_2_7_2_970404, CC1_CYGNUS_2_7_2_970404
Host: HOST_CC (C99 compiler), JOBS (default: CPU count), WIN32_RUNNER, DOS_RUNNER / DOS_RUNNER_BIN (+ DOS_RUNNER_ARGS)
EOF
}
export MSYS_NO_PATHCONV=1; export MSYS2_ARG_CONV_EXCL='*'
unset C_INCLUDE_PATH CPLUS_INCLUDE_PATH GCC_EXEC_PREFIX COMPILER_PATH SN_PATH PSYQ_PATH
IS_WINDOWS=0
case "$(uname -s 2>/dev/null || echo unknown)" in
    MINGW*|MSYS*|CYGWIN*) IS_WINDOWS=1 ;;
    *) [ "${OS:-}" = "Windows_NT" ] && IS_WINDOWS=1 ;;
esac

host_path() {
    if [ "$IS_WINDOWS" = "1" ] && command -v cygpath >/dev/null 2>&1; then
        cygpath -w "$1"
    else
        printf '%s\n' "$1"
    fi
}

# Resolve a directory to its physical absolute path with CDPATH suppressed so
# build, tool, header, and kit-library paths survive per-unit and link cwd changes.
resolve_physical_dir() (
    [ -n "${1:-}" ] || exit 1
    case "$1" in -*) set -- "./$1" ;; esac
    CDPATH= cd -P "$1" && pwd -P
)

file_sha256() {
    if command -v sha256sum >/dev/null 2>&1; then
        sha256sum "$1" | awk '{print tolower($1)}'
    elif command -v shasum >/dev/null 2>&1; then
        shasum -a 256 "$1" | awk '{print tolower($1)}'
    else
        echo "error: sha256sum or shasum is required" >&2
        exit 1
    fi
}
tool_path() {
    if [ "$IS_WINDOWS" = "1" ] && command -v cygpath >/dev/null 2>&1; then
        cygpath -m "$1"
    else
        printf '%s\n' "$1"
    fi
}

ensure_host_tool() {
    _ht_src="$1" _ht_base="$2"
    _ht_exe="$_ht_base"
    [ "$IS_WINDOWS" = "1" ] && _ht_exe="${_ht_base}.exe"
    _ht_stamp="${_ht_exe}.sha256"
    _ht_sha=$(file_sha256 "$_ht_src")
    if [ -x "$_ht_exe" ] && [ -f "$_ht_stamp" ] && [ "$(cat "$_ht_stamp")" = "$_ht_sha" ]; then
        printf '%s\n' "$_ht_exe"
        return 0
    fi
    mkdir -p "$(dirname "$_ht_exe")"
    _ht_tsrc=$(tool_path "$_ht_src")
    _ht_tmp="${_ht_exe}.tmp$$"
    [ "$IS_WINDOWS" = "1" ] && _ht_tmp="${_ht_base}.tmp$$.exe"
    _ht_ttmp=$(tool_path "$_ht_tmp")
    _ht_ok=0
    _ht_pflag=""
    [ "$IS_WINDOWS" != "1" ] && _ht_pflag="-pthread"
    if [ -n "${HOST_CC:-}" ]; then
        # shellcheck disable=SC2086
        case "$HOST_CC" in
            *cl|*cl.exe|*CL|*CL.EXE)
                _ht_cdir="$(dirname "$_ht_exe")/cl.$$"
                mkdir -p "$_ht_cdir"
                (cd "$_ht_cdir" && $HOST_CC /nologo /O2 "/Fe:${_ht_ttmp}" "$_ht_tsrc" >&2) && _ht_ok=1
                rm -rf "$_ht_cdir"
                ;;
            *)
                _ht_hm=$($HOST_CC -dumpmachine 2>/dev/null || true)
                case "$_ht_hm" in *mingw*|*windows*) _ht_hp="" ;; *) _ht_hp="-pthread" ;; esac
                $HOST_CC -std=c99 -O2 -Wall -Wextra $_ht_hp "$_ht_tsrc" -o "$_ht_ttmp" >&2 && _ht_ok=1
                ;;
        esac
    else
        # On Windows prefer a native compiler (MinGW/Clang/Zig/cl) over
        # Cygwin/MSYS so the helper uses CreateProcess rather than emulated fork.
        for _ht_cand in cc gcc clang; do
            if command -v "$_ht_cand" >/dev/null 2>&1; then
                if [ "$IS_WINDOWS" = "1" ]; then
                    case "$("$_ht_cand" -dumpmachine 2>/dev/null || true)" in *cygwin*|*msys*) continue ;; esac
                fi
                if "$_ht_cand" -std=c99 -O2 -Wall -Wextra $_ht_pflag "$_ht_tsrc" -o "$_ht_ttmp" >&2; then
                    _ht_ok=1
                    break
                fi
            fi
        done
        if [ "$_ht_ok" = "0" ] && command -v zig >/dev/null 2>&1; then
            if zig cc -std=c99 -O2 -Wall -Wextra $_ht_pflag "$_ht_tsrc" -o "$_ht_ttmp" >&2; then
                _ht_ok=1
            fi
        fi
        if [ "$_ht_ok" = "0" ] && command -v cl >/dev/null 2>&1; then
            _ht_cdir="$(dirname "$_ht_exe")/cl.$$"
            mkdir -p "$_ht_cdir"
            if (cd "$_ht_cdir" && cl /nologo /O2 "/Fe:${_ht_ttmp}" "$_ht_tsrc" >&2); then
                _ht_ok=1
            fi
            rm -rf "$_ht_cdir"
        fi
        if [ "$_ht_ok" = "0" ] && [ "$IS_WINDOWS" = "1" ]; then
            for _ht_cand in cc gcc; do
                if command -v "$_ht_cand" >/dev/null 2>&1; then
                    if "$_ht_cand" -std=c99 -O2 -Wall -Wextra -pthread "$_ht_tsrc" -o "$_ht_ttmp" >&2; then
                        _ht_ok=1
                        break
                    fi
                fi
            done
        fi
    fi
    if [ "$_ht_ok" != "1" ] || [ ! -f "$_ht_tmp" ]; then
        rm -f "$_ht_tmp"
        echo "error: failed to compile $_ht_src (set HOST_CC to a C99 compiler such as cc, gcc, clang, 'zig cc', or cl)" >&2
        return 1
    fi
    mv "$_ht_tmp" "$_ht_exe"
    printf '%s\n' "$_ht_sha" > "$_ht_stamp"
    printf '%s\n' "$_ht_exe"
}
resolve_native_override() {
    _ov_var="$1" _ov_val="$2"
    if [ -f "$_ov_val" ]; then
        case "$_ov_val" in
            *.exe|*.EXE) ;;
            *) [ -x "$_ov_val" ] || { echo "error: $_ov_var is not executable: $_ov_val" >&2; return 1; } ;;
        esac
        _ov_dir=$(resolve_physical_dir "$(dirname "$_ov_val")" 2>/dev/null) || { echo "error: $_ov_var invalid path: $_ov_val" >&2; return 1; }
        printf '%s/%s\n' "$_ov_dir" "$(basename "$_ov_val")"
        return 0
    elif command -v "$_ov_val" >/dev/null 2>&1; then
        command -v "$_ov_val"
        return 0
    fi
    echo "error: $_ov_var does not name an executable binary: $_ov_val" >&2
    return 1
}
BUILD_DIR="${BUILD_DIR:-}" REPORT_DIR="" WANT_BUILDS=""
while [ "$#" -gt 0 ]; do
    case "$1" in
        -h|--help) usage; exit 0 ;;
        --build-dir) BUILD_DIR="$2"; shift 2 ;; --build-dir=*) BUILD_DIR="${1#*=}"; shift ;;
        --report) REPORT_DIR="$2"; shift 2 ;; --report=*) REPORT_DIR="${1#*=}"; shift ;;
        --jobs|-j) JOBS="$2"; shift 2 ;; --jobs=*) JOBS="${1#*=}"; shift ;; -j*) JOBS="${1#-j}"; shift ;;
        -*) echo "error: unknown option $1" >&2; usage >&2; exit 2 ;;
        *) WANT_BUILDS="$WANT_BUILDS $1"; shift ;;
    esac
done
ROOT="$(resolve_physical_dir .)"; [ -n "$BUILD_DIR" ] || BUILD_DIR="$ROOT/build-verify"
case "$BUILD_DIR" in -*) BUILD_DIR="./$BUILD_DIR" ;; esac
mkdir -p "$BUILD_DIR/tmp" "$BUILD_DIR/tool"
BUILD_DIR="$(resolve_physical_dir "$BUILD_DIR")"
[ -n "${DOS_RUNNER_BIN:-}" ] || [ -n "${DOS_RUNNER:-}" ] || { echo "error: DOS period tools require DOS_RUNNER or DOS_RUNNER_BIN" >&2; exit 1; }
BUILD_TOOL=$(ensure_host_tool "$ROOT/$CONFIG_DIR/build_tool.c" "$BUILD_DIR/tool/build_tool")
_plan="$BUILD_DIR/tmp/plan.$$.tsv"
trap 'rm -f "$_plan"' EXIT
_tpath() { if [ -n "${1:-}" ]; then tool_path "$1"; else printf '\n'; fi; }
_drbin=""
if [ -n "${DOS_RUNNER_BIN:-}" ]; then
    case "$DOS_RUNNER_BIN" in */*|*\\*|?:*) _drbin=$(tool_path "$DOS_RUNNER_BIN") ;; *) _drbin="$DOS_RUNNER_BIN" ;; esac
fi
_rdir=""
if [ -n "$REPORT_DIR" ]; then mkdir -p "$REPORT_DIR"; _rdir=$(tool_path "$(resolve_physical_dir "$REPORT_DIR")"); fi
eval "PRIMARY_KIT=\${PSYQ_4_1:-}"; INCLUDE_KIT=''
OV_ERR=0
OV_CPP_0=""; if [ -n "${CPP_CYGNUS_2_7_2_970404:-}" ]; then OV_CPP_0=$(resolve_native_override CPP_CYGNUS_2_7_2_970404 "$CPP_CYGNUS_2_7_2_970404") || OV_ERR=1; fi
OV_CC1_4=""; if [ -n "${CC1_CYGNUS_2_7_2_970404:-}" ]; then OV_CC1_4=$(resolve_native_override CC1_CYGNUS_2_7_2_970404 "$CC1_CYGNUS_2_7_2_970404") || OV_ERR=1; fi
[ "$OV_ERR" = "0" ] || exit 1
{
    printf 'root\t%s\n' "$(tool_path "$ROOT")"
    printf 'config_dir\t%s\n' "$CONFIG_DIR"
    printf 'build_dir\t%s\n' "$(tool_path "$BUILD_DIR")"
    printf 'report_dir\t%s\n' "$_rdir"
    printf 'build_mode\t%s\n' "$BUILD_MODE"
    printf 'tool_sha\t%s\n' "$(cat "${BUILD_TOOL}.sha256")"
    printf 'jobs\t%s\n' "${JOBS:-}"
    printf 'primary_kit\t%s\n' "$(_tpath "$PRIMARY_KIT")"
    printf 'include_kit\t%s\n' "$(_tpath "$INCLUDE_KIT")"
    printf 'lib_dir\t%s\n' "$(_tpath "${LIB_DIR:-}")"
    printf 'scoped_libs\t0\n'
    printf 'has_unit_recipes\t0\n'
    printf 'needs_dos\t1\n'
    printf 'cpp_id\t%s\n' 'CPP_0'
    printf 'asmpsx_id\t%s\n' 'ASMPSX_1'
    printf 'dmpsx_id\t%s\n' 'DMPSX_2'
    printf 'link_id\t%s\n' 'LINK_3'
    printf 'win32_runner\t%s\n' "${WIN32_RUNNER:-}"
    printf 'dos_runner_bin\t%s\n' "$_drbin"
    printf 'dos_runner_args\t%s\n' "${DOS_RUNNER_ARGS:-}"
    printf 'dos_runner\t%s\n' "${DOS_RUNNER:-}"
    printf 'report_total\t47\n'
    printf 'report_stem\t%s\n' 'SLUS_006.72'
    printf 'report_stem\t%s\n' 'SCPS_100.51'
    printf 'report_stem\t%s\n' 'SCES_013.12'
    printf 'tool\tCPP_0\tCPPPSX.EXE\t2eef12fc06c6f02844e2679d3fb42dab88886b84a1a7ca1fb01cc713c466c78d\tPSYQ_4_1\t0\t%s\t%s\n' "$(_tpath "${PSYQ_4_1:-}")" "$(_tpath "${OV_CPP_0:-}")"
    printf 'tool\tASMPSX_1\tASMPSX.EXE\t48dbf425831d4c7d7086e12ce6ab92c92770ebbea4d2939e0d0f8e8b2abfd74f\tPSYQ_4_1\t0\t%s\n' "$(_tpath "${PSYQ_4_1:-}")"
    printf 'tool\tDMPSX_2\tDMPSX.EXE\td651d94d7a346d8e723436ce3264a5d3c29f52eb0874e8e4927811c38e8936a9\tPSYQ_4_1\t1\t%s\n' "$(_tpath "${PSYQ_4_1:-}")"
    printf 'tool\tLINK_3\tPSYLINK.EXE\t0ee365fa3d31da71ba7086ccecd3d0df2fa39d4ad429e6a983fd9e4037272c6b\tPSYQ_4_3\t0\t%s\n' "$(_tpath "${PSYQ_4_3:-}")"
    printf 'tool\tCC1_4\tCC1PSX.EXE\t17b0d9dc6a80b2aaec90f912bb442321ec8bc5cecaf7071f5bd187e1d6525d49\tPSYQ_4_1\t0\t%s\t%s\n' "$(_tpath "${PSYQ_4_1:-}")" "$(_tpath "${OV_CC1_4:-}")"
    printf 'tool\tAS_5\tASPSX.EXE\t44103a7e64432095d0795e434232aa8deabeade393063f56e00ce0d329382df7\tPSYQ_4_1\t0\t%s\n' "$(_tpath "${PSYQ_4_1:-}")"
    if [ -n "${PSYQ_ROOTS_LINES:-}" ]; then
        printf '%s\n' "$PSYQ_ROOTS_LINES" | while IFS= read -r _kr; do [ -n "$_kr" ] && printf 'kit_root\t%s\n' "$(tool_path "$_kr")"; done
    else
        for _kr in ${PSYQ_ROOTS:-}; do printf 'kit_root\t%s\n' "$(tool_path "$_kr")"; done
    fi
    for _wb in $WANT_BUILDS; do printf 'want\t%s\n' "$_wb"; done
} > "$_plan"
"$BUILD_TOOL" ps1-build "$(tool_path "$_plan")"
