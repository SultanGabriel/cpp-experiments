cmake_minimum_required(VERSION 3.21)

project(sx-world-sphere-workspace
  VERSION 0.1.0
  LANGUAGES CXX
)

set(SX_GIT_VERSION "${PROJECT_VERSION}-development")
find_package(Git QUIET)
if (GIT_FOUND)
  execute_process(
    COMMAND "${GIT_EXECUTABLE}" describe --tags --always --dirty
    WORKING_DIRECTORY "${CMAKE_SOURCE_DIR}"
    OUTPUT_VARIABLE SX_GIT_VERSION_FROM_REPOSITORY
    RESULT_VARIABLE SX_GIT_VERSION_RESULT
    OUTPUT_STRIP_TRAILING_WHITESPACE
    ERROR_QUIET
  )
  if (SX_GIT_VERSION_RESULT EQUAL 0 AND SX_GIT_VERSION_FROM_REPOSITORY)
    set(SX_GIT_VERSION "${SX_GIT_VERSION_FROM_REPOSITORY}")
  endif()
endif()

file(MAKE_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/generated/sx")
configure_file(
  "${CMAKE_CURRENT_SOURCE_DIR}/common/version.h.in"
  "${CMAKE_CURRENT_BINARY_DIR}/generated/sx/version.h"
  @ONLY
)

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

option(SX_BUILD_DEBUG_UTILS "Build the existing debug utility application" OFF)
option(SX_BUILD_GAME "Build the new game application" OFF)
option(SX_BUILD_DASHBOARD "Build the SX Dashboard application" ON)
option(SX_BUILD_REORDER "Build the SX Reorder application" ON)

add_subdirectory(common)

if (SX_BUILD_DEBUG_UTILS)
  add_subdirectory(apps/debug-utils)
endif()

if (SX_BUILD_GAME)
  add_subdirectory(apps/game)
endif()

if (SX_BUILD_DASHBOARD)
  add_subdirectory(apps/sx-dashboard)
endif()

if (SX_BUILD_REORDER)
  add_subdirectory(apps/sx-reorder)
endif()
