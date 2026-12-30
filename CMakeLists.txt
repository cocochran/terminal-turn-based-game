cmake_minimum_required(VERSION 3.21)
project(DungeonCrawler LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Bundle the MinGW runtime so the game can't pick up a mismatched DLL from PATH.
if(MINGW)
  add_link_options(-static)
endif()

# Curses draws the screen and reads single key presses. Windows has no ncurses, so
# there we download and build PDCurses, which has the same functions.
if(WIN32)
  include(FetchContent)
  FetchContent_Declare(pdcurses
    GIT_REPOSITORY https://github.com/wmcbrine/PDCurses.git
    GIT_TAG 3.9
    GIT_SHALLOW TRUE
  )
  FetchContent_MakeAvailable(pdcurses)
  file(GLOB PDCURSES_SOURCES
    ${pdcurses_SOURCE_DIR}/pdcurses/*.c
    ${pdcurses_SOURCE_DIR}/wincon/*.c
  )
  add_library(curses STATIC ${PDCURSES_SOURCES})
  target_include_directories(curses SYSTEM PUBLIC ${pdcurses_SOURCE_DIR})
  # Lets us draw characters outside plain ASCII, written as UTF-8.
  target_compile_definitions(curses PUBLIC PDC_WIDE PDC_FORCE_UTF8)
  target_link_libraries(curses PUBLIC user32 advapi32 winmm)
else()
  set(CURSES_NEED_WIDE TRUE)  # for characters outside plain ASCII
  find_package(Curses REQUIRED)
  add_library(curses INTERFACE)
  target_include_directories(curses SYSTEM INTERFACE ${CURSES_INCLUDE_DIRS})
  target_link_libraries(curses INTERFACE ${CURSES_LIBRARIES})
  # Without this, ncurses defines a macro named "move" that breaks std::move.
  target_compile_definitions(curses INTERFACE NCURSES_NOMACROS)
endif()

add_executable(crawler
  src/game_objects/group.cpp
  src/game_objects/item.cpp
  src/game_objects/player.cpp
  src/main.cpp
  src/map_generation/map.cpp
  src/map_generation/object_grid.cpp
  src/ui/battle.cpp
  src/ui/equipment_screen.cpp
  src/ui/first_person_view.cpp
  src/ui/inventory_screen.cpp
  src/ui/keyboard.cpp
  src/ui/map_screen.cpp
  src/ui/menu.cpp
)
# Includes are written from src, e.g. "game_objects/player.hpp".
target_include_directories(crawler PRIVATE src)
target_link_libraries(crawler PRIVATE curses)
