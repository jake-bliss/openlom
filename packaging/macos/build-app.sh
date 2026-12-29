#!/bin/sh
set -eu

here=$(cd "$(dirname "$0")" && pwd)
root=$(cd "$here/../.." && pwd)
out=${1:-"$root/build/macos"}
jobs=${LOM_JOBS:-$(sysctl -n hw.ncpu)}
target=11.0

mkdir -p "$out"
out=$(cd "$out" && pwd)

sdl=${SDL3_PREFIX:-}
if [ -z "$sdl" ]; then
  sdl="$out/sdl"
  LOM_JOBS=$jobs sh "$here/build-sdl.sh" "$out"
fi

if [ -z "${LOM_RTC:-}" ]; then
  MACOSX_DEPLOYMENT_TARGET=$target LOM_JOBS=$jobs LOM_CMAKE_ARGS="-DCMAKE_OSX_DEPLOYMENT_TARGET=$target" \
    sh "$root/packaging/build-rtc.sh" "$out/deps"
  LOM_RTC=$out/deps/rtc
fi

cmake -S "$root/game" -B "$out/game" -DLOM_FIND_INSTALL=ON -DCMAKE_OSX_DEPLOYMENT_TARGET=$target \
  -DSDL3="$sdl/lib/libSDL3.dylib" -DSDL3_INCLUDE="$sdl/include" -DLOM_RTC="$LOM_RTC"
cmake --build "$out/game" -j "$jobs"

app="$out/Lords of Magic.app"
rm -rf "$app" "$out/lom.iconset"
mkdir -p "$app/Contents/MacOS" "$app/Contents/Frameworks" "$app/Contents/Resources" "$out/lom.iconset"
cp "$here/Info.plist" "$app/Contents/Info.plist"
number() { awk -v n="LOM_VERSION_$1" '$1 == "#define" && $2 == n { print $3 }' "$root/platform/include/lom_version.h"; }
test=$(number TEST)
plutil -replace CFBundleShortVersionString -string "$(number MAJOR).$(number MINOR).$(number PATCH)-test$test" "$app/Contents/Info.plist"
plutil -replace CFBundleVersion -string "$test" "$app/Contents/Info.plist"
cp "$out/game/lomse" "$app/Contents/MacOS/lomse"
mkdir "$app/Contents/Resources/licences"
cp "$root/third_party/miniz-3.1.2/LICENSE" "$app/Contents/Resources/licences/miniz.txt"
cp "$root/third_party/zstd-1.5.7/LICENSE" "$app/Contents/Resources/licences/zstd.txt"
cp "$root/third_party/monocypher-4.0.2/LICENCE.md" "$app/Contents/Resources/licences/monocypher.txt"
for f in libdatachannel libjuice usrsctp plog mbedtls; do
  cp "$LOM_RTC/LICENSE-$f.txt" "$app/Contents/Resources/licences/$f.txt"
done
cp -L "$sdl/lib/libSDL3.0.dylib" "$app/Contents/Frameworks/libSDL3.0.dylib"

python3 -B "$here/icon.py" "$out/lom.png"
for size in 16 32 128 256 512; do
  sips -z $size $size "$out/lom.png" --out "$out/lom.iconset/icon_${size}x${size}.png" >/dev/null
  double=$((size * 2))
  sips -z $double $double "$out/lom.png" --out "$out/lom.iconset/icon_${size}x${size}@2x.png" >/dev/null
done
iconutil -c icns -o "$app/Contents/Resources/lom.icns" "$out/lom.iconset"

bin="$app/Contents/MacOS/lomse"
lib="$app/Contents/Frameworks/libSDL3.0.dylib"
install_name_tool -id @rpath/libSDL3.0.dylib "$lib"
linked=$(otool -L "$bin" | awk '/libSDL3/ { print $1; exit }')
install_name_tool -change "$linked" @rpath/libSDL3.0.dylib "$bin"
otool -l "$bin" | awk '/cmd LC_RPATH/ { getline; getline; print $2 }' | while read -r path; do
  install_name_tool -delete_rpath "$path" "$bin"
done
install_name_tool -add_rpath @executable_path/../Frameworks "$bin"

codesign --force --sign - "$lib"
codesign --force --sign - "$app"
codesign --verify --deep --strict "$app"

if { otool -L "$bin" "$lib"; otool -l "$bin" "$lib"; } | grep -E '/opt/homebrew|/usr/local/(opt|lib|Cellar)'; then
  echo "the app still refers to a local library" >&2
  exit 1
fi
echo "built $app"
