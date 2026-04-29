# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\ConsoleApp_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\ConsoleApp_autogen.dir\\ParseCache.txt"
  "ConsoleApp_autogen"
  )
endif()
