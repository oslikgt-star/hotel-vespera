#!/usr/bin/env bash
# Builds the native Android ARM64 libraries (libSDL2.so + libmain.so) with
# CMake + Android NDK and stages them together with the game assets.
#
# Usage: scripts/build-native-android.sh --out <dir> [--build-dir <dir>] [--clean]
# Environment: ANDROID_NDK_HOME (or ANDROID_NDK_ROOT) must point to Android NDK r26+.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
OUT_DIR=""
BUILD_DIR="$ROOT/build/android-arm64"
CLEAN=0
JOBS="$(nproc 2>/dev/null || echo 4)"

while [ $# -gt 0 ]; do
  case "$1" in
    --out) OUT_DIR="${2:-}"; shift 2 ;;
    --build-dir) BUILD_DIR="${2:-}"; shift 2 ;;
    --clean) CLEAN=1; shift ;;
    --jobs) JOBS="${2:-4}"; shift 2 ;;
    -h|--help)
      sed -n '2,8p' "$0"; exit 0 ;;
    *) echo "Unknown argument: $1" >&2; exit 2 ;;
  esac
done

if [ -z "$OUT_DIR" ]; then
  echo "ERROR: --out <dir> is required" >&2
  exit 2
fi

NDK="${ANDROID_NDK_HOME:-${ANDROID_NDK_ROOT:-}}"
if [ -z "$NDK" ]; then
  echo "ERROR: set ANDROID_NDK_HOME to an Android NDK (r26+)." >&2
  exit 2
fi
if [ ! -d "$NDK/toolchains/llvm/prebuilt/linux-x86_64/sysroot" ]; then
  echo "ERROR: ANDROID_NDK_HOME does not look like an Android NDK: $NDK" >&2
  exit 2
fi
export ANDROID_NDK_HOME="$NDK"

if [ ! -f "$ROOT/third_party/SDL2/CMakeLists.txt" ]; then
  bash "$ROOT/scripts/fetch-sdl2.sh"
fi

if [ "$CLEAN" = "1" ]; then
  rm -rf "$BUILD_DIR"
fi
mkdir -p "$BUILD_DIR"

GENERATOR="Unix Makefiles"
if command -v ninja >/dev/null 2>&1; then
  GENERATOR="Ninja"
fi

echo "== Configuring HOTEL VÉSPERA for Android ARM64 =="
cmake -S "$ROOT" -B "$BUILD_DIR" -G "$GENERATOR" \
  -DCMAKE_TOOLCHAIN_FILE="$ROOT/cmake/android-toolchain.cmake" \
  -DCMAKE_BUILD_TYPE=Release \
  -DHOTEL_BUILD_SDL2=ON \
  -DANDROID_NDK_HOME="$NDK"

echo "== Building (CMake, -j${JOBS}) =="
cmake --build "$BUILD_DIR" --target main -- -j"$JOBS"

mkdir -p "$OUT_DIR/jniLibs/arm64-v8a" "$OUT_DIR/assets"
cp -f "$BUILD_DIR/sdl2/libSDL2.so" "$OUT_DIR/jniLibs/arm64-v8a/libSDL2.so"
cp -f "$BUILD_DIR/libmain.so" "$OUT_DIR/jniLibs/arm64-v8a/libmain.so"

# Stage game assets for the APK (assets/ -> APK assets/).
find "$OUT_DIR/assets" -mindepth 1 -maxdepth 1 -exec rm -rf {} +
cp -a "$ROOT/assets/." "$OUT_DIR/assets/"

if command -v readelf >/dev/null 2>&1; then
  echo "== Native library dependencies =="
  readelf -d "$OUT_DIR/jniLibs/arm64-v8a/libmain.so" | grep -E 'NEEDED|SONAME' || true
fi
ls -lh "$OUT_DIR/jniLibs/arm64-v8a/"*.so
echo "Native build staged at $OUT_DIR"
