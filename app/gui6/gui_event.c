#include "gui_event.h"
#include "gui_config.h"
#include "gui_internal.h"
#include "FreeRTOS.h"
#include "queue.h"
typedef struct {gui_event_type_t type;uint32_t value;} event_t;
static QueueHandle_t q;
bool gui_event_init(void){if(!q)q=xQueueCreate(GUI_EVENT_QUEUE_LEN,sizeof(event_t));return q!=NULL;}
void gui_event_deinit(void){if(q){vQueueDelete(q);q=NULL;}}
bool gui_event_post(gui_event_type_t type,uint32_t value){event_t e={type,value};return q && xQueueSend(q,&e,0)==pdPASS;}
void gui_event_process(void){event_t e;for(unsigned i=0;q && i<GUI_EVENT_QUEUE_LEN && xQueueReceive(q,&e,0)==pdPASS;i++){if(e.type==GUI_EVENT_SCREEN_CHANGE)gui_manager_show((gui_screen_id_t)e.value);else gui_model_event(e.type,e.value);}}
