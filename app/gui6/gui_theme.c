#include "gui_theme.h"
void gui_theme_init(lv_display_t *display) {
#if LV_USE_THEME_DEFAULT
 lv_display_set_theme(display,lv_theme_default_init(display,lv_palette_main(LV_PALETTE_BLUE),lv_palette_main(LV_PALETTE_CYAN),true,LV_FONT_DEFAULT));
#else
 (void)display;
#endif
}
