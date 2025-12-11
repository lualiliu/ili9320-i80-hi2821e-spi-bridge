/**
 * Copyright (c) HiSilicon (Shanghai) Technologies Co., Ltd. 2024-2024. All rights reserved.
 *
 * Description: SPI Bridge Demo - HI2821E作为桥接芯片，通过i80方式点亮ili9320，并作为SPI从设备接收屏数据
 *
 * History:
 * 2024-12-XX, Create file.
 */

#include "pinctrl.h"
#include "spi.h"
#include "ili9320_i80.h"
#include "osal_debug.h"
#include "cmsis_os2.h"
#include "app_init.h"

#define SPI_SLAVE_NUM                   1
#define SPI_FREQUENCY                   10  /* 10MHz */
#define SPI_CLK_POLARITY                0
#define SPI_CLK_PHASE                   0
#define SPI_FRAME_FORMAT                0
#define SPI_FRAME_FORMAT_STANDARD       0
#define SPI_FRAME_SIZE_8                0x1f
#define SPI_TMOD                        0
#define SPI_WAIT_CYCLES                 0x10

#define SPI_TASK_STACK_SIZE             0x2000
#define SPI_TASK_DURATION_MS            10
#define SPI_TASK_PRIO                   (osPriority_t)(17)

/* 显示参数 */
#define ILI9320_WIDTH                   240
#define ILI9320_HEIGHT                  320
#define ILI9320_PIXEL_COUNT             (ILI9320_WIDTH * ILI9320_HEIGHT)

/* SPI接收缓冲区大小（像素数据，每个像素2字节） */
#define SPI_RX_BUFFER_SIZE              (1024 * 2)  /* 1024像素 = 2048字节 */

/* 接收缓冲区 */
static uint8_t g_spi_rx_buffer[SPI_RX_BUFFER_SIZE] = {0};
static uint16_t g_pixel_buffer[ILI9320_WIDTH] = {0};  /* 一行像素缓冲区 */

/* 初始化SPI引脚 */
static void app_spi_init_pin(void)
{
    if (CONFIG_SPI_BRIDGE_SLAVE_BUS_ID == 0) {
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_DI_SLAVE_PIN, HAL_PIO_SPI0_RXD);
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_DO_SLAVE_PIN, HAL_PIO_SPI0_TXD);
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_CLK_SLAVE_PIN, HAL_PIO_SPI0_SCLK);
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_CS_SLAVE_PIN, HAL_PIO_SPI0_CS0);
    } else if (CONFIG_SPI_BRIDGE_SLAVE_BUS_ID == 1) {
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_DI_SLAVE_PIN, HAL_PIO_SPI1_RXD);
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_DO_SLAVE_PIN, HAL_PIO_SPI1_TXD);
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_CLK_SLAVE_PIN, HAL_PIO_SPI1_CLK);
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_CS_SLAVE_PIN, HAL_PIO_SPI1_CS0);
    } else if (CONFIG_SPI_BRIDGE_SLAVE_BUS_ID == 2) {
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_DI_SLAVE_PIN, HAL_PIO_SPI2_RXD);
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_DO_SLAVE_PIN, HAL_PIO_SPI2_TXD);
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_CLK_SLAVE_PIN, HAL_PIO_SPI2_CLK);
        uapi_pin_set_mode(CONFIG_SPI_BRIDGE_CS_SLAVE_PIN, HAL_PIO_SPI2_CS0);
    }
}

/* 初始化SPI从设备配置 */
static void app_spi_slave_init_config(void)
{
    spi_attr_t config = {0};
    spi_extra_attr_t ext_config = {0};

    config.is_slave = true;
    config.slave_num = SPI_SLAVE_NUM;
    config.bus_clk = SPI_CLK_FREQ;
    config.freq_mhz = SPI_FREQUENCY;
    config.clk_polarity = SPI_CLK_POLARITY;
    config.clk_phase = SPI_CLK_PHASE;
    config.frame_format = SPI_FRAME_FORMAT;
    config.spi_frame_format = HAL_SPI_FRAME_FORMAT_STANDARD;
    config.frame_size = SPI_FRAME_SIZE_8;
    config.tmod = SPI_TMOD;
    config.sste = 1;

    ext_config.qspi_param.wait_cycles = SPI_WAIT_CYCLES;

#if defined(CONFIG_SPI_SUPPORT_DMA) && (CONFIG_SPI_SUPPORT_DMA == 1)
    uapi_dma_init();
    uapi_dma_open();
#endif

    uapi_spi_init(CONFIG_SPI_BRIDGE_SLAVE_BUS_ID, &config, &ext_config);
}

/* 将SPI接收的字节数据转换为像素数据并写入显示 */
static void process_spi_data_to_display(uint8_t *data, uint32_t len)
{
    uint32_t pixel_count = len / 2;  /* 每个像素2字节 */
    uint32_t i;
    
    /* 将字节数据转换为16位像素数据 */
    for (i = 0; i < pixel_count && i < ILI9320_WIDTH; i++) {
        g_pixel_buffer[i] = (uint16_t)(data[i * 2] | (data[i * 2 + 1] << 8));
    }
    
    /* 通过i80接口写入显示 */
    if (pixel_count > 0) {
        ili9320_i80_write_data_array(g_pixel_buffer, pixel_count);
    }
}

/* SPI从设备任务 */
static void *spi_bridge_task(const char *arg)
{
    unused(arg);
    errcode_t ret;
    
    osal_printk("SPI Bridge Demo Start!\r\n");
    
    /* 初始化ILI9320显示 */
    osal_printk("Initializing ILI9320 display...\r\n");
    ret = ili9320_init_display();
    if (ret != ERRCODE_SUCC) {
        osal_printk("ILI9320 init failed! ret=0x%x\r\n", ret);
        return NULL;
    }
    osal_printk("ILI9320 display initialized successfully!\r\n");
    
    /* 设置全屏窗口 */
    ili9320_set_window(0, 0, ILI9320_WIDTH - 1, ILI9320_HEIGHT - 1);
    
    /* SPI引脚配置 */
    app_spi_init_pin();
    
    /* SPI从设备初始化 */
    app_spi_slave_init_config();
    
    osal_printk("SPI slave initialized, waiting for data...\r\n");
    
    /* SPI数据配置 */
    spi_xfer_data_t data = {
        .tx_buff = NULL,
        .tx_bytes = 0,
        .rx_buff = g_spi_rx_buffer,
        .rx_bytes = SPI_RX_BUFFER_SIZE,
    };
    
    uint32_t total_received = 0;
    uint16_t current_line = 0;
    
    while (1) {
        /* 接收SPI数据 */
        ret = uapi_spi_slave_read(CONFIG_SPI_BRIDGE_SLAVE_BUS_ID, &data, 0xFFFFFFFF);
        if (ret == ERRCODE_SUCC && data.rx_bytes > 0) {
            /* 处理接收到的数据并写入显示 */
            process_spi_data_to_display(g_spi_rx_buffer, data.rx_bytes);
            
            total_received += data.rx_bytes;
            
            /* 每接收一行数据后更新显示位置 */
            if (total_received >= (ILI9320_WIDTH * 2)) {
                current_line++;
                total_received = 0;
                
                if (current_line >= ILI9320_HEIGHT) {
                    current_line = 0;
                    /* 重新设置窗口到起始位置 */
                    ili9320_set_window(0, 0, ILI9320_WIDTH - 1, ILI9320_HEIGHT - 1);
                } else {
                    /* 设置下一行窗口 */
                    ili9320_set_window(0, current_line, ILI9320_WIDTH - 1, current_line);
                }
            }
            
            osal_printk("Received %d bytes, total: %d, line: %d\r\n", 
                       data.rx_bytes, total_received, current_line);
        } else {
            osDelay(SPI_TASK_DURATION_MS);
        }
    }
    
    return NULL;
}

/* 入口函数 */
static void spi_bridge_entry(void)
{
    osThreadAttr_t attr;

    attr.name = "SpiBridgeTask";
    attr.attr_bits = 0U;
    attr.cb_mem = NULL;
    attr.cb_size = 0U;
    attr.stack_mem = NULL;
    attr.stack_size = SPI_TASK_STACK_SIZE;
    attr.priority = SPI_TASK_PRIO;

    if (osThreadNew((osThreadFunc_t)spi_bridge_task, NULL, &attr) == NULL) {
        osal_printk("Create SPI bridge task failed!\r\n");
    }
}

/* 运行spi_bridge_entry */
app_run(spi_bridge_entry);

