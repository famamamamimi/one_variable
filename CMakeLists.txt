cmake_minimum_required(VERSION 4.0)
project(Nombers)

set(CMAKE_CXX_STANDARD 26)

set(LIB_DIR "${CMAKE_CURRENT_SOURCE_DIR}/PolStr")

include_directories(${LIB_DIR})

add_library(PolStr STATIC IMPORTED)
set_target_properties(PolStr PROPERTIES
        IMPORTED_LOCATION ${LIB_DIR}/lib/PolStr.a
)

add_executable(Nombers main.cpp)
target_link_libraries(Nombers PolStr)
