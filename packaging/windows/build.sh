#!/bin/sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$here/../.." && pwd)
work=${1:-$repo/build-windows}
jobs=${LOM_JOBS:-2}
case $(uname -s) in
  Darwin) tc=llvm-mingw-20261215-ucrt-macos-universal
          tc_sum=b4351e7d29b9b0a706802a29e9006b0c617e06608d8d781d521d463c783bf46c ;;
  *) echo "set LOM_LLVM_MINGW to an llvm-mingw 20261215 ucrt toolchain" >&2; tc= ;;
esac
mkdir -p "$work/dl" "$work/deps"

fetch() {
  [ -f "$work/dl/$2" ] || curl -fL --retry 3 -o "$work/dl/$2" "$1"
  echo "$3  $work/dl/$2" | shasum -a 256 -c - >/dev/null
  tar -xf "$work/dl/$2" -C "$work/deps"
}

if [ -z "${LOM_LLVM_MINGW:-}" ]; then
  [ -n "$tc" ] || exit 1
  [ -d "$work/deps/$tc" ] || fetch "https://github.com/mstorsjo/llvm-mingw/releases/download/20261215/$tc.tar.xz" "$tc.tar.xz" "$tc_sum"
  LOM_LLVM_MINGW=$work/deps/$tc
fi
[ -d "$work/deps/SDL3-3.4.22" ] || fetch https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-devel-3.4.22-mingw.tar.gz SDL3.tar.gz ae41d22d9ce52214e9d691415caaa1205d9e3eedd0a903a87b0202dba73975c0
[ -d "$work/deps/zlib-1.3.1" ] || fetch https://zlib.net/fossils/zlib-1.3.1.tar.gz zlib.tar.gz 9a93b2b7dfdac77ceba5a558a580e74667dd6fede4585b91eefb60f03b72df23
export LOM_LLVM_MINGW
export LOM_SDL3="$work/deps/SDL3-3.4.22/x86_64-w64-mingw32"
export LOM_ZLIB="$work/deps/zlib-1.3.1"
# The connection library needs Windows Vista or later, so the XP package is built without online play.
if [ -n "${LOM_XP:-}" ]; then
  LOM_RTC=
elif [ -z "${LOM_RTC:-}" ]; then
  LOM_JOBS=$jobs LOM_MAP="-ffile-prefix-map=$LOM_LLVM_MINGW=llvm-mingw" \
    LOM_CMAKE_ARGS="-DCMAKE_TOOLCHAIN_FILE=$here/rtc-toolchain.cmake" sh "$repo/packaging/build-rtc.sh" "$work/deps"
  LOM_RTC=$work/deps/rtc
fi
export LOM_RTC

cmake -S "$repo/game" -B "$work/cmake" -DCMAKE_TOOLCHAIN_FILE="$here/toolchain.cmake" -DLOM_FIND_INSTALL=ON -DLOM_RTC="$LOM_RTC"
cmake --build "$work/cmake" --target lomse -j "$jobs"
python3 -B -I "$here/check_paths.py" "$work/cmake"

pkg=$work/package/lom-windows-x64
rm -rf "$work/package"
mkdir -p "$pkg/licences"
"$LOM_LLVM_MINGW/bin/llvm-strip" --strip-debug -o "$pkg/openlom.exe" "$work/cmake/lomse.exe"
cp "$LOM_SDL3/bin/SDL3.dll" "$pkg/"
python3 -B -I "$here/pe_checksum.py" "$pkg/openlom.exe" "$pkg/SDL3.dll"
cp "$work/deps/SDL3-3.4.22/LICENSE.txt" "$pkg/licences/SDL3.txt"
cp "$LOM_ZLIB/LICENSE" "$pkg/licences/zlib.txt"
cp "$LOM_LLVM_MINGW/LICENSE.TXT" "$pkg/licences/llvm-mingw.txt"
for f in MinGW-w64-runtime winpthreads; do cp "$LOM_LLVM_MINGW/x86_64-w64-mingw32/share/mingw32/COPYING.$f.txt" "$pkg/licences/$f.txt"; done
cp "$repo/third_party/libsmacker-76094fb/COPYING" "$pkg/licences/libsmacker.txt"
cp "$repo/third_party/zstd-1.5.7/LICENSE" "$pkg/licences/zstd.txt"
cp "$repo/third_party/monocypher-4.0.2/LICENCE.md" "$pkg/licences/monocypher.txt"
cp "$repo/third_party/miniz-3.1.2/LICENSE" "$pkg/licences/miniz.txt"
if [ -n "$LOM_RTC" ]; then
  for f in libdatachannel libjuice usrsctp plog mbedtls; do cp "$LOM_RTC/LICENSE-$f.txt" "$pkg/licences/$f.txt"; done
fi
python3 -B -I "$here/check_imports.py" "$LOM_LLVM_MINGW" "$LOM_SDL3" "$pkg/openlom.exe"
(cd "$work/package" && zip -qr lom-windows-x64.zip lom-windows-x64)
echo "$work/package/lom-windows-x64.zip"
