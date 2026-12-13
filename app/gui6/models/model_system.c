#include "gui_internal.h"
#include "gui_event.h"
#include <stdio.h>
static char values[4][32]={"Unknown","Unknown","--","--"};
static lv_obj_t *labels[4][5];
void gui_model_bind(unsigned slot,lv_obj_t *label){if(slot>=4)return;for(unsigned i=0;i<5;i++)if(!labels[slot][i]){labels[slot][i]=label;break;}lv_label_set_text(label,values[slot]);}
void gui_model_refresh(void){for(unsigned s=0;s<4;s++)for(unsigned i=0;i<5;i++)if(labels[s][i])lv_label_set_text(labels[s][i],values[s]);}
void gui_model_event(unsigned type,uint32_t value){switch(type){case GUI_EVENT_NETWORK_UP:case GUI_EVENT_NETWORK_DOWN:snprintf(values[0],32,"%s",type==GUI_EVENT_NETWORK_UP?"Connected":"Disconnected");break;case GUI_EVENT_STORAGE_MOUNT:case GUI_EVENT_STORAGE_UNMOUNT:snprintf(values[1],32,"%s",type==GUI_EVENT_STORAGE_MOUNT?"Mounted":"Unmounted");break;case GUI_EVENT_CPU_UPDATE:snprintf(values[2],32,"%lu%%",(unsigned long)value);break;case GUI_EVENT_HEAP_UPDATE:snprintf(values[3],32,"%lu bytes",(unsigned long)value);break;default:return;}gui_model_refresh();}
