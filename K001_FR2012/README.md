# K001 三键三模无线键盘（开源资料说明）

K001 是一款**三键三模无线键盘**：蓝牙（BLE HID）/ 2.4G（配 USB 接收器）/ USB 有线三种连接模式；三个键帽可通过上位机配置为**标准键盘键 / 鼠标键 / 宏**；内置 PDM 麦克风支持**按住说话（PTT）语音输入**；三颗幻彩灯（ARGB）指示状态；锂电供电 + Type-C 充电。配套亚克力外壳，是一台桌面放行的迷你可编程输入设备。

主控为 **Freqchip FR2012A**（FR801x 系列 BLE SoC，QFN32 封装）。

> 📄 完整功能与规格要求见固件目录内的**《K001_X816_项目规格书.docx》**，本说明为其速览 + 开发指引。

---

## 1. 产品速览

| 项目 | 规格 |
|---|---|
| 主控 | Freqchip FR2012A（QFN32，FR801xH SDK） |
| 连接模式 | ① BLE HID 键盘 ×3 配对通道　② 2.4G（配 USB 接收器，2M PHY）　③ USB 有线 HID |
| 蓝牙名称 | `ukey`（3 通道同名），MAC 高 2 字节固定 `C1:88` |
| 2.4G 广播名 | 配对 `SY_KB_DG_P` / 回连 `SY_KB_DG` |
| USB VID:PID | 键盘有线 `0xCAA1:0xABCA`；配套接收器 `0xCAA1:0xABC9` |
| 按键 | 3 个热插拔键座（默认 1 / 2 / Enter）+ K4 恢复出厂 + 旋钮按压键 K6（语音键） |
| 旋轮 | EC11 编码器（A/B 相，滚动调节） |
| 语音 | PDM 数字麦克风 MSM261D4030H1R，16 kHz 采集，实时传输，0x21/0x22 信令 |
| 宏 | 单条最多 33 个动作（键盘/鼠标/多媒体/滚轮/XY 位移 + 毫秒级延时），3 包下发 |
| 指示灯 | 3 颗 RGB6028 可寻址幻彩灯（蓝=蓝牙 / 绿=2.4G / 白=USB，静止 60 s 熄灭） |
| 电源 | 602030 锂电 300 mAh，TP4065 充电（4.2 V），SPX3819 3.3 V LDO，三模开关关机档硬件断电 |
| 报告率 | 蓝牙 8 ms；2.4G 可设 ≥2 ms；USB 有线 HID |
| PCB | 2 层板，约 101.7 × 39.7 mm，板厚 1.6 mm |

---

## 2. 目录结构

```
K001_FR2012/
├── FR2012A_K001_三键_CODE/            ← 固件（本章 §3）
│   ├── FR2012A_K001_三键/
│   │   ├── FR2012A_X816/              ← 固件工程根目录（含 .git 仓库）
│   │   │   ├── components/            ← SDK：ble 协议栈库 / driver 驱动 / toolchain
│   │   │   ├── examples/none_evm/ble_simple_mouse/code/   ← ★ 应用代码（user_*.c）
│   │   │   ├── temp_docs/             ← SDK 指南、FAQ 等参考 PDF
│   │   │   └── K001_X816_项目规格书.docx
│   │   └── SN_FE0126A101000001.bin    ← SN 烧写数据文件（8 字节，见 §3.1）
└── K001三键键盘-B85_打板/              ← 硬件（本章 §4）
    ├── K001_3K_3M_ARGB V1.0三键键盘/   ← Altium 工程（PrjPcb/SchDoc/PcbDoc/库/STEP/PDF）
    ├── K001_3K_3M_ARGB V1.0三键键盘_BOM.xls
    ├── Gerber/                        ← 打板 Gerber + 钻孔（及打包 rar）
    └── 客供文件/                       ← PCB 板框 DXF/DWG、结构源文件
```

---

## 3. 程序说明（固件）

### 3.1 工程与编译

- 基于 **Freqchip FR801xH SDK**（BLE 5.0，详见 `temp_docs/sdk_guide.pdf`，108 页官方指南）。
- 应用代码全部在 `examples/none_evm/ble_simple_mouse/code/`，SDK（`components/`）保持原厂目录结构。
- 工具链二选一（`components/toolchain/` 下均有配套脚本）：
  - **Keil MDK（armcc）**：使用 `components/toolchain/armcc/fr800x.sct` 分散加载；
  - **GCC**：使用 `components/toolchain/gcc/ldscript.ld`（FLASH 0x1000_0000 / RAM 0x1100_1000，Cortex-M）。
- 日志串口：UART0 TX = PA2，115200（`app_config.h` 可改）。
- 产物：编译输出的 app 镜像即固件 bin（本包未附带固件镜像，需自行编译）。
- SN：`SN_FE0126A101000001.bin` 是 **8 字节 SN 烧写数据文件**（内容 `FE 01 26 A1 01 00 00 01`，与文件名一致），产线用烧写工具独立写入固定 Flash 地址，固件只读、应答 0x26 查询命令时返回。

### 3.2 应用模块一览（code/ 目录）

| 文件 | 职责 |
|---|---|
| `proj_main.c` / `user_app.c` | 主流程、系统初始化、任务调度；HID 鼠标/键盘报文发送 |
| `ble_simple_peripheral.c` | BLE 协议栈适配（广播 / 连接 / 回连 / MTU 协商） |
| `profile/ble_hid` | BLE HID 键盘服务 |
| `profile/ble_ota` | BLE OTA 服务（双区升级） |
| `profile/ble_batt` | 电量服务 |
| `user_config.h` | ★ 产品配置：通道名、URL、USB VID/PID、DPI、休眠时间 |
| `app_config.h` | ★ 系统配置：48 MHz 时钟、Flash 容量/分区、BLE 缓冲 |
| `user_customize_button.c` | 三键三态配置与宏回放（含报文优先级/抬键可靠送达保护） |
| `user_button_keyscan.c` / `user_button_gpio.c` | 按键扫描与事件（短按/长按/组合） |
| `user_usb_hid.c` / `user_usb.c` | USB 有线 HID 键盘（枚举、报文、总线挂起跟随） |
| `user_pdm.c` | PDM 麦克风采集（16 kHz，语音 PTT 链路入口） |
| `user_argb.c` / `user_led.c` | 幻彩灯效状态机（颜色/快闪/慢闪/常亮/自动熄灭） |
| `user_bat.c` / `user_adc.c` | 电量采样（1/4 分压）、线性映射、充电补偿、低电保护 |
| `user_wheel.c` / `user_side_wheel.c` | EC11 编码器滚轮 |
| `user_inflash.c` | 用户配置 / 按键配置 / SN / 绑定信息的 Flash 持久化 |
| `user_bond.c` | 蓝牙配对绑定与回连 |
| `user_sleep.c` | 广播超时休眠（40 s）、连接态低功耗、任意键唤醒 |
| `user_sensor.c` | 光学传感器接口（兼容派生自鼠标平台，可选） |
| `smg.c` | 段码显示驱动（T1~T5 扫描，备用显示扩展） |

### 3.3 上位机协议（蓝牙厂商通道）

帧头 `0x0A`，第二字节为命令。常用命令：

| 命令 | 方向 | 说明 |
|---|---|---|
| 0x07 | 设备→上位机 | 心跳（每秒 1 帧，含 DPI、电量） |
| 0x26 | 上位机→设备 | 查询 SN（应答含 8B SN + 电量%） |
| 0x22 / 0x0F 0x11 / 0x0F 0x12 / 0x0F 0x14 | 上位机→设备 | 设 DPI / 读配置 / 设回报率 / 设休眠时间 |
| 0x10 / 0x11 / 0xFF | 上位机→设备 | 写宏（3 包）/ 写普通键 / 恢复默认（后两者受连接后 10 s 保护窗限制） |
| 0x21 / 0x22 | 设备→上位机 | 语音键长按 / 松开信令 |

### 3.4 二次开发常见入口

- **改通道名 / URL / USB ID**：`user_config.h`（`DEVICE_BT1_NAME`、`USER_URL`、`USB_VID/PID`）。
- **改按键功能与宏**：`user_customize_button.c` + 协议 0x10/0x11。
- **改灯效**：`user_argb.c`。
- **改休眠/广播时长**：`user_config.h`（`DEVICE_ADV_TIME_PER_SEC` 等）。
- **换 Flash 容量**：`app_config.h` 的 `FLASH_CAPACITY`（绑定信息/密钥分区地址随其切换）。

---

## 4. PCB 硬件说明

### 4.1 工程文件

| 文件 | 说明 |
|---|---|
| `K001_3K_3M_ARGB V1.0三键键盘.PrjPcb` | Altium Designer 工程总入口 |
| `....SchDoc` / `....SCHLIB` | 原理图与原理图库 |
| `....PcbDoc` / `....PcbLib` | PCB 与封装库 |
| `....pdf` | 原理图 PDF（A2，速查用） |
| `....step` | PCB 3D 模型（结构核对用） |
| `Gerber/` | 打板文件（RS-274X + 钻孔 DRL，含 rar 打包） |
| `客供文件/` | PCB 板框 DXF/DWG（V1.0 与 V3.0 版本）、结构源文件 |
| `K001_..._BOM.xls` | 贴片 BOM（含位号/封装/替代料备注） |

### 4.2 板卡要点

- **2 层板**，约 101.7 × 39.7 mm，T=1.6 mm，FR-4。
- 核心器件：FR2012A（QFN32）、TP4065 充电 IC、SPX3819M5-3.3 LDO、MSM261D4030H1R PDM 麦克风、3× RGB6028 反贴幻彩灯（WS2812 类单线级联）、EC11 编码器、SW-1P3T 三模拨动开关（关机档硬件断电）、Type-C 16P、24 MHz 晶振、1.25 mm 2P 电池座、3× 热插拔键座。
- 射频：板载 2.4G PCB 天线（RF1），匹配网络 L/C 已按 FR2012A 调好，改板时保持走线阻抗。
- 电源链路：VBUS → TP4065（恒流 ~300 mA，4.2 V）→ 电池 → SPX3819 → 3.3 V；VBAT 经 1/4 电阻分压进 ADC 做电量检测。
- 调试：UART0（PA2）115200；烧录/调试焊盘见原理图 `2.4 / TEST` 标记。

### 4.3 打板与生产

- 直接下单：把 `Gerber/` 目录（或 rar）发给板厂即可，2 层喷锡/沉金均可。
- 贴片：按 `K001_..._BOM.xls` 备料，注意 BOM 中标注"NC/不贴"的位号。
- 产线烧录顺序：**整片擦除 → 烧固件 → 烧 SN**（重新生成蓝牙 MAC 必须整片擦除；MAC/SN 变更后已绑定主机需重新配对）。
- 整机装配（BOM 尾部）：亚克力外壳整套、M2 螺丝×4、3 个键帽、编码器帽、接收器、602030 300 mAh 电池。

---

## 5. 注意事项

1. **接收器（dongle）固件不在本包内**：2.4G 模式依赖配套 USB 接收器（可用 fr800x 方案或泰凌 TL8251 方案 dongle，USB ID 见 §1）；K001 端与接收器按广播名 `SY_KB_DG(_P)` 绑定，连接后切 2M PHY、事件间隔 2.5 ms 量级。
2. 语音输入需上位机在线（声云生态软件，长按语音键 0x21 开始 / 0x22 结束）。
3. 固件目录为独立 git 仓库（单次初始提交），可在此基础上自行维护版本历史。
