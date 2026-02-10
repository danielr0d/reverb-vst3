cmake_minimum_required(VERSION 3.15)
project(EchoVST3 VERSION 1.0.0)

set(CMAKE_CXX_STANDARD 17)

if(MSVC)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} /W4")
else()
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
endif()

message(STATUS "Building for ${CMAKE_SYSTEM_NAME}")

if(APPLE)
    set(PLUGIN_NAME "EchoVST3")
    set(PLUGIN_OUTPUT_DIR "Build/Release")
elseif(MSVC)
    set(PLUGIN_NAME "EchoVST3")
    set(PLUGIN_OUTPUT_DIR "Build/Release")
else()
    set(PLUGIN_NAME "echovy3")
    set(PLUGIN_OUTPUT_DIR "Build/Release")
endif()

set(VST3_SDK_PATH "${CMAKE_CURRENT_SOURCE_DIR}/vst3sdk" CACHE PATH "Path to VST3 SDK")

if(NOT EXISTS "${VST3_SDK_PATH}/CMakeLists.txt")
    message(FATAL_ERROR "VST3 SDK not found at ${VST3_SDK_PATH}. Please download it from https://github.com/steinbergmedia/vst3sdk")
endif()

add_subdirectory(${VST3_SDK_PATH} vst3sdk)

set(PLUGIN_SRCS
    source/processor.cpp
    source/controller.cpp
    source/entry.cpp
    vst3sdk/public.sdk/source/main/linuxmain.cpp
)

set(PLUGIN_HEADERS
    source/processor.h
    source/controller.h
    source/ids.h
)

smtg_add_vst3plugin(${PLUGIN_NAME} 
    ${PLUGIN_SRCS}
    ${PLUGIN_HEADERS}
)

target_include_directories(${PLUGIN_NAME} PUBLIC ${VST3_SDK_PATH})

target_link_libraries(${PLUGIN_NAME} PRIVATE sdk)

if(MSVC)
    set_target_properties(${PLUGIN_NAME} PROPERTIES VS_DPI_AWARE "ON")
endif()

if(APPLE)
    smtg_target_set_bundle(${PLUGIN_NAME}
        BUNDLE_IDENTIFIER "com.echovy3.plugin"
        VERSION "1.0.0.0"
        COMPANY_NAME "YourCompany"
        PRODUCT_NAME "Echo VST3"
    )
endif()
