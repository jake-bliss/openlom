openlom: test build for Windows XP x64

This is an early test. It has not been run on a real XP computer yet.
You need your own copy of Lords of Magic Special Edition.

1. You need Windows XP Professional x64 Edition with Service Pack 2.
2. Extract ALL files from the zip into a normal folder, for example C:\openlom.
   Use only plain English letters in the folder names.
3. Open a Command Prompt, go to that folder and type:

       openlom.exe --game "D:\path\to\your\game"

   Put the folder where your game is between the quotes.
4. To add a mod, download its file yourself and use Add mod on the Mods screen.
   Get mods does not work on XP, because it needs a program called curl.
   This XP build has no online play, so the multiplayer in the other test4
   builds is not in it.
5. If something goes wrong, send this file:

       %APPDATA%\lomse\lomse.log

   You can paste that line into the address bar of any folder window.
   Copy the file before you start the game again, or it is written over.
