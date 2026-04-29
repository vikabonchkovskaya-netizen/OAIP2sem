# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\LR5_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\LR5_autogen.dir\\ParseCache.txt"
  "LR5_autogen"
  )
endif()
