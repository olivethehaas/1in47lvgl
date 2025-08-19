#ifndef ST7789_H
#define ST7789_H


// SPI Defines
// We are going to use SPI 0, and allocate it to the following GPIO pins
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
#define LCD_SPI_PORT spi0 
#define LCD_CS 17
#define LCD_SCK 18      
#define LCD_MOSI 19   
#define LCD_RESET 20    
#define LCD_DC 16       
#define LCD_LED 21      
#define LCD_LED_PWM_MAX 2000 
#define RGB_IO 22


#define LCD_1IN47_HEIGHT 320
#define LCD_1IN47_WIDTH  172

#define HORIZONTAL 0
#define VERTICAL   1

#define LCD_1IN47_SetBacklight(Value) ; 

/* ST7789 ID code */
#define ST7789_DEVICE_CODE (0x858552u)

/* Level 1 Commands (from the display Datasheet) */
#define ST7789_CMD_NOP                             0x00
#define ST7789_CMD_SOFTWARE_RESET                  0x01
#define ST7789_CMD_READ_DISP_ID                    0x04

#define ST7789_CMD_READ_DISP_STATUS                0x09
#define ST7789_CMD_READ_DISP_POWER_MODE            0x0A
#define ST7789_CMD_READ_DISP_MADCTRL               0x0B
#define ST7789_CMD_READ_DISP_PIXEL_FORMAT          0x0C
#define ST7789_CMD_READ_DISP_IMAGE_MODE            0x0D
#define ST7789_CMD_READ_DISP_SIGNAL_MODE           0x0E
#define ST7789_CMD_READ_DISP_SELF_DIAGNOSTIC       0x0F
#define ST7789_CMD_ENTER_SLEEP_MODE                0x10
#define ST7789_CMD_SLEEP_OUT                       0x11
#define ST7789_CMD_PARTIAL_MODE_ON                 0x12
#define ST7789_CMD_NORMAL_DISP_MODE_ON             0x13
#define ST7789_CMD_DISP_INVERSION_OFF              0x20
#define ST7789_CMD_DISP_INVERSION_ON               0x21
#define ST7789_CMD_GAMMA_SET                       0x26
#define ST7789_CMD_DISPLAY_OFF                     0x28
#define ST7789_CMD_DISPLAY_ON                      0x29
#define ST7789_CMD_COLUMN_ADDRESS_SET              0x2A
#define ST7789_CMD_ROW_ADDRESS_SET                 0x2B
#define ST7789_CMD_MEMORY_WRITE                    0x2C
#define ST7789_CMD_MEMORY_READ                     0x2E
#define ST7789_CMD_PARTIAL_AREA                    0x30
#define ST7789_CMD_VERT_SCROLL_DEFINITION          0x33
#define ST7789_CMD_TEARING_EFFECT_LINE_OFF         0x34
#define ST7789_CMD_TEARING_EFFECT_LINE_ON          0x35
#define ST7789_CMD_MEMORY_ACCESS_CONTROL           0x36
#define ST7789_CMD_VERT_SCROLL_START_ADDRESS       0x37
#define ST7789_CMD_IDLE_MODE_OFF                   0x38
#define ST7789_CMD_IDLE_MODE_ON                    0x39
#define ST7789_CMD_INTERFACE_PIXEL_FORMAT_SET      0x3A
#define ST7789_CMD_WRITE_MEMORY_CONTINUE           0x3C
#define ST7789_CMD_READ_MEMORY_CONTINUE            0x3E
#define ST7789_CMD_SET_TEAR_SCANLINE               0x44
#define ST7789_CMD_GET_SCANLINE                    0x45
#define ST7789_CMD_WRITE_DISPLAY_BRIGHTNESS        0x51
#define ST7789_CMD_READ_DISPLAY_BRIGHTNESS         0x52
#define ST7789_CMD_WRITE_CTRL_DISPLAY              0x53
#define ST7789_CMD_READ_CTRL_DISPLAY               0x54
#define ST7789_CMD_WRITE_CONTENT_ADAPT_BRIGHTNESS  0x55
#define ST7789_CMD_READ_CONTENT_ADAPT_BRIGHTNESS   0x56
#define ST7789_CMD_WRITE_MIN_CAB_LEVEL             0x5E
#define ST7789_CMD_READ_MIN_CAB_LEVEL              0x5F
#define ST7789_CMD_READ_ABC_SELF_DIAG_RES          0x68
#define ST7789_CMD_READ_ID1                        0xDA
#define ST7789_CMD_READ_ID2                        0xDB
#define ST7789_CMD_READ_ID3                        0xDC

/* Level 2 Commands (from the display Datasheet) */
#define ST7789_CMD_RAM_CONTROL                     0xB0
#define ST7789_CMD_RGB_INTERFACE_CONTROL           0xB1
#define ST7789_CMD_PORCH_SETTING                   0xB2
#define ST7789_CMD_FRAME_RATE_CONTROL_PARTIAL      0xB3

#define ST7789_CMD_PARTIAL_MODE_CONTROL            0xB5

#define ST7789_CMD_GATE_CONTROL                    0xB7
#define ST7789_CMD_GATE_ON_TIMING_ADJ              0xB8
#define ST7789_CMD_DIGITAL_GAMMA_ADJ               0xBA
#define ST7789_CMD_VCOMS_SETTING                   0xBB
#define ST7789_CMD_LCM_CONTROL                     0xC0
#define ST7789_CMD_ID_COM_SETTING                  0xC1
#define ST7789_CMD_VDV_VRH_ENABLE                  0xC2
#define ST7789_CMD_VRH_SET                         0xC3
#define ST7789_CMD_VDV_SET                         0xC4
#define ST7789_CMD_VCOM_OFFSET_SET                 0xC5
#define ST7789_CMD_FRAME_RATE_CONTROL              0xC6
#define ST7789_CMD_CABC_CONTROL                    0xC7
#define ST7789_CMD_REG_VALUE_SELECTION_1           0xC8
#define ST7789_CMD_REG_VALUE_SELECTION_2           0xCA

#define ST7789_CMD_PWM_FREQ_SELECTION              0xCC

#define ST7789_CMD_POWER_CONTROL_1                 0xD0

#define ST7789_CMD_ENABLE_VAP_VAN                  0xD2

#define ST7789_CMD_GATE_OUTPUT_SEL                 0xD6
#define ST7789_CMD_COMMAND_2_ENABLE                0xDF
#define ST7789_CMD_POSITIVE_GAMMA_CONTROL          0xE0
#define ST7789_CMD_NEGATIVE_GAMMA_CONTROL          0xE1
#define ST7789_CMD_DIGITAL_GAMMA_LUT_RED           0xE2
#define ST7789_CMD_DIGITAL_GAMMA_LUT_BLUE          0xE3
#define ST7789_CMD_GATE_CTRL                       0xE4
#define ST7789_CMD_SPI2_ENABLE                     0xE7
#define ST7789_CMD_POWET_CONTROL_2                 0xE8
#define ST7789_CMD_EQUALIZE_TIME_CONTROL           0xE9
#define ST7789_CMD_PROGRAM_MODE_CONTROL            0xEC
#define ST7789_CMD_PROGRAM_MODE_ENABLE             0xFA
#define ST7789_CMD_NVM_SETTING                     0xFC
#define ST7789_CMD_PROGRAM_ACTION                  0xFE

// TFT DATA
#define TFT_MAD_MY  0x80
#define TFT_MAD_MX  0x40
#define TFT_MAD_MV  0x20
#define TFT_MAD_ML  0x10
#define TFT_MAD_RGB 0x00
#define TFT_MAD_BGR 0x08
#define TFT_MAD_MH  0x04
#define TFT_MAD_SS  0x02
#define TFT_MAD_GS  0x01


typedef struct{
    uint16_t WIDTH;
    uint16_t HEIGHT;
    uint8_t SCAN_DIR;
}LCD_1IN47_ATTRIBUTES;

extern LCD_1IN47_ATTRIBUTES LCD_1IN47;


void st7789_Init(uint8_t Scan_dir);

void st7789_Reset();

void st7789_SstLED(uint parcent);

void st7789_SendInitStr();

void st7789_SetCS(bool val);

void st7789_SetDC(bool val);

void st7789_Send_Cmd(uint8_t cmd);

void st7789_SendData(uint8_t data);

void st7789_setAttributes(uint8_t Scan_dir);

void st7789_SetWindow(uint Xstart, uint Ystart, uint Xend, uint Yend);

uint lcd_Get_Width(void);

uint lcd_Get_height(void);

#endif
