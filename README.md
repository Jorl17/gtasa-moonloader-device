# MoonLoader Device

[MoonLoader](https://www.blast.hk/moonloader/) leaves the graphics device alone, so the upscaler of [Proper Shaders](https://www.patreon.com/djjr) stays on.

An add-on for GTA San Andreas. It is part of [my custom GTA San Andreas mod set](https://github.com/Jorl17/gtasa-mods), the way in which I play the game. That repository lists all the parts.

## What you need

- GTA San Andreas **1.0 US** (`gta_sa.exe`). Other versions have other addresses, and Steam and Rockstar copies must be downgraded first.
- [Mod Loader](https://github.com/thelink2012/modloader) and an [ASI loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader).
- [MoonLoader](https://www.blast.hk/moonloader/) 026.
- [SA Proper Shaders](https://www.patreon.com/djjr) 12-26 by Junior_Djjr and Jéssica Natália.

## Install

1. Install everything under "What you need".
2. Build the add-on, see "Build". There are no ready builds here yet.
3. Close the game and put the `.asi` file into a new folder in `modloader`, for example `modloader/MoonLoader Device/`.
4. Start the game. The `.log` file next to the add-on says whether it works. To remove the add-on, delete the file again.

I install my own setup with [App Recipes](https://github.com/Jorl17/app-recipes), my personal tool that puts a whole modded game together from a recipe. You do not need it for this add-on.

## How it works

AppRecipes.MoonLoaderDevice.asi 1.0.0: leaves the Direct3D device of GTA San Andreas alone when MoonLoader is installed.

MoonLoader puts an object of its own in front of the Direct3D 9 device, for scripts that draw on the screen. Proper
Shaders turns its upscaler off when the device is not the one of d3d9.dll, and the frame alignment of HDR Output depends
on the upscaler.

MoonLoader stores the device for itself and then gives its own object to the game. We remove the second step, so the
game keeps the device. Scripts still run, because MoonLoader runs them from CGame::Process, but the script events for
drawing and for a lost device do not happen. [Project Birds](https://www.patreon.com/c/MrRealistic) uses none of them.

AppRecipes.MoonLoaderDevice.log, next to the .asi, contains whether the change was made.

## Build

`sh build.sh`, with the `bin` folder of [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) (i686) in `PATH`.

Tests: `test_moonloader_device.c`. The comment at the top of each one says how to run it.

## Licence

GNU General Public License, version 3, see [LICENSE](LICENSE). GTA San Andreas belongs to Rockstar Games, and the other mods to their authors. This project has no connection to them.
