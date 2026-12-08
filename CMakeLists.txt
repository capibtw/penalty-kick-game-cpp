cmake_minimum_required(VERSION 3.20)
project(PenaltyKickGame LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(penalty_game main.cpp)

if(MSVC)
    target_compile_options(penalty_game PRIVATE /utf-8)
endif()
