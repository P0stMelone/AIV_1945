cmake_minimum_required(VERSION 3.18)
project(1945 LANGUAGES C)

file(GLOB_RECURSE SOURCES src/*.c)
add_executable(1945 ${SOURCES})
target_include_directories(1945 PRIVATE include)

target_link_directories(1945 PRIVATE lib)
target_link_libraries(1945 PRIVATE raylibdll)

add_custom_command(TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:1945>
)

add_custom_command(TARGET 1945 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:1945>/resources
)

# .exe for Unit Test (Clove-Unit)

set(TEST_SOURCES ${SOURCES})
list(FILTER TEST_SOURCES EXCLUDE REGEX ".*/main\\.c$")

add_executable(1945_tests tests/test_main.c ${TEST_SOURCES})
target_include_directories(1945_tests PRIVATE include tests)

target_link_directories(1945_tests PRIVATE lib)
target_link_libraries(1945_tests PRIVATE raylibdll)

add_custom_command(TARGET 1945_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        ${CMAKE_SOURCE_DIR}/lib/raylib.dll $<TARGET_FILE_DIR:1945_tests>
)

add_custom_command(TARGET 1945_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/resources
        $<TARGET_FILE_DIR:1945_tests>/resources
)

# WIN32, APPLE, UNIX
#if (WIN32)
#    message(STATUS "I'm on WINDOWS!")
#elseif(APPLE) 
#    message(STATUS "I'm on MAC!")
#elseif(UNIX)
#    message(STATUS "I'm on Unix (maybe)!")
#endif()