cmake_minimum_required(VERSION 3.14)
project(problem11)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(TEST_SOURCES test_sim.cpp)
set(SOURCES Acorn.cpp Squirrel.cpp Fox.cpp Simulator.cpp)
set(HEADERS Acorn.hpp Squirrel.hpp Fox.hpp Grid.hpp Grid.tpp Simulator.hpp)
set(PROVIDED Agent.hpp)
set(VISUALIZER visualizer/bitmap.hpp visualizer/gif.h visualizer/GifFile.hpp
    visualizer/driver.cpp visualizer/visualize.cmake visualizer/README.txt)

add_executable(problem11_tests ${TEST_SOURCES} ${SOURCES} ${HEADERS} ${PROVIDED} catch.hpp
    visualizer/bitmap.hpp visualizer/gif.h visualizer/GifFile.hpp)

enable_testing()
add_test(NAME test-problem11 COMMAND problem11_tests)

add_custom_target(direct_download
    COMMAND ${CMAKE_COMMAND} -E tar "cfv"
        "${CMAKE_CURRENT_BINARY_DIR}/../problem11.zip"
        --format=zip
        ${TEST_SOURCES} ${SOURCES} ${HEADERS} ${PROVIDED} ${VISUALIZER} catch.hpp CMakeLists.txt
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

add_custom_target(submission
    COMMAND ${CMAKE_COMMAND} -E tar "cfv"
        "${CMAKE_CURRENT_BINARY_DIR}/problem11_submission.zip"
        --format=zip
        ${TEST_SOURCES} ${SOURCES} ${HEADERS}
    WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR})

add_custom_target(visualize
    COMMAND ${CMAKE_COMMAND} "-DSRC=${CMAKE_CURRENT_SOURCE_DIR}" "-DBIN=${CMAKE_CURRENT_BINARY_DIR}"
       "-DCXX=${CMAKE_CXX_COMPILER}" "-DSYSROOT=${CMAKE_OSX_SYSROOT}"
       -P "${CMAKE_CURRENT_SOURCE_DIR}/visualizer/visualize.cmake"
    VERBATIM)