/*drive for st7789
4-Line Serial Interface 
color mode 65K RGB 565
*/
#include <stdio.h>
#include "pico/stdlib.h"
#include "hardware/spi.h"
#include "hardware/dma.h"
#include "hardware/pwm.h"
#include "st7789.h"

LCD_1IN47_ATTRIBUTES LCD_1IN47;

uint slice_num;

typedef struct {
        uint8_t cmd;
        uint8_t dat[16];
        uint datLen;
        uint32_t sleep;
} st7789_ini_str_t;

st7789_ini_str_t lcd_ini_str[] = {
        {ST7789_CMD_SLEEP_OUT, {0x00}, 0, 120}, 
        {ST7789_CMD_INTERFACE_PIXEL_FORMAT_SET, {0x05}, 1, 0},
        {ST7789_CMD_PORCH_SETTING,{0X0C,0X0C,0X00,0X33,0X33}, 5, 0},
        {ST7789_CMD_GATE_CONTROL, {0X35}, 1, 0},
        {ST7789_CMD_VCOMS_SETTING, {0X35}, 1, 0},
        {ST7789_CMD_LCM_CONTROL, {0X2C}, 1, 0},
        {ST7789_CMD_VDV_VRH_ENABLE, {0X01}, 1, 0},
        {ST7789_CMD_VRH_SET, {0X13}, 1, 0},
        {ST7789_CMD_VDV_SET, {0X20}, 1, 0},
        {ST7789_CMD_FRAME_RATE_CONTROL, {0X0F}, 1, 0},
        {ST7789_CMD_POWER_CONTROL_1, {0XA4,0XA1}, 2, 0},
        {ST7789_CMD_GATE_OUTPUT_SEL, {0XA1}, 1, 0},
        {ST7789_CMD_POSITIVE_GAMMA_CONTROL, {0XF0,0X00,0X04,0X04,0X04,
         0X05,0X29,0X33,0X3E,0X38,0X12,0X12,0X28,0X30}, 14, 0},
        {ST7789_CMD_NEGATIVE_GAMMA_CONTROL, {0XF0,0X07,0X0A,0X0D,0X0B,
         0X07,0X28,0X33,0X3E,0X36,0X14,0X14,0X29,0X32}, 14, 0},
        {ST7789_CMD_DISP_INVERSION_ON, {0X00}, 0, 0},
        {ST7789_CMD_SLEEP_OUT, {0x00}, 0, 120}, 
        {ST7789_CMD_DISPLAY_ON, {0X00, 0, 0}},
        {0x00, {0x00}, 0, 0}                            /* EOL */
};

struct
{
        uint width;
        uint height;
} st7789_resolution;


void st7789_Init(uint8_t Scan_dir)
{

        // SPI initialisation. This example will use SPI at 1MHz.
        spi_init(LCD_SPI_PORT, 1 * 1000 * 1000);
        spi_set_baudrate(LCD_SPI_PORT, 46000000);
        //gpio_set_function(LCD_CS, GPIO_FUNC_SIO);
        gpio_set_function(LCD_SCK, GPIO_FUNC_SPI);
        gpio_set_function(LCD_MOSI, GPIO_FUNC_SPI);

        // Chip select is active-low, so we'll initialise it to a driven-high state
        gpio_init(LCD_CS);
        gpio_set_dir(LCD_CS, GPIO_OUT);
        gpio_put(LCD_CS, 1);
        gpio_init(LCD_DC);
        gpio_set_dir(LCD_DC, GPIO_OUT);
        gpio_put(LCD_DC, 0);
        gpio_init(LCD_RESET);
        gpio_set_dir(LCD_RESET, GPIO_OUT);
        gpio_put(LCD_RESET, 1);

        
        // LCD BackLight PWM control
        gpio_set_function(LCD_LED, GPIO_FUNC_PWM);
        slice_num = pwm_gpio_to_slice_num(LCD_LED);
        pwm_set_wrap(slice_num, (LCD_LED_PWM_MAX - 1));
        pwm_set_chan_level(slice_num, LCD_LED, 0);
        pwm_set_enabled(slice_num, true);
        
       
        // initialize LCD
        st7789_Reset();
        st7789_SstLED(10);
        // Set the resolution and scanning method of the screen
        st7789_setAttributes(Scan_dir);

        st7789_SendInitStr();

        st7789_SstLED(100);
}

void st7789_Reset()
{
        gpio_put(LCD_RESET, 1);
        sleep_ms(100);
        gpio_put(LCD_RESET, 0);
        sleep_ms(100);
        gpio_put(LCD_RESET, 1);
        sleep_ms(100);
}

void st7789_SstLED(uint parcent)
{
        if (parcent > 100)
        {
                parcent = 100;
        }
        pwm_set_chan_level(slice_num, LCD_LED, parcent * 20);
}

void st7789_SendInitStr()
{
        st7789_SetCS(0);
        uint i = 0;
        while(lcd_ini_str[i].cmd != 0x00)
        {
                uint8_t cmd = lcd_ini_str[i].cmd;
                uint datLen = lcd_ini_str[i].datLen;
                uint8_t *dat;
                dat = &(lcd_ini_str[i].dat[0]);
                uint32_t slp = lcd_ini_str[i].sleep;

                st7789_SetDC(0);
                st7789_SetCS(0);
                spi_write_blocking(LCD_SPI_PORT, &cmd, 1);
                st7789_SetCS(1);

                if(datLen > 0)
                {
                        for(int i = 0; i<datLen; i++)
                        {
                        st7789_SetDC(1);
                        st7789_SetCS(0);
                        spi_write_blocking(LCD_SPI_PORT, dat+i, 1);
                        st7789_SetCS(1);
                        }
                }
                if(slp > 0)
                {
                        sleep_ms(slp);
                }
                i++;
        }
        st7789_SetCS(1);
}

void st7789_SetCS(bool val)
{
        asm volatile("nop\n");
        asm volatile("nop\n");
        gpio_put(LCD_CS, val);
        asm volatile("nop\n");
        asm volatile("nop\n");
}

void st7789_SetDC(bool val)
{
        asm volatile("nop\n");
        asm volatile("nop\n");
        gpio_put(LCD_DC, val);
        asm volatile("nop\n");
        asm volatile("nop\n");
}

void st7789_Send_Cmd(uint8_t cmd)
{
        st7789_SetDC(0);
        st7789_SetCS(0);   
        spi_write_blocking(LCD_SPI_PORT, &cmd, 1);
        st7789_SetCS(1);
}


void st7789_SendData(uint8_t data)
{
        st7789_SetDC(1);
        st7789_SetCS(0);
        spi_write_blocking(LCD_SPI_PORT, &data, 1);
        st7789_SetCS(1);
}



void st7789_setAttributes(uint8_t Scan_dir)
{    // Get the screen scan direction
    LCD_1IN47.SCAN_DIR = Scan_dir;
    uint8_t MemoryAccessReg = 0x00;

    // Get GRAM and LCD width and height
    if (Scan_dir == HORIZONTAL)
    {
        LCD_1IN47.HEIGHT = LCD_1IN47_WIDTH;
        LCD_1IN47.WIDTH = LCD_1IN47_HEIGHT;
        MemoryAccessReg = 0X00;
    }
    else
    {
        LCD_1IN47.HEIGHT = LCD_1IN47_HEIGHT;
        LCD_1IN47.WIDTH = LCD_1IN47_WIDTH;
        MemoryAccessReg = 0X70;
    }

        st7789_Send_Cmd(ST7789_CMD_MEMORY_ACCESS_CONTROL);
        st7789_SendData(MemoryAccessReg);
}

void st7789_SetWindow(uint Xstart, uint Ystart, uint Xend, uint Yend)
{
 	if (LCD_1IN47.SCAN_DIR == HORIZONTAL)
	{ 
		// set the X coordinates
		st7789_Send_Cmd(0x2A);
		st7789_SendData(0x00);
		st7789_SendData(Xstart + 0x22);
		st7789_SendData(((Xend + 0x22) - 1) >> 8);
		st7789_SendData((Xend + 0x22) - 1);

		// set the Y coordinates
		st7789_Send_Cmd(0x2B);
		st7789_SendData(0x00);
		st7789_SendData(Ystart);
		st7789_SendData((Yend - 1) >> 8);
		st7789_SendData(Yend - 1);
	}
	else
	{ 
		// set the X coordinates
		st7789_Send_Cmd(0x2A);
		st7789_SendData(Xstart >> 8);
		st7789_SendData(Xstart);
		st7789_SendData((Xend - 1) >> 8);
		st7789_SendData(Xend - 1);

		// set the Y coordinates
		st7789_Send_Cmd(0x2B);
		st7789_SendData(Ystart >> 8);
		st7789_SendData(Ystart + 0x22);
		st7789_SendData((Yend - 1 + 0x22) >> 8);
		st7789_SendData(Yend - 1 + 0x22);
	}
        st7789_Send_Cmd(ST7789_CMD_MEMORY_WRITE);
}

uint lcd_Get_Width()
{
        return(LCD_1IN47.WIDTH);
}


uint lcd_Get_height()
{
        return(LCD_1IN47.HEIGHT);
}
