#module名称
cmake_minimum_required(VERSION 3.5)
cmake_policy(SET CMP0048 NEW)
project(lidar_driver)


#=======================================
# Custom Point Type (XYZI, XYZIRT)
#=======================================
set(POINT_TYPE XYZIRT)

#=======================================
# Compile setup (ORIGINAL, CATKIN, COLCON)
#=======================================
set(COMPILE_METHOD COLCON)

option(ENABLE_TRANSFORM "Enable transform functions" ON)
if(${ENABLE_TRANSFORM})
  add_definitions("-DENABLE_TRANSFORM")

  #find_package(Eigen3 REQUIRED)
  #include_directories(${EIGEN3_INCLUDE_DIR})
endif(${ENABLE_TRANSFORM})

option(ENABLE_EPOLL_RECEIVE "Receive packets with epoll() instead of select()" OFF)
if(${ENABLE_EPOLL_RECEIVE})
  add_definitions("-DENABLE_EPOLL_RECEIVE")
endif(${ENABLE_EPOLL_RECEIVE})

option(ENABLE_DOUBLE_RCVBUF "Enable double size of RCVBUF" OFF)
if(${ENABLE_DOUBLE_RCVBUF})
  add_definitions("-DENABLE_DOUBLE_RCVBUF")
endif(${ENABLE_DOUBLE_RCVBUF})

option(ENABLE_WAIT_IF_QUEUE_EMPTY "Enable waiting for a while in handle thread if the queue is empty" OFF)
if(${ENABLE_WAIT_IF_QUEUE_EMPTY})
  add_definitions("-DENABLE_WAIT_IF_QUEUE_EMPTY")
endif(${ENABLE_WAIT_IF_QUEUE_EMPTY})

option(ENABLE_STAMP_WITH_LOCAL "Enable stamp point cloud with local time" OFF)
if(${ENABLE_STAMP_WITH_LOCAL})
  add_definitions("-DENABLE_STAMP_WITH_LOCAL")
endif(${ENABLE_STAMP_WITH_LOCAL})

option(ENABLE_SOURCE_PACKET_LEGACY "Enable ROS Source of MSOP/DIFOP Packet v1.3.x" OFF)
if(${ENABLE_SOURCE_PACKET_LEGACY})
  add_definitions("-DENABLE_SOURCE_PACKET_LEGACY")
endif(${ENABLE_SOURCE_PACKET_LEGACY})

#========================
# Project details / setup
#========================
set(PROJECT_NAME lidar_driver)

add_definitions(-DPROJECT_PATH="${PROJECT_SOURCE_DIR}")

if (CMAKE_BUILD_TYPE STREQUAL "")
  set(CMAKE_BUILD_TYPE Release)
  add_definitions(-O3)
endif()

#========================
# Point Type Definition
#========================
if(${POINT_TYPE} STREQUAL "XYZI")
  add_definitions(-DPOINT_TYPE_XYZI)
elseif(${POINT_TYPE} STREQUAL "XYZIRT")
  add_definitions(-DPOINT_TYPE_XYZIRT)
endif()

message(=============================================================)
message("-- POINT_TYPE is ${POINT_TYPE}")
message(=============================================================)

#========================
# Dependencies Setup
#========================

set(MODULE_NAME "lidar_driver")
ADD_DEFINITIONS(-DMDC_PRODUCTION_MDC300)

#调用函数，把src，generated的子目录分别保存在变量中,filters可用于过滤包含指定字符串的文件夹
list(APPEND filters "")
#调用函数，把src子目录保存在SRC_DIRS变量中
list_sub_dir(SRC_DIRS ${CMAKE_CURRENT_SOURCE_DIR} "${filters}")
#调用函数，把generated子目录保存在GENERATED_DIRS变量中
list_sub_dir(GENERATED_DIRS ${CMAKE_SOURCE_DIR}/generated "${filters}")

#把目录下的c和c++所有源文件分别保存在变量中
file(GLOB_RECURSE
    SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/*.c
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cxx
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/*.cc
    ${CMAKE_SOURCE_DIR}/generated/*.cpp)

#默认编译c和c++文件
add_executable(${MODULE_NAME}_host ${SOURCES})
#add_executable(${MODULE_NAME}_mini ${SOURCES}) 

#
#find_package(roscpp REQUIRED)
#list(APPEND THIRD_PARTY_INCLUDE_DIR ${roscpp_INCLUDE_DIRS})
#list(APPEND THIRD_PARTY_LIBS ${roscpp_LIBRARIES})

# 避免有多个yaml版本造成冲突
find_package(yaml-cpp 0.6 REQUIRED)

#用户可在此添加编译选项
target_compile_options(${MODULE_NAME}_host PRIVATE -Wall)
#target_compile_options(${MODULE_NAME}_mini PRIVATE -Wall)   
         
#用户可在此添加头文件路径
set(MDC_ACLLIB_SDK ${MDC_SDK}/sysroot/usr/local/Ascend/acllib)
set(MDC_ADSFI_SDK ${MDC_SDK}/sysroot/usr/include/adsfi)
set(MDC_ACLLIB_SDK ${MDC_SDK}/sysroot/usr/local/Ascend/runtime)
message(${SRC_DIRS})
target_include_directories(${MODULE_NAME}_host
    PRIVATE
    ${SRC_DIRS}
    ../../jsoncpp/include/json/
    ${GENERATED_DIRS}
    ${AP_INCLUDE_DIRS}
    ${MDC_SDK}/sysroot/usr/include
    #${PCL_INCLUDE_DIRS}
    # ${MDC_SDK}/sysroot/usr/include/yaml-cpp
    ${YAML_CPP_INCLUDE_DIR}
    ${MDC_SDK}/sysroot/usr/include/pcl-1.11
    ${MDC_SDK}/sysroot/usr/include/adsfi/adb/include
    ${MDC_SDK}/sysroot/usr/include/adsfi/adsf/include
    ${MDC_SDK}/sysroot/usr/include/adsfi/arxml_include
    ${MDC_SDK}/sysroot/opt/ros/melodic/include
    ${MDC_ACLLIB_SDK}/include
    ${MDC_ACLLIB_SDK}/include/acl
    #${MDC_ACLLIB_SDK}/include/acl/ops
    ${MDC_SDK}/sysroot/usr/driver/include
    ${MDC_ACLLIB_SDK}/include
    ${MDC_ACLLIB_SDK}/include/acl
    ${MDC_ACLLIB_SDK}/include/acl/ops
   )

#target_include_directories(${MODULE_NAME}_mini
#    PRIVATE
#    ${SRC_DIRS}
#    ${GENERATED_DIRS}
#    ${AP_INCLUDE_DIRS}
#    ${MDC_SDK}/sysroot/usr/include
#    #${PCL_INCLUDE_DIRS}
#    ${YAML_CPP_INCLUDE_DIR}
#    ${MDC_SDK}/sysroot/usr/include/adsfi/adb/include
#    ${MDC_SDK}/sysroot/usr/include/adsfi/adsf/include
#    ${MDC_SDK}/sysroot/usr/include/adsfi/arxml_include
#    ${MDC_SDK}/sysroot/opt/ros/melodic/include
#    ${MDC_SDK}/sysroot/usr/include/pcl-1.8
#    ${MDC_ACLLIB_SDK}/include
#    ${MDC_ACLLIB_SDK}/include/acl
#    ${MDC_ACLLIB_SDK}/include/acl/ops
#    ${MDC_SDK}/sysroot/usr/driver/include
#    #${Boost_LIBRARIES}
#    )

#find_library(acl_lib
#    NAMES acl_dvpp
#    PATHS ${MDC_ACLLIB_SDK}/lib64)

#find_library(ascend_lib
#    NAMES ascend_hal
#    PATHS ${MDC_SDK}/sysroot/usr/driver/lib64)

#find_library(dvpp_lib
#    NAMES Dvpp_api
#    PATHS ${MDC_SDK}/sysroot/usr/driver/lib64)

find_library(pcl_common_lib
	NAMES pcl_common
	PATHS ${MDC_SDK}/sysroot/usr/lib/aarch64-linux-gnu)

find_library(boost_system_lib
	NAMES boost_system
	PATHS ${MDC_SDK}/sysroot/usr/lib/aarch64-linux-gnu)

find_library(boost_filesystem_lib
	NAMES boost_filesystem
	PATHS ${MDC_SDK}/sysroot/usr/lib/aarch64-linux-gnu)

find_library(pcl_io_lib
	NAMES pcl_io
	PATHS ${MDC_SDK}/sysroot/usr/lib/aarch64-linux-gnu)

find_library(jsoncpp_lib
	NAMES jsoncpp
#	PATHS ${MDC_SDK}/sysroot/usr/lib/aarch64-linux-gnu)
	PATHS ../../jsoncpp/lib)
#
#find_library(uuid_lib
#	NAMES uuid
#	PATHS ${MDC_SDK}/sysroot/usr/lib/aarch64-linux-gnu)

#find_library(uuid_lib
#	NAMES uuid
#	PATHS ${MDC_SDK}/sysroot/usr/lib/aarch64-linux-gnu)
#	PATHS ${MDC_SDK}/sysroot/lib/aarch64-linux-gnu/libuuid.so.1)
#	PATHS ${MDC_SDK}/sysroot/lib/aarch64-linux-gnu/libuuid.so.1.3.0)



#find_package(OpenCV REQUIRED)
#find_library(rostime_lib
#	NAMES rostime
#	PATHS ${MDC_SDK}/sysroot/opt/ros/melodic/lib/)
#
#find_library(roscpp_lib
#	NAMES roscpp
#	PATHS ${MDC_SDK}/sysroot/opt/ros/melodic/lib/)
#
#find_library(rosconsole_lib
#	NAMES rosconsole
#	PATHS ${MDC_SDK}/sysroot/opt/ros/melodic/lib/)
#
#find_library(roscpp_serialization
#	NAMES roscpp_serialization
#	PATHS ${MDC_SDK}/sysroot/opt/ros/melodic/lib/)

#add_library( avutil SHARED IMPORTED )
#set_target_properties( avutil PROPERTIES IMPORTED_LOCATION ${ffmpeg_libs_DIR}/libavutil.so )
#link_directories(${CMAKE_CURRENT_SOURCE_DIR}/lib/libpcap.so)

#用户可在此添加链接库
target_link_libraries(${MODULE_NAME}_host
    PRIVATE
    ${AP_LIBRARIES}
    pthread
    log
    yaml-cpp
    #pcap
    ${CMAKE_CURRENT_SOURCE_DIR}/lib/libpcap.so
    #adsf
    visual
    adb
    #pcie_trans
    ${pcl_common_lib}
    ${boost_system_lib}
    ${boost_filesystem_lib}
    /home/jyzhang/mds_workspace/lidar_driver/jsoncpp/lib/libjsoncpp.so
    #/usr/local/mdc_sdk_llvm/dp_gea/mdc_cross_compiler/sysroot/lib/aarch64-linux-gnu/libuuid.so.1.3.0
    #${MDC_SDK}/sysroot/usr/lib/aarch64-linux-gnu/libboost_filesystem.so.1.65.1
    # ${uuid}
    #${expat}
   # ${MDC_SDK}/sysroot/lib/aarch64-linux-gnu/libuuid.so.1.3.0
    #${MDC_SDK}/sysroot/lib/aarch64-linux-gnu/libexpat.so.1.6.7
    ${pcl_io_lib}
   # ${rostime_lib}
    #roscpp_lib
   # ${MDC_SDK}/sysroot/opt/ros/melodic/lib/libroscpp.so
    #${MDC_SDK}/sysroot/opt/ros/melodic/lib/libroslib.so
   # ${rosconsole_lib}
    #${roscpp_serialization}
    )
#target_link_libraries(${MODULE_NAME}_mini
#    PRIVATE
#    ${AP_LIBRARIES}
#    pthread
#    log
#    yaml-cpp
#    #pcap
#    ${CMAKE_CURRENT_SOURCE_DIR}/lib/libpcap.so
#    #${acl_lib}
#    #${ascend_lib}
#    ${dvpp_lib}
#    adsf
#    visual
#    adb
#    pcie_trans
#    ${pcl_common_lib}
#    ${boost_system_lib}
#    ${boost_filesystem_lib}
#    #${MDC_SDK}/sysroot/usr/lib/aarch64-linux-gnu/libboost_filesystem.so.1.65.1
#   # ${uuid}
#    #${expat}
#    ${MDC_SDK}/sysroot/lib/aarch64-linux-gnu/libuuid.so.1.3.0
#    ${MDC_SDK}/sysroot/lib/aarch64-linux-gnu/libexpat.so.1.6.7
#    ${pcl_io_lib}
#    ${rostime_lib}
#    ${MDC_SDK}/sysroot/opt/ros/melodic/lib/libroscpp.so
#    ${MDC_SDK}/sysroot/opt/ros/melodic/lib/libroslib.so
#    #${roscpp_lib}
#    ${rosconsole_lib}
#    ${roscpp_serialization}
#    )

#用户可在此添加链接参数
set_target_properties(${MODULE_NAME}_host PROPERTIES LINK_FLAGS "-Wl,--as-needed" )
set_target_properties(${MODULE_NAME}_host PROPERTIES LINK_FLAGS_RELEASE "-s")

#set_target_properties(${MODULE_NAME}_mini PROPERTIES LINK_FLAGS "-Wl,--as-needed" )
#set_target_properties(${MODULE_NAME}_mini PROPERTIES LINK_FLAGS_RELEASE "-s")


