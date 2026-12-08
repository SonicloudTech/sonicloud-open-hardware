# -*- coding: utf-8 -*-
"""K001(X816) 三键三模键盘 产品功能规格书(客户版) (python-docx)"""
import docx
from docx import Document
from docx.shared import Pt, Cm, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_TABLE_ALIGNMENT
from docx.oxml.ns import qn
from docx.oxml import OxmlElement

OUT = r"D:\code\FR2012A_X816\FR2012A_X816\K001_X816_功能规格书_客户版_V1.1.docx"

DARK = RGBColor(0x1A, 0x2A, 0x3A)
ACCENT = RGBColor(0x1F, 0x4E, 0x79)
GRAY = RGBColor(0x59, 0x59, 0x59)
HEADER_BG = "D9E2F3"

doc = Document()

# ---------- 全局样式 ----------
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
    r = p.add_run("第 ")
    r.font.size = Pt(9); r.font.color.rgb = GRAY
    fld = OxmlElement("w:fldSimple")
    fld.set(qn("w:instr"), "PAGE")
    p._p.append(fld)
    r2 = p.add_run(" 页")
    r2.font.size = Pt(9); r2.font.color.rgb = GRAY

add_page_number(sec)

def cjk(run):
    run.font.name = "Calibri"
    run.element.rPr.rFonts.set(qn("w:eastAsia"), "微软雅黑")

def H(text, lvl=1):
    doc.add_heading(text, level=lvl)

def P(text, indent=True):
    p = doc.add_paragraph(text)
    if indent:
        p.paragraph_format.first_line_indent = Pt(21)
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
        c = t.rows[0].cells[i]
        c.text = ""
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
r = p.add_run("K001 三键三模键盘")
r.font.size = Pt(26); r.font.bold = True; r.font.color.rgb = ACCENT
cjk(r)
p = doc.add_paragraph(); p.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = p.add_run("产品功能规格书")
r.font.size = Pt(20); r.font.bold = True; r.font.color.rgb = DARK
cjk(r)
doc.add_paragraph(); doc.add_paragraph()
T(["项目", "内容"], [
    ["产品型号", "K001 三键三模无线键盘"],
    ["连接方式", "蓝牙 / 2.4G（配 USB 接收器）/ USB 有线"],
    ["固件版本", "V1.0"],
    ["编制日期", "2026 年 11 月"],
], widths=[5, 10])
doc.add_page_break()

# ================= 目录 =================
p = doc.add_paragraph(); p.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = p.add_run("目  录")
r.font.size = Pt(16); r.font.bold = True; r.font.color.rgb = ACCENT
cjk(r)
p = doc.add_paragraph()
fld = OxmlElement("w:fldSimple")
fld.set(qn("w:instr"), r'TOC \o "1-2" \h \z \u')
run = OxmlElement("w:r")
t = OxmlElement("w:t"); t.text = "（打开后右键目录 → 更新域，以刷新页码）"
run.append(t); fld.append(run)
p._p.append(fld)
doc.add_page_break()

# ================= 1 概述 =================
H("1 产品概述")
P("K001 是一款三键三模无线键盘，支持蓝牙、2.4G（配 USB 接收器）、USB 有线三种连接方式，通过机身拨动开关一键切换。三个按键均支持功能自定义（标准键盘键 / 鼠标键 / 宏序列），并配备三颗幻彩指示灯实时指示工作状态。")
P("产品内置可充电锂电池，支持 USB 充电、电量检测、低电自动保护与智能休眠，兼顾性能与续航。")
P("设备内置麦克风，支持按住语音键进行语音输入：说话内容经蓝牙实时传输至配套软件，可用于语音打字等场景。")
T(["项目", "规格"], [
    ["连接模式", "蓝牙（3 个配对通道）/ 2.4G 私有协议 / USB 有线 / 关机档"],
    ["按键", "3 个可自定义按键（K2 / K3 / K4）+ 编码旋钮"],
    ["指示灯", "3 颗幻彩灯（三灯同显）"],
    ["供电", "可充电锂电池，USB 充电"],
    ["充电规格", "5V USB 输入，恒流约 300mA，充满自动终止"],
    ["语音输入", "内置麦克风，按住语音键（旋钮按压键）说话，语音实时传输至配套软件"],
], widths=[4, 11])

# ================= 2 产品标识 =================
H("2 产品标识")
P("产品各连接方式的标识如下，供驱动安装、设备识别与配套软件使用：")
T(["标识项", "值", "说明"], [
    ["键盘 USB 标识（VID:PID）", "0xCAA1 : 0xABCA", "USB 有线模式接入电脑时的设备标识"],
    ["2.4G 接收器 USB 标识", "0xCAA1 : 0xABC9", "配套接收器接入电脑时的设备标识"],
    ["蓝牙名称", "ukey", "3 个配对通道同名，手机 / 电脑搜索时显示"],
    ["蓝牙识别码", "0xC1 0x88", "广播识别码；蓝牙地址前缀为 C1:88"],
], widths=[4.2, 4.3, 6.5])

# ================= 3 工作模式 =================
H("3 工作模式与切换")
H("3.1 三模拨动开关", 2)
B("蓝牙档：以蓝牙方式连接手机、平板、电脑等设备。")
B("2.4G 档：与配套 USB 接收器连接使用，即插即用、延迟最低。")
B("关机档：完全断电，适合收纳与运输。")
B("任意档位间拨动开关即时生效；拨动开关也可将设备从休眠中唤醒。")
H("3.2 USB 插入与拔出", 2)
B("插入 USB 线：自动开始充电；连接电脑后自动切换为 USB 有线模式使用。")
B("USB 有线模式下蓝牙功能暂停；拔出 USB 线后自动恢复原模式连接。")

# ================= 4 蓝牙功能 =================
H("4 蓝牙功能")
H("4.1 连接与回连", 2)
B("标准蓝牙 HID 键盘，兼容 iOS / Android / Windows / macOS 等主流系统，无需驱动。")
B("支持 3 个配对通道（BT1 / BT2 / BT3），可分别绑定 3 台设备。")
B("开机自动回连最近连接的设备；回连失败自动进入等待连接状态。")
H("4.2 配对", 2)
B("新设备配对：同时长按 K2+K3 约 1.5 秒后松开，指示灯快闪表示等待配对。")
B("在手机 / 电脑蓝牙设置中选择 \u201cukey\u201d 完成配对，配对信息自动保存，重连无需重复操作。")
H("4.3 报告率", 2)
B("蓝牙模式报告率 8ms，满足日常办公与输入需求。")

# ================= 5 2.4G =================
H("5 2.4G 功能（配 USB 接收器）")
B("与配套 USB 接收器使用，插入电脑即用，无需配对设置。")
B("首次连接自动完成设备绑定，此后开机自动回连。")
B("2.4G 模式延迟最低，报告率可经配套软件调节（最低 2ms），适合对响应速度要求高的场景。")
B("接收器与键盘出厂已配对；更换键盘或接收器时，按住 K2+K3 使键盘进入配对状态后插入接收器即可重新绑定。")

# ================= 6 USB =================
H("6 USB 有线功能")
B("USB 线连接电脑即为有线键盘模式，即插即用。")
B("连接期间同时为电池充电，使用与充电两不误。")
B("USB 有线模式下指示灯显示白色常亮。")

# ================= 7 按键 =================
H("7 按键自定义功能")
H("7.1 按键功能类型", 2)
P("三个按键（K2 / K3 / K4）均支持独立自定义，提供三种功能类型：")
T(["功能类型", "说明"], [
    ["标准键盘键（默认）", "K2 / K3 / K4 默认键值 1 / 2 / Enter，可改为任意按键"],
    ["鼠标键", "映射为鼠标左键 / 右键 / 中键等"],
    ["宏", "一键回放一段自定义按键序列（见第 9 章）"],
], widths=[5, 10])
H("7.2 组合键与特殊键操作", 2)
B("K2+K3 长按 1.5 秒松开：进入蓝牙配对模式。")
B("K4 长按 3 秒：全部按键恢复出厂默认设置。")
B("旋钮按压键（语音键）长按：开始语音输入（见第 9 章）。")
H("7.3 配置保存", 2)
B("按键配置保存在设备内部存储中，断电、重启不丢失。")
B("设备重新连接后按键配置保持不变，可随时通过配套软件修改。")

# ================= 8 语音 =================
H("8 语音输入功能")
P("设备内置麦克风，支持按住说话（PTT）式语音输入。在配套软件运行并连接设备的状态下，按住语音键说话，松开即结束，语音内容实时传输至配套软件处理，可用于语音打字、语音指令等场景。")
T(["操作", "动作", "说明"], [
    ["按住语音键", "长按旋钮按压键（K6）", "开始语音采集并实时传输，配套软件同步进入语音状态"],
    ["松开语音键", "松开旋钮按压键", "结束本次语音输入，配套软件自动完成识别处理"],
], widths=[3.8, 4.6, 6.6])
B("语音键即旋钮的按压键：旋钮用于滚动调节，按下并长按即为语音键。")
B("音频规格：16kHz 采样、SBC 编码实时传输，保障语音清晰度与低延迟。")
B("使用前提：配套软件已开启并与设备保持蓝牙连接；未连接配套软件时长按该键为其他快捷功能。")
B("语音过程中设备持续以蓝牙传输音频，结束后自动恢复常规输入模式。")

# ================= 9 宏 =================
H("9 宏功能")
P("宏功能可将一串按键 / 鼠标操作录制为一个按键，一键触发，适合常用短语、快捷操作等场景。单条宏最多包含 33 个动作，每个动作可设置独立的执行间隔（毫秒级）。支持的动作类型：")
T(["动作类型", "说明"], [
    ["键盘按键 按下 / 抬起", "任意键值，支持组合修饰键（Shift / Ctrl / Alt / Win）"],
    ["多媒体键 按下 / 抬起", "音量、播放控制等 Consumer 键"],
    ["鼠标键 按下 / 抬起", "鼠标左 / 右 / 中键等"],
    ["滚轮滚动", "滚轮步进量"],
    ["指针位移", "X / Y 方向位移量"],
], widths=[5.5, 9.5])
B("宏通过配套软件编辑并下发到设备，保存在设备内部，断电不丢失。")
B("按下配置为宏的按键即按设定序列自动回放，回放结束自动复位全部按键状态。")

# ================= 9 配套软件协议 =================
H("10 配套软件通信协议")
P("设备与配套上位机软件通过蓝牙连接通信，帧头 0x0A。当前固件支持的命令集如下：")
T(["命令", "方向", "功能 / 应答"], [
    ["状态心跳", "设备→软件", "每秒 1 帧，携带当前 DPI 与运行状态，用于链路保活"],
    ["查询 SN 码", "软件→设备", "应答（16 字节）：0A 0B + SN 码（8 字节）+ 05 + 电量百分比 + 保留字节"],
    ["设置 DPI", "软件→设备", "6 档 DPI 调节，写入后立即生效并保存"],
    ["读取 DPI / 报告率", "软件→设备", "应答携带当前 DPI、6 档 DPI 值、报告率、工作模式与休眠参数"],
    ["设置报告率", "软件→设备", "2.4G / USB 模式下可调（2ms 起步）；蓝牙模式固定 8ms"],
    ["设置休眠时间", "软件→设备", "空闲进入休眠的时间可调，保存后生效"],
    ["写入宏配置", "软件→设备", "分 3 包下发完整宏序列，收齐后自动保存（见第 9 章）"],
    ["写入普通键配置", "软件→设备", "设置按键为标准键盘键或鼠标键"],
    ["恢复按键默认", "软件→设备", "全部按键恢复出厂默认（等效于 K4 长按 3 秒）"],
    ["语音输入信令", "设备→软件", "语音键长按 / 松开时发送开始（0x21）/ 结束（0x22）信令，软件据此同步语音状态"],
], widths=[3.8, 2.6, 8.6])
P("设备 SN 码为 8 字节唯一编号（如 FE 01 26 A1 01 00 00 01），随查询命令返回，可用于设备管理与追溯。")

# ================= 10 电量 =================
H("11 电量管理")
H("11.1 电量检测", 2)
B("设备每 10 秒自动检测一次电池电压，换算为电量百分比（0~100%）。")
B("电量信息通过蓝牙实时上报，配套软件与手机系统状态栏均可查看。")
H("11.2 充电", 2)
B("插入 USB 线自动充电（恒流约 300mA），充满自动终止，充电中可正常使用。")
B("充电过程中电量基于电压估算，显示会略高于静止值；拔出充电线后短时间内自动恢复至实际电量，属正常现象。")
H("11.3 低电保护", 2)
B("电量低于 10% 时进入低电提醒状态。")
B("电量耗尽（0%）设备自动关机，保护电池免受过放损坏；充电后开机即可恢复使用。")

# ================= 11 灯效 =================
H("12 指示灯说明")
P("三颗幻彩灯同步显示当前工作模式与连接状态：")
T(["颜色", "模式"], [
    ["蓝色", "蓝牙模式"],
    ["绿色", "2.4G 模式"],
    ["白色", "USB 有线模式"],
], widths=[4, 11])
T(["状态", "灯效", "含义"], [
    ["快闪（200ms）", "对应模式色闪烁", "等待配对 / 等待新设备连接"],
    ["慢闪（500ms）", "对应模式色闪烁", "等待已绑定设备回连"],
    ["常亮", "对应模式色", "连接成功；静止约 60 秒后自动熄灭省电，有操作时重新点亮"],
    ["断连", "恢复闪烁", "连接断开后自动恢复回连指示，提示用户检查连接"],
], widths=[3.8, 4.2, 7])
B("关机档拨动后灯光短暂点亮随即熄灭，为正常关机过程。")

# ================= 12 功耗 =================
H("13 功耗与休眠")
B("设备闲置后自动进入低功耗休眠，按任意键或拨动开关即可唤醒，唤醒即用无需等待。")
B("连接状态下指示灯静止 60 秒自动熄灭，有操作自动点亮，兼顾指示与续航。")
B("休眠等待时间可通过配套软件调节，满足不同使用习惯。")
B("USB 有线模式下设备跟随电脑休眠与唤醒。")

# ================= 13 注意事项 =================
H("14 使用注意事项")
B("USB 有线模式下蓝牙功能暂停，拔出 USB 线后自动恢复。")
B("更换手机 / 电脑连接时，建议先在原设备上删除配对记录，再按 K2+K3 与新设备配对。")
B("设备长期存放建议保持 50% 以上电量，并拨至关机档。")
B("请使用标准 5V USB 电源充电；充电时指示灯保持当前状态显示，充满后自动停止充电。")

doc.save(OUT)
print("saved:", OUT)
