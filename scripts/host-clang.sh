#!/bin/sh
# Wrapper para o clang do host (Alpine/musl) usado apenas no build desktop.
# Em alguns ambientes o clang nao localiza automaticamente crtbeginS.o/libgcc
# da instalacao do GCC; este wrapper acrescenta os caminhos necessarios.
set -eu
REAL="${HOTEL_REAL_CLANG:-/usr/bin/clang}"
EXTRA=""
for d in /usr/lib/gcc/*/*; do
  if [ -f "$d/crtbeginS.o" ]; then
    EXTRA="$EXTRA -B$d -L$d"
  fi
done
SHIM="${HOTEL_GCC_SHIM_DIR:-${TMPDIR:-/tmp}/hotel-vespera-gccshim}"
if [ -d /usr/lib/gcc ]; then
  mkdir -p "$SHIM"
  for f in /usr/lib/libgcc_s.so.1 /lib/libgcc_s.so.1; do
    if [ -f "$f" ] && [ ! -e "$SHIM/libgcc_s.so" ]; then
      ln -sf "$f" "$SHIM/libgcc_s.so" || true
    fi
  done
  EXTRA="$EXTRA -L$SHIM"
fi
# shellcheck disable=SC2086
exec "$REAL" "$@" $EXTRA
