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