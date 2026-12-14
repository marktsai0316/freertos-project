#include <stdio.h>
#include <stdint.h>

#include "FreeRTOS.h"
#include "task.h"

#include "lvgl.h"
#include "bsp_gui.h"
#include "gui.h"
#include "lvgl.h"
#include "examples/lv_examples.h"
#include "demos/lv_demos.h"
//#if LV_USE_DEMO_WIDGETS
//#include "widgets/lv_demo_widgets.h"
//#endif


static lv_obj_t *counter_label;
static uint32_t counter = 0;

static void button_event_cb(lv_event_t *event)
{
    if (lv_event_get_code(event) == LV_EVENT_CLICKED)
    {
        counter++;

        lv_label_set_text_fmt(
            counter_label,
            "Counter: %lu",
            (unsigned long)counter
        );

        printf("[GUI] Counter: %lu\n",
               (unsigned long)counter);
    }
}
//TODO: 
static void gui_create_example(void)
{
/*
#define lv_example_get_started_1       lv_example_get_started_hello_world
#define lv_example_get_started_2       lv_example_get_started_button
#define lv_example_get_started_3       lv_example_get_started_slider
#define lv_example_get_started_4       lv_example_get_started_styles
*/
    lv_example_get_started_1();
    lv_example_get_started_2();
    lv_example_get_started_3();
    lv_example_get_started_4();

}
//TODO: 
static void gui_create_demo0(void)
{
    //widgets
    void lv_demo_widgets(void);
    //lv_demo_widgets();
    //benchmark
    void lv_demo_benchmark(void);
    //lv_demo_benchmark();
    //stress
    void lv_demo_stress(void);
    //lv_demo_stress();
    //music
    void lv_demo_music(void);
    //lv_demo_music();
    //keypad_encoder
    void lv_demo_keypad_encoder(void);
    //lv_demo_keypad_encoder();
    //vector_graphic_buffered
    void lv_demo_vector_graphic_buffered(void);
    //lv_demo_vector_graphic_buffered();
    //lv_demo_vector_graphic_not_buffered();
    //render
    void lv_demo_render(void);
    //lv_demo_render();
    //glTF
    void lv_demo_gltf(void);
    //lv_demo_gltf();

   
}
static void gui_create_demo(void)
{
    //widgets
    //benchmark
    char * args[] = {"benchmark"};
    printf("[GUI] Creating demo\n");
    if (!lv_demos_create(args, 1)) {
        printf("[GUI] Failed to create demo\n");
        lv_demos_show_help();
    }
    printf("[GUI] Demo created\n");
   // lv_demos_show_help();
}
static void gui_create_screen(void)
{
    lv_obj_t *screen = lv_screen_active();

    lv_obj_set_style_bg_color(
        screen,
        lv_color_hex(0xF4F6F9),
        0
    );

    /* Title */

    lv_obj_t *title = lv_label_create(screen);

    lv_label_set_text(title, "Hello FreeRTOS!");

    lv_obj_set_style_text_font(
        title,
        &lv_font_montserrat_24,
        0
    );

    lv_obj_align(
        title,
        LV_ALIGN_CENTER,
        0,
        -100
    );

    /* Version */

    lv_obj_t *version = lv_label_create(screen);

    lv_label_set_text(
        version,
        "GUI BSP v0.1 | LVGL + SDL2"
    );

    lv_obj_align(
        version,
        LV_ALIGN_CENTER,
        0,
        -55
    );

    /* Counter */

    counter_label = lv_label_create(screen);

    lv_label_set_text(
        counter_label,
        "Counter: 0"
    );

    lv_obj_align(
        counter_label,
        LV_ALIGN_CENTER,
        0,
        0
    );

    /* Button */

    lv_obj_t *button = lv_button_create(screen);

    lv_obj_set_size(button, 160, 50);

    lv_obj_align(
        button,
        LV_ALIGN_CENTER,
        0,
        65
    );

    lv_obj_add_event_cb(
        button,
        button_event_cb,
        LV_EVENT_CLICKED,
        NULL
    );

    lv_obj_t *label = lv_label_create(button);

    lv_label_set_text(label, "Click Me");

    lv_obj_center(label);
}

void lv_example_get_started_hello_world_mark(void)
{
    lv_obj_t * screen = lv_screen_active();
    lv_obj_set_style_bg_color(screen, lv_color_hex(0x003a57), 0);
    lv_obj_set_style_text_color(screen, lv_color_hex(0xffffff), 0);

    lv_obj_t * label = lv_label_create(screen);
    lv_obj_set_align(label, LV_ALIGN_CENTER);
    lv_label_set_text(label, "Hello world");
}

void gui_task(void *arg)
{
    (void)arg;

    printf("[GUI] Task started\n");

    lv_init();

    if (bsp_gui_init() != 0)
    {
        printf("[GUI] BSP init failed\n");

        vTaskDelete(NULL);
        return;
    }
//TODO: 
    //gui_create_example();
    //gui_create_screen();
    gui_create_demo();
//    lv_demo_widgets();
//lv_demo_benchmark();
//lv_demo_music();
//lv_example_button_1();
//lv_example_button_2();
//lv_example_get_started_1();
//extern void lv_example_get_started_hello_world(void);
//lv_example_get_started_hello_world_mark();

    printf("[GUI] Screen created\n");

    while (1)
    {
        lv_timer_handler();

        vTaskDelay(pdMS_TO_TICKS(10));
    }
}