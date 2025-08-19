#include "lvgl_init.h"
#include "st7789.h"


int dma_tx;
dma_channel_config c;


void lvgl_init()
{

    // Get a free channel, panic() if there are none
    dma_tx = dma_claim_unused_channel(true);
    c = dma_channel_get_default_config(dma_tx);
    channel_config_set_transfer_data_size(&c, DMA_SIZE_8);
    channel_config_set_dreq(&c, spi_get_dreq(LCD_SPI_PORT, true));
    channel_config_set_read_increment(&c, true);
    channel_config_set_write_increment(&c, false);

    add_repeating_timer_ms(5, repeating_lvgl_timer_callback, NULL, &lvgl_timer);

    lv_init();

      /*3.Init LVGL display*/
    buf0 = (lv_color_t *)malloc(LCD_1IN47_WIDTH * LCD_1IN47_HEIGHT / 2 * sizeof(lv_color_t));
    buf1 = (lv_color_t *)malloc(LCD_1IN47_WIDTH * LCD_1IN47_HEIGHT / 2 * sizeof(lv_color_t));
    lv_disp_draw_buf_init(&disp_buf, buf0, buf1, LCD_1IN47_WIDTH * LCD_1IN47_HEIGHT / 2); 
    lv_disp_drv_init(&disp_drv);    
    disp_drv.flush_cb = disp_flush_cb;
    disp_drv.draw_buf = &disp_buf;        
    disp_drv.ver_res = LCD_1IN47_WIDTH;
    disp_drv.hor_res = LCD_1IN47_HEIGHT;
    lv_disp_t *disp= lv_disp_drv_register(&disp_drv);   
    /*Init DMA for transmit color data from memory to SPI*/
    dma_channel_set_irq0_enabled(dma_tx, true);
    irq_set_exclusive_handler(DMA_IRQ_0, dma_handler);
    irq_set_enabled(DMA_IRQ_0, true);
}

/********************************************************************************
brief:	Refresh image by transferring the color data to the SPI bus by DMA
parameter:
********************************************************************************/

static void disp_flush_cb(lv_disp_drv_t * disp, const lv_area_t * area, lv_color_t * color_p)
{
    st7789_SetWindow(area->x1, area->y1, area->x2+1, area->y2+1);
    st7789_SetDC(1);
    st7789_SetCS(0);
         dma_channel_configure(
                dma_tx,             // Channel to be configured
                &c,                     // The configuration we just created
                &spi_get_hw(LCD_SPI_PORT)->dr,                    // The initial write address
                color_p,                    // The initial read address
                ((area->x2 + 1 - area-> x1)*(area->y2 + 1 - area -> y1))*2,    
                true);                    // Start immediately.
}


/********************************************************************************
brief:   Indicate ready with the flushing when DMA complete transmission
parameter:
********************************************************************************/
static void dma_handler(void)
{
    if (dma_channel_get_irq0_status(dma_tx)) {
        dma_channel_acknowledge_irq0(dma_tx);
        st7789_SetCS(1);
        lv_disp_flush_ready(&disp_drv); // Indicate you are ready with the flushing
    }
}


/********************************************************************************
brief:   Report the elapsed time to LVGL each 5ms
parameter:
********************************************************************************/
static bool repeating_lvgl_timer_callback(struct repeating_timer *t) 
{
    lv_tick_inc(5);
    return true;
}
