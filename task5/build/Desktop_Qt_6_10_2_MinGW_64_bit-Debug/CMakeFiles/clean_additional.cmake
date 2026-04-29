# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\FileExplorerApp_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\FileExplorerApp_autogen.dir\\ParseCache.txt"
  "FileExplorerApp_autogen"
  )
endif()
