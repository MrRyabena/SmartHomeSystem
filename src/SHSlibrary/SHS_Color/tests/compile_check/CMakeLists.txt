cmake_minimum_required(VERSION 3.27)
project(SHS_ColorCompileCheck LANGUAGES C CXX)

set(SHSCORE_SOURCE_DIR
    "${CMAKE_CURRENT_LIST_DIR}/../../../../SHScore"
    CACHE PATH "Path to SHScore source")
set(SHS_APIids_SOURCE_DIR
    "${CMAKE_CURRENT_LIST_DIR}/../../../SHS_APIids"
    CACHE PATH "Path to SHS_APIids source")

add_subdirectory("${SHSCORE_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/SHScore")
add_subdirectory("${SHS_APIids_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/SHS_APIids")
add_subdirectory("${CMAKE_CURRENT_LIST_DIR}/../../src" "${CMAKE_BINARY_DIR}/SHS_Color")
