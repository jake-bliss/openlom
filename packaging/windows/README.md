# Windows x64 build

Cross-compiled with clang and mingw-w64. Tested from macOS arm64. Building on Windows itself is not supported.

Needs cmake 3.20 or later, python3, make, curl, zip and shasum.

    sh packaging/windows/build.sh [work-folder]

The result is `<work-folder>/package/lom-windows-x64.zip` (default work folder `build-windows`): `openlom.exe`, `SDL3.dll` and licences. It holds no game files. The player needs their own copy of the game. The program looks for an installed copy and asks for the folder if it finds none; `openlom.exe --game <folder>` or `LOM_GAME_DIR` names one and `openlom.exe --choose` asks again. Saves and settings go to a per-user folder and the game folder is not written to.

## Pinned versions

| Part | Version |
|---|---|
| llvm-mingw | 20261215, UCRT |
| SDL3 | 3.4.22 mingw |
| zlib | 1.3.1 |

The llvm-mingw version is pinned because the build depends on details of that release. It compiles for the `x86_64-pc-windows-cygnus` target, so that `long` is 64 bits and C++ names stay in the Itanium style, then links against mingw-w64 and UCRT. The mingw and SDL3 headers are copied with every `long` narrowed to 32 bits (`lp64_headers.py`), and the build checks structure layouts and imported functions against that assumption. A newer release can add headers or imports that these steps have not seen. To move the pin, change `build.sh` and run the whole build and the scenarios again.

On a Linux host set `LOM_LLVM_MINGW` to the matching Linux release of llvm-mingw. This is untested.

## Limits

Windows 10 or later, 64-bit. A crash writes a log to `%LOCALAPPDATA%\lomse\lomse.log`.

## Windows XP x64 package

    LOM_LLVM_MINGW=<the UCRT toolchain above> sh packaging/windows/build-xp64.sh [work-folder]

A second package, `<work-folder>/package/lom-windows-xp64.zip`, for Windows XP Professional x64 (NT 5.2, SP2). The normal package is not changed by it. The script downloads the msvcrt.dll release of the same llvm-mingw (`llvm-mingw-20261215-msvcrt-ubuntu-22.04-x86_64.tar.xz`, sha256 `3977993456c53a4347f444c103d84db2dc05a83e358c3a30816601ed1ad6a9a7`, same licences as the UCRT one), puts its libraries into a copy of the toolchain, and replaces the Vista lock calls of libc++ with stand-ins from `win_posix.c`.

`check_xp64.py` stops the build if `openlom.exe` or `SDL3.dll` imports anything that is not in `xp64_imports.txt`. That list was reviewed against:

- KERNEL32: Geoff Chappell's export table with the versions of each function, <https://www.geoffchappell.com/studies/windows/win32/kernel32/api/index.htm>
- the other system DLLs: the `.spec` files of ReactOS (commit 45216eb1b3a76ba0e5633803da55d81b969827cb), taking entries that apply to version 0x502 on x86-64. This is a secondary source, not a list taken from Microsoft's DLLs.

It has not been run on a real XP x64 computer. Known limits there:

- There is no online play: the connection library needs Windows Vista or later.
- Get mods needs `curl.exe`, which XP does not have. It says so; Add mod works with a downloaded file.
- XP ignores the UTF-8 setting of the manifest, so folder or user names with letters outside plain English may fail.
- A game folder or saves folder reached through a junction or link is refused.
- A crash writes its log to `%APPDATA%\lomse\lomse.log`.
