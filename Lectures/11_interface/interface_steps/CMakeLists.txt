cmake_minimum_required(VERSION 3.14)
project(interface_steps)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(STEPS
    catch.hpp
    # test_interface1a.cpp Array1.hpp SafeArray1.hpp SafeArray1.tpp SearchableArray1.hpp SearchableArray1.tpp UniqueArray1.hpp UniqueArray1.tpp
    # test_interface1b.cpp Array1.hpp SafeArray1.hpp SafeArray1.tpp SearchableArray1.hpp SearchableArray1.tpp UniqueArray1.hpp UniqueArray1.tpp
    # test_interface1c.cpp Array1.hpp SafeArray1.hpp SafeArray1.tpp SearchableArray1.hpp SearchableArray1.tpp UniqueArray1.hpp UniqueArray1.tpp Date1c.hpp Date1c.cpp
    test_interface1d.cpp Array1.hpp SafeArray1.hpp SafeArray1.tpp SearchableArray1.hpp SearchableArray1.tpp UniqueArray1.hpp UniqueArray1.tpp Date1d.hpp Date1d.cpp
)

add_executable(test_interface_steps ${STEPS})

enable_testing()
add_test(NAME test-interface COMMAND test_interface_steps)