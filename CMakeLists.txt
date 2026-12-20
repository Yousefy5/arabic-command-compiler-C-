cmake_minimum_required(VERSION 3.16)
project(ArabicCommandCompiler CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

if(MINGW)
    add_link_options(-static)
endif()

file(GLOB CORE_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.cpp")
list(REMOVE_ITEM CORE_SOURCES "${CMAKE_SOURCE_DIR}/src/main.cpp")

add_library(compiler_core STATIC ${CORE_SOURCES})
target_include_directories(compiler_core PUBLIC "${CMAKE_SOURCE_DIR}/src")

file(SIZE "${CMAKE_SOURCE_DIR}/src/main.cpp" MAIN_CPP_SIZE)
if(MAIN_CPP_SIZE GREATER 0)
    add_executable(arabic_compiler "${CMAKE_SOURCE_DIR}/src/main.cpp")
    target_link_libraries(arabic_compiler PRIVATE compiler_core)
endif()

enable_testing()
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/tests/test_*.cpp")
foreach(TEST_SRC ${TEST_SOURCES})
    file(SIZE "${TEST_SRC}" TEST_SRC_SIZE)
    if(TEST_SRC_SIZE GREATER 0)
        get_filename_component(TEST_NAME "${TEST_SRC}" NAME_WE)
        add_executable(${TEST_NAME} "${TEST_SRC}")
        target_link_libraries(${TEST_NAME} PRIVATE compiler_core)
        add_test(NAME ${TEST_NAME} COMMAND ${TEST_NAME})
    endif()
endforeach()
