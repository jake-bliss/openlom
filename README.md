# openlom

A rebuild of the program of Lords of Magic Special Edition (1998) as source code that runs natively on a modern
computer.

This project is unofficial. It is not affiliated with or endorsed by the owners of Lords of Magic. The game, its art,
sound, scripts and trademarks belong to their owners.

## Where it runs

| System | State |
|---|---|
| macOS on Apple silicon | The tested version. It has been played. It is the reference for the scenarios below. |
| Linux x86-64 | Early test build. The full comparison with the Mac build was last made for the second test build: in every scenario compared it drew the same pictures and followed the same timeline, apart from leftover memory in the trade window that players do not see. It has not been repeated since. Tested in containers and with automated runs without a screen. A real desktop, sound, window and the folder picker have not been tried. Needs glibc 2.38 or newer (Ubuntu 24.04, Debian 13). |
| Windows x64 | Early test build. Tested with automated runs under Wine without a screen. Our tests of it run under Wine; we have not tested it on a real Windows PC. |

The automated runs are new games, saving and loading, battles and sieges, spells, temples and faith, quests, trade,
prisoners and spies, city and army screens, a game won and a game lost. They compare this project's builds with each
other, not with the original game.
No arm64 download or build steps are offered yet.

## Get the game

You need a purchased copy of Lords of Magic Special Edition. It is sold on Steam and on GOG. There are no game files
here: no art, sound, scripts, maps or original programs. Do not ask for game files and do not post them.

The program reads the game's files, including some tables inside your `lomse.exe`, from your copy. It is tested with the
1998 Special Edition `lomse.exe` of the Steam release and of the CD version with the official 3.01 patch. The GOG release
should work, but it is untested.
The program tells you if yours is a different one.

The Steam and GOG installers are made for Windows. On a Mac or Linux, install the game with something that can run them,
such as Steam's compatibility tool, CrossOver or Wine, or copy an installed game folder from a Windows PC. The folder
you need is the one that holds `lomse.exe` and the `.mpq` files.

## Download and play

Ready-made test builds are on the [Releases](../../releases) page, marked as pre-releases. They hold no game files, so
you still need your own copy of the game.

### Mac (Apple silicon)

1. Download the file ending in `macos-arm64.zip`, double-click it and move Lords of Magic to Applications.
2. Open it once. The app is not signed with an Apple developer identity and is not notarised, so macOS will refuse.
   Close the warning.
3. Open System Settings, then Privacy & Security, scroll to the message about Lords of Magic and choose Open Anyway.

### Windows (x64, Windows 10 or later, early test build)

1. Download the file ending in `windows-x64.zip`, right-click it and choose Extract All.
2. Open the folder and start `openlom.exe`. Keep the files in that folder together.
3. Windows SmartScreen will warn you, because the program is not signed. Choose More info, then Run anyway.

### Linux (x86-64, early test build)

1. Download the file ending in `linux-x86_64.tar.gz`.
2. Unpack it with `tar xzf` followed by the file name.
3. Go into the folder and run `./lomse`. It needs glibc 2.38 or newer (Ubuntu 24.04, Debian 13).

Only run a build you downloaded from this repository. `SHA256SUMS` on the same page lets you check that your download
is complete.

## Run and choose your game folder

Start the program; on a Mac, open the app. It takes the first of these that holds a whole game (`lomse.exe`, `gs.mpq`,
`imp.mpq`, `pic.mpq`, `sndfx.mpq` and the `map` folder):

1. The folder the program is in, or the folder above that one. On a Mac, the folder the app is in, or the folder above
   it.
2. The folder you chose before, or that it found before.
3. The usual Steam, GOG and Wine places.

If there is none, it asks you to choose a folder, and remembers your choice.

To be asked for a folder, start the program with `--choose`. Cancel keeps the folder you had and closes the program.
The ways to type it:

- Linux: `./lomse --choose`

- Windows: make a shortcut to `openlom.exe`, open the shortcut's Properties, and type ` --choose` at the end of Target.
- macOS: in Terminal, `open "/path/to/Lords of Magic.app" --args --choose`.

On a Mac the program does not look for a game by itself in Downloads, Documents or Desktop. If you want it to use the
folder it sits in, move the app and the game somewhere else first, with Finder. A folder you choose yourself may be
anywhere.

On any system you can name the folder yourself, with `--game "/path/to/your/game"` or by setting `LOM_GAME_DIR`.

To keep a second copy of the game for experiments, copy the whole game folder, then put the program's folder inside the
copy, or choose the copy with `--choose`.
A program that sits in or just under a game folder uses that folder on every start, whatever you chose before.

It opens as a borderless full screen window. Set `LOM_WINDOW_MODE=windowed` or `LOM_WINDOW_MODE=fullscreen` to change
that.

## Classic and Enhanced

There are two ways to play. **Classic** plays as the original does. **Enhanced** adds fixes, most of them small
conveniences, among them an autosave at every turn. One balance change is offered and is off unless you choose it.

A new player starts in Enhanced. So does anyone coming from an earlier test build who never chose a mode. Classic is one
click away: choose **Mods** on the main menu, then **Switch**. **Fixes** on the same screen turns single fixes on or off.

## Mods

**Mods** on the main menu (or Ctrl+M there, for a mod whose own menu has no button) lists your mods. **Add mod** adds one
from your computer, **Get mods** downloads one from the list on [lordsofmagic.net](https://lordsofmagic.net), and
**Apply** starts the game again with your choice. If the mod has its own main menu, as GS5R3 does,
a note about Ctrl+M appears first; choose **Apply** once more. A newly installed mod starts switched off. Your game folder is never
changed. Only add mods from people you trust.

GS5R3, the large mod by Mantera, is offered through Get mods, from
[openlom-mods](https://github.com/jake-bliss/openlom-mods). It is Mantera's work; see
[Mantera's site](http://mantera.xorgate.com/website.html). It is not part of this repository or its downloads.

How mods work, how saved games are kept apart, and how to make one are in [docs/mods.md](docs/mods.md).

## Playing with a friend (early test)

Choose Multiplay on the main menu. One of you hosts and gets a code; the other joins with it. You take turns, one at a
time. You both need the same version of openlom, the same game files, mode, mods and settings for the fixes that change
play; the mode and the fixes are locked during a match. Trading between two
people is not available yet. Play only with friends you trust: your game loads what theirs sends and cannot check all of
it. The release notes say how to send a log when something goes wrong.

## Saved games

When the program has found or been told your game folder, it does not write into it. Saves and settings go to the `game`
folder inside:

- macOS: `~/Library/Application Support/lom-native/Lords of Magic/`
- Linux: `~/.local/share/lom-native/Lords of Magic/`
- Windows: `%APPDATA%\lom-native\Lords of Magic\`

Saves already in your game folder are still listed. Set `LOM_USER_DIR` to keep them somewhere else.

A program built without the folder search, and started from inside the game folder without `--game`, saves into that
folder. Keep a backup of it.

## Build on macOS

Install the Xcode command line tools and CMake:

    xcode-select --install
    brew install cmake

Then, in this folder:

    sh packaging/macos/build-app.sh

The script downloads SDL 3, builds it, and builds the app `build/macos/Lords of Magic.app`.

## Build on Linux (early test build)

Tested on Debian trixie. You need SDL 3.4.22 or later, and the build stops with a message if yours is older. Install
the tools:

    sudo apt install clang lld llvm cmake ninja-build python3 pkg-config zlib1g-dev curl ca-certificates

SDL 3 in Debian trixie and in older releases is older than 3.4.22. If your system has 3.4.22 or later, install its
development package (`libsdl3-dev`) and skip the next step. Otherwise build SDL 3 yourself. These are the libraries it
needs for windows and sound:

    sudo apt install make libx11-dev libxext-dev libxrandr-dev libxcursor-dev libxfixes-dev libxi-dev libxss-dev \
        libxtst-dev libxkbcommon-dev libwayland-dev wayland-protocols libwayland-bin libdecor-0-dev libdrm-dev \
        libgbm-dev libegl1-mesa-dev libgl1-mesa-dev libgles2-mesa-dev libasound2-dev libpulse-dev libpipewire-0.3-dev \
        libdbus-1-dev libudev-dev libibus-1.0-dev
    sh packaging/linux/build-sdl.sh "$HOME/sdl3"

Then, in this folder:
    cmake -S game -B build-linux -G Ninja -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_ASM_COMPILER=clang -DCMAKE_PREFIX_PATH="$HOME/sdl3" -DLOM_FIND_INSTALL=ON
    ninja -C build-linux

The program is `build-linux/lomse`. All three compiler settings are needed.

## Build for Windows (early test build)

The Windows program is cross-built on a Mac. Building on a Windows PC is not supported or tested. You need CMake 3.20 or
later, Python 3, `make`, `curl` and `zip`:

    sh packaging/windows/build.sh

The script downloads its compiler, SDL 3 and zlib, and writes `build-windows/package/lom-windows-x64.zip`. Unzip it on
the PC and keep the files together.

## Differences from the original

- Multiplayer is an early test.
- It is a 64-bit program that uses SDL 3 for the window, input and sound.
- Videos are played by libsmacker, so they may look or sound slightly different.
- The program does not use the Windows registry. Your game options and saved games are kept in your own folder, not
  beside the program, so they stay when you update.
- It is not finished. Expect bugs and crashes, and save often.

Several Enhanced fixes follow ideas from the 3.02 Unofficial Patch by Ascension64. The Enhanced fixes repeat a few
short lines of the game's own scripts where they have to replace them or work the same way. The rest is our own work.

## Report a bug

Open an issue in this repository and say:

- what you did, step by step, and what happened;
- what the original game does, if you know;
- your system, its version and your computer;
- the text the program printed in the terminal, if it stopped.

Do not attach any file from the game or your game folder, and no screenshots of the game's art. Keep a saved game from
just before the problem, so you can try a fix on it.

## Licence

This project's own contributions are offered under the GNU General Public License, version 3, see
[LICENSE](LICENSE). That covers only what this project's contributors wrote and can license.

The game, its art, sound, scripts and trademarks belong to their owners. The source here was rebuilt from the game's
program, and the licence gives no rights to that program or to anything else of theirs.

libsmacker, zlib, miniz, zstd, Monocypher, the blast decoder and SDL 3 keep their own licences. They are listed in
[THIRD_PARTY.md](THIRD_PARTY.md), with the full texts in `licenses/`.
