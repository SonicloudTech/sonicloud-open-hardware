# X5 AI 语音鼠标（S5 贸号版）开源资料说明

X5 是一款基于 **Telink TLSR8251** 的 AI 语音鼠标（"S5 贸号版"壳料）：**三段拨动开关**上拨=普通鼠标、中间=OFF 关机、下拨=**云电脑鼠标**；支持 2.4G（配 USB 接收器）+ 蓝牙 1 + 蓝牙 2 + USB 有线四通道。配有 **语音输入键、翻译键、AI 键、M 自定义键**，配合上位机实现语音打字、语音翻译与 AI 创作；单板设计（相对 M2 的双板架构更易复刻）。

> 📄 完整产品要求见《X5声云新品开发需求表20251225.xlsx》，本说明为其速览 + 开发指引。

---

## 1. 产品速览

| 项目 | 规格 |
|---|---|
| 主控 | Telink **TLSR8251F512ET48**（B85 系列，QFN48 7×7） |
| 光学传感器 | 原相 **PAW3220DB-TJDS**（B3 版本；驱动同时兼容 PAW3212/3610/3311/3205） |
| 模式开关 | 三段 1P3T（MSKT-13C01）：上=普通鼠标 / 中=OFF / 下=云电脑鼠标 |
| 连接通道 | 2.4G（配接收器）+ 蓝牙 1 + 蓝牙 2 + USB 有线 |
| 蓝牙名称 | 需求指定 `BT1 MH S5` / `BT2 MH S5`（固件默认常量 `uMouse` / `BT2_uMouse`，见 §3.3） |
| 报告率 | 2.4G / 有线 500 Hz（默认），蓝牙 125 Hz |
| 麦克风 | 韦尔 MWW7037AT2 模拟麦克风（AMIC）→ 16 kHz → ADPCM 实时上传 |
| 按键 | 左 / 中 / 右 + AI 键 + 语音输入键 + 翻译键 + M 自定义键 + 配对键 + 滚轮编码器 |
| 指示灯 | RGB 1615 共阴模式灯（2.4G 红 / 蓝牙 1 蓝 / 蓝牙 2 紫）+ 充电红常亮、充满灭 + 低电红闪 |
| 特色功能 | M 键自定义（回车/后退/翻译等，上位机配置）；未装上位机时长按 AI 键/中键弹下载网址；底部键长按弹 SN 码 |
| 电源 | PH2.0-2P 电池座，TP4066 充电（4.2 V，ESOP8），SPX3819 3.3 V LDO，SY6280 负载开关 |
| USB | Type-C 16P（数据 + 充电共用） |

---

## 2. 目录结构

```
X5_TL8251/
├── X5_B85_CODE/                                        ← 固件（本章 §3）
│   └── TL8251_Unify - 副本/                            ← Telink SDK 工程根目录（Eclipse CDT）
│       ├── vendor/8258_dual_mouse/                     ← ★ 应用代码（AAA_*.c）
│       ├── vendor/common/、drivers/、stack/ …          ← Telink SDK 原始内容
│       ├── config.h / boot.link / tl_check_fw2.exe
│       └── sdk_version.txt                             ← B85m_BLE_Single_Connection_SDK_v3.4.2.1
│       （同级：TL_X5_SY_260226_V01.bin ← 量产固件 bin）
└── X5-B85打板/
    └── MouseTX_X5-USB-2.4-BLM_TLSR_B3/
        ├── 1、X5-USB-2.4-BLM_TLSR_B3/                  ← Altium 工程（PrjPCB/SchDoc/PcbDoc/库）
        ├── 2、客供源文件/                               ← X5.PcbDoc 客供版 + PCB 板框图 DWG
        ├── 4、X5声云新品开发需求表20251225.xlsx
        ├── 5.X5-USB-2.4-BLM_TLSR_B3 BOM.xlsx
        └── 5、Gerber/                                  ← 单板 Gerber + 拼板（pinban）Gerber
```

> 量产 bin `TL_X5_SY_260226_V01.bin` 位于 `X5_B85_CODE/` 下。

---

## 3. 程序说明（固件）

### 3.1 工程与编译

- 基于 **Telink B85m_BLE_Single_Connection_SDK_v3.4.2.1**，与 M2 同源（`TL8251_Unify` 统一工程），应用代码在 `vendor/8258_dual_mouse/`（`AAA_` 前缀）。
- 编译：Telink IDE（Eclipse CDT + tc32-elf-gcc）选择 `Telink_QFN32_PRJ` 配置；`.bin` 经 `tl_check_fw2.exe` 加 CRC 头后用 Telink Burning Tool 烧录。
- 设备版本号 `DEVICE_VERSION = 0x6813`（M2 为 0x6912），上位机据此区分型号。

### 3.2 与 M2 固件的主要差异

| 差异点 | X5 | M2 |
|---|---|---|
| 光学传感器 | PAW3220（新增 `SENSOR_PAW3220=0x07`） | PAW3212 |
| 云电脑模式 | 有（三段开关下拨，`cloud_mode`，见 `AAA_app.c` / `AAA_Public.c`） | 无 |
| 按键矩阵 | 8 键（左/右/中/AI/语音/M/配对/模式）；翻译键引脚已预留 PA1 | 9 键（多翻译键） |
| 传感器 MOTION 脚 | PB1（M2 为 PA3），另有 RES=PA4 | PA3 |
| 弹窗网址 | `https://imouse.tech/` | `https://imouse.tech/`（原渠道定制链接已删除） |

其余（三模状态机、AMIC→ADPCM 语音链路、2.4G 命令帧 `PAIR_CMD=2/MOUSE_CMD=4/KB_CMD=6/APP_DATA_CMD=13`、OTA、EMI 产测、电量管理）与 M2 完全同构，开发说明请参考 **M2 目录 README §3**。

### 3.3 板级引脚（AAA_app_config_Telink_QFN32.h 摘要）

| 功能 | 引脚 |
|---|---|
| 传感器 SIF | MOTION=PB1、SCL=PB4、SDA=PB5、RES=PA4 |
| 按键 | 左=PB0、右=PD3、中=PD1、配对=PD2、语音=PA3、AI=PA2、M=PA0、翻译=PA1、模式开关=PB3 |
| 滚轮 | A=PC3、B=PC2 |
| 模拟麦克风 | BIAS=PC4、SP=PC0、SN=PC1 |

### 3.4 二次开发常见入口

- **改蓝牙名称为客户指定 `MH S5`**：`AAA_app_config_Telink_QFN32.h` 的 `DEVICE_NAME1/2_AAA`（注意 `Microsoft_Swift_Pairing_ENABLE` 要求名长 ≤11）。
- **云电脑档行为**：`AAA_Public.c` 中 `cloud_mode` 相关分支（HID 映射/参数切换）。
- **M 键自定义功能**：上位机下发配置，`btn_callback()` 中 M 键分支执行。
- **改弹窗网址**：`AAA_app_config_Telink_QFN32.h` 的 `USER_URL`（长度配 `USER_URL_LEN`）。

---

## 4. PCB 硬件说明

### 4.1 工程文件

| 文件 | 说明 |
|---|---|
| `1、X5-USB-2.4-BLM_TLSR_B3/X5-USB-2.4-BLM_TLSR_B3.PrjPCB` | Altium 工程入口 |
| 同目录 `....SchDoc / .PcbDoc / .PcbLib / .SCHLIB` | 原理图、PCB、封装库 |
| `.... pinban.PcbDoc` | 拼板版 PcbDoc |
| `2、客供源文件/X5.PcbDoc` + `X5 PCB板框图.dwg` | 客供 PCB 与结构板框 |
| `5.X5-USB-2.4-BLM_TLSR_B3 BOM.xlsx` | BOM（含 NC 位号标注） |
| `5、Gerber/Project Outputs for X5-USB-2.4-BLM_TLSR_B3` | **单板** Gerber + 钻孔 + 测试点报告 |
| `5、Gerber/Project Outputs for ... pinban` | **拼板** Gerber |

### 4.2 板卡要点

- **单板 2 层板**，全部器件在一块 PCB 上（对比 M2 的主板+按键板双板架构，装配更简单）。
- 核心器件：TLSR8251F512ET48（QFN48）、24 MHz 晶振、PAW3220DB-TJDS 光学传感器、TP4066-4.2V 充电（ESOP8）、SPX3819M5-3.3 LDO、SY6280AAC 负载开关（VBUS/电池切换）、MWW7037AT2 模拟麦克风、MSKT-13C01 三段开关、ENC H9 编码器、Type-C 16P、RGB1615 共阴模式灯 + R/G/B 0603 灯组 + F5 草帽蓝灯、PH2.0-2P 电池座。
- 射频：板载天线 + 1.3 nH/1.8 nH 匹配（与 B85 参考设计一致），改板保持 50 Ω 阻抗与走线长度。
- ESD：PESDUC2FD3V3B×3（USB D+/D-/VBUS）。
- 测试点坐标见 Gerber 目录 `Fabrication Testpoint Report`（产测夹具用）。

### 4.3 生产参考

- 单板打样用单板 Gerber，量产贴片用拼板 Gerber；BOM 中标注 `/NC` 的位号不贴。
- 固件烧录参考 bin：`TL_X5_SY_260226_V01.bin`；SN 通过底部键长按弹出核对，产线烧写流程与 M2 相同。

---

## 5. 注意事项

1. **接收器（dongle）固件不在本包内**：2.4G 模式需配套泰凌方案 USB 接收器，协议同 M2（见 M2 README §3.2），二次开发需两端配套。
2. 语音/AI/弹网址功能依赖**声云上位机软件**；M 键功能在未配置时默认为截图键行为。
3. 需求表固化为量产基准（2025-12-25 版），改功能前先对照需求表；"云电脑鼠标"档为下拨专用通道，行为与上位机生态耦合。
4. 工程目录名含"副本"为历史拷贝命名，开源发布前可自行重命名（不影响编译，注意 IDE 工作空间路径同步）。
