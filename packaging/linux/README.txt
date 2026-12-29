Lords of Magic native port, Linux x86-64.

Run ./lomse --game /path/to/your/Lords/of/Magic/folder
The folder is your own installed copy of the game, the one that holds lomse.exe. Without --game the game uses a complete
game folder it sits in, then the one it remembers, then looks for an installation, and asks you to pick the folder if it
finds none. ./lomse --choose asks again. SDL3 is included in lib/.
