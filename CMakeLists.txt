cmake_minimum_required(VERSION 3.20)

project(RuleOfFive LANGUAGES CXX)

set(PROJECT_VERSION 1.0)

file(GLOB SOURCES "src/*.cpp")

add_executable(RuleOfFive ${SOURCES})

target_include_directories(RuleOfFive PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/includes)

target_compile_features(RuleOfFive PRIVATE cxx_std_20)