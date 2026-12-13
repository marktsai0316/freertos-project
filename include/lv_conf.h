#ifndef LV_CONF_H
#define LV_CONF_H
/*LV_COLOR_DEPTH is deprecated and will be removed in a future release. Define LV_COLOR_FORMAT_DEFAULT instead
 #warning LV_COLOR_DEPTH is deprecated and will be removed in a future release. Define LV_COLOR_FORMAT_DEFAULT instead*/
//#define LV_COLOR_DEPTH 32

#define LV_COLOR_FORMAT_DEFAULT LV_COLOR_FORMAT_XRGB8888

/* Memory */
#define LV_USE_STDLIB_MALLOC LV_STDLIB_BUILTIN
#define LV_MEM_SIZE (256U * 1024U)

/* Operating System */
#define LV_USE_OS LV_OS_NONE

/* Display refresh */
#define LV_DEF_REFR_PERIOD  33

/* Logging */
#define LV_USE_LOG 1
#define LV_LOG_LEVEL LV_LOG_LEVEL_WARN

/* Font */
#define LV_FONT_MONTSERRAT_14 1
#define LV_FONT_MONTSERRAT_24 1

#define LV_FONT_DEFAULT &lv_font_montserrat_14

/* Widgets */
#define LV_USE_LABEL  1
#define LV_USE_BUTTON 1

/* SDL2 Simulator */
#define LV_USE_SDL 1

#define LV_SDL_INCLUDE_PATH <SDL2/SDL.h>
#define LV_SDL_RENDER_MODE LV_DISPLAY_RENDER_MODE_DIRECT

#endif