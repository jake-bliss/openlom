# Third-party code

These pieces keep their own licences. The GPL in `LICENSE` covers this project's own contributions and does not replace
them.

| Piece | Where | In the built program | Licence |
|---|---|---|---|
| libsmacker 1.2.0, (c) 2012-2021 Greg Kennedy | `third_party/libsmacker-76094fb` | yes, linked statically | LGPL 2.1, `licenses/LGPL-2.1.txt` |
| zlib 1.0.7, (c) 1995-1998 Jean-loup Gailly and Mark Adler | `third_party/zlib-1.0.7` | yes, compiled into it | zlib, `licenses/zlib.txt` |
| miniz 3.1.2, (c) Rich Geldreich, Tenacious Software, RAD Game Tools and Valve | `third_party/miniz-3.1.2` | yes, compiled into it | MIT, `licenses/miniz.txt` |
| zstd 1.5.7, decompressor only, (c) Meta Platforms, Inc. and affiliates | `third_party/zstd-1.5.7` | yes, compiled into it | BSD 3-clause, `licenses/zstd.txt` |
| Monocypher 4.0.2, (c) 2017-2023 Loup Vaillant and others | `third_party/monocypher-4.0.2` | yes, compiled into it | BSD 2-clause or CC0, `licenses/monocypher.txt` |
| blast, (c) 2003-2013 Mark Adler | the `explode` decoder in `platform/src/lom_storm_sfile.c` and `tools/mpq_read.py` | yes | zlib, `licenses/blast.txt` |
| SDL 3, (c) Sam Lantinga | not in this repository; you install it or the build script downloads it | yes, loaded as a shared library | zlib, `licenses/SDL3.txt` |
| zlib from your system | not in this repository | macOS and Linux: loaded as a shared library | zlib |
| libdatachannel 0.25.0 and libjuice, (c) Paul-Louis Ageneau | downloaded by the macOS, Windows and Linux package builds | macOS, Windows and Linux: linked statically | MPL 2.0, copied into the download; source at https://github.com/paullouisageneau/libdatachannel, changed by packaging/patches/libdatachannel-mbedtls-full-write.patch (same licence) |
| usrsctp, (c) Randall Stewart and Michael Tuexen | downloaded with libdatachannel | macOS, Windows and Linux: linked statically | BSD 3-clause, copied into the download |
| plog, (c) Sergey Podobry | downloaded with libdatachannel | macOS, Windows and Linux: compiled in | MIT, copied into the download |
| Mbed TLS 3.6.8, (c) The Mbed TLS Contributors | downloaded by the macOS, Windows and Linux package builds | macOS, Windows and Linux: linked statically | Apache 2.0 or GPL 2.0 or later, copied into the download |
| zlib 1.3.1 | downloaded by the Windows build | Windows: compiled in | zlib, `licenses/zlib.txt` |
| mingw-w64 runtime, winpthreads and LLVM runtime libraries | part of the downloaded llvm-mingw toolchain | Windows: linked statically | their own notices, copied into the Windows zip |

The `explode` decoder is an altered version of blast: it was rewritten to fit the archive reader here and is not the
original software.

The zlib copy is version 1.0.7 because the program has to produce the same compressed data as the original game. That
version is old and has published security flaws. Only open save games and game data you trust.

## libsmacker and the LGPL

libsmacker is under the GNU Lesser General Public License, version 2.1, and is linked into the program. Its complete
source is in `third_party/libsmacker-76094fb`. You may change it and build the program again with your version by following
the build steps in the README.

It is not the upstream copy: `smacker.c` and `smk_malloc.h` were changed on 2026-12-28 so that a damaged or hostile movie
is refused or skipped. Each changed file says so at its top.

Anyone who passes on a built copy of the program must also pass on this notice and `licenses/LGPL-2.1.txt`, and offer
the source that builds that exact copy. For the purpose of the LGPL, you may modify the program for your own use and
reverse engineer it to debug your changes to libsmacker.
