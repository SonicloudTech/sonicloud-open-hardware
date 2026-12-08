# -*- coding: utf-8 -*-
"""K001 三键三模键盘 项目规格书(全新开发基准版, 芯片无关)"""
from docx import Document
from docx.shared import Pt, Cm, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.oxml.ns import qn
from docx.oxml import OxmlElement

OUT = r"D:\code\FR2012A_X816\FR2012A_X816\K001_X816_项目规格书.docx"

DARK = RGBColor(0x1A, 0x2A, 0x3A)
ACCENT = RGBColor(0x1F, 0x4E, 0x79)
GRAY = RGBColor(0x59, 0x59, 0x59)
HEADER_BG = "D9E2F3"

doc = Document()
st = doc.styles["Normal"]
st.font.name = "Calibri"
st.font.size = Pt(10.5)
st.font.color.rgb = DARK
st.element.rPr.rFonts.set(qn("w:eastAsia"), "微软雅黑")
st.paragraph_format.line_spacing = 1.3

for lvl, sz, col in ((1, 16, ACCENT), (2, 13, ACCENT), (3, 11.5, DARK)):
    s = doc.styles[f"Heading {lvl}"]
    s.font.name = "Calibri"
    s.font.size = Pt(sz)
    s.font.bold = True
    s.font.color.rgb = col
    s.element.rPr.rFonts.set(qn("w:eastAsia"), "微软雅黑")
    s.paragraph_format.space_before = Pt(12 if lvl == 1 else 8)
    s.paragraph_format.space_after = Pt(6)

sec = doc.sections[0]
sec.page_width, sec.page_height = Cm(21.0), Cm(29.7)
sec.top_margin = sec.bottom_margin = Cm(2.3)
sec.left_margin = sec.right_margin = Cm(2.5)

def add_page_number(section):
    p = section.footer.paragraphs[0]
    p.alignment = WD_ALIGN_PARAGRAPH.CENTER
    r = p.add_run("第 "); r.font.size = Pt(9); r.font.color.rgb = GRAY
    fld = OxmlElement("w:fldSimple"); fld.set(qn("w:instr"), "PAGE")
    p._p.append(fld)
    r2 = p.add_run(" 页"); r2.font.size = Pt(9); r2.font.color.rgb = GRAY
add_page_number(sec)

def cjk(run):
    run.font.name = "Calibri"
    run.element.rPr.rFonts.set(qn("w:eastAsia"), "微软雅黑")

def H(text, lvl=1):
    doc.add_heading(text, level=lvl)

def P(text, indent=True):
    p = doc.add_paragraph(text)
    if indent: p.paragraph_format.first_line_indent = Pt(21)
    p.paragraph_format.line_spacing = 1.3
    return p

def B(text):
    p = doc.add_paragraph(text, style="List Bullet")
    p.paragraph_format.line_spacing = 1.3
    return p

def shade(cell, color):
    tcPr = cell._tc.get_or_add_tcPr()
    sh = OxmlElement("w:shd")
    sh.set(qn("w:val"), "clear"); sh.set(qn("w:fill"), color)
    tcPr.append(sh)

def T(headers, rows, widths=None):
    t = doc.add_table(rows=1, cols=len(headers))
    t.style = "Table Grid"
    t.alignment = WD_TABLE_ALIGNMENT.CENTER
    for i, h in enumerate(headers):
        c = t.rows[0].cells[i]; c.text = ""
        r = c.paragraphs[0].add_run(h)
        r.font.bold = True; r.font.size = Pt(10)
        shade(c, HEADER_BG)
    for row in rows:
        cells = t.add_row().cells
        for i, v in enumerate(row):
            cells[i].text = ""
            r = cells[i].paragraphs[0].add_run(str(v))
            r.font.size = Pt(9.5)
    if widths:
        for i, w in enumerate(widths):
            for row in t.rows:
                row.cells[i].width = Cm(w)
    doc.add_paragraph()
    return t

# ================= 封面 =================
doc.add_paragraph().paragraph_format.space_after = Pt(180)
p = doc.add_paragraph(); p.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = p.add_run("K001 三键三模键盘"); r.font.size = Pt(26); r.font.bold = True; r.font.color.rgb = ACCENT; cjk(r)
p = doc.add_paragraph(); p.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = p.add_run("项目规格书（全新开发基准）"); r.font.size = Pt(20); r.font.bold = True; r.font.color.rgb = DARK; cjk(r)
doc.add_paragraph(); doc.add_paragraph()
T(["项目", "内容"], [
    ["产品型号", "K001 三键三模无线键盘"],
    ["文档版本", "V1.0"],
    ["编制日期", "2026-11-13"],
], widths=[5, 10])
p = doc.add_paragraph()
r = p.add_run("本文档为 K001 产品的规格基准，供全新开发（主控平台不限）的实施方作为需求依据；内容为功能与规格要求，不绑定具体芯片与既有实现。")
r.font.size = Pt(9); r.font.color.rgb = GRAY
doc.add_page_break()

# ================= 目录 =================
p = doc.add_paragraph(); p.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = p.add_run("目  录"); r.font.size = Pt(16); r.font.bold = True; r.font.color.rgb = ACCENT; cjk(r)
p = doc.add_paragraph()
fld = OxmlElement("w:fldSimple"); fld.set(qn("w:instr"), r'TOC \o "1-2" \h \z \u')
run = OxmlElement("w:r"); t = OxmlElement("w:t"); t.text = "（打开后右键目录 → 更新域，以刷新页码）"
run.append(t); fld.append(run); p._p.append(fld)
doc.add_page_break()

# ================= 1 项目概述 =================
H("1 项目概述")
H("1.1 项目目标", 2)
P("K001 为三键三模无线键盘：蓝牙（BLE HID）/ 2.4G（配 USB 接收器）/ USB 有线三种连接模式，三键可配置（键盘键 / 鼠标键 / 宏），内置麦克风支持按住语音输入，三颗幻彩灯指示，电池供电与 USB 充电管理，低功耗休眠。")
H("1.2 系统组成", 2)
T(["组成", "说明"], [
    ["键盘本体", "本规格书的主要对象（固件 + 整机）"],
    ["2.4G USB 接收器", "与键盘配套的 USB 接收器，标识与协议见第 6 章"],
    ["上位机软件", "经蓝牙厂商通道与键盘通信（配置 / 查询，见第 6 章）"],
], widths=[5, 10])
H("1.3 产品标识", 2)
T(["标识项", "值", "说明"], [
    ["键盘 USB VID:PID", "0xCAA1 : 0xABCA", "USB 有线模式设备标识"],
    ["接收器 USB VID:PID", "0xCAA1 : 0xABC9", "配套接收器设备标识"],
    ["蓝牙名称", "ukey", "3 个配对通道同名"],
    ["广播厂商特征码", "0xC1 0x88", "广播包厂商字段 03 FF C1 88；上位机按 MAC 高位识别"],
    ["蓝牙 MAC", "C1:88:xx:xx:xx:xx", "高 2 字节固定 C1:88，低 4 字节取硬件唯一 ID（保证量产唯一性）"],
], widths=[4, 3.5, 7.5])

# ================= 2 硬件需求 =================
H("2 硬件需求（平台无关）")
H("2.1 产品硬件构成", 2)
T(["硬件", "规格要求"], [
    ["电池充电管理", "锂电充电，恒流约 300mA，目标电压 4.2V，充满自动终止；提供充电状态指示信号（充电中电平）"],
    ["电池电压检测", "VBAT 经电阻分压（1/4）送 ADC，量程覆盖 3.0~4.3V"],
    ["指示灯", "3 颗可寻址幻彩灯（ARGB）级联，单线数据驱动，三灯同显"],
    ["麦克风", "数字麦克风（PDM 或等效），采样 16kHz，支持语音采集实时传输"],
    ["按键", "4 个独立按键：K2 / K3 / K4 / K6（K6 兼旋钮按压），均须支持休眠唤醒"],
    ["旋轮", "编码器 A/B 相（滚动调节）"],
    ["三模开关", "3 档拨动开关（蓝牙档 / 2.4G 档 / 关机档），关机档硬件断电；信号可唤醒休眠"],
    ["USB 接口", "Type-C，数据（HID）与充电共用；提供插入检测信号"],
    ["调试串口", "UART 115200（开发调试用）"],
], widths=[4, 11])
H("2.2 低功耗设计约束", 2)
B("指示灯常亮为最大耗电流（约 30mA），须配合静止自动熄灭策略。")
B("休眠期间所有按键 / 旋轮 / 开关 / USB 插拔均须可唤醒；唤醒后自动恢复广播。")
B("USB 有线模式跟随总线挂起与唤醒。")

# ================= 3 软件功能模块 =================
H("3 软件功能模块划分")
P("固件应包含以下功能模块（划分方式由实施方自定）：")
T(["模块", "职责"], [
    ["连接管理", "三模式状态机、广播 / 回连 / 配对、模式切换"],
    ["HID 输入", "键盘 / 鼠标 / 多媒体报文，USB 与蓝牙双通路"],
    ["按键系统", "按键事件（短按 / 长按 / 组合）、三态功能配置、宏回放"],
    ["语音链路", "麦克风采集、编码（SBC 或等效）、实时传输与信令"],
    ["电量管理", "电池采样、电量计算、充电状态、低电保护与上报"],
    ["指示灯控制", "灯效状态机（颜色 / 闪烁 / 常亮 / 自动熄灭）"],
    ["休眠管理", "广播超时休眠、连接态低功耗、唤醒恢复"],
    ["上位机协议", "厂商通道命令处理与应答（第 6 章）"],
    ["持久化存储", "用户配置 / 按键配置 / SN / 绑定信息 flash 管理"],
], widths=[4, 11])
H("3.1 持久化存储需求", 2)
T(["数据", "要求"], [
    ["用户数据", "DPI / 回报率 / 休眠参数 / 绑定地址等，掉电保持，首次上电自动初始化"],
    ["按键配置", "至少 5 个配置槽（槽号 0~4），掉电保持"],
    ["SN 码", "8 字节唯一编号，须支持产线烧录工具独立写入固定地址（地址由实施平台定义），固件只读；应答查询命令时返回"],
    ["蓝牙 MAC", "首次初始化时生成并持久化（规则见 1.3），重新生成须整片擦除"],
], widths=[4, 11])

# ================= 4 功能规格 =================
H("4 功能规格")
H("4.1 工作模式", 2)
B("三模开关：蓝牙档 / 2.4G 档 / 关机档（硬件断电）；固件轮询开关电平，拨动即时切换模式并重启对应广播。")
B("USB 插入即充电；枚举成功进入 USB 有线模式（HID 键盘，白灯常亮，蓝牙广播暂停、配对不可用）；拔出后恢复原模式并自动恢复广播。")
H("4.2 蓝牙功能", 2)
B("BLE HID 键盘，3 个配对通道，广播名 ukey，兼容主流系统免驱。")
B("开机自动回连最近设备（定向广播，间隔 20ms），失败转公开广播等待连接；连接后 MTU 协商（≥188 字节）与参数更新。")
B("配对：K2+K3 长按 1.5 秒松开触发（快闪指示等待配对），固定 PIN；配对守护 15 秒（未完成加密即断开，仅蓝牙模式）。")
B("蓝牙模式报告率固定 8ms。")
H("4.3 2.4G 功能", 2)
B("配 USB 接收器使用；接收器按广播名识别（配对名 SY_KB_DG_P / 回连名 SY_KB_DG），首次连接自动绑定，此后开机定向回连。")
B("连接后 2M PHY 与参数更新（事件间隔 2.5ms / latency 100 量级）；报告率可设（≥2ms）；不启用配对守护。")
H("4.4 按键与宏", 2)
B("三键三态：标准键盘键（默认 1 / 2 / Enter）/ 鼠标键 / 宏，独立配置并持久化。")
B("K4 长按 3 秒恢复出厂默认。")
B("连接建立后 10 秒内应拒绝恢复默认（0xFF）与写普通键（0x11）命令，保障宏配置不被连接同步流程覆盖；写宏命令不受限。")
B("宏：单条最多 33 个动作（3 包下发）；动作类型含键盘按下 / 抬起、多媒体、鼠标按下 / 抬起、滚轮、XY 位移；每动作 16bit 毫秒级延时；按延时序列自动回放，结束自动复位全部报文状态。")
B("发送通道优先级（必须）：HID 输入报文（尤其按键抬起与宏结束清零报文）优先级高于心跳等状态报文；发送额度紧张或输入密集期（宏回放）状态报文须主动让路；任何丢弃不得破坏按键状态一致性——按键抬起 / 清零报文须可靠送达（重发或确认机制兜底），否则接收端会出现按键卡死。")
H("4.5 语音输入", 2)
B("语音键 = K6（旋钮按压键），按住说话（PTT）：长按开始采集与实时传输（16kHz，SBC 或等效编码），松开结束。")
B("使用前提：上位机在线且蓝牙已连接；开始 / 结束时发送信令（0x21 / 0x22）供上位机同步状态。")
H("4.6 电量管理", 2)
B("采样：每 10 秒一轮（多拍去极值平均），电压按 1/4 分压还原。")
B("电量计算：3300~4100mV 线性映射 0~100%；充电中电压补偿（<4150mV 减 80 / <4200mV 减 50）；放电电量只降不升、每采样拍最多降 1%，充电每拍最多升 1%；采样毛刺须多拍确认。")
B("低电：≤10% 低电提醒；电量耗尽自动关机，关机电压阈值取 3250mV。无电池 + USB 供电时电量显示爬升至 100%。")
B("上报：蓝牙连接时周期上报（GATT 通知），SN 应答帧同步携带电量百分比。")
H("4.7 指示灯", 2)
T(["状态", "灯效"], [
    ["模式色", "蓝牙 = 蓝，2.4G = 绿，USB = 白（三灯同显）"],
    ["配对广播", "快闪（200ms 周期）"],
    ["回连广播", "慢闪（500ms 周期）"],
    ["连接成功", "常亮，静止 60 秒自动熄灭，有操作重新点亮"],
    ["断连", "立即恢复广播闪烁指示"],
    ["USB 有线模式", "白色常亮（不受静止熄灭限制）"],
], widths=[4, 11])
B("关机档拨动后短暂点亮随即熄灭为正常关机现象。")
H("4.8 休眠策略", 2)
B("连接态：链路事件驱动的实时低功耗。")
B("广播态：蓝牙 / 2.4G 广播持续 40 秒无连接、无按键、无动作（旋轮等）即进入休眠；期间任一事件（按键 / 旋轮 / 连接建立）清零计时重新计。USB 模式不计时。")
B("休眠唤醒：任一按键 / 旋轮 / 开关拨动 / USB 插拔唤醒，唤醒后自动恢复广播并重新计时。")
B("指示灯静止 60 秒自动熄灭；休眠等待参数可由上位机设置（仅保存）。")

# ================= 5 生产需求 =================
H("5 生产需求")
T(["项目", "要求"], [
    ["版本标识", "固件须内嵌可核对的版本标识（如构建时间 / 版本号），供烧录后核对"],
    ["SN 烧写", "产线支持独立烧写 8 字节 SN 至固定地址（如 FE 01 26 A1 01 00 00 01，正序）；补烧 SN 不影响其它分区数据"],
    ["整片擦除场景", "重新生成蓝牙 MAC 须整片擦除，标准顺序：整片擦 → 烧固件 → 烧 SN"],
    ["绑定失效", "MAC / SN 变更后已绑定主机失效，需重新配对（产测流程须涵盖）"],
], widths=[4, 11])

# ================= 6 协议 =================
H("6 上位机通信协议")
P("蓝牙厂商通道，帧头 0x0A，第二字节为命令 / 子命令：")
T(["命令", "方向", "说明 / 应答"], [
    ["0x07 心跳", "设备→上位机", "每秒 1 帧（16B）：0A 07 99 00 [DPI] 55 …"],
    ["0x26 查询 SN", "上位机→设备", "应答 16B：0A 0B + SN(8B) + 05 + 电量% + 00×4"],
    ["0x22 设置 DPI", "上位机→设备", "6 档（值×50），立即生效并保存"],
    ["0x0F 0x11 读 DPI/回报率", "上位机→设备", "应答 0A 11 0F：当前 DPI + 6 档值 + 回报率 + 模式 + 休眠参数"],
    ["0x0F 0x12 设置回报率", "上位机→设备", "2.4G / USB 模式可设（≥2ms）"],
    ["0x0F 0x14 设置休眠时间", "上位机→设备", "参数保存"],
    ["0x10 写宏", "上位机→设备", "3 包（序号 0/1/2）× 11 条，收齐自动保存"],
    ["0x11 写普通键", "上位机→设备", "受连接后 10 秒保护窗限制"],
    ["0xFF 恢复按键默认", "上位机→设备", "受连接后 10 秒保护窗限制；等效 K4 长按 3 秒"],
    ["0x21 / 0x22 语音信令", "设备→上位机", "语音键长按 / 松开发送"],
], widths=[4.2, 2.6, 8.2])

# ================= 7 修订 =================
H("7 修订记录")
T(["日期", "版本", "内容"], [
    ["2026-11-13", "V1.0", "规格书首次成文（全新开发实施基准，平台无关）"],
], widths=[2.5, 2, 10.5])

doc.save(OUT)
print("saved:", OUT)
