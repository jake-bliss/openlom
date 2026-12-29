# Mods for openlom

openlom runs your own copy of Lords of Magic Special Edition. A mod changes what it loads. Your game folder is never
changed: turn a mod off and the game is as it was.

## For players

### Adding a mod

1. On the main menu, choose **Mods**. If a mod replaced the menu and the button is gone, press **Ctrl+M**.
2. Choose **Add mod** and pick the mod's zip file, its `.lompack` file, or the `mod.ini` inside its folder.
3. Click the mod in the list, then **On/Off**.
4. Choose **Apply**. The game starts again with the mod on. If the mod has its own main menu, as GS5R3 does, a note
   about Ctrl+M appears first; choose **Apply** once more.

Only add mods from people you trust.

A build that offers **Get mods** can also download and install a mod for you. An installed mod starts switched off.

### The Mods screen

| Button | What it does |
| --- | --- |
| On/Off | Turns the chosen mod on or off |
| Up, Down | Moves it in the list; mods higher in the list win, but a mod's `after` and `requires` come before list order |
| Add mod | Adds a mod from your computer |
| Folder | Opens the folder your mods are kept in |
| Remove | Deletes the chosen mod; its saved games are kept |
| Apply | Saves your choice and starts the game again |
| Switch | Changes between Classic and Enhanced mode |
| Fixes | Turns single Enhanced fixes on or off. Those that change how the game plays are listed apart and start off; **Defaults** puts every fix back |
| Help | Opens this page on the web |

A mod that is on for the current game cannot be taken away while the game runs. It is marked, and goes the next time you
start the game.

### Saved games

Saved games made with mods that change the rules are kept apart, one set for each combination of mods. Your unmodded
saves are not touched, and they are there again when you turn the mods off. A mod that only changes pictures and sounds
uses your usual saves, unless its author asked for its own.

A scenario map you saved in the map editor is kept the same way: it is not offered while a mod with its own saves is on,
and it is there again when you turn the mod off.

### If the game will not start

- Hold **Shift** while the game starts to run it without mods.
- If a start with mods did not finish, openlom asks whether to start without them.
- If a script in a mod has an error, the first one is written to the game's log as
  `mods: first script error while starting: ...`.

### Fixes a mod leaves no place for

If a mod changes a script that an Enhanced fix needs, the Fixes screen shows that line as `--`. It cannot be switched
while the mod is on, and your own choice is kept for later.

## For creators

A mod is a folder named after its id, holding `mod.ini` and the files it changes. To share it, zip the folder.

A small example is in [`mods/sample/sample-hello`](../mods/sample/sample-hello): it adds a sign to the main menu. Copy
it, change the id in both the folder name and `mod.ini`, and add it with **Add mod**.

### mod.ini

One `key=value` a line. Lines starting with `#` or `;` are ignored.

| Key | Meaning |
| --- | --- |
| `format` | Required. Always `1` |
| `id` | Required. The same as the folder name |
| `name` | Required. Shown in the list |
| `version` | Required |
| `author` | Who made it |
| `description` | A short line about it |
| `kind` | `art` (pictures and sounds only), `data` (the default) or `total` (a whole-game mod; only one can be on) |
| `saves` | For `art` mods: `own` keeps saved games apart. `data` and `total` mods always have their own |
| `requires` | Ids of mods that must also be on, separated by commas |
| `conflicts` | Ids of mods that cannot be on at the same time |
| `after` | Ids of mods this one is applied after |
| `min_openlom` | The oldest openlom it works with, written `0.1.0` or `0.1.0-test3`. An older one does not load it |

### The files

The game's archives are `gs.mpq` (scripts), `pic.mpq`, `imp.mpq`, `sndfx.mpq` and `special.mpq`.

| In the mod folder | What it does |
| --- | --- |
| `gs.mpq/gs/...` (and the same for the others) | Replaces those single files inside the archive |
| `append/gs.mpq/gs/...` | Adds your text to the end of that script, so several mods can change one script |
| `replace/gs.mpq` | Replaces the whole archive with yours |
| `override.mpq`, `patch.mpq` | Your own archive of changed files; `override.mpq` is read first |
| `files/...` | Replaces loose files of the game folder, such as movies and music |

Prefer `append` for scripts. If two mods replace the same script, only the higher one counts, and a replaced script can
also stop Enhanced fixes that need it.

An `art` mod may hold only pictures and sounds. If it holds anything else it does not load.

### A mod with its own main menu

A menu script in a numbered copy, such as `newdlg5.gs`, is treated the same as `newdlg.gs`.

A mod that replaces `newdlg.gs` may leave no room for the Mods button. **Ctrl+M** at the main menu opens the Mods screen,
as long as the script still defines `newdlg`; the player is told so before turning such a mod on.

openlom knows the menu appeared when its own menu code runs. That needs a `newdlg.gs` that still defines `newdlg` with
`allocate_objects`, `free_objects` and `newgame_additems`, and the fonts and dialog operators the game's own menu uses.
A mod whose menu does not can never report it: its players are only asked about a problem if a script error is raised in
the first minute, so such a menu should raise none.

### Sharing

Share your own work only. Do not put the game's files in a mod you give out.

A large mod that ships whole archives can be packed as changes against the player's own game, so that the game itself is
never handed out. `tools/lompack.py make` builds such a `.lompack` file, and `tools/lompack.py check` compares one with
the mod it was made from. Both need a copy of the unchanged game and the `zstd` program.
A mod's own loose files, such as scenario maps, go in with `--files DIR` (`DIR/map/name.scn` is seen by the game only while
the mod is on), and notes for players with `--doc FILE`.
