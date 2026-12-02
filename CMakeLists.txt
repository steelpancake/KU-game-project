cmake_minimum_required(VERSION 3.16)
project(pathfinder VERSION 0.0.1 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


option(PATHFINDER_SHARED "Build third-party libraries as DLLs" ON)
if(PATHFINDER_SHARED)
  set(DEP_LIB_TYPE SHARED)
else()
  set(DEP_LIB_TYPE STATIC)
endif()

# WARNING: Imports from ./game/gfc/sdl/include, which is not the actual SDL we are using
# 

#
#  GFC
#

set(GFC_DIR ${CMAKE_SOURCE_DIR}/gfc)

add_library(gfc STATIC
    ${GFC_DIR}/Graphics.cpp
    ${GFC_DIR}/Sound.cpp
    ${GFC_DIR}/Game.cpp
    ${GFC_DIR}/GameApp.cpp
    ${GFC_DIR}/SDL_collide.cpp
    ${GFC_DIR}/Sprite.cpp
    ${GFC_DIR}/SpriteOval.cpp
    ${GFC_DIR}/SpriteRect.cpp
    ${GFC_DIR}/SpriteText.cpp
    ${GFC_DIR}/pch.cpp
)

target_include_directories(gfc PUBLIC
    # WARNING: this import should not be here, but sdl_net.h is here
    ${GFC_DIR}/sdl/include
    ${GFC_DIR}/include
    ${GFC_DIR}
)

if(WIN32)
  target_compile_options(gfc PRIVATE
    -fpermissive -Wl,--export-all-symbols -municode)
else()
  target_compile_options(gfc PRIVATE
    -fpermissive -Wl,--export-all-symbols)
endif()

target_compile_definitions(gfc PRIVATE
  $<$<CONFIG:Debug>:DEBUG_BUILD>
)



#
#  micropather
#

set(MICROPATHER_DIR ${CMAKE_SOURCE_DIR}/game/micropather)

#
# Game
#

if(WIN32)
add_executable(pathfinder
    game/main.cpp
    game/MyGame.cpp
    game/Entity.cpp
    game/Enemy.cpp
    game/Tiles.cpp
    game/Bullet.cpp
    game/tinyxml2.cpp
  ${MICROPATHER_DIR}/micropather.cpp
    game/winmain.cpp
)
target_link_options(pathfinder PRIVATE -mwindows)
else()
add_executable(pathfinder
    game/main.cpp
    game/MyGame.cpp
    game/Entity.cpp
    game/Enemy.cpp
    game/Tiles.cpp
    game/Bullet.cpp
    game/tinyxml2.cpp
  ${MICROPATHER_DIR}/micropather.cpp
)
endif()

target_include_directories(pathfinder PRIVATE
    game
    ${GFC_DIR}/include
  ${MICROPATHER_DIR}/
)

target_link_libraries(pathfinder PRIVATE
    SDLmain gfc
)

target_compile_definitions(pathfinder PRIVATE
  $<$<CONFIG:Debug>:DEBUG_BUILD>
)


target_compile_options(pathfinder PRIVATE
-fpermissive -Wl,--export-all-symbols)

#
# SDL
#

if(WIN32)
  set(SDL_DIR ${GFC_DIR}/SDL_mingw)
  set(SDL_INCLUDE_DIR ${SDL_DIR}/include/SDL)
  set(SDL_LINK_DIR ${SDL_DIR}/lib)
  
  target_include_directories(gfc PUBLIC ${SDL_INCLUDE_DIR}/)
  target_link_directories(gfc PUBLIC ${SDL_LINK_DIR}/)
  
  add_custom_command(TARGET pathfinder POST_BUILD
      COMMAND ${CMAKE_COMMAND} -E copy_if_different
      ${SDL_DIR}/bin/SDL.dll
              $<TARGET_FILE_DIR:pathfinder>)
else()
  #set(SDL_DIR ${CMAKE_SOURCE_DIR}/SDL-1.2)
  #set(SDL_INCLUDE_DIR ${SDL_DIR}/include)

  # --- SDL 1.2 -----------------------------------------------------------
  # Try the sdl12-compat name first, then the classic SDL 1.2 name.
  find_library(SDL_LIB_A NAMES SDL-1.2)
  find_library(SDL_LIB_B NAMES SDL)
  
  find_path(SDL_INCLUDE_DIR NAMES SDL.h
            PATH_SUFFIXES SDL SDL-1.2 SDL12)
  
  # Pick the first one that was found and store it in a single variable.
  set(SDL_LIBRARY "")
  if(SDL_LIB_A)
    set(SDL_LIBRARY ${SDL_LIB_A})
  elseif(SDL_LIB_B)
    set(SDL_LIBRARY ${SDL_LIB_B})
  endif()
  
  if(NOT SDL_LIBRARY OR NOT SDL_INCLUDE_DIR)
    message(FATAL_ERROR "SDL 1.2 not found. Set SDL_LIBRARY and SDL_INCLUDE_DIR manually.")
  endif()
  
  message(STATUS "SDL library: ${SDL_LIBRARY}")
  message(STATUS "SDL include: ${SDL_INCLUDE_DIR}")
  
  target_include_directories(gfc PRIVATE ${SDL_INCLUDE_DIR})
  target_link_libraries(gfc PRIVATE ${SDL_LIBRARY})
  
endif()

#
# FreeType (built from source)
#

set(FT_DISABLE_ZLIB     ON)
set(FT_DISABLE_BZIP2    ON)
set(FT_DISABLE_PNG      ON)
set(FT_DISABLE_HARFBUZZ ON)
set(FT_DISABLE_BROTLI   ON)

set(BUILD_SHARED_LIBS ${PATHFINDER_SHARED})
add_subdirectory(${GFC_DIR}/freetype)

#
# SDL_ttf
#

set (SDLTTF_DIR ${GFC_DIR}/SDL_ttf)

add_library(sdl_ttf ${DEP_LIB_TYPE}
  ${SDLTTF_DIR}/SDL_ttf.c
)

target_include_directories(sdl_ttf PUBLIC
  ${SDLTTF_DIR}/
  ${SDL_INCLUDE_DIR}/
)

target_link_directories(sdl_ttf PRIVATE ${SDL_LINK_DIR})
target_link_libraries(sdl_ttf PUBLIC freetype PRIVATE SDL)

#
# SDL_gfx
#

set(SDLGFX_DIR ${GFC_DIR}/SDL_gfx)

add_library(sdl_gfx ${DEP_LIB_TYPE}
  ${SDLGFX_DIR}/SDL_framerate.c
  ${SDLGFX_DIR}/SDL_gfxBlitFunc.c
  ${SDLGFX_DIR}/SDL_gfxPrimitives.c
  ${SDLGFX_DIR}/SDL_imageFilter.c
  ${SDLGFX_DIR}/SDL_rotozoom.c
)

target_include_directories(sdl_gfx PUBLIC ${SDLGFX_DIR}
  ${SDL_INCLUDE_DIR}/
)
target_link_directories(sdl_gfx PRIVATE ${SDL_LINK_DIR}/)
target_link_libraries(sdl_gfx PRIVATE SDL)



#
# SDL_image
#

set(SDLIMAGE_DIR ${GFC_DIR}/SDL_image)

add_library(sdl_image ${DEP_LIB_TYPE}
  ${SDLIMAGE_DIR}/IMG.c
  ${SDLIMAGE_DIR}/IMG_png.c
  ${SDLIMAGE_DIR}/IMG_bmp.c
  ${SDLIMAGE_DIR}/IMG_gif.c
  ${SDLIMAGE_DIR}/IMG_jpg.c
  ${SDLIMAGE_DIR}/IMG_lbm.c
  ${SDLIMAGE_DIR}/IMG_pcx.c
  ${SDLIMAGE_DIR}/IMG_pnm.c
  ${SDLIMAGE_DIR}/IMG_tga.c
  ${SDLIMAGE_DIR}/IMG_tif.c
  ${SDLIMAGE_DIR}/IMG_webp.c
  ${SDLIMAGE_DIR}/IMG_xcf.c
  ${SDLIMAGE_DIR}/IMG_xpm.c
  ${SDLIMAGE_DIR}/IMG_xv.c
  ${SDLIMAGE_DIR}/IMG_xxx.c
)

target_include_directories(sdl_image PUBLIC ${SDLIMAGE_DIR}
  ${SDL_INCLUDE_DIR}/
)

target_compile_definitions(sdl_image PRIVATE LOAD_PNG)
target_compile_options(sdl_image PRIVATE -Wno-incompatible-pointer-types)
if(WIN32)
  target_link_directories(sdl_image PRIVATE /usr/x86_64-w64-mingw32/lib)
  target_include_directories(sdl_image PRIVATE /usr/x86_64-w64-mingw32/include)
else()
endif()
target_link_libraries(sdl_image PRIVATE png z SDL)


target_link_directories(sdl_image PRIVATE ${SDL_LINK_DIR}/)
target_link_libraries(sdl_image PRIVATE SDL)


#
# SDL_mixer 
#

set(SDLMIXER_DIR ${GFC_DIR}/SDL_mixer)

add_library(sdl_mixer ${DEP_LIB_TYPE}
  ${SDLMIXER_DIR}/dynamic_flac.c
  ${SDLMIXER_DIR}/dynamic_fluidsynth.c
  ${SDLMIXER_DIR}/dynamic_mod.c
  ${SDLMIXER_DIR}/dynamic_mp3.c
  ${SDLMIXER_DIR}/dynamic_ogg.c
  ${SDLMIXER_DIR}/effect_position.c
  ${SDLMIXER_DIR}/effects_internal.c
  ${SDLMIXER_DIR}/effect_stereoreverse.c
  ${SDLMIXER_DIR}/fluidsynth.c
  ${SDLMIXER_DIR}/load_aiff.c
  ${SDLMIXER_DIR}/load_flac.c
  ${SDLMIXER_DIR}/load_ogg.c
  ${SDLMIXER_DIR}/load_voc.c
  ${SDLMIXER_DIR}/mixer.c
  ${SDLMIXER_DIR}/music.c
  ${SDLMIXER_DIR}/music_cmd.c
  ${SDLMIXER_DIR}/music_flac.c
  ${SDLMIXER_DIR}/music_mad.c
  ${SDLMIXER_DIR}/music_mod.c
  ${SDLMIXER_DIR}/music_modplug.c
  ${SDLMIXER_DIR}/music_ogg.c
)

target_include_directories(sdl_mixer PUBLIC ${SDLMIXER_DIR}
  ${SDL_INCLUDE_DIR}/
)

target_link_directories(sdl_mixer PRIVATE ${SDL_LINK_DIR}/)
target_link_libraries(sdl_mixer PRIVATE SDL)

set(MINGW_BIN /usr/x86_64-w64-mingw32/bin)

if(WIN32)
add_custom_command(TARGET pathfinder POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    ${MINGW_BIN}/libpng16-16.dll
    ${MINGW_BIN}/libssp-0.dll
    ${MINGW_BIN}/zlib1.dll
    $<TARGET_FILE_DIR:pathfinder>)

add_custom_command(TARGET pathfinder POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
    $<TARGET_RUNTIME_DLLS:pathfinder>
    $<TARGET_FILE_DIR:pathfinder>
    COMMAND_EXPAND_LISTS)
endif()

set_target_properties(sdl_ttf sdl_gfx sdl_image PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

target_link_libraries(gfc PUBLIC SDLmain sdl_ttf sdl_gfx sdl_image sdl_mixer SDL)
