#ifndef KERNEL_MONITOR_H
#define KERNEL_MONITOR_H

#include <stdio.h>
#include "malloc.h"
#include <console.h>
#include "devices/input.h"

void kernel_monitor_init(void);
bool strncmp_m(char* a, char* b, int16_t n);

#endif
