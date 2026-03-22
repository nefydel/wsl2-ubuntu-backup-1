cmake_minimum_required(VERSION 3.10)
project(RestfulApiFramework VERSION 1.0)
add_library(rest_framework INTERFACE)
target_include_directories(rest_framework INTERFACE 
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
    $<INSTALL_INTERFACE:include>
)
target_compile_features(rest_framework INTERFACE cxx_std_17)
add_library(RestAPI::framework ALIAS rest_framework)
