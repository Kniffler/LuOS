cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)

project(extram
	DESCRIPTION "Control for the external PSRAM on the picocalc."
)

add_library(extram INTERFACE)

target_sources(extram INTERFACE
	extram.c
)
pico_generate_pio_header(${PROJECT_NAME} ${CMAKE_CURRENT_LIST_DIR}/extram.pio)

target_link_libraries(extram INTERFACE
	pico_stdlib
	pico_malloc
	hardware_pio
)

target_include_directories(extram INTERFACE ${CMAKE_CURRENT_LIST_DIR})
