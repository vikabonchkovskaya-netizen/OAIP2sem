# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "BattleshipGame_autogen"
  "CMakeFiles\\BattleshipGame_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\BattleshipGame_autogen.dir\\ParseCache.txt"
  )
endif()
