#include "gui.h"
#include "FreeRTOS.h"
#include "task.h"

static lv_obj_t *screen;
static lv_obj_t *status_label;

static void button_event_cb(lv_event_t *e)
{
    lv_label_set_text(status_label, "System Running");
}

lv_obj_t *gui_create_screen(void)
{
    /* Create root screen */
    lv_obj_t *scr = lv_obj_create(NULL);

    lv_obj_set_style_bg_color(
        scr, lv_color_hex(0x101722), 0);

    lv_obj_set_style_text_color(
        scr, lv_color_white(), 0);

    lv_obj_remove_flag(scr, LV_OBJ_FLAG_SCROLLABLE);

    /* Title */
    lv_obj_t *title = lv_label_create(scr);

    lv_label_set_text(title, "FreeRTOS Dashboard");

    lv_obj_align(title, LV_ALIGN_TOP_MID, 0, 15);

    /* System status */
    status_label = lv_label_create(scr);

    lv_label_set_text(status_label, "System Ready");

    lv_obj_align(status_label, LV_ALIGN_CENTER, 0, -40);

    /* Button */
    lv_obj_t *btn = lv_button_create(scr);

    lv_obj_set_size(btn, 160, 45);

    lv_obj_align(btn, LV_ALIGN_CENTER, 0, 20);

    lv_obj_add_event_cb(
        btn,
        button_event_cb,
        LV_EVENT_CLICKED,
        NULL);

    lv_obj_t *label = lv_label_create(btn);

    lv_label_set_text(label, "Start");

    lv_obj_center(label);

    return scr;
}