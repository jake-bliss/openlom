#!/bin/sh
set -eu
here=$(cd "$(dirname "$0")" && pwd)
repo=$(cd "$here/../.." && pwd)
work=${1:-$repo/build-windows-xp64}
: "${LOM_LLVM_MINGW:?set LOM_LLVM_MINGW to the llvm-mingw 20261215 ucrt toolchain for this computer}"
crt=llvm-mingw-20261215-msvcrt-ubuntu-22.04-x86_64
crt_sum=3977993456c53a4347f444c103d84db2dc05a83e358c3a30816601ed1ad6a9a7
mkdir -p "$work/dl" "$work/deps"
[ -f "$work/dl/$crt.tar.xz" ] || curl -fL --retry 3 -o "$work/dl/$crt.tar.xz" "https://github.com/mstorsjo/llvm-mingw/releases/download/20261215/$crt.tar.xz"
echo "$crt_sum  $work/dl/$crt.tar.xz" | shasum -a 256 -c - >/dev/null
tc=$work/deps/tc-msvcrt
rm -rf "$tc" "$work/deps/$crt"
tar -xf "$work/dl/$crt.tar.xz" -C "$work/deps"
cp -R "$LOM_LLVM_MINGW" "$tc"
rm -rf "$tc/generic-w64-mingw32/include" "$tc/x86_64-w64-mingw32/lib" "$tc/x86_64-w64-mingw32/share"
cp -R "$work/deps/$crt/generic-w64-mingw32/include" "$tc/generic-w64-mingw32/include"
cp -R "$work/deps/$crt/x86_64-w64-mingw32/lib" "$work/deps/$crt/x86_64-w64-mingw32/share" "$tc/x86_64-w64-mingw32/"
for d in "$tc"/lib/clang/*/lib/windows; do cp "$work/deps/$crt"/lib/clang/*/lib/windows/libclang_rt.builtins-x86_64.a "$d/"; done

: > "$work/xp.syms"
for n in AcquireSRWLockExclusive TryAcquireSRWLockExclusive ReleaseSRWLockExclusive WakeConditionVariable \
         WakeAllConditionVariable SleepConditionVariableSRW InitOnceExecuteOnce; do
  printf '%s lom_xp_%s\n__imp_%s __imp_lom_xp_%s\n' "$n" "$n" "$n" "$n" >> "$work/xp.syms"
done
for a in "$tc/x86_64-w64-mingw32/lib/libc++.a" "$tc"/lib/clang/*/lib/windows/libclang_rt.builtins-x86_64.a; do
  "$tc/bin/llvm-objcopy" --redefine-syms="$work/xp.syms" "$a"
done

LOM_XP=1 LOM_LLVM_MINGW=$tc sh "$here/build.sh" "$work"
pkg=$work/package/lom-windows-xp64
rm -rf "$pkg" "$pkg.zip"
mv "$work/package/lom-windows-x64" "$pkg"
sed 's/$/\r/' "$here/README-XP64.txt" > "$pkg/README-XP64.txt"
rm "$work/package/lom-windows-x64.zip"
python3 -B -I "$here/check_xp64.py" "$tc" "$pkg/openlom.exe" "$pkg/SDL3.dll"
(cd "$work/package" && zip -qr lom-windows-xp64.zip lom-windows-xp64)
echo "$work/package/lom-windows-xp64.zip"
