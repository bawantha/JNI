cmake_minimum_required(VERSION 3.22.1)

project("jni")

add_library(
    jni
    SHARED
    native-lib.cpp
)

find_library(
    log-lib
    log
)

target_link_libraries(
    jni
    ${log-lib}
)