# CMakeList.txt : CMake project for projekt prsi, include source and define
# project specific logic here.
#

cmake_minimum_required (VERSION 3.8)
project ("projekt prsi")

# Add source to this project's executable.
add_executable (CMakeTarget "projekt prsi.cpp" "projekt prsi.h" "card.cpp" "card.h" "deck.cpp" "deck.h" "rules.cpp" "rules.h" "game.cpp" "game.h" "ui.cpp" "ui.h" "stats.cpp" "stats.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET CMakeTarget PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
