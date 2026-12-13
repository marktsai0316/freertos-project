message(STATUS "Target Board: ${BOARD}")

if(BOARD STREQUAL "simulator")
    
    # Configure FreeRTOS Port
    set(FREERTOS_PORT "MSVC_MINGW"
        CACHE STRING "FreeRTOS Port" FORCE)

    # Configure FreeRTOS Heap
    set(FREERTOS_HEAP "4"
        CACHE STRING "FreeRTOS Heap" FORCE)

    # Board-specific compile definitions
    add_compile_definitions(BOARD_SIMULATOR=1)

# Todo:elseif(BOARD STREQUAL "stm32")
# Todo:elseif(BOARD STREQUAL "esp32")
# Todo:elseif(BOARD STREQUAL "esp8266")
# Todo:elseif(BOARD STREQUAL "NCT6694B")
else()

    message(FATAL_ERROR "Unsupported BOARD: ${BOARD}")

endif()