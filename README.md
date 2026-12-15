# 开源产品资料总览

简体中文 | [English](README.en.md)

本仓库包含三款已量产验证的无线输入设备（设计资料 + 生产资料），均面向 **AI 语音输入生态**（声云上位机 / imouse.tech）：两台 AI 语音鼠标、一台三模可编程迷你键盘。每款产品目录内各有独立的 `README.md`，含**程序说明 + PCB 硬件说明**，请进入对应目录阅读。

## 产品一览

| | K001 三键键盘 | M2 AI 语音鼠标 | X5 AI 语音鼠标 |
|---|---|---|---|
| 形态 | 三键可编程迷你键盘（亚克力壳） | AI 语音鼠标（主板+按键板双架构） | AI 语音鼠标（S5 贸号版，单板） |
| 主控 | Freqchip **FR2012A**（QFN32） | Telink **TLSR8251F512ET48**（QFN48） | Telink **TLSR8251F512ET48**（QFN48） |
| 固件 SDK | FR801xH SDK（components/examples 布局） | B85m_BLE_Single_Connection_SDK_v3.4.2.1 | 同 M2（TL8251_Unify 统一工程） |
| 连接 | BLE×3 通道 + 2.4G（配 dongle）+ USB 有线 | 2.4G + 蓝牙×2 + USB 有线（四通道） | 2.4G + 蓝牙×2 + USB 有线 + 云电脑档 |
| 特色 | 三键三态（键盘/鼠标/宏）+ PDM 语音 + ARGB | AI/语音/翻译/截图键 + AMIC 语音打字 | 语音/翻译/AI/M 自定义键 + 三段开关 |
| 传感器 | —（EC11 旋轮） | 原相 PAW3212 | 原相 PAW3220 |
| PCB | 1 块 2 层板（~101.7×39.7 mm） | 主板 + KEY 板（FPC 16P 连接） | 1 块 2 层板 |
| 资料入口 | [K001_FR2012/README.md](K001_FR2012/README.md) | [M2_TL8251/README.md](M2_TL8251/README.md) | [X5_TL8251/README.md](X5_TL8251/README.md) |

## 目录导航

```
开源产品/
├── K001_FR2012/
│   ├── FR2012A_K001_三键_CODE/     固件工程（Freqchip SDK）+ 量产 bin + 项目规格书
│   └── K001三键键盘-B85_打板/       Altium 工程 + BOM + Gerber + 板框 DXF
├── M2_TL8251/
│   ├── M2_B85_CODE/                固件工程（Telink SDK）+ 量产 bin
│   └── M2-B85打板/                 主板/按键板 Altium 工程 + 三级 BOM + 拼板 Gerber + 需求表
└── X5_TL8251/
    ├── X5_B85_CODE/                固件工程（Telink SDK）+ 量产 bin
    └── X5-B85打板/                 Altium 工程 + BOM + 单板/拼板 Gerber + 需求表
```

## 共同生态与开发环境

- **上位机**：三款设备均通过 HID 自定义通道与"声云"上位机软件交互（语音打字、语音翻译、AI 问答创作、DPI/回报率/按键配置、宏下发），协议命令详见各产品 README。
- **2.4G 接收器**：2.4G 模式依赖配套 USB 接收器（泰凌 8208C 方案；K001 亦可用 fr800x 方案 dongle）。**接收器固件不在本开源包内**，鼠标端 2.4G 协议（命令帧 / 跳频 / access code）已在各 README 中说明。
- **固件开发**：
  - K001 → Keil MDK（armcc）或 GCC（Cortex-M），日志串口 UART0@115200；
  - M2 / X5 → Telink IDE（Eclipse CDT + tc32-elf-gcc），bin 需过 `tl_check_fw2.exe` 加 CRC 头。
- **硬件开发**：Altium Designer 打开各 `*.PrjPcb`；Gerber 可直接发板厂打样。

## 许可与配套接收器

声云自有的原创固件采用 MIT，原创硬件设计采用 CERN-OHL-P-2.0。适用范围和许可证正文见 [LICENSE](LICENSE)。

相关第三方 SDK 提供方已知晓其 SDK 在本开源项目中的使用。第三方 SDK 及其组件适用各自的许可条款。

购买配套 2.4G USB 接收器，请联系 [xu_heng_yu@sinicloud.com](mailto:xu_heng_yu@sinicloud.com)。

<img src="DOC/img/微信.png" alt="声云微信联系二维码" width="200" style="max-width: 100%; height: auto;">
