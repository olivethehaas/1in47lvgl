#ifndef _LVGL_INIT_H_
#define _LVGL_INIT_H_

#include <stdio.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "libraries/lvgl/lvgl.h"
#include "hardware/timer.h"
#include "hardware/spi.h"
#include "hardware/dma.h"


// LVGL
static lv_disp_draw_buf_t disp_buf;
static lv_color_t *buf0;
static lv_color_t *buf1;
static lv_disp_drv_t disp_drv;


// Timer 
static struct repeating_timer lvgl_timer;


void lvgl_init();
static void disp_flush_cb(lv_disp_drv_t * disp, const lv_area_t * area, lv_color_t * color_p);
static void dma_handler(void);
static bool repeating_lvgl_timer_callback(struct repeating_timer *t); 
#endif