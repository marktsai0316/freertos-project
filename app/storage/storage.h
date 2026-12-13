#ifndef STORAGE_H
#define STORAGE_H

#include "FreeRTOS.h"

BaseType_t storage_init(void);

BaseType_t storage_self_test(void);

void storage_task(void *arg);

#endif