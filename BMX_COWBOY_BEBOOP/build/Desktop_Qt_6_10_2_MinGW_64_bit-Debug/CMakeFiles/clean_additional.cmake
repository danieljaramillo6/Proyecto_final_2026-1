# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Debug")
  file(REMOVE_RECURSE
  "BMX_COWBOY_BEBOOP_autogen"
  "CMakeFiles\\BMX_COWBOY_BEBOOP_autogen.dir\\AutogenUsed.txt"
  "CMakeFiles\\BMX_COWBOY_BEBOOP_autogen.dir\\ParseCache.txt"
  )
endif()
