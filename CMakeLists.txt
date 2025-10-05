cmake_minimum_required(VERSION 3.12)

project(lab6)


set(CMAKE_CXX_STANDARD 23)

set(CMAKE_EXPORT_COMPILE_COMMANDS true)


add_subdirectory(cpr)
add_subdirectory(json)

add_subdirectory(check_correct_data)
add_subdirectory(json_parse)
add_subdirectory(bin)


