cmake_minimum_required(VERSION 3.16)

add_executable(orga6141 main.c)

target_compile_definitions(orga6141 PRIVATE
    AT91SAM9G45
    BOARD_ORGA6141
)

install(TARGETS orga6141 RUNTIME DESTINATION bin)
