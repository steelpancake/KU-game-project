
# GFC to Linux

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
* TODO: FileMgr path resolution is currently broken
* must cd into game/images so files can load
* must compile in an environment with sdl 1.2 source files

# Linux: Currently Unsupported
* audio (not tested)
* 

# Significant changes
* 
