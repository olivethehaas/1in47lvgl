#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/dma.h"

#include "ui/screens.h"
#include "ui/ui.h"
#include "libraries/comp/st7789.h"
#include "libraries/lvgl/lvgl.h"
#include "lvgl_init.h"


int main()
{
  stdio_init_all();
  st7789_Init(VERTICAL);
  lvgl_init();
  ui_init();
  while (true)
  {
    lv_timer_handler();
    sleep_ms(5);
  }
}
