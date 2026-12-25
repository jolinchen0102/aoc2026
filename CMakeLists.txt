cmake_minimum_required(VERSION 3.20)
project(AOC2026)
set(CMAKE_CXX_STANDARD 23)

# project() has already created CMAKE_BUILD_TYPE as an empty cache entry by
# this point, and a plain set(... CACHE ...) will not overwrite an existing
# entry -- so the default only applies when nothing was requested on the
# command line. Without the guard+FORCE, this silently stays empty.
if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Debug CACHE STRING "Build type" FORCE)
endif()

set_property(CACHE CMAKE_BUILD_TYPE PROPERTY STRINGS Debug Release RelWithDebInfo)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(PROJECT_INCLUDE_DIR "inc")

# ---------------------------------------------------------------------------
# Flags shared by every target.
#
# Directory-scope add_compile_* only affects targets created *after* the call,
# so this block must stay above add_library/add_executable below.
# ---------------------------------------------------------------------------
add_compile_options(-Wall -Wextra)

# Not yet clean under -Wall -Wextra (unused locals + int/size_t comparisons),
# so -Werror would break the build today. Uncomment once those are fixed.
# add_compile_options(-Werror)

# Standard-library bounds checking in Debug: makes out-of-range vector[] /
# string[] abort with a message instead of silently reading past the end.
add_compile_definitions(
    $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:Clang,AppleClang>>:_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG>
    $<$<AND:$<CONFIG:Debug>,$<CXX_COMPILER_ID:GNU>>:_GLIBCXX_ASSERTIONS>
)

# Opt-in: cmake -S . -B build -DAOC_SANITIZE=ON
# Catches null derefs, heap overreads and signed overflow at the point they
# happen. Off by default so the normal Debug build stays fast to link.
option(AOC_SANITIZE "Enable Address/UB sanitizers in Debug builds" OFF)

if(AOC_SANITIZE)
    add_compile_options(
        $<$<CONFIG:Debug>:-fsanitize=address,undefined>
        $<$<CONFIG:Debug>:-fno-sanitize-recover=undefined>
        $<$<CONFIG:Debug>:-fno-omit-frame-pointer>
    )
    add_link_options($<$<CONFIG:Debug>:-fsanitize=address,undefined>)
endif()

# set input directory
add_compile_definitions(INPUT_DIR="${CMAKE_CURRENT_SOURCE_DIR}/input")

add_library(utils src/utils.cpp)
target_include_directories(utils PUBLIC ${PROJECT_INCLUDE_DIR})

function(add_day DAY)
    set(PART1 src/day${DAY}/part1.cpp)
    set(PART2 src/day${DAY}/part2.cpp)
    set(LOGGING_DEFINITION PRIVATE $<$<CONFIG:Debug>:ENABLE_LOGGING>)

    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${PART1})
        add_executable(day${DAY}_part1 ${PART1})

        target_link_libraries(day${DAY}_part1 utils)
        target_include_directories(day${DAY}_part1 PUBLIC ${PROJECT_INCLUDE_DIR})
        target_compile_definitions(day${DAY}_part1 ${LOGGING_DEFINITION})
    endif()

    if(EXISTS ${CMAKE_CURRENT_SOURCE_DIR}/${PART2})
        add_executable(day${DAY}_part2 ${PART2})

        target_link_libraries(day${DAY}_part2 utils)
        target_include_directories(day${DAY}_part2 PUBLIC ${PROJECT_INCLUDE_DIR})
        target_compile_definitions(day${DAY}_part2 ${LOGGING_DEFINITION})
    endif()
endfunction()

add_day(01)
add_day(02)
add_day(03)
add_day(04)
add_day(05)
add_day(06)
add_day(07)
add_day(08)
