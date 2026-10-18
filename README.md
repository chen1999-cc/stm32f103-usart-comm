# STM32F103C8T6 串口通信实验

基于 STM32F103C8T6 + ST 标准外设库（SPL）的串口通信练习工程。
通过串口命令控制板载 LED，同时在 OLED 上实时显示接收到的数据字节。

## 硬件连接

| 外设 | 型号 / 说明 | 引脚 |
|---|---|---|
| 主控 | STM32F103C8T6（Cortex-M3，72MHz） | — |
| 板载 LED | 低电平点亮 | PC13 |
| OLED | 0.96" SSD1306，软件模拟 I2C | SCL = PB8，SDA = PB9 |
| 串口 | USART1，115200-8-N-1 | TX = PA9，RX = PA10 |
| 下载调试 | ST-Link（SWD） | SWDIO / SWCLK |

## 串口帧格式

上位机发送（PC → 单片机）：

| 帧头 | 数据 | 帧尾 |
|---|---|---|
| `0x55` | `b0 b1 b2 b3`（4 字节） | `0xFF` |

命令表：

| b0 | b1 | b2 | b3 | 功能 |
|---|---|---|---|---|
| `0x00` | `0x01` | `0x00` | `0x00` | 点亮 LED |
| `0x00` | `0x00` | `0x00` | `0x00` | 熄灭 LED |

其他组合返回 `cmd error`。

## 已实现

- **USART1 中断收发**，帧解析用状态机：找帧头 → 累积数据 → 检测帧尾
- **ORE 溢出错误处理**：读 SR + DR 清除标志，避免接收通道永久卡死
- **接收缓冲区边界检查**：超过 200 字节时丢弃当前帧并复位状态机
- 中断与主循环共享变量统一加 `volatile`
- 发送接口：单字节 / 数组 / 字符串 / 整数（自写 `num_pow` 做整数幂，
  避免引入 `<math.h>` 带来的浮点库开销）
- `printf` 重定向 + 自定义 `USART1_sprintf`（基于 `vsnprintf`，有长度保护）
- OLED 实时显示接收到的 4 个字节

## 待实现（按学习计划推进）

- 帧格式加入**长度字段 + 校验和**，支持变长负载与错误检测
- 流式状态机处理**粘包 / 半包**
- **超时重发**机制（当前阻塞等待 `TXE` / `TC` 尚无超时）
- 分层重构：物理层 / 帧层 / 应用层
- 接入 DHT11 温湿度、ESP-01S（WiFi），做数据上报

## 代码来源

| 文件 | 来源 |
|---|---|
| `USER/main.c`、`HARDWARE/usart.c`、`HARDWARE/usart.h`、`HARDWARE/led.c`、`HARDWARE/led.h` | **本人编写** |
| `HARDWARE/OLED.c`、`HARDWARE/OLED.h`、`HARDWARE/OLED_Font.h`、`HARDWARE/Delay.c`、`HARDWARE/Delay.h` | 江协科技（江科大）公开教程 |
| `FWLib/`、`CORE/` | ST 官方标准外设库与 CMSIS（BSD-3-Clause） |

本仓库不含 AI 生成的正式代码，也不含任何第三方竞赛平台代码。

## 编译方法

1. Keil MDK 5（ARMCC V5 或 V6）
2. 打开 `CW_TEXT.uvprojx`
3. `Rebuild`，预期 **0 error 0 warning**
4. ST-Link 下载到板子

## 目录结构

```
CORE/       启动文件、CMSIS、系统时钟（ST 官方）
FWLib/      ST 标准外设库（ST 官方）
HARDWARE/   外设驱动（本人 + 江协科技教程）
USER/       main.c、中断入口、库配置
Objects/    编译产物（已 gitignore）
Listings/   反汇编与内存映射（已 gitignore）
```

## 许可

- 本人编写的代码：可自由用于学习与参考。
- `FWLib/` 与 `CORE/`：遵循 ST 的 BSD-3-Clause 许可。
- `OLED` / `Delay` 相关文件源自江协科技教程，版权归原作者。
