
cmake_minimum_required(VERSION 3.12.2)

project(hive_metastore_client
  VERSION 1.0.0
  LANGUAGES CXX C ASM)

message(STATUS "This is BINARY dir " ${PROJECT_BINARY_DIR})
message(STATUS "This is SOURCE dir " ${PROJECT_SOURCE_DIR})

set(DEP_DIR "${CMAKE_SOURCE_DIR}/deps/3rd")
set(DEVEL_DIR "${DEP_DIR}/usr/local/oceanbase/deps/devel")
set(DEVTOOLS_DIR "${DEP_DIR}/usr/local/oceanbase/devtools")

find_program(CC gcc
  PATHS ${DEVTOOLS_DIR}/bin
  NO_DEFAULT_PATH)
find_program(CXX g++
  PATHS ${DEVTOOLS_DIR}/bin
  NO_DEFAULT_PATH)

if (CC AND CXX)
  set(CMAKE_C_COMPILER ${CC})
  set(CMAKE_CXX_COMPILER ${CXX})
else()
  message(FATAL_ERROR "can't find suitable compiler")
endif()

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_C_COMPILER_WORKS 1)
set(CMAKE_CXX_COMPILER_WORKS 1)
set(CMAKE_CXX_STANDARD_REQUIRED True)
set(CMAKE_POSITION_INDEPENDENT_CODE ON)

# 设置编译选项
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -fPIC -std=gnu++11 -D_GLIBCXX_USE_CXX11_ABI=0")
set(CMAKE_C_FLAGS "${CMAKE_C_FLAGS} -fPIC")

add_subdirectory(src)
