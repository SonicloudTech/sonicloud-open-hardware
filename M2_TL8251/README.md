# M2 AI 语音鼠标开源资料说明

M2 是一款基于 **Telink TLSR8251** 的**三模四通道 AI 语音鼠标**：2.4G（配 USB 接收器）+ 蓝牙通道 1 + 蓝牙通道 2 + USB 有线，共四个工作通道。除标准键鼠功能外，配有 **AI 键 / 语音输入键 / 翻译键 / 截图（M）键**，长按对话即可在配套上位机中实现语音打字、语音翻译、AI 问答创作。机身由主板（Main board）与按键板（KEY 板）两块 PCB 通过 16P FPC 软排线连接组成。

> 📄 完整产品要求见《M2声云新品开发需求表.xlsx》，本说明为其速览 + 开发指引。

---

## 1. 产品速览

| 项目 | 规格 |
|---|---|
| 主控 | Telink **TLSR8251F512ET48**（B85 系列，QFN48 7×7） |
| 光学传感器 | 原相 **PAW3212DB-TJDT**（DIP8，四档 DPI 800/1200/1600/2400，默认 1600，掉电保持） |
| 连接通道 | 2.4G（配接收器）+ 蓝牙 1（`uMouse`）+ 蓝牙 2（`BT2_uMouse`）+ USB 有线，共四通道；开机默认 2.4G |
| 报告率 | 2.4G 500 Hz（默认 250 Hz）/ 蓝牙 125 Hz / 有线 500 Hz（开关机不重置） |
| 麦克风 | 韦尔 MWW7037AT2 模拟麦克风（AMIC）→ 16 kHz 采样 → ADPCM 编码实时上传 |
| 按键 | 左 / 中 / 右 + AI 键 + 语音输入键 + 翻译键 + 截图（M）键 + 底部模式切换键 + 滚轮编码器 |
| 模式切换 | 底部按键短按循环 2.4G → 蓝牙 1 → 蓝牙 2；长按 4~5 s 进对码（或左+中+右强制对码） |
| 指示灯 | 2.4G 绿灯 / 蓝牙蓝灯；充电红灯常亮、充满熄灭；低电红灯闪烁；F5 灯珠充电指示 |
| 电源 | 602030 锂电 450 mAh（PH2.0-2P），TP4065 充电（4.2 V），SPX3819 3.3 V LDO，2 段拨动开关 |
| 弹网址 | 长按中键弹出上位机下载网址（`USER_URL` 可配，默认 `https://imouse.tech/`） |
| 配套 | 泰凌方案 USB 接收器（TLSR8208C，整机 BOM 第 5 项） |

---

## 2. 目录结构

```
M2_TL8251/
├── M2_B85_CODE/                                  ← 固件（本章 §3）
│   ├── M2_B85/                                   ← Telink SDK 工程根目录（Eclipse CDT）
│   │   ├── vendor/8258_dual_mouse/               ← ★ 应用代码（AAA_*.c）
│   │   ├── vendor/ 其他 demo、drivers/、stack/…   ← Telink SDK 原始内容
│   │   ├── config.h / boot.link / tl_check_fw2.exe
│   │   └── sdk_version.txt                       ← B85m_BLE_Single_Connection_SDK_v3.4.2.1
│   └── TL_M2_SY_260202_V03.bin                   ← 量产固件 bin（SY=声云）
└── M2-B85打板/                                    ← 硬件（本章 §4）
    ├── 1.Project/
    │   ├── B.M2-USB-2.4-BL_Main board/           ← 主板 Altium 工程（SchDoc/PcbDoc/PDF/库）
    │   └── C.M2-USB-2.4-BL_KEY/                  ← 按键板 Altium 工程（同上）
    ├── 2.客供源文件/                               ← M2 板框图 DWG
    ├── 3.M2-USB-2.4-BL_TLSRXXX_B1 BOM.xls        ← SMT BOM + 插件 BOM + 整机装配 BOM
    ├── 4.M2声云新品开发需求表.xlsx
    └── 5.Gerber/                                  ← 两块板的拼板（pinban）Gerber + rar
```

---

## 3. 程序说明（固件）

### 3.1 工程与编译

- 基于 **Telink B85m_BLE_Single_Connection_SDK_v3.4.2.1**（单连接 BLE SDK，SDK 补丁记录见 `sdk_version.txt`）。
- 应用代码全部集中在 `vendor/8258_dual_mouse/`，以 `AAA_` 前缀区分于官方 demo；其余目录（drivers/stack/common 等）为 SDK 原始内容，一般无需改动。
- 编译：使用 **Telink IDE（Eclipse CDT + tc32-elf-gcc 工具链）** 打开工程根目录，选择 `Telink_QFN32_PRJ` 构建配置编译；产物 `.elf` → objcopy 出 `.bin` → 用 `tl_check_fw2.exe` 加 CRC 校验头（同目录 `tl_check_fw.sh` 为参考脚本）。
- 烧录：Telink 烧录器（Buring EVK）+ Telink Burning Tool，或产线 OTP 流程；量产参考 bin：`TL_M2_SY_260202_V03.bin`。

### 3.2 应用模块一览（vendor/8258_dual_mouse/）

| 文件 | 职责 |
|---|---|
| `AAA_main.c` | 用户入口：`user_init` 初始化与主循环 `main_loop` |
| `AAA_app.c` | 三模主状态机：BLE 广播/连接/回连、休眠管理、语音任务（开麦/上行/回放） |
| `AAA_app_config_Telink_QFN32.h` | ★ 板级配置：全部 GPIO 引脚、功能开关、设备名、通道参数 |
| `AAA_app_config.h` | 全局配置（时钟 48 MHz、Flash 用户区地址、RF FIFO 配额等） |
| `AAA_Public.c` | 业务核心：按键事件机 `btn_callback()`、下行命令解析 `ble_rx_data_cope()` |
| `AAA_24G_RF.c` / `AAA_24G_APP.c` | 2.4G 私有协议：跳频表、access code、配对回连 |
| `AAA_24G_rf_frame.h` | 2.4G 命令帧定义：`PAIR_CMD=2 / MOUSE_CMD=4 / KB_CMD=6 / APP_DATA_CMD=13`（语音等应用数据） |
| `AAA_Sensor.c` / `AAA_Sensor.h` | 光学传感器驱动（PAW3212/3065/3610/3311/3205 多型号自适应，1-wire SIF 接口） |
| `AAA_USB.c` / `AAA_usb_desc.c` / `AAA_usb_default.h` | USB 有线模式：HID 描述符、报告发送、音频端点参数 |
| `AAA_battery_check.c` | 电量采样与上报 |
| `AAA_LED.c` | 灯效（模式灯 / 充电 / 低电 / 对码快闪） |
| `AAA_emi.c` | EMI 产测模式（射频一致性测试） |

### 3.3 板级引脚（AAA_app_config_Telink_QFN32.h 摘要）

| 功能 | 引脚 |
|---|---|
| 传感器 SIF | MOTION=PA3、SCL=PB4、SDA=PB5 |
| 按键矩阵 | 左 / 右 / 中 / AI / 语音 / M / 翻译 / 配对 / 模式切换（PB3），见 `BTN_MATRIX` |
| 滚轮 | A=PC3、B=PC2 |
| 模拟麦克风 | BIAS=PC4、SP=PC0、SN=PC1（`BLE_DMIC_ENABLE=0` 表示 AMIC 方案） |

### 3.4 语音链路（与上位机配合）

```
AMIC(16 kHz) → 片上 PGA/HPF/ALC → ADPCM 编码（248 采样 → 128 B/包，约 15.5 ms）
  ├─ BLE：notify 上传（AUDIO_MIC_INPUT_DP_H）
  ├─ 2.4G：拆 4×32 B 子包 → APP_DATA_CMD（单包 RF payload ≤ 60 B）
  └─ USB：HID 自定义通道上传
下行 TTS：分片序号 0→3 重组 → ADPCM 解码 → SDM DAC 回放
```

关键入口：开麦 `ui_enable_mic(1)`、上行 `task_audio()`、回放 `audio_out_task()`、下行解析 `ble_rx_data_cope()`。

### 3.5 二次开发常见入口

- **改设备名 / 弹窗网址**：`AAA_app_config_Telink_QFN32.h`（`DEVICE_NAME1/2_AAA`、`USER_URL`）。
- **改按键行为**：`AAA_Public.c` 的 `btn_callback()`（AI 键、语音键、M 键逻辑均在此）。
- **改 2.4G 协议/命令**：`AAA_24G_rf_frame.h`（注意与接收器固件配套）。
- **换传感器**：`AAA_Sensor.c` 已内置多型号探测，换 PAW 系列只需确认 SIF 引脚与供电。
- **改 DPI 档位 / 回报率**：`AAA_Public.c` 命令处理 + `DPI_SAVE_FLASH` 持久化。

---

## 4. PCB 硬件说明

### 4.1 双板架构

主板与按键板通过 **0.5 mm 间距 16P FPC 软排线（50 mm，反向）** 对插连接（J2 抽屉座），整机装配 BOM 见 BOM 表第三页。

| 板 | 工程文件（1.Project/ 下） | 说明 |
|---|---|---|
| Main board | `B.M2-USB-2.4-BL_Main board/`（PrjPcb、SchDoc、PcbDoc、PDF、PcbLib/SCHLIB） | 2 层板；承载主控、射频、电源、传感器、USB |
| KEY 板 | `C.M2-USB-2.4-BL_KEY/`（同上） | 2 层板；全部按键、编码器、指示灯，经 FPC 回连主板 |

### 4.2 Main board 要点

- **TLSR8251F512ET48（QFN48）** + 24 MHz 晶振 + 板载 2.4G 天线（L2/L4/L3 匹配电感已调好）。
- 电源：Type-C 16P → TP4065 充电（PH2.0-2P 电池座）→ SPX3819 3.3 V；VBAT 分压（R16 300 kΩ/100 kΩ）进 ADC 测电量。
- 传感器：PAW3212DB-TJDT 插件焊接（DIP8），68 Ω 串联 + 滤波；F5 mm 充电灯珠。
- 板载：底部模式切换键 S8（铜头四脚）、2 段拨动开关 SW1、调试/烧录焊盘、ESD 保护（PESDUC2FD3V3B×3）。
- Gerber 为**拼板（pinban）** 版本：主板 + KEY 板拼板出货，下单直接用 `5.Gerber/` 下对应目录或 rar；单板外形见 `2.客供源文件/M2-pcb板框图(1).dwg`。

### 4.3 KEY 板要点

- 按键（插件）：S1 中键轻触、S2 语音输入键、S3 左键（微动三脚）、S4 截图/M 键（高座轻触）、S5 翻译键（支架键）、S6 右键轻触、S7 AI 键（支架键）。
- 滚轮：9 mm 静音编码器（ENC-H9，15±6 gf）。
- 指示：LED1/LED2 红灯（3 MΩ 上拉检测防误亮）。
- 信号经 FPC 以 `TL_Left / TL_MiddleB / TL_Right / TL_AI / TL_Cut / TL_BB / Zwheel1/2` 等网络名回主板。

### 4.4 生产参考

- SMT / 插件 / 整机装配三级 BOM 均在 `3.M2-USB-2.4-BL_TLSRXXX_B1 BOM  20250112.xls`，注意备注列"不贴"位号。
- 整机装配含：FPC 排线、M2 螺丝、M2 壳料（魔方造型）、TLSR8208C 接收器、602030 450 mAh 电池、说明书与包装。

---

## 5. 注意事项

1. **接收器（dongle）固件不在本包内**：2.4G 模式依赖配套接收器（整机 BOM 为泰凌 8208C 方案）；鼠标与接收器的 2.4G 协议（命令帧、跳频、access code）见 §3.2，二次开发需两端配套修改。
2. 语音/AI 功能需配合**声云上位机软件**使用（语音打字 / 翻译 / AI 创作），未装软件时长按中键或 AI 键弹出下载网址。
3. 需求表 / BOM 已作脱敏处理：客户与供应商名称、渠道链接均已删除（BOM 部分物料描述中的空格占位为脱敏残留，属正常现象）；固件默认弹窗网址已统一为 `https://imouse.tech/`。
4. 需求表固化为量产基准，改功能前先对照《M2声云新品开发需求表.xlsx》。
