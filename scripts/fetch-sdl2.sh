#!/usr/bin/env bash
# Downloads the official SDL2 source release into third_party/SDL2.
# SDL2 is zlib-licensed and is NOT vendored in this repository.
set -euo pipefail

ROOT="$(cd "$(dirname "$0")/.." && pwd)"
DEST="$ROOT/third_party/SDL2"
SDL_VERSION="2.32.10"
URL="https://github.com/libsdl-org/SDL/archive/refs/tags/release-${SDL_VERSION}.tar.gz"
SHA256="03f9d7c191a837525c9cda6406af2f2e48be02b5e7eb03d949cc9f1e9ca41c8b"

if [ -f "$DEST/CMakeLists.txt" ]; then
  echo "SDL2 already present in third_party/SDL2"
  exit 0
fi

mkdir -p "$ROOT/third_party"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT

echo "Downloading SDL2 ${SDL_VERSION} from GitHub..."
curl -fL --retry 3 --retry-delay 2 -o "$TMP/sdl2.tar.gz" "$URL"
echo "${SHA256}  $TMP/sdl2.tar.gz" | sha256sum -c -
mkdir -p "$TMP/src"
tar -xzf "$TMP/sdl2.tar.gz" -C "$TMP/src" --strip-components=1
mkdir -p "$DEST"
cp -a "$TMP/src/." "$DEST/"
echo "SDL2 ${SDL_VERSION} ready at third_party/SDL2"
