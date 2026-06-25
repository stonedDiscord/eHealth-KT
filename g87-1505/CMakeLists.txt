cmake_minimum_required(VERSION 3.16)

# at91lib sources for AT91SAM9260
set(AT91LIB_SOURCES
    "${AT91LIB}/boards/at91sam9260-ek/board_cstartup.S"
    "${AT91LIB}/peripherals/pmc/pmc.c"
    "${AT91LIB}/peripherals/pio/pio.c"
    "${AT91LIB}/peripherals/spi/spi.c"
)

add_executable(g87-1505
    ${AT91LIB_SOURCES}
    main.c
    display.c
)

target_include_directories(g87-1505 PRIVATE
    "${AT91LIB}/boards/at91sam9260-ek"
    "${AT91LIB}/boards/at91sam9260-ek/at91sam9260"
    "${AT91LIB}/peripherals"
    "${AT91LIB}/utility"
    "${AT91LIB}"
    "${CMAKE_CURRENT_SOURCE_DIR}"
)

target_compile_definitions(g87-1505 PRIVATE
    at91sam9260          # triggers chip header inclusion in board.h
    AT91SAM9260
    BOARD_G87_1505
    TRACE_LEVEL=0        # silence at91lib TRACE_* macros
    NOASSERT             # silence at91lib ASSERT() macro
)

# -nostartfiles: we supply our own startup via board_cstartup.S
# -specs=nosys.specs: newlib stub syscalls (no OS required)
target_link_options(g87-1505 PRIVATE
    -nostartfiles
    -specs=nosys.specs
    -T "${AT91LIB}/boards/at91sam9260-ek/at91sam9260/sdram.lds"
)

install(TARGETS g87-1505 RUNTIME DESTINATION bin)
