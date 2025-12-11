/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2024-2024. All rights reserved.
 *
 * Description: ILI9320 i80 interface driver implementation
 *
 * History:
 * 2024-12-XX, Create file.
 */

#include "ili9320_i80.h"
#include "osal_debug.h"
#include "cmsis_os2.h"

/* 数据线引脚数组（16位） */
static const pin_t g_data_pins[] = {
    ILI9320_I80_D0_PIN,
    ILI9320_I80_D1_PIN,
    ILI9320_I80_D2_PIN,
    ILI9320_I80_D3_PIN,
    ILI9320_I80_D4_PIN,
    ILI9320_I80_D5_PIN,
    ILI9320_I80_D6_PIN,
    ILI9320_I80_D7_PIN,
    ILI9320_I80_D8_PIN,
    ILI9320_I80_D9_PIN,
    ILI9320_I80_D10_PIN,
    ILI9320_I80_D11_PIN,
    ILI9320_I80_D12_PIN,
    ILI9320_I80_D13_PIN,
    ILI9320_I80_D14_PIN,
    ILI9320_I80_D15_PIN,
};

/* 内联函数：设置16位数据线 */
static inline void i80_set_data(uint16_t data)
{
    for (int i = 0; i < 16; i++) {
        uapi_gpio_set_val(g_data_pins[i], (data >> i) & 0x01 ? GPIO_LEVEL_HIGH : GPIO_LEVEL_LOW);
    }
}

/* 内联函数：写使能脉冲 */
static inline void i80_write_pulse(void)
{
    uapi_gpio_set_val(ILI9320_I80_WR_PIN, GPIO_LEVEL_LOW);
    /* 短暂延时 */
    for (volatile int i = 0; i < 5; i++);
    uapi_gpio_set_val(ILI9320_I80_WR_PIN, GPIO_LEVEL_HIGH);
    /* 短暂延时 */
    for (volatile int i = 0; i < 5; i++);
}

/* 初始化i80接口引脚 */
errcode_t ili9320_i80_init(void)
{
    //errcode_t ret;
    
    /* 配置所有引脚为GPIO输出模式 */
    uapi_pin_set_mode(ILI9320_I80_CS_PIN, HAL_PIO_FUNC_GPIO);
    uapi_pin_set_mode(ILI9320_I80_RS_PIN, HAL_PIO_FUNC_GPIO);
    uapi_pin_set_mode(ILI9320_I80_WR_PIN, HAL_PIO_FUNC_GPIO);
    uapi_pin_set_mode(ILI9320_I80_RD_PIN, HAL_PIO_FUNC_GPIO);
    uapi_pin_set_mode(ILI9320_I80_RST_PIN, HAL_PIO_FUNC_GPIO);
    
    for (int i = 0; i < 16; i++) {
        uapi_pin_set_mode(g_data_pins[i], HAL_PIO_FUNC_GPIO);
    }
    
    /* 设置GPIO方向为输出 */
    uapi_gpio_set_dir(ILI9320_I80_CS_PIN, GPIO_DIRECTION_OUTPUT);
    uapi_gpio_set_dir(ILI9320_I80_RS_PIN, GPIO_DIRECTION_OUTPUT);
    uapi_gpio_set_dir(ILI9320_I80_WR_PIN, GPIO_DIRECTION_OUTPUT);
    uapi_gpio_set_dir(ILI9320_I80_RD_PIN, GPIO_DIRECTION_OUTPUT);
    uapi_gpio_set_dir(ILI9320_I80_RST_PIN, GPIO_DIRECTION_OUTPUT);
    
    for (int i = 0; i < 16; i++) {
        uapi_gpio_set_dir(g_data_pins[i], GPIO_DIRECTION_OUTPUT);
    }
    
    /* 初始化信号状态 */
    uapi_gpio_set_val(ILI9320_I80_CS_PIN, GPIO_LEVEL_HIGH);
    uapi_gpio_set_val(ILI9320_I80_RS_PIN, GPIO_LEVEL_LOW);
    uapi_gpio_set_val(ILI9320_I80_WR_PIN, GPIO_LEVEL_HIGH);
    uapi_gpio_set_val(ILI9320_I80_RD_PIN, GPIO_LEVEL_HIGH);
    uapi_gpio_set_val(ILI9320_I80_RST_PIN, GPIO_LEVEL_HIGH);
    
    /* 复位序列 */
    uapi_gpio_set_val(ILI9320_I80_RST_PIN, GPIO_LEVEL_LOW);
    osDelay(10);
    uapi_gpio_set_val(ILI9320_I80_RST_PIN, GPIO_LEVEL_HIGH);
    osDelay(10);
    
    return ERRCODE_SUCC;
}

/* 写命令 */
errcode_t ili9320_i80_write_cmd(uint16_t cmd)
{
    /* 选择命令模式 */
    uapi_gpio_set_val(ILI9320_I80_RS_PIN, GPIO_LEVEL_LOW);
    /* 片选有效 */
    uapi_gpio_set_val(ILI9320_I80_CS_PIN, GPIO_LEVEL_LOW);
    
    /* 一次写入16位命令 */
    i80_set_data(cmd);
    i80_write_pulse();
    
    /* 片选无效 */
    uapi_gpio_set_val(ILI9320_I80_CS_PIN, GPIO_LEVEL_HIGH);
    
    return ERRCODE_SUCC;
}

/* 写数据 */
errcode_t ili9320_i80_write_data(uint16_t data)
{
    /* 选择数据模式 */
    uapi_gpio_set_val(ILI9320_I80_RS_PIN, GPIO_LEVEL_HIGH);
    /* 片选有效 */
    uapi_gpio_set_val(ILI9320_I80_CS_PIN, GPIO_LEVEL_LOW);
    
    /* 一次写入16位数据 */
    i80_set_data(data);
    i80_write_pulse();
    
    /* 片选无效 */
    uapi_gpio_set_val(ILI9320_I80_CS_PIN, GPIO_LEVEL_HIGH);
    
    return ERRCODE_SUCC;
}

/* 写命令和数据 */
errcode_t ili9320_i80_write_cmd_data(uint16_t cmd, uint16_t data)
{
    ili9320_i80_write_cmd(cmd);
    ili9320_i80_write_data(data);
    return ERRCODE_SUCC;
}

/* 写数据数组 */
errcode_t ili9320_i80_write_data_array(const uint16_t *data, uint32_t len)
{
    if (data == NULL || len == 0) {
        return ERRCODE_INVALID_PARAM;
    }
    
    /* 选择数据模式 */
    uapi_gpio_set_val(ILI9320_I80_RS_PIN, GPIO_LEVEL_HIGH);
    /* 片选有效 */
    uapi_gpio_set_val(ILI9320_I80_CS_PIN, GPIO_LEVEL_LOW);
    
    for (uint32_t i = 0; i < len; i++) {
        /* 一次写入16位数据 */
        i80_set_data(data[i]);
        i80_write_pulse();
    }
    
    /* 片选无效 */
    uapi_gpio_set_val(ILI9320_I80_CS_PIN, GPIO_LEVEL_HIGH);
    
    return ERRCODE_SUCC;
}

/* 初始化显示 */
errcode_t ili9320_init_display(void)
{
    /* 初始化i80接口 */
    ili9320_i80_init();
    osDelay(50);
    
    /* ILI9320初始化序列 */
    ili9320_i80_write_cmd_data(ILI9320_DRIVER_OUTPUT_CTRL, 0x0100);
    ili9320_i80_write_cmd_data(ILI9320_DRIVING_WAVEFORM_CTRL, 0x0700);
    ili9320_i80_write_cmd_data(ILI9320_ENTRY_MODE, 0x1030);
    ili9320_i80_write_cmd_data(ILI9320_DISPLAY_CTRL2, 0x0202);
    ili9320_i80_write_cmd_data(ILI9320_DISPLAY_CTRL3, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_DISPLAY_CTRL4, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_RGB_DISPLAY_INTERFACE, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_FRAME_MARKER_POSITION, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_POWER_CTRL1, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_POWER_CTRL2, 0x0007);
    ili9320_i80_write_cmd_data(ILI9320_POWER_CTRL3, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_POWER_CTRL4, 0x0000);
    osDelay(200);
    ili9320_i80_write_cmd_data(ILI9320_POWER_CTRL1, 0x1690);
    ili9320_i80_write_cmd_data(ILI9320_POWER_CTRL2, 0x0227);
    osDelay(50);
    ili9320_i80_write_cmd_data(ILI9320_POWER_CTRL3, 0x001A);
    osDelay(50);
    ili9320_i80_write_cmd_data(ILI9320_POWER_CTRL4, 0x1800);
    ili9320_i80_write_cmd_data(ILI9320_POWER_CTRL7, 0x002A);
    osDelay(50);
    ili9320_i80_write_cmd_data(ILI9320_FRAME_RATE_COLOR_CTRL, 0x000D);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL1, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL2, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL3, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL4, 0x0206);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL5, 0x0808);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL6, 0x0007);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL7, 0x0201);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL8, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL9, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_GAMMA_CTRL10, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_HORIZONTAL_START, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_HORIZONTAL_END, 0x00EF);
    ili9320_i80_write_cmd_data(ILI9320_VERTICAL_START, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_VERTICAL_END, 0x013F);
    ili9320_i80_write_cmd_data(ILI9320_GATE_SCAN_CTRL, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_BASE_IMAGE_DISPLAY_CTRL, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_VERTICAL_SCROLL_CTRL, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_PARTIAL_IMAGE1_DISPLAY, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_PARTIAL_IMAGE1_START, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_PARTIAL_IMAGE1_END, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_PARTIAL_IMAGE2_DISPLAY, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_PARTIAL_IMAGE2_START, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_PARTIAL_IMAGE2_END, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_PANEL_INTERFACE_CTRL1, 0x0010);
    ili9320_i80_write_cmd_data(ILI9320_PANEL_INTERFACE_CTRL2, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_PANEL_INTERFACE_CTRL4, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_HORIZONTAL_ADDRESS, 0x0000);
    ili9320_i80_write_cmd_data(ILI9320_VERTICAL_ADDRESS, 0x0000);
    
    /* 打开显示 */
    ili9320_i80_write_cmd_data(ILI9320_DISPLAY_CTRL1, 0x0133);
    osDelay(50);
    
    return ERRCODE_SUCC;
}

/* 设置显示窗口 */
errcode_t ili9320_set_window(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2)
{
    ili9320_i80_write_cmd_data(ILI9320_HORIZONTAL_START, x1);
    ili9320_i80_write_cmd_data(ILI9320_HORIZONTAL_END, x2);
    ili9320_i80_write_cmd_data(ILI9320_VERTICAL_START, y1);
    ili9320_i80_write_cmd_data(ILI9320_VERTICAL_END, y2);
    ili9320_i80_write_cmd_data(ILI9320_HORIZONTAL_ADDRESS, x1);
    ili9320_i80_write_cmd_data(ILI9320_VERTICAL_ADDRESS, y1);
    ili9320_i80_write_cmd(ILI9320_WRITE_DATA_TO_GRAM);
    return ERRCODE_SUCC;
}

/* 填充颜色 */
errcode_t ili9320_fill_color(uint16_t color, uint32_t pixel_count)
{
    /* 选择数据模式 */
    uapi_gpio_set_val(ILI9320_I80_RS_PIN, GPIO_LEVEL_HIGH);
    /* 片选有效 */
    uapi_gpio_set_val(ILI9320_I80_CS_PIN, GPIO_LEVEL_LOW);
    
    for (uint32_t i = 0; i < pixel_count; i++) {
        /* 一次写入16位颜色数据 */
        i80_set_data(color);
        i80_write_pulse();
    }
    
    /* 片选无效 */
    uapi_gpio_set_val(ILI9320_I80_CS_PIN, GPIO_LEVEL_HIGH);
    
    return ERRCODE_SUCC;
}

