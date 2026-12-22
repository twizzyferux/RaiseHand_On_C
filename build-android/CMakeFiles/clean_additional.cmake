# Additional clean files
cmake_minimum_required(VERSION 3.16)

if("${CONFIG}" STREQUAL "" OR "${CONFIG}" STREQUAL "Release")
  file(REMOVE_RECURSE
  [[CMakeFiles\RaiseHand_autogen.dir\AutogenUsed.txt]]
  [[CMakeFiles\RaiseHand_autogen.dir\ParseCache.txt]]
  "RaiseHand_autogen"
  )
endif()
