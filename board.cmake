message(STATUS "Target Board: ${BOARD}")

if(BOARD STREQUAL "simulator")

    set(FREERTOS_PORT "MSVC_MINGW"
        CACHE STRING "FreeRTOS Port" FORCE)

    set(FREERTOS_HEAP "4"
        CACHE STRING "FreeRTOS Heap" FORCE)

    add_compile_definitions(BOARD_SIMULATOR=1)

else()

    message(FATAL_ERROR "Unsupported BOARD: ${BOARD}")

endif()