cmake_minimum_required(VERSION 3.12)

set(project_name chess)

project(${project_name})

file(GLOB_RECURSE source_files CONFIGURE_DEPENDS "source/*.cpp")
file(GLOB_RECURSE header_files CONFIGURE_DEPENDS "include/*.h")

add_executable(${project_name} ${source_files} ${header_files})

target_include_directories(${project_name} PRIVATE "include")

target_compile_features(${project_name} PRIVATE cxx_std_20)
target_compile_options(${project_name} PRIVATE -Wall -Wextra -Werror -pedantic)