# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\LR8_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\LR8_autogen.dir\\ParseCache.txt"
  "LR8_autogen"
  )
endif()
