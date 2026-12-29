#!/bin/sh
# build-rtc.sh OUTDIR: builds libdatachannel (MPL-2.0) on Mbed TLS (Apache-2.0) as static libraries into OUTDIR/rtc
set -eu
rtc_tag=v0.25.0
rtc_commit=af4d275e6a61ba3da7ed83dec8d2edb63f51a2bc
tls_version=3.6.8
tls_sha256=bc54b818e87f49c0b3281dd85d24adaede0e63b4e822e3fbd49c005a38b9595b

out=${1:?usage: build-rtc.sh OUTDIR}
mkdir -p "$out"
out=$(cd "$out" && pwd)
jobs=${LOM_JOBS:-4}
rtc="$out/rtc"
patch=$(cd "$(dirname "$0")" && pwd)/patches/libdatachannel-mbedtls-full-write.patch
if command -v sha256sum >/dev/null; then sum=sha256sum; else sum="shasum -a 256"; fi
stamp=$($sum "$patch" | cut -d' ' -f1)
if [ -f "$rtc/lib/libdatachannel-static.a" ] && [ "$(cat "$rtc/openlom-patch.sha256" 2>/dev/null)" = "$stamp" ]; then exit 0; fi
rm -f "$rtc/openlom-patch.sha256" "$rtc/lib/libdatachannel-static.a"
work="$out/work"
mkdir -p "$work"
tarball="$work/mbedtls-$tls_version.tar.bz2"
[ -f "$tarball" ] || curl -fsSL --retry 3 -o "$tarball" \
  "https://github.com/Mbed-TLS/mbedtls/releases/download/mbedtls-$tls_version/mbedtls-$tls_version.tar.bz2"
echo "$tls_sha256  $tarball" | $sum -c -
tar -xjf "$tarball" -C "$work"
config="$work/mbedtls-$tls_version/include/mbedtls/mbedtls_config.h"
sed 's|^#define MBEDTLS_SELF_TEST|//#define MBEDTLS_SELF_TEST|' "$config" > "$config.new" && mv "$config.new" "$config"
[ -d "$work/libdatachannel" ] || git clone -q --depth 1 --branch $rtc_tag \
  https://github.com/paullouisageneau/libdatachannel.git "$work/libdatachannel"
[ "$(git -C "$work/libdatachannel" rev-parse HEAD)" = $rtc_commit ]
git -C "$work/libdatachannel" checkout -q -- src
git -C "$work/libdatachannel" apply "$patch"
git -C "$work/libdatachannel" submodule update -q --init --depth 1 deps/libjuice deps/usrsctp deps/plog

common="-DCMAKE_BUILD_TYPE=Release -DCMAKE_INSTALL_PREFIX=$rtc -DCMAKE_INSTALL_LIBDIR=lib -DCMAKE_PREFIX_PATH=$rtc"
# The libraries keep __FILE__ strings, so the folders of the building computer are renamed.
defs="-DMBEDTLS_SSL_DTLS_SRTP -ffile-prefix-map=$out=rtc ${LOM_MAP:-}"
cmake -S "$work/mbedtls-$tls_version" -B "$work/tls-build" $common "-DCMAKE_C_FLAGS=$defs" "-DCMAKE_CXX_FLAGS=$defs" ${LOM_CMAKE_ARGS:-} \
  -DENABLE_TESTING=OFF -DENABLE_PROGRAMS=OFF
cmake --build "$work/tls-build" -j "$jobs"
cmake --install "$work/tls-build"
cmake -S "$work/libdatachannel" -B "$work/rtc-build" $common "-DCMAKE_C_FLAGS=$defs -UNOMINMAX" "-DCMAKE_CXX_FLAGS=$defs" ${LOM_CMAKE_ARGS:-} \
  -DUSE_MBEDTLS=ON -DNO_MEDIA=ON -DNO_EXAMPLES=ON -DNO_TESTS=ON -DBUILD_SHARED_LIBS=OFF -DCMAKE_FIND_ROOT_PATH="$rtc"
cmake --build "$work/rtc-build" -j "$jobs" --target datachannel-static
cp "$work/rtc-build/libdatachannel-static.a" "$work/rtc-build/deps/libjuice/libjuice-static.a" "$rtc/lib/" 2>/dev/null ||
  cp "$work/rtc-build/libdatachannel-static.a" "$rtc/lib/"
find "$work/rtc-build/deps" -name '*.a' -exec cp {} "$rtc/lib/" \;
cp -R "$work/libdatachannel/include/rtc" "$rtc/include/"
cp "$work/libdatachannel/LICENSE" "$rtc/LICENSE-libdatachannel.txt"
cp "$work/libdatachannel/deps/libjuice/LICENSE" "$rtc/LICENSE-libjuice.txt"
cp "$work/libdatachannel/deps/usrsctp/LICENSE.md" "$rtc/LICENSE-usrsctp.txt"
cp "$work/libdatachannel/deps/plog/LICENSE" "$rtc/LICENSE-plog.txt"
cp "$work/mbedtls-$tls_version/LICENSE" "$rtc/LICENSE-mbedtls.txt"
echo "#define OPENLOM_RTC_PATCHED 1" > "$rtc/include/rtc/openlom_patch.h"
echo "$stamp" > "$rtc/openlom-patch.sha256"
