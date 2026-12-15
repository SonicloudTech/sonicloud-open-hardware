# Open Hardware Product Overview

English | [简体中文](README.md)

This repository contains design and production files for three wireless input devices validated in mass production. The K001 programmable mini keypad and the M2 and X5 voice mice work with the SoniCloud desktop app (imouse.tech) for AI-assisted voice input. Each product directory has a README covering its firmware and PCB design.

## Products

| | K001 Three-Key Keypad | M2 AI Voice Mouse | X5 AI Voice Mouse |
| --- | --- | --- | --- |
| Design | Three-key programmable keypad with an acrylic enclosure | Voice mouse with a main board and a separate button board | Single-board voice mouse in an S5 enclosure |
| Main chip | Freqchip **FR2012A** (QFN32) | Telink **TLSR8251F512ET48** (QFN48) | Telink **TLSR8251F512ET48** (QFN48) |
| Firmware SDK | FR801xH SDK (`components` and `examples` layout) | `B85m_BLE_Single_Connection_SDK_v3.4.2.1` | Same SDK as the M2, using the shared `TL8251_Unify` project |
| Connectivity | Three BLE channels, 2.4 GHz with a USB dongle, and wired USB | 2.4 GHz, two Bluetooth channels, and wired USB | 2.4 GHz, two Bluetooth channels, and wired USB, with a cloud PC mode |
| Features | Keys configurable for keyboard, mouse, or macro actions, PDM microphone, and ARGB lighting | AI, voice, translation, and screenshot buttons, plus an analog microphone for dictation | Voice, translation, AI, and customizable M buttons, plus a three-position switch |
| Sensor or encoder | EC11 rotary encoder | PixArt PAW3212 optical sensor | PixArt PAW3220 optical sensor |
| PCB | One two-layer board (approx. 101.7 × 39.7 mm) | Main board and button board connected by a 16-pin FPC | One two-layer board |
| Documentation | [K001 guide (Chinese)](K001_FR2012/README.md) | [M2 guide (Chinese)](M2_TL8251/README.md) | [X5 guide (Chinese)](X5_TL8251/README.md) |

## Repository Layout

```text
sonicloud-open-hardware/
├── K001_FR2012/
│   ├── FR2012A_K001_三键_CODE/    Freqchip firmware project, production binaries, and project specification
│   └── K001三键键盘-B85_打板/      Altium project, BOM, Gerber files, and DXF board outline
├── M2_TL8251/
│   ├── M2_B85_CODE/              Telink firmware project and production binaries
│   └── M2-B85打板/               Altium projects for both boards, three-level BOM, panel Gerbers, and requirements
└── X5_TL8251/
    ├── X5_B85_CODE/              Telink firmware project and production binaries
    └── X5-B85打板/               Altium project, BOM, single-board and panel Gerbers, and requirements
```

## Desktop App and Development Tools

- **Desktop app.** All three devices use a custom HID channel to communicate with the SoniCloud app for voice typing, translation, AI chat and writing, DPI and polling rate settings, button configuration, and macro uploads. The product guides document the protocol commands.
- **2.4 GHz receiver.** This mode requires a compatible USB receiver based on the Telink 8208C. The K001 can also use an FR800x-based dongle. Receiver firmware is outside the scope of this release. The product guides describe the device-side protocol, including command frames, frequency hopping, and access codes.
- **Firmware.** Build the K001 firmware with Keil MDK (`armcc`) or GCC for Cortex-M. It logs over UART0 at 115200 baud. Build the M2 and X5 firmware with Telink IDE (Eclipse CDT and `tc32-elf-gcc`), then use `tl_check_fw2.exe` to add the CRC header to the binary.
- **Hardware.** Open the `*.PrjPcb` files in Altium Designer. Use the Gerber files to order prototype boards.

## Licensing and Receivers

Original firmware owned by SoniCloud is available under MIT. Original hardware designs are available under CERN-OHL-P-2.0. See [LICENSE](LICENSE) for the scope and full license texts.

The relevant third-party SDK providers have been informed that their SDKs are used in this open hardware project. Third-party SDKs and components are subject to their respective license terms.

To purchase a compatible 2.4 GHz USB receiver, email [xu_heng_yu@sinicloud.com](mailto:xu_heng_yu@sinicloud.com).

<img src="DOC/img/微信.png" alt="SoniCloud WeChat contact QR code" width="200" style="max-width: 100%; height: auto;">
