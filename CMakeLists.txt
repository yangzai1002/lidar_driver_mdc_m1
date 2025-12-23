cmake_minimum_required(VERSION 3.10.1)

project(lidar_driver)

message(STATUS "Toolchain file: ${CMAKE_TOOLCHAIN_FILE}")

#mdc sdk相关内容
find_package(ara-exec)
find_package(ara-com)
find_package(ara-core)
find_package(ara-per)
find_package(ara-log)

#ap库头文件
set(AP_INCLUDE_DIRS
    ${ara-exec_INCLUDE_DIRS}
    ${ara-com_INCLUDE_DIRS}
    ${ara-core_INCLUDE_DIRS}
    ${ara-per_INCLUDE_DIRS}
    ${ara-log_INCLUDE_DIRS})
#ap库 
set(AP_LIBRARIES
    ${ara-exec_LIBRARIES}
    ${ara-com_LIBRARIES}
    ${ara-core_LIBRARIES}
    ${ara-per_LIBRARIES}
    ${ara-log_LIBRARIES})
    
set(CMAKE_CXX_STANDARD 14)

set(CMAKE_CXX_FLAGS_RELEASE "-O1 -DNDEBUG")
set(CMAKE_C_FLAGS_RELEASE "-O1 -DNDEBUG")

#引入modules
add_subdirectory(modules)
add_subdirectory(tests)