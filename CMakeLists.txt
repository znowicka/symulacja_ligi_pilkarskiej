cmake_minimum_required(VERSION 3.20)
project(LeagueSimulation VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Domyślnie Release - symulacja działa wtedy wielokrotnie szybciej niż w Debug.
if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Release)
endif()

add_executable(league_simulation
    src/main.cpp
    src/FileReader.cpp
    src/League.cpp)

# MinGW/MSYS2: dołączamy biblioteki statycznie, żeby .exe działał bez dodatkowych plików DLL.
if(MINGW)
    target_link_options(league_simulation PRIVATE -static)
endif()
