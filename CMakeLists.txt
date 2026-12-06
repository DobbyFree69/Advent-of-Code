cmake_minimum_required(VERSION 3.20)
project(AdventOfCode LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

file(GLOB UTILS_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/Utils/*.cpp")

if(UTILS_SOURCES)
    add_library(aoc_utils STATIC ${UTILS_SOURCES})
    target_include_directories(aoc_utils PUBLIC
            "${CMAKE_CURRENT_SOURCE_DIR}"
            "${CMAKE_CURRENT_SOURCE_DIR}/Utils"
    )
endif()

# Matches 2025/Day_01/Day_01.cpp, 2026/Day_01/Day_01.cpp, etc.
file(GLOB DAY_SOURCES CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*/Day_*/Day_*.cpp")
list(SORT DAY_SOURCES)

foreach(DAY_PATH ${DAY_SOURCES})
    get_filename_component(DAY_DIR "${DAY_PATH}" DIRECTORY)
    get_filename_component(YEAR_DIR "${DAY_DIR}" DIRECTORY)
    get_filename_component(YEAR_NAME "${YEAR_DIR}" NAME)
    get_filename_component(DAY_NAME "${DAY_PATH}" NAME_WE)

    set(TARGET_NAME "${YEAR_NAME}_${DAY_NAME}")
    add_executable(${TARGET_NAME} "${DAY_PATH}")

    if(TARGET aoc_utils)
        target_link_libraries(${TARGET_NAME} PRIVATE aoc_utils)
    endif()

    set(DAY_INPUT "${DAY_DIR}/input.txt")
    if(EXISTS "${DAY_INPUT}")
        add_custom_command(TARGET ${TARGET_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "${DAY_INPUT}"
                "$<TARGET_FILE_DIR:${TARGET_NAME}>/input.txt"
        )
    endif()
endforeach()