target_sources(firmware PRIVATE
    gui.c
    gui_event.c
    gui_manager.c
    gui_theme.c
    models/model_system.c
    screens/screen_home.c
    screens/screen_network.c
    screens/screen_services.c
    screens/screen_settings.c
    screens/screen_storage.c
    widgets/widget_card.c
    widgets/widget_footer.c
    widgets/widget_header.c
    widgets/widget_navbar.c
    widgets/widget_status.c
)
target_include_directories(firmware PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(firmware PRIVATE lvgl bsp)
target_compile_definitions(firmware PRIVATE ENABLE_GUI=1)
