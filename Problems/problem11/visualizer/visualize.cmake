# Problem 11 trace checker (provided, do not edit; not graded).
# Run by the "visualize" build target. It compiles your classes with a small probe program,
# runs a fixed set of small scenes, one process per scene, and writes simulation_log.txt in your
# Problem 11 folder (next to CMakeLists.txt).
# Load that file in the "Check my Simulator" screen of the Schenley Park game on Canvas.
# The format of the file is described at the top of driver.cpp.

set(WORK "${BIN}/visualizer_work")
file(REMOVE_RECURSE "${WORK}")
file(MAKE_DIRECTORY "${WORK}")

foreach(name Acorn.hpp Acorn.cpp Squirrel.hpp Squirrel.cpp Fox.hpp Fox.cpp Grid.hpp Grid.tpp
             Simulator.hpp Simulator.cpp Agent.hpp)
    if(EXISTS "${SRC}/${name}")
        file(COPY "${SRC}/${name}" DESTINATION "${WORK}")
    endif()
endforeach()
# the probe program, and the drawing headers that Simulator.cpp includes as "visualizer/..."
file(COPY "${SRC}/visualizer/driver.cpp" DESTINATION "${WORK}")
foreach(name bitmap.hpp gif.h GifFile.hpp)
    file(COPY "${SRC}/visualizer/${name}" DESTINATION "${WORK}/visualizer")
endforeach()

set(FLAGS -std=c++17 -g)
if(SYSROOT)
    list(APPEND FLAGS -isysroot "${SYSROOT}")
endif()
set(SECONDS 5)   # time limit for one scene

set(OUT "P11VIZ\t1\n")
set(SUMMARY "")

# one build for all scenes
execute_process(
    COMMAND "${CXX}" ${FLAGS} Acorn.cpp Squirrel.cpp Fox.cpp Simulator.cpp driver.cpp -o viz
    WORKING_DIRECTORY "${WORK}"
    RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE err)
if(NOT rc EQUAL 0)
    set(log "${out}${err}")
    string(REPLACE "${WORK}/" "" log "${log}")
    string(LENGTH "${log}" len)
    if(len GREATER 6000)
        string(SUBSTRING "${log}" 0 6000 log)
    endif()
    string(REPLACE "\r" "" log "${log}")
    string(REGEX REPLACE "\n+$" "" log "${log}")
    string(REPLACE "\n" "\nLOG\t" log "${log}")
    set(OUT "${OUT}BUILD\tfail\nLOG\t${log}\n")
    set(SUMMARY "  Your classes do not compile yet, so no scene was run.\n  The compiler messages are in the file.\n")
else()
    set(OUT "${OUT}BUILD\tok\n")
    execute_process(
        COMMAND "${WORK}/viz" count
        WORKING_DIRECTORY "${WORK}" TIMEOUT ${SECONDS}
        RESULT_VARIABLE rc OUTPUT_VARIABLE count ERROR_VARIABLE err)
    # take the last number printed, so text that student code prints before main() does not matter
    if(count MATCHES "([0-9]+)[ \t\r\n]*$")
        set(count "${CMAKE_MATCH_1}")
    endif()
    if(NOT rc EQUAL 0 OR NOT count MATCHES "^[0-9]+$")
        set(OUT "${OUT}RUNFAIL\t${rc}\n")
        set(SUMMARY "  The probe program stopped before the first scene (${rc}).\n")
    else()
        set(OUT "${OUT}SCENES\t${count}\n")
        foreach(k RANGE 1 ${count})
            # each scene runs in its own process, so a crash or an endless loop only loses that scene
            execute_process(
                COMMAND "${WORK}/viz" ${k} "scene${k}.txt"
                WORKING_DIRECTORY "${WORK}" TIMEOUT ${SECONDS}
                RESULT_VARIABLE rc OUTPUT_VARIABLE out ERROR_VARIABLE err)
            set(text "")
            if(EXISTS "${WORK}/scene${k}.txt")
                file(READ "${WORK}/scene${k}.txt" text)
            endif()
            if(NOT text STREQUAL "" AND NOT text MATCHES "\n$")
                set(text "${text}\n")
            endif()
            set(name "")
            if(text MATCHES "^SCENE\t([^\t]*)\t")
                set(name " (${CMAKE_MATCH_1})")
            endif()
            if(rc MATCHES "timeout")
                set(OUT "${OUT}RUN\t${k}\n${text}TIMEOUT\t${k}\t${SECONDS}\n")
                set(SUMMARY "${SUMMARY}  Scene ${k}${name}: stopped after ${SECONDS} seconds (endless loop?)\n")
            else()
                set(OUT "${OUT}RUN\t${k}\n${text}EXIT\t${k}\t${rc}\n")
                if(NOT rc EQUAL 0)
                    set(SUMMARY "${SUMMARY}  Scene ${k}${name}: crashed (${rc})\n")
                elseif(text MATCHES "\nNOTIMPL\n")
                    set(SUMMARY "${SUMMARY}  Scene ${k}${name}: not implemented yet\n")
                elseif(text MATCHES "\nEXC\t")
                    set(SUMMARY "${SUMMARY}  Scene ${k}${name}: stopped by an exception\n")
                elseif(text MATCHES "\nSETFAIL\t")
                    set(SUMMARY "${SUMMARY}  Scene ${k}${name}: ran, but some agents could not be placed\n")
                else()
                    set(SUMMARY "${SUMMARY}  Scene ${k}${name}: ran\n")
                endif()
            endif()
        endforeach()
    endif()
endif()

file(WRITE "${SRC}/simulation_log.txt" "${OUT}")
message("\nSimulation log written to:\n  ${SRC}/simulation_log.txt\n${SUMMARY}Load this file in the \"Check my Simulator\" screen of the Schenley Park game on Canvas to compare your code with the expected result, tick by tick.\n")
