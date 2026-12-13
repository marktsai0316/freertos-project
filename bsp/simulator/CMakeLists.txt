add_library(bsp STATIC
    # v0.1
    bsp.c
    gpio.c
    uart.c

    # v0.2
    i2c.c
    spi.c
    flash.c
    reg.c

    # v0.3
    espi.c
    pch.c
    power.c
    mailbox.c
    irq.c
)

target_sources(bsp PRIVATE
    logging.c
)

target_include_directories(bsp PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

target_link_libraries(bsp PUBLIC
    freertos_kernel
)

#FreeRTOS-Plus-FAT
set(FAT_DIR "${PROJECT_SOURCE_DIR}/FreeRTOS-Plus-FAT")

target_sources(bsp
    PRIVATE
        #mark: storage/ramdisk.c
        ${FAT_DIR}/portable/common/ff_ramdisk.c
        storage/filedisk.c
)

target_link_libraries(bsp PUBLIC
    freertos_kernel
    freertos_plus_fat
)
target_include_directories(bsp
    PRIVATE
        ${FAT_DIR}/portable/common

    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
)

target_link_libraries(bsp
    PUBLIC
        freertos_plus_fat
)


if(ENABLE_GUI_OLD)

    target_sources(bsp
        PRIVATE
            gui/gui_sdl.c
    )

    target_link_libraries(bsp
        PUBLIC
            lvgl
            SDL2::SDL2
    )

endif()


if(ENABLE_GUI)

   target_sources(bsp PRIVATE
        ../common/gui/gui_bsp.c
        gui/display_sdl.c
        gui/input_sdl.c
    )

    target_include_directories(bsp PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/../include
    )

    target_link_libraries(bsp
        PUBLIC
            lvgl
            SDL2::SDL2
    )

endif()