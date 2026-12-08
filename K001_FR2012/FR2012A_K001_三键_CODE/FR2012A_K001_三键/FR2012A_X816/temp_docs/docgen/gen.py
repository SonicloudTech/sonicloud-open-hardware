# -*- coding: utf-8 -*-
"""K001三键键盘(ukey)功能测试文档生成脚本
设计规范: docx skill R1封面配方 + DM-1配色 + Profile A正式文档排版
"""
from docx import Document
from docx.shared import Pt, Twips, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH, WD_LINE_SPACING
from docx.enum.table import WD_ALIGN_VERTICAL
from docx.enum.section import WD_SECTION
from docx.oxml.ns import qn
from docx.oxml import OxmlElement

# ── DM-1 Deep Cyan 配色 (tech) ──
BG      = "162235"   # 封面底色
ACCENT  = "37DCF2"   # 封面强调色
T_HEAD  = "1B6B7A"   # 表头底色(白页暗化版)
T_LINE  = "C8DDE2"   # 表内线
T_SURF  = "EDF3F5"   # 斑马纹底
C_TITLE = "FFFFFF"
C_SUB   = "B0B8C0"
C_META  = "90989F"
C_FOOT  = "687078"
BLACK   = "000000"

OUT = r"D:\code\FR2012A_X816\FR2012A_X816\K001三键键盘ukey功能测试文档.docx"

# ══════════════ XML 工具 ══════════════
def set_eastasia(style_or_run, name):
    rPr = style_or_run.element.get_or_add_rPr() if hasattr(style_or_run, "element") else style_or_run._element.get_or_add_rPr()
    rF = rPr.find(qn('w:rFonts'))
    if rF is None:
        rF = OxmlElement('w:rFonts'); rPr.append(rF)
    rF.set(qn('w:eastAsia'), name)

def shd(el_pr, fill):
    s = OxmlElement('w:shd')
    s.set(qn('w:val'), 'clear'); s.set(qn('w:color'), 'auto'); s.set(qn('w:fill'), fill)
    el_pr.append(s)

def cell_shading(cell, fill):
    shd(cell._tc.get_or_add_tcPr(), fill)

def cell_pct(cell, pct):
    tcW = OxmlElement('w:tcW')
    tcW.set(qn('w:w'), str(pct * 50)); tcW.set(qn('w:type'), 'pct')
    cell._tc.get_or_add_tcPr().append(tcW)

def tbl_borders(table, top_sz=8, bottom_sz=8, inner=True):
    tblPr = table._tbl.tblPr
    b = OxmlElement('w:tblBorders')
    def bd(tag, sz, color):
        e = OxmlElement('w:' + tag)
        e.set(qn('w:val'), 'single' if sz else 'none')
        if sz:
            e.set(qn('w:sz'), str(sz)); e.set(qn('w:color'), color)
        b.append(e)
    bd('top', top_sz, T_HEAD); bd('bottom', bottom_sz, T_HEAD)
    bd('left', 0, ''); bd('right', 0, '')
    bd('insideH', 4 if inner else 0, T_LINE); bd('insideV', 0, '')
    tblPr.append(b)

def tbl_margins(table, top=60, bottom=60, left=120, right=120):
    tblPr = table._tbl.tblPr
    m = OxmlElement('w:tblCellMar')
    for tag, v in (('top', top), ('left', left), ('bottom', bottom), ('right', right)):
        e = OxmlElement('w:' + tag); e.set(qn('w:w'), str(v)); e.set(qn('w:type'), 'dxa')
        m.append(e)
    tblPr.append(m)

def tbl_no_borders(table):
    tblPr = table._tbl.tblPr
    b = OxmlElement('w:tblBorders')
    for tag in ('top', 'bottom', 'left', 'right', 'insideH', 'insideV'):
        e = OxmlElement('w:' + tag); e.set(qn('w:val'), 'none'); b.append(e)
    tblPr.append(b)

def row_exact(row, twips):
    trPr = row._tr.get_or_add_trPr()
    h = OxmlElement('w:trHeight')
    h.set(qn('w:val'), str(twips)); h.set(qn('w:hRule'), 'exact')
    trPr.append(h)

def row_flags(row, header=False):
    trPr = row._tr.get_or_add_trPr()
    cs = OxmlElement('w:cantSplit'); trPr.append(cs)
    if header:
        th = OxmlElement('w:tblHeader'); trPr.append(th)

def p_border(par, side, sz, color, space=8):
    pPr = par._p.get_or_add_pPr()
    pBdr = pPr.find(qn('w:pBdr'))
    if pBdr is None:
        pBdr = OxmlElement('w:pBdr'); pPr.append(pBdr)
    e = OxmlElement('w:' + side)
    e.set(qn('w:val'), 'single'); e.set(qn('w:sz'), str(sz))
    e.set(qn('w:color'), color); e.set(qn('w:space'), str(space))
    pBdr.append(e)

def add_field(par, instr, result_text=" "):
    r1 = OxmlElement('w:r'); f1 = OxmlElement('w:fldChar'); f1.set(qn('w:fldCharType'), 'begin'); r1.append(f1)
    r2 = OxmlElement('w:r'); it = OxmlElement('w:instrText'); it.set(qn('xml:space'), 'preserve'); it.text = instr; r2.append(it)
    r2s = OxmlElement('w:r'); f2 = OxmlElement('w:fldChar'); f2.set(qn('w:fldCharType'), 'separate'); r2s.append(f2)
    r3 = OxmlElement('w:r'); t3 = OxmlElement('w:t'); t3.set(qn('xml:space'), 'preserve'); t3.text = result_text; r3.append(t3)
    r4 = OxmlElement('w:r'); f4 = OxmlElement('w:fldChar'); f4.set(qn('w:fldCharType'), 'end'); r4.append(f4)
    for r in (r1, r2, r2s, r3, r4):
        par._p.append(r)

# ══════════════ 文档与样式 ══════════════
doc = Document()

st = doc.styles['Normal']
st.font.name = 'Times New Roman'; st.font.size = Pt(12); st.font.color.rgb = RGBColor.from_string(BLACK)
set_eastasia(st, 'SimSun')
st.paragraph_format.line_spacing = 1.3
st.paragraph_format.space_after = Pt(4)

for name, size in (('Heading 1', 16), ('Heading 2', 14), ('Heading 3', 12)):
    s = doc.styles[name]
    s.font.name = 'Times New Roman'; s.font.size = Pt(size); s.font.bold = True
    s.font.color.rgb = RGBColor.from_string(BLACK)
    set_eastasia(s, 'SimHei')
    s.paragraph_format.space_before = Pt(14 if name == 'Heading 1' else 10)
    s.paragraph_format.space_after = Pt(8 if name == 'Heading 1' else 6)
    s.paragraph_format.line_spacing = 1.3

def H1(text):
    p = doc.add_paragraph(text, style='Heading 1'); return p

def H2(text):
    p = doc.add_paragraph(text, style='Heading 2'); return p

def body(text, indent=True):
    p = doc.add_paragraph()
    p.alignment = WD_ALIGN_PARAGRAPH.JUSTIFY
    if indent:
        p.paragraph_format.first_line_indent = Twips(480)
    r = p.add_run(text); r.font.size = Pt(12)
    return p

def caption(text):
    p = doc.add_paragraph()
    p.paragraph_format.keep_with_next = True
    p.paragraph_format.space_before = Pt(8); p.paragraph_format.space_after = Pt(4)
    r = p.add_run(text); r.font.bold = True; r.font.size = Pt(10.5)
    set_eastasia(r, 'SimHei')
    return p

def mk_table(headers, widths, rows, zebra=False):
    """headers: list[str]; widths: list[pct]; rows: list[list[str]]"""
    t = doc.add_table(rows=1 + len(rows), cols=len(headers))
    t.autofit = False
    tbl_borders(t); tbl_margins(t)
    hdr = t.rows[0]
    row_flags(hdr, header=True)
    for i, (h, w) in enumerate(zip(headers, widths)):
        c = hdr.cells[i]; cell_pct(c, w)
        cell_shading(c, T_HEAD)
        c.vertical_alignment = WD_ALIGN_VERTICAL.CENTER
        p = c.paragraphs[0]; p.alignment = WD_ALIGN_PARAGRAPH.CENTER
        p.paragraph_format.line_spacing = 1.15
        r = p.add_run(h); r.font.bold = True; r.font.size = Pt(10.5)
        r.font.color.rgb = RGBColor.from_string("FFFFFF"); set_eastasia(r, 'SimHei')
    for ri, data in enumerate(rows):
        row = t.rows[ri + 1]
        row_flags(row)
        for ci, val in enumerate(data):
            c = row.cells[ci]; cell_pct(c, widths[ci])
            if zebra and ri % 2 == 1:
                cell_shading(c, T_SURF)
            c.vertical_alignment = WD_ALIGN_VERTICAL.CENTER
            p = c.paragraphs[0]
            p.paragraph_format.line_spacing = 1.15
            if ci == 0:
                p.alignment = WD_ALIGN_PARAGRAPH.CENTER
            r = p.add_run(val if val else " ")
            r.font.size = Pt(10.5)
    return t

TC_HDR = ["编号", "测试项", "步骤", "预期结果", "结论"]
TC_W = [9, 15, 30, 38, 8]

def cases(items):
    mk_table(TC_HDR, TC_W, [[i, n, s, e, "\u25a1"] for i, n, s, e in items], zebra=True)

# ══════════════ 第1节: 封面 (R1配方, 边距0) ══════════════
sec0 = doc.sections[0]
sec0.page_width = Twips(11906); sec0.page_height = Twips(16838)
for m in ('top_margin', 'bottom_margin', 'left_margin', 'right_margin'):
    setattr(sec0, m, 0)

cover_tbl = doc.add_table(rows=1, cols=1)
cover_tbl.autofit = False
tbl_no_borders(cover_tbl)
tbl_margins(cover_tbl, 0, 0, 0, 0)
crow = cover_tbl.rows[0]
row_exact(crow, 16838)
ccell = crow.cells[0]
cell_pct(ccell, 100)
cell_shading(ccell, BG)
ccell.vertical_alignment = WD_ALIGN_VERTICAL.TOP

def cp(text="", size=12, color=C_SUB, bold=False, before=0, after=0,
       indent_l=None, indent_r=None, align=None, font='Microsoft YaHei'):
    p = ccell.paragraphs[0] if not ccell.paragraphs[0].runs and not getattr(cp, '_used', False) else ccell.add_paragraph()
    cp._used = True
    pf = p.paragraph_format
    pf.space_before = Twips(before); pf.space_after = Twips(after)
    if indent_l is not None: pf.left_indent = Twips(indent_l)
    if indent_r is not None: pf.right_indent = Twips(indent_r)
    if align is not None: p.alignment = align
    if text:
        r = p.add_run(text); r.font.size = Pt(size)
        r.font.bold = bold
        r.font.color.rgb = RGBColor.from_string(color)
        set_eastasia(r, font)
    return p

# 顶部留白
cp(before=2200)
# 英文标签 + 下边框
p = cp("U K E Y   F U N C T I O N A L   T E S T   S P E C", size=9, color=ACCENT,
       indent_l=1200, indent_r=800, after=500)
p_border(p, 'bottom', 6, ACCENT, 8)
# 主标题 (12字, 36pt 单行)
tp = cp("K001三键键盘功能测试文档", size=36, color=C_TITLE, bold=True, before=500, after=300,
        indent_l=1200, font='SimHei')
tp.paragraph_format.line_spacing = Pt(44)
# 副标题
cp("基本功能测试与三模切换测试", size=15, color=C_SUB, indent_l=1200, after=600)
# 元信息 (左侧强调条)
for line in ("产品型号：K001 三键键盘（ukey）",
             "有线USB标识：VID 0xAB02 / PID 0xCA04",
             "2.4G接收器标识：VID 0xAB02 / PID 0xCA05",
             "蓝牙广播名称：ukey（特征码 C3 88）",
             "固件平台：FR2012A X816（三模：USB / 2.4G / 蓝牙）",
             "文档版本：V1.0"):
    p = cp(line, size=11, color=C_META, indent_l=1400, after=100)
    p_border(p, 'left', 12, ACCENT, 12)
# 底部留白 + 页脚线
cp(before=3800)
fp = cp("ukey 3-Key Keyboard", size=8, color=C_FOOT, indent_l=1200, indent_r=800, before=400)
p_border(fp, 'top', 2, ACCENT, 8)

# ══════════════ 第2节: 目录 ══════════════
sec1 = doc.add_section(WD_SECTION.NEW_PAGE)
sec1.page_width = Twips(11906); sec1.page_height = Twips(16838)
sec1.top_margin = Twips(1440); sec1.bottom_margin = Twips(1440)
sec1.left_margin = Twips(1701); sec1.right_margin = Twips(1417)

tp = doc.add_paragraph()
tp.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = tp.add_run("目  录"); r.font.size = Pt(16); r.font.bold = True; set_eastasia(r, 'SimHei')
tp.paragraph_format.space_after = Pt(16)

tocp = doc.add_paragraph()
add_field(tocp, ' TOC \\o "1-2" \\h \\z \\u ')

hint = doc.add_paragraph()
hr = hint.add_run("（目录页码为域更新占位：打开文档后在目录上点击右键，选择更新域即可刷新页码）")
hr.font.size = Pt(9); hr.font.italic = True
hr.font.color.rgb = RGBColor.from_string("909090"); set_eastasia(hr, 'SimSun')

# ══════════════ 第3节: 正文 ══════════════
sec2 = doc.add_section(WD_SECTION.NEW_PAGE)
sec2.page_width = Twips(11906); sec2.page_height = Twips(16838)
sec2.top_margin = Twips(1440); sec2.bottom_margin = Twips(1440)
sec2.left_margin = Twips(1701); sec2.right_margin = Twips(1417)

# 正文页码从1开始
sectPr = sec2._sectPr
pgNum = OxmlElement('w:pgNumType')
pgNum.set(qn('w:start'), '1'); pgNum.set(qn('w:fmt'), 'decimal')
sectPr.append(pgNum)

# 页眉页脚
sec2.header.is_linked_to_previous = False
sec2.footer.is_linked_to_previous = False
hp = sec2.header.paragraphs[0]
hp.alignment = WD_ALIGN_PARAGRAPH.CENTER
hrz = hp.add_run("K001三键键盘（ukey）功能测试文档  V1.0")
hrz.font.size = Pt(9); hrz.font.color.rgb = RGBColor.from_string("888888"); set_eastasia(hrz, 'SimSun')
p_border(hp, 'bottom', 4, "C8DDE2", 4)

fp2 = sec2.footer.paragraphs[0]
fp2.alignment = WD_ALIGN_PARAGRAPH.CENTER
add_field(fp2, ' PAGE \\* arabic \\* MERGEFORMAT ')

# ─────────── 1 测试概述 ───────────
H1("1  测试概述")
H2("1.1  测试目的")
body("本文档规定 K001 三键键盘（产品名 ukey）的整机功能测试项目与通过标准，覆盖基本功能测试与 USB、2.4G、蓝牙三种工作模式的切换测试，用于固件开发自测、样机验证与产线测试参考。")
H2("1.2  被测对象")
caption("表 1-1  被测对象信息")
mk_table(["项目", "内容"], [26, 74], [
    ["产品名称", "ukey（K001 三键键盘，三模：USB 有线 / 2.4G / 蓝牙）"],
    ["主控平台", "FR2012A（Freqchip FR801xH SDK）"],
    ["固件标识", "串口横幅 Simple Mouse FW:1 + 编译日期时间（每次烧录后核对）"],
    ["有线 USB 标识", "VID 0xAB02 / PID 0xCA04，USB 产品名 ukey"],
    ["2.4G 接收器标识", "VID 0xAB02 / PID 0xCA05"],
    ["蓝牙标识", "广播名称 ukey，广播厂商特征码 C3 88，免密配对（Just Works）"],
    ["2.4G 配对广播名", "SY_KB_DG_P（配对态）/ SY_KB_DG（回连态）"],
])
H2("1.3  判定标准")
body("全部用例标记通过方可判定版本通过；标记阻塞的用例需注明阻塞原因。结论栏填写方式：通过 / 不通过，并在备注中记录现象与串口日志关键行。")

# ─────────── 2 测试环境与准备 ───────────
H1("2  测试环境与准备")
H2("2.1  环境清单")
caption("表 2-1  测试环境")
mk_table(["设备 / 工具", "要求", "用途"], [30, 40, 30], [
    ["测试 PC", "Windows 10/11，含设备管理器", "USB 模式、dongle、日志观察"],
    ["安卓手机", "支持 BLE 4.2 以上", "蓝牙模式配对与连接"],
    ["串口调试工具", "现有调试器与串口线", "观察开机横幅与运行日志"],
    ["2.4G 接收器", "fr800x dongle（VID 0xAB02 PID 0xCA05 固件）", "2.4G 模式配对与回连"],
    ["USB 线 / 充电头", "数据线一根、5V 充电头一个", "USB 模式 / 电池供电测试"],
])
H2("2.2  测试前通用检查")
body("每次烧录新固件后，先核对串口横幅的编译时间是否为新烧录版本；蓝牙测试前删除手机中旧的 ukey / BT1-uMouse 配对记录；蓝牙与 2.4G 测试使用电池或充电头供电，禁止插 USB 数据线（插线即进入 USB 模式，无线功能被禁止）。")
H2("2.3  产品标识核对")
caption("表 2-2  产品标识核对表")
mk_table(["核对项", "核对方法", "期望值"], [26, 40, 34], [
    ["USB VID/PID", "USB 线连接 PC，设备管理器查看硬件 ID", "VID_0xAB02&PID_0xCA04"],
    ["USB 产品名", "设备管理器设备名称（换口或卸载重枚举后为准）", "ukey"],
    ["dongle VID/PID", "插入 dongle 后设备管理器查看", "VID_0xAB02&PID_0xCA05"],
    ["蓝牙广播名", "手机蓝牙搜索", "ukey"],
    ["蓝牙特征码", "串口广播数据打印", "… 03 FF C3 88 05 09 75 6B 65 79 …"],
])

# ─────────── 3 基本功能 ───────────
H1("3  基本功能测试")
H2("3.1  开机与按键")
caption("表 3-1  开机与按键功能用例")
cases([
    ("FUN-01", "开机自检", "电池供电上电，观察串口日志",
     "打印固件横幅（含编译时间）；打印 switch detect 档位检测行；约 0.4 秒后按当前档位开启广播；无断言复位循环", ),
    ("FUN-02", "K2 默认输出", "蓝牙或 USB 模式连接成功后按 K2（未改键状态）",
     "输出键盘字符 1，按下出字符、松开停止；串口打印 k2 down / k2 up", ),
    ("FUN-03", "K3 默认输出", "同上，按 K3",
     "输出键盘字符 2；串口打印 k3 down / k3 up", ),
    ("FUN-04", "K4 默认输出", "同上，按 K4",
     "输出 Enter 回车；串口打印 k4 down / k4 up", ),
    ("FUN-05", "旋钮左旋 / 右旋", "连接成功后旋转旋钮",
     "等效鼠标滚轮：左旋上滚、右旋下滚，步进 1；快速旋转连续滚动", ),
    ("FUN-06", "旋钮按压 K6", "长按旋钮 2 秒以上后松开（上位机已连接并启用）",
     "长按开始发语音开始事件 0x21，松开发语音结束事件 0x22；短按无功能输出", ),
    ("FUN-07", "改键配置", "上位机下发改键命令（0x10 宏 / 0x11 普通键，槽位 1/2/3），再按对应键",
     "K2/K3/K4 按新配置输出；槽位对应 K2=1、K3=2、K4=3（本项依赖上位机按键识别功能，当前固件键值待定义，允许标记阻塞）", ),
])
H2("3.2  电量与充电")
caption("表 3-2  电量与充电用例")
cases([
    ("FUN-08", "充电检测", "插入 5V 充电器（或 PC USB 口）",
     "开机日志打印 charg(PC0)=0（充电中）或 =1（未充电），充电指示状态正确", ),
    ("FUN-09", "电量采样", "上电后观察串口约 1 秒",
     "打印 ADC 采样行与电量百分比（bat voltage / precent），电量值不为 0（除非电池真实耗尽）", ),
    ("FUN-10", "低电行为", "电池持续放电至低电（或以低电样机验证）",
     "电量不高于 10% 低电指示开启；电量 0% 时设备自动关机断链，不会出现刚连上即断", ),
])
H2("3.3  休眠与唤醒")
caption("表 3-3  休眠唤醒用例")
cases([
    ("FUN-11", "空闲与唤醒", "连接状态下静置 10 分钟后按任意键",
     "当前版本空闲自动休眠逻辑未启用，设备保持响应；任意按键立即有输出，无死机、无异常重启", ),
])

# ─────────── 4 蓝牙模式 ───────────
H1("4  蓝牙模式测试")
body("蓝牙为免密配对（Just Works），三个通道 BT1/BT2/BT3 广播名均为 ukey。当前硬件档位默认进入 BT1 通道；BT2/BT3 通道由上位机多通道功能启用后按 BT-01 同法验证。")
caption("表 4-1  蓝牙模式用例")
cases([
    ("BT-01", "首次配对", "手机删除旧记录；设备拨 BT 档上电；手机搜索 ukey 并点击连接",
     "无 PIN 弹框直接配对成功；串口依次出现 111 / slave[0],connect / bond success / slave[0]_encrypted，约 5 秒后 update link param 与 exchange mtu；手机显示已连接", ),
    ("BT-02", "断电回连", "配对成功后关闭设备电源再开机",
     "设备以回连广播等待；手机端点击设备或自动回连成功；日志出现 ble undirect 或 ble direct", ),
    ("BT-03", "重新配对（换地址）", "长按 K2+K3 约 1.5 秒后松开",
     "串口打印 k2/k3 pair hold、Start pairing；设备以新地址进入配对广播（ble pair），手机可搜到新设备并完成配对", ),
    ("BT-04", "配对失败恢复", "在手机配对弹窗阶段取消 / 关闭手机蓝牙",
     "若手机占用连接超过 15 秒，设备打印 pair guard timeout 并主动断开，随后自动恢复广播可再次配对；不会从搜索列表永久消失", ),
    ("BT-05", "按键与滚轮上报", "连接成功后操作 K2/K3/K4 与旋钮",
     "手机 / PC 端字符与滚轮响应正确，无连击、无丢键", ),
    ("BT-06", "广播特征码", "配对广播状态下查看串口广播数据行",
     "广播包含 03 FF C3 88（特征码 C3 88）与 05 09 75 6B 65 79（名称 ukey）", ),
    ("BT-07", "旧记录兼容", "手机保留旧固件配对记录直接点击连接",
     "如报 PIN 或密码错误，删除该记录后按 BT-01 重配即可恢复（属预期行为，非故障）", ),
])

# ─────────── 5 2.4G模式 ───────────
H1("5  2.4G 模式测试")
body("2.4G 模式经接收器（dongle）与 PC 通信，配对广播名 SY_KB_DG_P，回连广播名 SY_KB_DG，连接后使用 2M PHY 与 2.5ms 回报率。注意：当前 dongle 固件对键盘广播的识别偏移未适配（见第 9 章已知问题 1），RF-01 可能阻塞。")
caption("表 5-1  2.4G 模式用例")
cases([
    ("RF-01", "首次配对", "拨至 2.4G 档；长按 K2+K3 约 1.5 秒松开；dongle 处于配对状态",
     "串口打印 2.4G pair 与 Start 2.4g pair advertising；dongle 连接后串口出现 paired / Phy update / update link param / exchange mtu；模式灯停止快闪", ),
    ("RF-02", "断电回连", "配对成功后重启设备",
     "串口打印 2.4G reconnnect；dongle 自动连回，无需重新配对", ),
    ("RF-03", "上报验证", "连接成功后操作按键与旋钮",
     "PC 端经 dongle 收到字符 1 / 2 / Enter 与滚轮动作", ),
    ("RF-04", "断连恢复", "拔出 dongle 再插回",
     "设备检测断连后自动恢复广播，dongle 插回后自动回连", ),
    ("RF-05", "dongle 标识", "PC 设备管理器查看 dongle",
     "VID 0xAB02 / PID 0xCA05", ),
])

# ─────────── 6 USB模式 ───────────
H1("6  USB 有线模式测试")
caption("表 6-1  USB 有线模式用例")
cases([
    ("USB-01", "插线枚举", "无线广播状态下插入 PC USB 线",
     "串口出现 USER_EVT_USB_IN，设备切换 USB 模式；设备管理器出现新 HID 设备，VID 0xAB02 PID 0xCA04，产品名 ukey", ),
    ("USB-02", "上报验证", "USB 模式下操作按键与旋钮",
     "PC 端字符 1 / 2 / Enter 与滚轮动作正确", ),
    ("USB-03", "拔线恢复", "拔出 USB 线（或移到充电头）",
     "串口出现 USER_EVT_USB_OUT 与 mode 打印；设备恢复原档位无线广播，蓝牙 / 2.4G 可再次连接", ),
])

# ─────────── 7 三模切换 ───────────
H1("7  三模切换测试")
body("三模开关定义：PB1 为低电平进入 2.4G 档，PA7 为低电平进入蓝牙档；USB 数据线插入后无条件切换 USB 模式，拔出后恢复拨档对应的无线模式。开关为每秒轮询检测，切换广播由固体重启完成。")
caption("表 7-1  三模切换用例")
cases([
    ("SW-01", "开机档位：2.4G", "断电状态下拨至 2.4G 档再上电",
     "开机日志 switch detect PA7(BT)=1 PB1(RF)=0；进入 2.4G 模式并按配对状态广播（2.4G pair 或 2.4G reconnnect）", ),
    ("SW-02", "开机档位：蓝牙", "断电状态下拨至 BT 档再上电",
     "开机日志 switch detect PA7(BT)=0 PB1(RF)=1；打印 bt1 并开启蓝牙广播（ble pair 或回连广播）", ),
    ("SW-03", "蓝牙切 2.4G", "蓝牙广播或连接状态下拨至 2.4G 档",
     "串口打印 mode switch -> 2.4G；蓝牙断开并立即以 2.4G 模式重启广播，dongle 可连接", ),
    ("SW-04", "2.4G 切蓝牙", "2.4G 广播或连接状态下拨至 BT 档",
     "串口打印 mode switch -> BT；立即以蓝牙模式重启广播，手机可搜到 ukey", ),
    ("SW-05", "无线切 USB", "蓝牙或 2.4G 连接状态下插入 USB 数据线",
     "立即切换 USB 模式，无线链路断开；USB 上报正常（见 USB-01/02）", ),
    ("SW-06", "USB 恢复无线", "USB 模式下拔线",
     "串口打印 USER_EVT_USB_OUT 与 mode 值；恢复拨档无线模式并重启广播，对应主机可回连", ),
    ("SW-07", "广播自愈", "广播状态下人为制造广播停止（如快速切换档位）后保持档位不变",
     "每秒轮询检测补广播，串口出现 adv recover 打印后设备恢复可搜 / 可连", ),
    ("SW-08", "切换稳定性", "在 BT 档与 2.4G 档之间快速来回拨动 10 次后停留",
     "无死机、无断言复位；最终档位工作正常；串口模式打印与实际档位一致", ),
    ("SW-09", "切换后功能抽验", "每次切换完成后执行当前模式的基本操作",
     "三模式下按键输出、旋钮滚轮均正常，模式间无串扰（USB 插线时无线无输出为预期）", ),
])

# ─────────── 8 结果汇总 ───────────
H1("8  测试结果汇总")
caption("表 8-1  测试结果汇总表（由测试人填写）")
mk_table(["模块", "用例数", "通过", "不通过", "阻塞", "备注"], [24, 12, 12, 12, 12, 28], [
    ["开机与按键（FUN-01~07）", "7", "", "", "", ""],
    ["电量与充电（FUN-08~10）", "3", "", "", "", ""],
    ["休眠唤醒（FUN-11）", "1", "", "", "", ""],
    ["蓝牙模式（BT-01~07）", "7", "", "", "", ""],
    ["2.4G 模式（RF-01~05）", "5", "", "", "", ""],
    ["USB 有线（USB-01~03）", "3", "", "", "", ""],
    ["三模切换（SW-01~09）", "9", "", "", "", ""],
    ["合计", "35", "", "", "", ""],
])

# ─────────── 9 已知问题 ───────────
H1("9  已知问题与风险")
caption("表 9-1  当前固件已知问题")
mk_table(["编号", "问题描述", "影响", "状态"], [8, 44, 28, 20], [
    ["1", "dongle 对键盘广播的识别偏移未适配（dongle 仅在广播包固定偏移处匹配设备名，与键盘实际广播布局不一致）", "2.4G 首次配对可能无法建立（RF-01 阻塞）", "待修改 dongle 或键盘任一侧"],
    ["2", "K2/K3/K4 未上报厂商通道键身份事件，上位机改键无法识别按键", "改键功能（FUN-07）受阻", "键值方案已拟定（0x31~0x36），待上位机确认后加入固件"],
    ["3", "电量仅在开机采样一次，运行中不刷新", "长时间使用后电量显示不更新", "低优先级，可移植 221 的 10 秒周期采样"],
    ["4", "空闲自动休眠逻辑未启用（计数代码被注释）", "待机功耗偏高", "按产品需求决定是否启用"],
    ["5", "手机残留旧固件配对记录时直接连接会报 PIN 或密码错误", "个别首次连接失败", "属预期行为：删除旧记录重新配对即可"],
])

# ─────────── 附录A 日志判据 ───────────
H1("附录A  串口日志判据速查表")
caption("表 A-1  关键日志与含义")
mk_table(["日志关键字", "含义 / 出现时机"], [34, 66], [
    ["Simple Mouse FW:1 …", "开机横幅，含固件编译日期时间（烧录核对依据）"],
    ["switch detect PA7(BT)=x PB1(RF)=x", "开机三模开关档位检测（0 为选中该档）"],
    ["bt1 / ble pair", "蓝牙 BT1 通道进入配对广播（无绑定记录）"],
    ["ble direct / ble undirect", "蓝牙回连广播（已有绑定记录）"],
    ["2.4G pair / 2.4G reconnnect", "2.4G 配对广播 / 回连广播"],
    ["111 / slave[0],connect", "蓝牙 / 2.4G 连接建立（若连接后无此打印，说明固件初始化异常）"],
    ["bond success / slave[0]_encrypted", "蓝牙配对绑定成功 / 链路加密成功"],
    ["paired / Phy update", "2.4G 与 dongle 完成配对存储 / 切换 2M PHY"],
    ["update link param / exchange mtu", "连接参数更新（蓝牙 7.5ms，2.4G 为 2.5ms）/ MTU 交换"],
    ["pair guard timeout", "蓝牙配对守护超时主动断链（15 秒未完成加密）"],
    ["mode switch -> 2.4G / -> BT", "运行中检测到档位切换"],
    ["adv recover -> 2.4G / -> BT", "广播自愈补开（每秒轮询发现广播未开）"],
    ["USER_EVT_USB_IN / USER_EVT_USB_OUT", "USB 枚举进入 USB 模式 / 拔出恢复无线模式"],
    ["k2 / k3 / k4 down|up", "按键 K2 / K3 / K4 按下与松开"],
])

# ─────────── 附录B 按键定义 ───────────
H1("附录B  按键定义与厂商键值")
caption("表 B-1  按键硬件定义")
mk_table(["按键", "引脚", "默认输出（未改键）", "改键槽位"], [16, 18, 40, 26], [
    ["K2", "PC7", "键盘字符 1（HID 0x1E）", "槽位 1"],
    ["K3", "PC6", "键盘字符 2（HID 0x1F）", "槽位 2"],
    ["K4", "PC5", "键盘 Enter（HID 0x28）", "槽位 3"],
    ["K6（旋钮按压）", "PC3", "短按无功能；长按语音开始 0x21 / 松开 0x22", "无"],
    ["旋钮左旋 / 右旋", "PD0 / PD3", "鼠标滚轮 -1 / +1", "无"],
])
caption("表 B-2  厂商通道现行键值（0x0A 0x07 包）")
mk_table(["键值", "事件", "状态"], [16, 54, 30], [
    ["0x00", "上位机 0xA0 启用命令的应答", "已生效"],
    ["0x21", "旋钮 K6 长按开始（语音开始）", "已生效"],
    ["0x22", "旋钮 K6 松开（语音结束）", "已生效"],
    ["0x55", "心跳包，每 1 秒一次", "已生效"],
    ["0x31~0x33", "K2 / K3 / K4 按下身份上报（拟定）", "待上位机确认后加入"],
    ["0x34~0x36", "旋钮左旋 / 右旋 / 短按（拟定）", "待上位机确认后加入"],
])

doc.save(OUT)
print("saved:", OUT)
