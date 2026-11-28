cmake_minimum_required(VERSION 3.22)
project(
  nsp-rom
  VERSION 1.0
  DESCRIPTION "Download Nintendo Switch Rom, Updates and Dlc"
  #HOMEPAGE_URL "https://github.com/rgeditv1/"
  LANGUAGES CXX C
)

set(CXX_STANDARD 20)
set(CXX_STANDARD_REQUIRED ON)

#QT OPTIONS
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

set(BUILD_SHARED_LIBS OFF CACHE BOOL "Build static libraries" FORCE)

#LEXBOR OPTIONS
set(LEXBOR_BUILD_STATIC ON  CACHE BOOL "Build Static lexbor" FORCE)
set(LEXBOR_BUILD_TESTS OFF  CACHE BOOL "Build Lexbor Tests" FORCE)
set(LEXBOR_BUILD_EXAMPLES OFF CACHE BOOL "Build Lexbor Examples" FORCE)
set(LEXBOR_BUILD_SEPARATELY ON CACHE BOOL "Build Separately Lexbor modules" FORCE)
set(LEXBOR_BUILD_TESTS_CPP OFF CACHE BOOL "Build Lexbor cpp test" FORCE)

#THIRDPARTYS

include(FetchContent)


#LEXBOR
FetchContent_Declare(
    lexbor
    GIT_REPOSITORY https://github.com/lexbor/lexbor.git
    GIT_TAG        v3.0.0
)

#LIBCPR
FetchContent_Declare(cpr GIT_REPOSITORY https://github.com/libcpr/cpr.git
                         GIT_TAG 1.15.1
)

FetchContent_MakeAvailable(cpr)
FetchContent_MakeAvailable(lexbor)

find_package(Qt6 COMPONENTS Widgets Gui Core REQUIRED)
qt_standard_project_setup()

file(GLOB_RECURSE RESOURCE CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/nsp-rom/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/nsp-rom/include/*.hpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/nsp-rom/gui/*.ui"
    "${CMAKE_CURRENT_SOURCE_DIR}/nsp-rom/core/*.cpp"
    "${CMAKE_CURRENT_SOURCE_DIR}/nsp-rom/core/*.hpp"
)
add_executable(${PROJECT_NAME}
            ${RESOURCE}
            #res.qrc
)

target_precompile_headers(${PROJECT_NAME} INTERFACE
                          QtWidgets.h QtCore.h QtGui.h
)

target_link_libraries(${PROJECT_NAME} Qt6::Widgets Qt6::Core Qt6::Gui cpr::cpr
                      lexbor unistring)
