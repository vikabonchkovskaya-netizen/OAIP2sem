# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "CMakeFiles\\LabWork2_Date_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\LabWork2_Date_autogen.dir\\ParseCache.txt"
  "LabWork2_Date_autogen"
  )
endif()
