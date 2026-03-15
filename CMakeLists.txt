
cmake_minimum_required(VERSION 3.1)
project(perception_visualization VERSION 3.1.9)

if(POLICY CMP0074)
  cmake_policy(SET CMP0074 NEW)
endif()

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
# set(CMAKE_BUILD_TYPE Release)


set(CMAKE_CXX_FLAGS "-Wall -Wextra -fPIC")
set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
set(CMAKE_CXX_FLAGS_RELEASE "-O3")


set(Boost_USE_STATIC_LIBS OFF)
add_definitions( -DBOOST_ERROR_CODE_HEADER_ONLY )
add_definitions(-DBOOST_SYSTEM_NO_DEPRECATED)

# find_package(PkgConfig REQUIRED)
find_package(Threads REQUIRED)
find_package(Boost REQUIRED COMPONENTS system regex program_options)
find_package(Protobuf REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(OpenCV 4 REQUIRED)

# pkg_check_modules(OpenCV REQUIRED opencv)


include_directories(
  ${PROJECT_SOURCE_DIR}
  modules
  protocol
  thirdparty
  SYSTEM ${Boost_INCLUDE_DIRS}
  SYSTEM ${OpenCV_INCLUDE_DIRS}
  ${Protobuf_INCLUDE_DIR}
)

link_directories(
    ${Protobuf_LIBRARIES_DIRS}
    protocol
    ${glog_LIBRARY_DIRS}
)

SET(THIRDPARTY_ROOT "${PROJECT_SOURCE_DIR}/thirdparty/dependency/")

add_library(fastrtps SHARED IMPORTED)
set_target_properties(fastrtps PROPERTIES
    IMPORTED_LOCATION ${THIRDPARTY_ROOT}/lib/libfastrtps.so
    INTERFACE_INCLUDE_DIRECTORIES ${THIRDPARTY_ROOT}/include
)

add_library(fastcdr SHARED IMPORTED)
set_target_properties(fastcdr PROPERTIES
    IMPORTED_LOCATION ${THIRDPARTY_ROOT}/lib/libfastcdr.so
    INTERFACE_INCLUDE_DIRECTORIES ${THIRDPARTY_ROOT}/include
)

add_library(cyber SHARED IMPORTED)
set_target_properties(cyber PROPERTIES
    IMPORTED_LOCATION ${THIRDPARTY_ROOT}/lib/libcyber.so
    INTERFACE_INCLUDE_DIRECTORIES ${THIRDPARTY_ROOT}/include
)

link_directories(
  # ${fastcdr_LIB_DIR}
  # ${fastrtps_LIB_DIR}
  ${Uuid_LIBRARIES_DIRS}
  ${Gflags_LIBRARY_DIRS}
  ${NlohmannJson_LIBRARY_DIRS}
  # ${Cyber_LIB_DIRS}
) 


add_subdirectory(protocol)
add_subdirectory(modules)
add_subdirectory(app)
