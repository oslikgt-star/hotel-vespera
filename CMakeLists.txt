cmake_minimum_required(VERSION 3.18)
project(HotelVespera VERSION 0.2.0 LANGUAGES C CXX)

# HOTEL VÉSPERA - native C++ / SDL2 edition.
# Android builds use cmake/android-toolchain.cmake (Android NDK r26+);
# desktop Linux builds are supported for automated tests and screenshots.

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

option(HOTEL_BUILD_SDL2 "Build the bundled SDL2 source for Android (third_party/SDL2)" ON)

set(HOTEL_SOURCES
  src/main.cpp
  src/Game.cpp
  src/DocumentReader.cpp
  src/Graphics.cpp
  src/Player.cpp
  src/CameraSystem.cpp
  src/PowerSystem.cpp
  src/LuciditySystem.cpp
  src/NightManager.cpp
  src/EnemyManager.cpp
  src/Elias.cpp
  src/Helena.cpp
  src/Artur.cpp
  src/Guest.cpp
  src/AudioManager.cpp
  src/SaveSystem.cpp
)

if(HOTEL_ANDROID_BUILD)
  set(HOTEL_ANDROID ON)

  # --- SDL2 (built from third_party/SDL2) --------------------------------
  if(HOTEL_BUILD_SDL2)
    if(NOT EXISTS "${CMAKE_SOURCE_DIR}/third_party/SDL2/CMakeLists.txt")
      message(FATAL_ERROR "third_party/SDL2 is missing. Run scripts/fetch-sdl2.sh first.")
    endif()
    set(SDL_SHARED ON CACHE BOOL "" FORCE)
    set(SDL_STATIC OFF CACHE BOOL "" FORCE)
    set(SDL_TEST OFF CACHE BOOL "" FORCE)
    set(SDL_TEST_LIBS OFF CACHE BOOL "" FORCE)
    add_subdirectory(third_party/SDL2 "${CMAKE_BINARY_DIR}/sdl2" EXCLUDE_FROM_ALL)
    # Make sure the library is a plain libSDL2.so with an unversioned DT_NEEDED.
    target_link_options(SDL2 PRIVATE "-Wl,-soname,libSDL2.so")
    set(HOTEL_SDL2_TARGET SDL2)
    set(HOTEL_SDL2_INCLUDE "${CMAKE_SOURCE_DIR}/third_party/SDL2/include")
  else()
    find_library(HOTEL_SDL2_LIBRARY NAMES SDL2 REQUIRED)
    set(HOTEL_SDL2_TARGET "${HOTEL_SDL2_LIBRARY}")
    set(HOTEL_SDL2_INCLUDE "${CMAKE_SOURCE_DIR}/third_party/SDL2/include")
  endif()

  add_library(main SHARED ${HOTEL_SOURCES})
  target_include_directories(main PRIVATE include "${HOTEL_SDL2_INCLUDE}")
  target_compile_definitions(main PRIVATE HOTEL_ANDROID_APP=1 HOTEL_VERSION="${PROJECT_VERSION}")
  target_compile_options(main PRIVATE -Wall -Wextra -Wno-unused-parameter)
  target_link_libraries(main PRIVATE ${HOTEL_SDL2_TARGET} log android)
  target_link_options(main PRIVATE "-Wl,-soname,libmain.so")
  set_target_properties(main PROPERTIES PREFIX "lib" OUTPUT_NAME "main")

else()
  # --- Desktop (Linux) build for tests, screenshots and development ------
  find_package(PkgConfig QUIET)
  if(PkgConfig_FOUND)
    pkg_check_modules(SDL2 REQUIRED IMPORTED_TARGET sdl2)
    set(HOTEL_DESKTOP_SDL2 PkgConfig::SDL2)
  else()
    find_package(SDL2 REQUIRED)
    set(HOTEL_DESKTOP_SDL2 SDL2::SDL2)
  endif()

  add_executable(hotel_vespera ${HOTEL_SOURCES})
  target_include_directories(hotel_vespera PRIVATE include)
  target_compile_definitions(hotel_vespera PRIVATE HOTEL_DESKTOP_APP=1 HOTEL_VERSION="${PROJECT_VERSION}" HOTEL_SOURCE_ASSETS_DIR="${CMAKE_SOURCE_DIR}/assets")
  target_compile_options(hotel_vespera PRIVATE -Wall -Wextra -Wno-unused-parameter)
  target_link_libraries(hotel_vespera PRIVATE ${HOTEL_DESKTOP_SDL2})
endif()
