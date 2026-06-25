cmake_minimum_required(VERSION 3.16)

add_executable(g87-1505 main.c)

target_compile_definitions(g87-1505 PRIVATE
    AT91SAM9260
    BOARD_G87_1505
)

install(TARGETS g87-1505 RUNTIME DESTINATION bin)
