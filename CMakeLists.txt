cmake_minimum_required(VERSION 3.21)

project(sx-world-sphere-workspace LANGUAGES CXX)

if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT
      "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

option(SX_BUILD_DEBUG_UTILS "Build the existing debug utility application" ON)
option(SX_BUILD_GAME "Build the new game application" ON)

add_subdirectory(common)

if (SX_BUILD_DEBUG_UTILS)
  add_subdirectory(apps/debug-utils)
endif()

if (SX_BUILD_GAME)
  add_subdirectory(apps/game)
endif()
