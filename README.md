# Videogame AI project submission
the correct branch is `game`


# GFC to Linux
branch `engine` is only the engine without any game commits

Compiles for windows and linux targets using CMake.

The Windows target uses custom libraries:
mingw-w64 for stdlib
sdl-mingw instead of game/gfc/sdl
for gfx, image, mixer, and ttf, 

The Linux target
uses CMake's find_library to find the proper library

Both targets compile several libraries from source:
SDL_gfx
SDL_image
freetype
SDL_ttf
SDL_mixer


# Running on Linux
* must compile in an environment with sdl 1.2 source files (sdl 1.2 compat is not supported, only real sdl 1.2)
* make sure there is a link to game/images wherever the executable is
Replace the `# Running on Linux` section with this:

# Running on Linux
* must compile in an environment with real SDL 1.2 (sdl12-compat is not supported)
* make sure there is a link to game/images wherever the executable is
* the game needs an `arial.ttf` font next to the executable. No font is included in the repo, so link any TTF file to that name

## Building and running in distrobox (Ubuntu 22.04)
Ubuntu 22.04 ships real SDL 1.2 packages, so it avoids sdl12-compat.

Create the container once, from the host:
```
distrobox create -n sdl12 -i ubuntu:22.04
```

Enter it and install the build tools and SDL 1.2:
```
distrobox enter sdl12
sudo apt update
sudo apt install build-essential cmake libsdl1.2-dev libsdl-image1.2-dev fonts-dejavu-core just
```

Configure and build from the repository root, in a separate build directory:
```
just config-debug-linux
just build-debug-linux
```

Link the assets and a font into the build directory:
```
cd debug-linux
ln -s ../game/images images
```

Run the game from the build directory:
```
./pathfinder
```

If CMake reports a missing SDL 1.2 library, install the matching `libsdl*1.2-dev` package and run the configure step again. Delete `build-sdl12` first if the failed lookup is still cached.


# Linux: Currently Unsupported
* audio (not tested)

# Significant changes
## CFileMgr in gfc/include/FileMgr.h
CFileMgr is used by Graphics.cpp and Sound.cpp. The port defines GetFileMgr() which is a function returning a reference to a contained static CFileMgr in each file. Any code refering to the previous static c_filemgr is replaced with GetFileMgr()
## No console is opened in Linux
## Debug.h
./gfc/include/Debug.h contains logging utilities
