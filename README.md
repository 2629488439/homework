# STM32F411 LED

基于 STM32CubeMX 和 STM32 HAL 库生成的 LED 示例工程。

## 环境

- MCU：STM32F411CEUx
- STM32Cube FW_F4：V1.27.1
- 工具链：Keil MDK-ARM V5

## 编译

1. 打开 `MDK-ARM/01_LED.uvprojx`
2. 在 Keil 中执行 Build
3. 连接下载器并烧录程序

## CubeMX配置

使用 STM32CubeMX 打开 `01_LED.ioc`，可以查看和修改时钟、GPIO及工程配置。
