cmake_minimum_required(VERSION 3.16)
project(eHealth C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(TARGET_BOARD "" CACHE STRING "Target board (g87-1505 or orga6141)")
set(TARGET_CPU   "" CACHE STRING "Target CPU identifier")

if(TARGET_BOARD STREQUAL "g87-1505")
    add_subdirectory(g87-1505)
elseif(TARGET_BOARD STREQUAL "orga6141")
    add_subdirectory(orga6141)
else()
    message(FATAL_ERROR "Unknown TARGET_BOARD '${TARGET_BOARD}'. Set -DTARGET_BOARD=g87-1505 or -DTARGET_BOARD=orga6141")
endif()
