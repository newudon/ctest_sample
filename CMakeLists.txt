cmake_minimum_required(VERSION 3.16)

project(CTestSample C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

enable_testing()

add_executable(test_temperature
    src/temperature.c
    test/mock_sensor.c
    test/test_temperature.c
)

target_include_directories(test_temperature PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}/src
    ${CMAKE_CURRENT_SOURCE_DIR}/test
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(test_temperature PRIVATE -Wall -Wextra -Werror)
endif()

add_test(NAME test_temperature COMMAND test_temperature)
