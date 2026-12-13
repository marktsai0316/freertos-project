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

# Todo:esp32,esp8266
elseif(BOARD STREQUAL "nct6694b")
    add_compile_definitions(BOARD_NCT6694B=1)
elseif(BOARD STREQUAL "npcm845")
    add_compile_definitions(BOARD_NPCM845=1)
elseif(BOARD STREQUAL "stm32")
    add_compile_definitions(BOARD_STM32=1)
else()

    message(FATAL_ERROR "Unsupported BOARD: ${BOARD}")

endif()