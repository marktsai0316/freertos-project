# Include using add_subdirectory(app/gui) AFTER creating firmware target.
# Remove any existing standalone app/gui/gui.c entry from firmware sources.
target_sources(firmware PRIVATE

    gui.c
    gui_manager.c
    gui_theme.c

    screens/screen_home.c
    screens/screen_network.c
    screens/screen_storage.c
    screens/screen_settings.c

    widgets/widget_header.c
    widgets/widget_status.c
    widgets/widget_navbar.c
)

target_include_directories(firmware PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
)

target_link_libraries(firmware PRIVATE
    lvgl
)
