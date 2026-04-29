# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\GeometricFigures_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\GeometricFigures_autogen.dir\\ParseCache.txt"
  "GeometricFigures_autogen"
  )
endif()
