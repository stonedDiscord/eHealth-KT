cmake_minimum_required(VERSION 3.16)

# at91lib sources for AT91SAM9G45
set(AT91LIB_SOURCES
    "${AT91LIB}/boards/at91sam9g45-ek/board_cstartup.S"
    "${AT91LIB}/peripherals/pmc/pmc.c"
    "${AT91LIB}/peripherals/pio/pio.c"
    "${AT91LIB}/peripherals/lcd/lcd.c"
)

add_executable(orga6141
    ${AT91LIB_SOURCES}
    main.c
    display.c
)

target_include_directories(orga6141 PRIVATE
    "${AT91LIB}/boards/at91sam9g45-ek"
    "${AT91LIB}/boards/at91sam9g45-ek/at91sam9g45"
    "${AT91LIB}/peripherals"
    "${AT91LIB}/utility"
    "${AT91LIB}"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_definitions(orga6141 PRIVATE
    at91sam9g45          # triggers chip header inclusion in board.h
    AT91SAM9G45
    BOARD_ORGA6141
    TRACE_LEVEL=0        # silence at91lib TRACE_* macros
    NOASSERT             # silence at91lib ASSERT() macro
)

# -nostartfiles: we supply our own startup via board_cstartup.S
# -specs=nosys.specs: newlib stub syscalls (no OS required)
target_link_options(orga6141 PRIVATE
    -nostartfiles
    -specs=nosys.specs
    -T "${AT91LIB}/boards/at91sam9g45-ek/at91sam9g45/ddram.lds"
)

install(TARGETS orga6141 RUNTIME DESTINATION bin)
