cmake_minimum_required(VERSION 3.20)

project(FreeRTOS_Project LANGUAGES C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(BOARD "simulator" CACHE STRING "Target board")

# Board configuration
include(${CMAKE_CURRENT_SOURCE_DIR}/board.cmake)

# FreeRTOS configuration
add_library(freertos_config INTERFACE)

target_include_directories(freertos_config SYSTEM
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# FreeRTOS Kernel
add_subdirectory(FreeRTOS-Kernel)

# FreeRTOS+TCP Configuration
add_library(freertos_plus_tcp_config INTERFACE)

target_include_directories(
    freertos_plus_tcp_config
    INTERFACE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

set(FREERTOS_PLUS_TCP_NETWORK_IF
    "WIN_PCAP" CACHE STRING "" FORCE)

set(FREERTOS_PLUS_TCP_BUFFER_ALLOCATION
    "2" CACHE STRING "" FORCE)

# FreeRTOS TCP/IP
add_subdirectory(FreeRTOS-Plus-TCP)

if(BOARD STREQUAL "simulator")

    target_include_directories(
        freertos_plus_tcp_network_if
        PRIVATE
            "${PCAP_INCLUDE_DIR}"
            #"third_party/winpcap/include"
    )

    target_link_libraries(
        freertos_plus_tcp_network_if
        PRIVATE
            "${PCAP_LIBRARY}"
            ws2_32
    )

endif()

# FreeRTOS FAT
include(cmake/freertos_fat.cmake)

# ==========================================
# GUI Configuration
# ==========================================
#option(ENABLE_GUI "Enable GUI support" OFF)

if(ENABLE_GUI)
    if(BOARD STREQUAL "simulator")
        find_package(SDL2 CONFIG REQUIRED)
    endif()
    set(LV_CONF_PATH
        "${CMAKE_CURRENT_SOURCE_DIR}/include/lv_conf.h"
        CACHE STRING "LVGL config file" FORCE
    )

    set(LV_CONF_INCLUDE_SIMPLE ON
        CACHE BOOL "" FORCE
    )

    set(LV_CONF_BUILD_DISABLE_EXAMPLES ON
        CACHE BOOL "" FORCE
    )

    set(LV_CONF_BUILD_DISABLE_DEMOS ON
        CACHE BOOL "" FORCE
    )
    set(CONFIG_LV_BUILD_DEMOS ON)
    
    add_subdirectory(third_party/lvgl)

    target_link_libraries(lvgl
        PUBLIC
            SDL2::SDL2
    )

endif()

# Board Support Package
add_subdirectory(bsp/${BOARD})

# JSON Library
set(ENABLE_CJSON_TEST OFF CACHE BOOL "" FORCE)
set(BUILD_SHARED_LIBS OFF CACHE BOOL "" FORCE)
add_subdirectory(third_party/cJSON)


if(ENABLE_GUI AND BOARD STREQUAL "simulator")

    #add_subdirectory(app/gui)

endif()





# Firmware Application
add_executable(firmware
    app/main.c
    app/network/network.c
    app/network/network_hooks.c
    app/http/http_server.c
    app/redfish/redfish.c
    app/network/ping.c
)

target_sources(firmware PRIVATE
    app/ssdp/ssdp.c
)

target_include_directories(firmware PRIVATE
    app/ssdp
)
target_include_directories(firmware PRIVATE
    app/network
    app/http
    app/redfish
    third_party/cJSON
)

target_link_libraries(firmware PRIVATE
    freertos_kernel
    freertos_plus_tcp
    bsp
    cjson
)

# FreeRTOS+FAT Storage
target_sources(firmware
    PRIVATE
        app/storage/storage.c
)

target_include_directories(firmware
    PRIVATE
        app/storage
)

target_link_libraries(firmware
    PRIVATE
        freertos_plus_fat
)
 

if(ENABLE_GUI)

    #gui1 + lvgl + bsp_display
    add_subdirectory(app/gui)

    target_compile_definitions(firmware PRIVATE

        ENABLE_GUI=1
    )

endif()

if(ENABLE_GUI_9 AND BOARD STREQUAL "simulator0")
    #gui0 + lvgl + sdl2
    target_sources(firmware
        PRIVATE
            app/gui0/gui.c
    )

    target_include_directories(firmware
        PRIVATE
            app/gui0
    )

    target_compile_definitions(firmware
        PRIVATE
            ENABLE_GUI=1
    )

    target_link_libraries(firmware
        PRIVATE
            lvgl
            lvgl_examples
            lvgl_demos
    )

endif()

#CMake 自動複製 sdl2.dll
if(BOARD STREQUAL "simulator" AND ENABLE_GUI)

    if(WIN32)
        add_custom_command(
            TARGET firmware POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy_if_different
                "$<TARGET_FILE:SDL2::SDL2>"
                "$<TARGET_FILE_DIR:firmware>"
            COMMENT "Copying SDL2 runtime DLL"
        )
    endif()

endif()