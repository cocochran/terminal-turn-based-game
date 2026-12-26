cmake_minimum_required(VERSION 3.21)
project(DungeonCrawler LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Bundle the MinGW runtime so the game can't pick up a mismatched DLL from PATH.
if(MINGW)
  add_link_options(-static)
endif()

add_executable(crawler
  src/main.cpp
  src/map.cpp
  src/map_generator.cpp
  src/object_grid.cpp
)
