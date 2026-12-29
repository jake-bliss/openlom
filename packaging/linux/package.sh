#!/bin/sh
set -e
cd "$(dirname "$0")/../.."
repo=$(pwd)
out=${1:-$repo/build-linux}
mkdir -p "$out"
docker build --platform linux/amd64 -t lom-linux-package packaging/linux
docker run --rm --init --platform linux/amd64 -e LOM_JOBS -v "$repo":/src:ro -v "$out":/out lom-linux-package sh -c '
set -e
CC=clang CXX=clang++ LOM_JOBS=${LOM_JOBS:-6} sh /src/packaging/build-rtc.sh /out/deps
cmake -S /src/game -B /tmp/build -G Ninja -DLOM_RTC=/out/deps/rtc -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_ASM_COMPILER=clang -DCMAKE_PREFIX_PATH=/opt/sdl3
ninja -C /tmp/build -j${LOM_JOBS:-6}
d=/tmp/lomse-linux-x86_64
mkdir -p $d/lib
cp /tmp/build/lomse $d/
strip --strip-debug $d/lomse
cp -L /opt/sdl3/lib/libSDL3.so.0 $d/lib/
cp /opt/sdl3/LICENSE.txt $d/lib/SDL3-LICENSE.txt
cp /src/packaging/linux/README.txt $d/
mkdir $d/licences
cp /src/third_party/miniz-3.1.2/LICENSE $d/licences/miniz.txt
cp /src/third_party/zstd-1.5.7/LICENSE $d/licences/zstd.txt
cp /src/third_party/monocypher-4.0.2/LICENCE.md $d/licences/monocypher.txt
for f in libdatachannel libjuice usrsctp plog mbedtls; do cp /out/deps/rtc/LICENSE-$f.txt $d/licences/$f.txt; done
tar czf /out/lomse-linux-x86_64.tar.gz -C /tmp lomse-linux-x86_64
'
ls -l "$out/lomse-linux-x86_64.tar.gz"
