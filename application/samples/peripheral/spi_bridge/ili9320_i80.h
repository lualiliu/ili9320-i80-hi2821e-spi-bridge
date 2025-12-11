/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2024-2024. All rights reserved.
 *
 * Description: ILI9320 i80 interface driver header file
 *
 * History:
 * 2024-12-XX, Create file.
 */

#ifndef ILI9320_I80_H
#define ILI9320_I80_H

#include <stdint.h>
#include "errcode.h"
#include "pinctrl.h"
#include "gpio.h"

#ifdef __cplusplus
#if __cplusplus
extern "C" {
#endif
#endif

/* ILI9320 i80接口引脚定义 */
#define ILI9320_I80_CS_PIN      S_MGPIO3   /* 片选信号 */
#define ILI9320_I80_RS_PIN      S_MGPIO4   /* 寄存器选择信号 (A0/DC) */
#define ILI9320_I80_WR_PIN      S_MGPIO5   /* 写使能信号 */
#define ILI9320_I80_RD_PIN      S_MGPIO6   /* 读使能信号 */
#define ILI9320_I80_RST_PIN     S_MGPIO7   /* 复位信号 */
#define ILI9320_I80_D0_PIN      S_MGPIO8   /* 数据线D0 */
#define ILI9320_I80_D1_PIN      S_MGPIO9   /* 数据线D1 */
#define ILI9320_I80_D2_PIN      S_MGPIO10  /* 数据线D2 */
#define ILI9320_I80_D3_PIN      S_MGPIO11  /* 数据线D3 */
#define ILI9320_I80_D4_PIN      S_MGPIO12  /* 数据线D4 */
#define ILI9320_I80_D5_PIN      S_MGPIO13  /* 数据线D5 */
#define ILI9320_I80_D6_PIN      S_MGPIO14  /* 数据线D6 */
#define ILI9320_I80_D7_PIN      S_MGPIO15  /* 数据线D7 */
#define ILI9320_I80_D8_PIN      S_MGPIO16  /* 数据线D8 */
#define ILI9320_I80_D9_PIN      S_MGPIO17  /* 数据线D9 */
#define ILI9320_I80_D10_PIN     S_MGPIO18  /* 数据线D10 */
#define ILI9320_I80_D11_PIN     S_MGPIO19  /* 数据线D11 */
#define ILI9320_I80_D12_PIN     S_MGPIO20  /* 数据线D12 */
#define ILI9320_I80_D13_PIN     S_MGPIO21  /* 数据线D13 */
#define ILI9320_I80_D14_PIN     S_MGPIO22  /* 数据线D14 */
#define ILI9320_I80_D15_PIN     S_MGPIO23  /* 数据线D15 */

/* ILI9320寄存器定义 */
#define ILI9320_REG_INDEX       0x00
#define ILI9320_REG_GRAM        0x22

/* ILI9320初始化命令 */
#define ILI9320_DRIVER_OUTPUT_CTRL      0x01
#define ILI9320_DRIVING_WAVEFORM_CTRL   0x02
#define ILI9320_ENTRY_MODE              0x03
#define ILI9320_DISPLAY_CTRL1           0x07
#define ILI9320_DISPLAY_CTRL2           0x08
#define ILI9320_DISPLAY_CTRL3           0x09
#define ILI9320_DISPLAY_CTRL4           0x0A
#define ILI9320_RGB_DISPLAY_INTERFACE   0x0C
#define ILI9320_FRAME_MARKER_POSITION   0x0D
#define ILI9320_POWER_CTRL1             0x10
#define ILI9320_POWER_CTRL2             0x11
#define ILI9320_POWER_CTRL3             0x12
#define ILI9320_POWER_CTRL4             0x13
#define ILI9320_HORIZONTAL_ADDRESS      0x20
#define ILI9320_VERTICAL_ADDRESS        0x21
#define ILI9320_WRITE_DATA_TO_GRAM      0x22
#define ILI9320_POWER_CTRL7             0x29
#define ILI9320_FRAME_RATE_COLOR_CTRL   0x2B
#define ILI9320_GAMMA_CTRL1             0x30
#define ILI9320_GAMMA_CTRL2             0x31
#define ILI9320_GAMMA_CTRL3             0x32
#define ILI9320_GAMMA_CTRL4             0x35
#define ILI9320_GAMMA_CTRL5             0x36
#define ILI9320_GAMMA_CTRL6             0x37
#define ILI9320_GAMMA_CTRL7             0x38
#define ILI9320_GAMMA_CTRL8             0x39
#define ILI9320_GAMMA_CTRL9             0x3C
#define ILI9320_GAMMA_CTRL10            0x3D
#define ILI9320_HORIZONTAL_START        0x50
#define ILI9320_HORIZONTAL_END          0x51
#define ILI9320_VERTICAL_START          0x52
#define ILI9320_VERTICAL_END            0x53
#define ILI9320_GATE_SCAN_CTRL          0x60
#define ILI9320_BASE_IMAGE_DISPLAY_CTRL 0x61
#define ILI9320_VERTICAL_SCROLL_CTRL    0x6A
#define ILI9320_PARTIAL_IMAGE1_DISPLAY  0x80
#define ILI9320_PARTIAL_IMAGE1_START    0x81
#define ILI9320_PARTIAL_IMAGE1_END     0x82
#define ILI9320_PARTIAL_IMAGE2_DISPLAY  0x83
#define ILI9320_PARTIAL_IMAGE2_START    0x84
#define ILI9320_PARTIAL_IMAGE2_END     0x85
#define ILI9320_PANEL_INTERFACE_CTRL1   0x90
#define ILI9320_PANEL_INTERFACE_CTRL2   0x92
#define ILI9320_PANEL_INTERFACE_CTRL4   0x95

/**
 * @brief 初始化ILI9320 i80接口
 * @retval ERRCODE_SUCC 成功
 * @retval Other 失败
 */
errcode_t ili9320_i80_init(void);

/**
 * @brief 写命令到ILI9320
 * @param cmd 命令值
 * @retval ERRCODE_SUCC 成功
 * @retval Other 失败
 */
errcode_t ili9320_i80_write_cmd(uint16_t cmd);

/**
 * @brief 写数据到ILI9320
 * @param data 数据值
 * @retval ERRCODE_SUCC 成功
 * @retval Other 失败
 */
errcode_t ili9320_i80_write_data(uint16_t data);

/**
 * @brief 写命令和数据到ILI9320
 * @param cmd 命令值
 * @param data 数据值
 * @retval ERRCODE_SUCC 成功
 * @retval Other 失败
 */
errcode_t ili9320_i80_write_cmd_data(uint16_t cmd, uint16_t data);

/**
 * @brief 写数据数组到ILI9320
 * @param data 数据数组
 * @param len 数据长度
 * @retval ERRCODE_SUCC 成功
 * @retval Other 失败
 */
errcode_t ili9320_i80_write_data_array(const uint16_t *data, uint32_t len);

/**
 * @brief 初始化ILI9320显示
 * @retval ERRCODE_SUCC 成功
 * @retval Other 失败
 */
errcode_t ili9320_init_display(void);

/**
 * @brief 设置显示窗口
 * @param x1 起始X坐标
 * @param y1 起始Y坐标
 * @param x2 结束X坐标
 * @param y2 结束Y坐标
 * @retval ERRCODE_SUCC 成功
 * @retval Other 失败
 */
errcode_t ili9320_set_window(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2);

/**
 * @brief 填充颜色到显示区域
 * @param color 颜色值 (RGB565格式)
 * @param pixel_count 像素数量
 * @retval ERRCODE_SUCC 成功
 * @retval Other 失败
 */
errcode_t ili9320_fill_color(uint16_t color, uint32_t pixel_count);

#ifdef __cplusplus
#if __cplusplus
}
#endif
#endif

#endif /* ILI9320_I80_H */

