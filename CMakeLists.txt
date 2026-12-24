cmake_minimum_required(VERSION 3.16)

project(opt-rot VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS src/*.cpp vendor/*.cpp)
add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE
    vendor

    src/io
    src/orientation
    src/types
    src/utils
)

include(cmake/CPM.cmake)
CPMAddPackage("gh:fmtlib/fmt#12.2.1")
CPMAddPackage("gh:prevter/slic@1.0.1")
set(ASSIMP_WARNINGS_AS_ERRORS OFF)
set(ASSIMP_BUILD_ALL_IMPORTERS_BY_DEFAULT OFF)
set(ASSIMP_BUILD_STL_IMPORTER ON)
set(ASSIMP_BUILD_3MF_IMPORTER ON)
set(ASSIMP_BUILD_OBJ_IMPORTER ON)
set(ASSIMP_BUILD_ALL_EXPORTERS_BY_DEFAULT OFF)
CPMAddPackage("gh:assimp/assimp@6.0.6")
target_compile_options(assimp PRIVATE
    $<$<COMPILE_LANGUAGE:CXX>:-include iostream>
)
CPMAddPackage("gl:libeigen/eigen#5.0.1")
CPMAddPackage("gh:3MFConsortium/lib3mf@2.5.0")
find_package(OpenMP REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE fmt slic assimp eigen OpenMP::OpenMP_CXX lib3mf)