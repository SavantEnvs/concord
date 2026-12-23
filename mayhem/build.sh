#!/usr/bin/env bash
#
# mayhem/build.sh — build concord (libdiscord.a) with the fuzz flags, the fuzz harnesses (+ standalone
# reproducers), and the known-answer self-test with the project's NORMAL flags.
# Re-runnable and offline: only apt -dev packages (libcurl, installed by the Dockerfile) are used.
set -euo pipefail

[ -n "${SOURCE_DATE_EPOCH:-}" ] || unset SOURCE_DATE_EPOCH
: "${SANITIZER_FLAGS=-fsanitize=address,undefined -fno-sanitize-recover=all -fno-omit-frame-pointer}"
: "${DEBUG_FLAGS:=-g -gdwarf-3}"
: "${CC:=clang}" ; : "${CXX:=clang++}" ; : "${LIB_FUZZING_ENGINE:=-fsanitize=fuzzer}"
: "${MAYHEM_JOBS:=$(nproc)}"
: "${COVERAGE_FLAGS=}"
: "${SRC:=/mayhem}"
export SANITIZER_FLAGS DEBUG_FLAGS CC CXX LIB_FUZZING_ENGINE MAYHEM_JOBS COVERAGE_FLAGS

cd "$SRC"

# The Makefiles use `CFLAGS +=` for their own -I/-std flags, so CFLAGS goes in via the
# ENVIRONMENT (a command-line CFLAGS would drop them). The gencodecs generator runs on the
# build host and needs a compiler/preprocessor that accepts the flags: clang for both.
MAKEVARS=(CC="$CC" HOSTCC="$CC" CPP="$CC -E")

clean_tree() {
  make -C core clean >/dev/null 2>&1 || true
  make -C gencodecs clean >/dev/null 2>&1 || true
  make -C src clean >/dev/null 2>&1 || true
  rm -f lib/libdiscord.a
}

# 1) Test build, project's NORMAL flags: lib + known-answer self-test.
clean_tree
CFLAGS="-O2 $COVERAGE_FLAGS" make -j"$MAYHEM_JOBS" "${MAKEVARS[@]}"
INC=(-Iinclude -Icore -Igencodecs -Isrc)
LIBS=(lib/libdiscord.a -lcurl -lpthread -lm)
$CC -O2 $COVERAGE_FLAGS -std=gnu99 "${INC[@]}" mayhem/selftest.c "${LIBS[@]}" -o "$SRC/concord_selftest"

# 2) Fuzz build: the project itself with sanitizers + SanCov (fuzzer-no-link) + DWARF<=3.
clean_tree
FUZZ_CFLAGS="-O1 $SANITIZER_FLAGS $DEBUG_FLAGS -fsanitize=fuzzer-no-link"
CFLAGS="$FUZZ_CFLAGS" make -j"$MAYHEM_JOBS" "${MAKEVARS[@]}"

# 3) Harnesses: fuzzer binary + standalone reproducer each (LeakSanitizer off at build time).
OBJ="$(mktemp -d)"
$CXX $SANITIZER_FLAGS $DEBUG_FLAGS -c mayhem/lsan_off.cc -o "$OBJ/lsan_off.o"
$CC $SANITIZER_FLAGS $DEBUG_FLAGS -c "$STANDALONE_FUZZ_MAIN" -o "$OBJ/standalone_main.o"

build_harness() {  # <name> <link inputs...>
  local n="$1"; shift
  $CC -O1 -std=gnu99 $SANITIZER_FLAGS $DEBUG_FLAGS -fsanitize=fuzzer-no-link "${INC[@]}" \
      -c "mayhem/$n.c" -o "$OBJ/$n.o"
  $CC $SANITIZER_FLAGS $DEBUG_FLAGS $LIB_FUZZING_ENGINE "$OBJ/$n.o" "$OBJ/lsan_off.o" "$@" -o "$SRC/$n"
  $CC $SANITIZER_FLAGS $DEBUG_FLAGS "$OBJ/standalone_main.o" "$OBJ/$n.o" "$OBJ/lsan_off.o" "$@" -o "$SRC/$n-standalone"
}
for n in fuzz_decoders fuzz_roundtrip fuzz_jsmnf fuzz_utils; do
  build_harness "$n" "${LIBS[@]}"
done
# fuzz_cws includes core/curl-websocket.c itself (static receive fn): it links sha1 + libcurl only.
build_harness fuzz_cws core/sha1.o -lcurl -lpthread -lm
# fuzz_gateway includes src/discord-gateway.c itself (static on_text handler): it links libdiscord.a
# minus that object, which the harness already provides.
GWLIB="$OBJ/libdiscord-nogw.a"
cp lib/libdiscord.a "$GWLIB"
ar d "$GWLIB" discord-gateway.o
build_harness fuzz_gateway "$GWLIB" -lcurl -lpthread -lm
rm -rf "$OBJ"
