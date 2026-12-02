cmake_minimum_required(VERSION 3.14)
project(final_exam)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TEST_SOURCES test_final.cpp)
set(SOURCES Final.cpp)
set(HEADERS Final.hpp Final.tpp)

add_executable(final_exam_tests ${TEST_SOURCES} ${SOURCES} ${HEADERS} catch.hpp)

enable_testing()
add_test(NAME test-final_exam COMMAND final_exam_tests)

add_custom_target(direct_download
    COMMAND ${CMAKE_COMMAND} -E tar "cfv"
        "${CMAKE_CURRENT_BINARY_DIR}/../final_exam.zip"
        --format=zip
        ${TEST_SOURCES} ${SOURCES} ${HEADERS} catch.hpp CMakeLists.txt
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})