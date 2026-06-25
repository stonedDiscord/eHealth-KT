cmake_minimum_required(VERSION 3.16)
project(eHealth C ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(TARGET_BOARD "" CACHE STRING "Target board (g87-1505 or orga6141)")
set(TARGET_CPU   "" CACHE STRING "Target CPU identifier")

# Fetch at91lib via the calao-samba repository.
# ASF3 (from the Docker image) does NOT support AT91SAM9 — at91lib is the
# correct Atmel bare-metal library for this chip family.
include(FetchContent)
FetchContent_Declare(
    calao_samba
    GIT_REPOSITORY https://github.com/calao-systems/calao-samba.git
    GIT_TAG        master
    GIT_SHALLOW    TRUE
)
FetchContent_GetProperties(calao_samba)
if(NOT calao_samba_POPULATED)
    FetchContent_Populate(calao_samba)
endif()
set(AT91LIB "${calao_samba_SOURCE_DIR}/applets/at91lib")

if(TARGET_BOARD STREQUAL "g87-1505")
    add_subdirectory(g87-1505)
elseif(TARGET_BOARD STREQUAL "orga6141")
    add_subdirectory(orga6141)
else()
    message(FATAL_ERROR
        "Unknown TARGET_BOARD '${TARGET_BOARD}'. "
        "Set -DTARGET_BOARD=g87-1505 or -DTARGET_BOARD=orga6141")
endif()
