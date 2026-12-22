#!/bin/bash
# Builds the mod inside MSYS2 UCRT64. Called by sync.ps1, which copies the exe to the game folder.
#   build.sh deps    install or update the build tools (safe to run again)
#   build.sh check   succeed only if the build tools are all there
#   build.sh art     rebuild ModArtData.h if a picture in mod-art/ changed
#   build.sh build   build the exe into build/PvZ-1.5-vX.YY.exe
set -o pipefail
cd "$(dirname "$0")/.." || exit 1

P=mingw-w64-ucrt-x86_64
PACKAGES="base-devel $P-cmake $P-gcc $P-libjpeg-turbo $P-libopenmpt $P-libpng $P-ninja $P-python $P-sdl3 $P-sdl3-mixer"

art() {
  local header=src/Lawn/ModArtData.h old
  old=$(mktemp) || return 1
  cp -p "$header" "$old" || return 1
  if ! python tools/pvz15/gen_modart.py; then
    cp -p "$old" "$header"; rm -f "$old"; return 1
  fi
  # Unchanged: put the old file back with its old date, so nothing is recompiled for it.
  cmp -s "$old" "$header" && cp -p "$old" "$header"
  rm -f "$old"
}

configure() {
  cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DBUILD_STATIC=ON
}

build() {
  if ! configure; then
    echo "Starting the build folder over."
    rm -rf build
    configure || return 1
  fi
  # The compiler sometimes crashes on one of our computers; running it again carries on from there.
  local try
  for try in 1 2 3; do
    cmake --build build && break
    [ "$try" = 3 ] && return 1
    echo "The build stopped. Trying again ($try of 2)."
  done
  local version
  version=$(sed -n 's/^#define PLANTFOOD_MOD_VERSION *"\([^"]*\)".*/\1/p' src/Lawn/PlantFood.h)
  [ -n "$version" ] || { echo "Could not read the version from PlantFood.h"; return 1; }
  rm -f build/PvZ-1.5-v*.exe
  strip -o "build/PvZ-1.5-v$version.exe" build/pvz-portable.exe
}

case "$1" in
  deps)  pacman -Syu --noconfirm && pacman -S --needed --noconfirm $PACKAGES ;;
  check) pacman -Q $PACKAGES >/dev/null 2>&1 || [ "$(pacman -T $PACKAGES | wc -l)" = 0 ] ;;
  art)   art ;;
  build) build ;;
  *)     echo "usage: build.sh deps|check|art|build"; exit 2 ;;
esac
