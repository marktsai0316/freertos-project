set(FAT_DIR "${PROJECT_SOURCE_DIR}/FreeRTOS-Plus-FAT")

add_library(freertos_plus_fat STATIC
    ${FAT_DIR}/ff_crc.c
    ${FAT_DIR}/ff_dir.c
    ${FAT_DIR}/ff_error.c
    ${FAT_DIR}/ff_fat.c
    ${FAT_DIR}/ff_file.c
    ${FAT_DIR}/ff_format.c
    ${FAT_DIR}/ff_ioman.c
    ${FAT_DIR}/ff_locking.c
    ${FAT_DIR}/ff_memory.c
    ${FAT_DIR}/ff_stdio.c
    ${FAT_DIR}/ff_string.c
    ${FAT_DIR}/ff_sys.c
    ${FAT_DIR}/ff_time.c
)

target_include_directories(freertos_plus_fat
    PUBLIC
        ${FAT_DIR}/include
        ${PROJECT_SOURCE_DIR}/include
)

target_link_libraries(freertos_plus_fat
    PUBLIC
        freertos_kernel
)