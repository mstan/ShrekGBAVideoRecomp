cmake_minimum_required(VERSION 3.20)
project(ShrekMovieRecomp VERSION 0.0.3 LANGUAGES C CXX)
set(GBARECOMP_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/gbarecomp" CACHE PATH "Shared engine")
include("${GBARECOMP_ROOT}/cmake/GbaGame.cmake")

gbarecomp_add_game(ShrekMovieRecomp
    CONFIG game.toml DEBUG_PORT 19883 WINDOW_TITLE "ShrekMovieRecomp" STACK 67108864
    DEFINITIONS "GBARECOMP_BUILTIN_SHA1=\"2dedea86ec289a0e31089299613d9f74cca03609\""
        GBARECOMP_BUILTIN_CRC32=0x690176E5 "GBARECOMP_BUILTIN_REGION=\"USA\""
    SOURCES src/main.cpp)
