# MoonLoader Device

Lets you use [MoonLoader](https://www.blast.hk/moonloader/) together with the upscaler of [SA Proper Shaders](https://www.patreon.com/djjr). Without this add-on, the upscaler is turned off as soon as [MoonLoader](https://www.blast.hk/moonloader/) is installed.

This is one part of [my custom GTA San Andreas mod set](https://github.com/Jorl17/gtasa-mods), the way in which I play the game.

## What you need

- GTA San Andreas **1.0 US** (`gta_sa.exe`). If you have the Steam or the Rockstar version, downgrade it to 1.0 US first.
- [Mod Loader](https://github.com/thelink2012/modloader) and an [ASI loader](https://github.com/ThirteenAG/Ultimate-ASI-Loader).
- [MoonLoader](https://www.blast.hk/moonloader/) 026.
- [SA Proper Shaders](https://www.patreon.com/djjr) 12-26 by Junior_Djjr and Jéssica Natália.
- [llvm-mingw](https://github.com/mstorsjo/llvm-mingw), to build the add-on. There is no finished file to download yet.

## Install

1. Install everything under "What you need".
2. Download this repository and build the add-on, see [Build and tests](#build-and-tests). You get the file `AppRecipes.MoonLoaderDevice.asi`.
3. Close the game. Make a new folder in `modloader`, for example `modloader/MoonLoader Device`, and copy `AppRecipes.MoonLoaderDevice.asi` into it.
4. Start the game. Then open `AppRecipes.MoonLoaderDevice.log`, which is in the same folder. The line `1.0.0 on: the game keeps its own device.` means that the add-on works.

To remove the add-on, delete that folder.

I normally install my whole game with [App Recipes](https://github.com/Jorl17/app-recipes), my personal installer. You do not need it here.

## How it works

**The problem.** [MoonLoader](https://www.blast.hk/moonloader/) puts an object of its own in front of the Direct3D 9 device, for scripts that draw on the screen. [Proper Shaders](https://www.patreon.com/djjr) turns its upscaler off when the device is not the original one of `d3d9.dll`. [HDR Output](https://github.com/Jorl17/gtasa-hdr-output) also needs the upscaler for its highlights.

**The fix.** [MoonLoader](https://www.blast.hk/moonloader/) first stores the device for itself and then gives its own object to the game. We remove the second step in memory, so the game keeps the original device.

**What no longer works.** Scripts still run, because [MoonLoader](https://www.blast.hk/moonloader/) runs them from `CGame::Process`. But the script events for drawing and for a lost device do not happen, so a script that draws on the screen with them shows nothing. [Project Birds](https://www.patreon.com/c/MrRealistic) does not use these events.

### Addresses in gta_sa.exe 1.0 US

We read, call or change these addresses:

| Address | Name in the source | What it is |
|---|---|---|
| `0xC97C28` | `(no name)` | the Direct3D device of the game, which we read to see whether we are early enough |

### Offsets in MoonLoader.asi 026

The offsets count from the start of the loaded file:

| Address | Name in the source | What it is |
|---|---|---|
| `0x386A` | `GIVE_OBJECT` | `mov [edi], eax`: the object becomes the device of the game |

## Build and tests

Put the `bin` folder of [llvm-mingw](https://github.com/mstorsjo/llvm-mingw) in `PATH` and run this in a shell such as [Git Bash](https://git-scm.com/downloads):

    sh build.sh

The test runs the function of your own `MoonLoader.asi` that creates the device, with a stand-in for Direct3D, before and after the change:

    test_moonloader_device.exe <MoonLoader.asi>

## Licence

GNU General Public License, version 3, see [LICENSE](LICENSE). GTA San Andreas belongs to Rockstar Games, and the other mods belong to their authors. This project has no connection to them.
