# -*- coding: utf-8 -*-
"""K001三键键盘(ukey)测试记录表 - 精简版: 功能测试 + 三模测试"""
from docx import Document
from docx.shared import Pt, Twips, RGBColor
from docx.enum.text import WD_ALIGN_PARAGRAPH
from docx.enum.table import WD_ALIGN_VERTICAL
from docx.enum.section import WD_SECTION
from docx.oxml.ns import qn
from docx.oxml import OxmlElement

T_HEAD = "1B6B7A"
T_LINE = "C8DDE2"
BLACK = "000000"
OUT = r"D:\code\FR2012A_X816\FR2012A_X816\K001三键键盘ukey功能测试文档.docx"

def set_eastasia(obj, name):
    rPr = obj.element.get_or_add_rPr() if hasattr(obj, "element") else obj._element.get_or_add_rPr()
    rF = rPr.find(qn('w:rFonts'))
    if rF is None:
        rF = OxmlElement('w:rFonts'); rPr.append(rF)
    rF.set(qn('w:eastAsia'), name)

def shd(pr, fill):
    s = OxmlElement('w:shd'); s.set(qn('w:val'), 'clear')
    s.set(qn('w:color'), 'auto'); s.set(qn('w:fill'), fill)
    pr.append(s)

def cell_pct(cell, pct):
    tcW = OxmlElement('w:tcW'); tcW.set(qn('w:w'), str(pct * 50)); tcW.set(qn('w:type'), 'pct')
    cell._tc.get_or_add_tcPr().append(tcW)

def tbl_borders(table):
    b = OxmlElement('w:tblBorders')
    def bd(tag, sz, color):
        e = OxmlElement('w:' + tag)
        if sz:
            e.set(qn('w:val'), 'single'); e.set(qn('w:sz'), str(sz)); e.set(qn('w:color'), color)
        else:
            e.set(qn('w:val'), 'none')
        b.append(e)
    bd('top', 8, T_HEAD); bd('bottom', 8, T_HEAD); bd('left', 0, ''); bd('right', 0, '')
    bd('insideH', 4, T_LINE); bd('insideV', 0, '')
    table._tbl.tblPr.append(b)

def tbl_margins(table, top=60, bottom=60, left=120, right=120):
    m = OxmlElement('w:tblCellMar')
    for tag, v in (('top', top), ('left', left), ('bottom', bottom), ('right', right)):
        e = OxmlElement('w:' + tag); e.set(qn('w:w'), str(v)); e.set(qn('w:type'), 'dxa')
        m.append(e)
    table._tbl.tblPr.append(m)

def row_flags(row, header=False):
    trPr = row._tr.get_or_add_trPr()
    trPr.append(OxmlElement('w:cantSplit'))
    if header:
        trPr.append(OxmlElement('w:tblHeader'))

def add_field(par, instr):
    r1 = OxmlElement('w:r'); f1 = OxmlElement('w:fldChar'); f1.set(qn('w:fldCharType'), 'begin'); r1.append(f1)
    r2 = OxmlElement('w:r'); it = OxmlElement('w:instrText'); it.set(qn('xml:space'), 'preserve'); it.text = instr; r2.append(it)
    r4 = OxmlElement('w:r'); f4 = OxmlElement('w:fldChar'); f4.set(qn('w:fldCharType'), 'end'); r4.append(f4)
    for r in (r1, r2, r4):
        par._p.append(r)

doc = Document()
st = doc.styles['Normal']
st.font.name = 'Times New Roman'; st.font.size = Pt(12); st.font.color.rgb = RGBColor.from_string(BLACK)
set_eastasia(st, 'SimSun')
st.paragraph_format.line_spacing = 1.3
for name, size in (('Heading 1', 15), ('Heading 2', 13)):
    s = doc.styles[name]
    s.font.name = 'Times New Roman'; s.font.size = Pt(size); s.font.bold = True
    s.font.color.rgb = RGBColor.from_string(BLACK); set_eastasia(s, 'SimHei')
    s.paragraph_format.space_before = Pt(12); s.paragraph_format.space_after = Pt(6)

sec = doc.sections[0]
sec.page_width = Twips(11906); sec.page_height = Twips(16838)
sec.top_margin = Twips(1200); sec.bottom_margin = Twips(1200)
sec.left_margin = Twips(1440); sec.right_margin = Twips(1200)

fp = sec.footer.paragraphs[0]
fp.alignment = WD_ALIGN_PARAGRAPH.CENTER
add_field(fp, ' PAGE \\* arabic \\* MERGEFORMAT ')

def mk_table(headers, widths, rows):
    t = doc.add_table(rows=1 + len(rows), cols=len(headers))
    t.autofit = False
    tbl_borders(t); tbl_margins(t)
    hdr = t.rows[0]; row_flags(hdr, header=True)
    for i, (h, w) in enumerate(zip(headers, widths)):
        c = hdr.cells[i]; cell_pct(c, w); shd(c._tc.get_or_add_tcPr(), T_HEAD)
        c.vertical_alignment = WD_ALIGN_VERTICAL.CENTER
        p = c.paragraphs[0]; p.alignment = WD_ALIGN_PARAGRAPH.CENTER
        p.paragraph_format.line_spacing = 1.15
        r = p.add_run(h); r.font.bold = True; r.font.size = Pt(10.5)
        r.font.color.rgb = RGBColor.from_string("FFFFFF"); set_eastasia(r, 'SimHei')
    for ri, data in enumerate(rows):
        row = t.rows[ri + 1]; row_flags(row)
        for ci, val in enumerate(data):
            c = row.cells[ci]; cell_pct(c, widths[ci])
            c.vertical_alignment = WD_ALIGN_VERTICAL.CENTER
            p = c.paragraphs[0]; p.paragraph_format.line_spacing = 1.15
            if ci == 0 or ci == len(data) - 1:
                p.alignment = WD_ALIGN_PARAGRAPH.CENTER
            r = p.add_run(val if val else " ")
            r.font.size = Pt(10.5)
    return t

HDR = ["编号", "测试项", "测试方法", "正常现象", "结果"]
W = [8, 14, 32, 38, 8]
def cases(items):
    mk_table(HDR, W, [[i, n, s, e, "\u25a1"] for i, n, s, e in items])

# ── 标题区 ──
tp = doc.add_paragraph(); tp.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = tp.add_run("K001 三键键盘（ukey）测试记录表")
r.font.size = Pt(18); r.font.bold = True; set_eastasia(r, 'SimHei')
tp.paragraph_format.space_after = Pt(4)

sp = doc.add_paragraph(); sp.alignment = WD_ALIGN_PARAGRAPH.CENTER
r = sp.add_run("功能测试与三模切换测试    文档版本 V1.0")
r.font.size = Pt(10.5); r.font.color.rgb = RGBColor.from_string("606060")
sp.paragraph_format.space_after = Pt(10)

mk_table(["产品名称", "ukey（K001 三键键盘）", "固件版本", ""],
         [15, 35, 15, 35], [["测试日期", "", "测试人", ""],
                            ["配套设备", "电脑（蓝牙 + USB 口）/ 2.4G接收器", "总体结论", "\u25a1通过   \u25a1不通过"]])

# ── 一、功能测试 ──
doc.add_paragraph("一、功能测试", style='Heading 1')
cases([
    ("F01", "开机自检", "电池供电上电，观察启动过程",
     "正常开机，指示灯亮，不反复重启；测试前电脑端已删除旧配对记录"),
    ("F02", "K2 按键", "任意模式连接成功后按 K2",
     "输出字符 1，按下出字、松开停止"),
    ("F03", "K3 按键", "按 K3", "输出字符 2"),
    ("F04", "K4 按键", "按 K4", "输出回车 Enter"),
    ("F05", "旋钮左旋", "连接成功后旋钮向左旋转", "页面向上滚动（等效鼠标滚轮 -1）"),
    ("F06", "旋钮右旋", "旋钮向右旋转", "页面向下滚动（等效鼠标滚轮 +1）"),
    ("F07", "旋钮按压", "长按旋钮 2 秒后松开（连接上位机时）",
     "长按开始语音、松开结束；日常短按无功能，不误触发"),
    ("F08", "按键可靠性", "快速连续按 K2/K3/K4 各 20 次", "无连击、无丢键、无卡键"),
    ("F09", "电量显示", "上电后查看电量（串口或上位机）", "电量百分比正常显示，不为 0（满电应显示高电量）"),
    ("F10", "充电功能", "插入 5V 充电器", "充电指示正常，充电中设备可正常使用"),
    ("F11", "改键功能", "上位机下发改键后按对应键", "按键按新配置输出（依赖上位机按键识别，可暂记阻塞）"),
])

# ── 二、三模测试 ──
doc.add_paragraph("二、三模测试", style='Heading 1')
cases([
    ("M01", "蓝牙配对", "拨蓝牙档，打开电脑蓝牙，搜索并点击 ukey",
     "不弹 PIN 码直接配对成功，电脑显示已连接"),
    ("M02", "蓝牙使用", "连接后操作按键与旋钮",
     "电脑端字符与滚轮响应正常"),
    ("M03", "蓝牙回连", "配对后重启设备", "电脑自动回连或点击即连，无需重新配对"),
    ("M04", "重新配对", "长按 K2+K3 约 1.5 秒松开",
     "进入配对模式（灯快闪），电脑可搜到并重新配对"),
    ("M05", "2.4G 配对", "拨 2.4G 档，长按 K2+K3 约 1.5 秒松开，接收器插在 PC 上",
     "接收器与设备连上（灯停止快闪），无需重新插拔"),
    ("M06", "2.4G 使用", "连接后操作按键与旋钮",
     "PC 端字符与滚轮响应正常（经接收器）"),
    ("M07", "2.4G 回连", "配对后重启设备", "接收器自动连回，无需重新配对"),
    ("M08", "USB 有线", "插入 PC 的 USB 线",
     "电脑识别为 ukey（硬件 ID：VID 0xAB02 PID 0xCA04），按键与旋轮正常"),
    ("M09", "切 2.4G 档", "蓝牙广播/连接状态下拨至 2.4G 档",
     "立即切换并重新广播，接收器可连上"),
    ("M10", "切蓝牙档", "2.4G 广播/连接状态下拨至蓝牙档",
     "立即切换并重新广播，电脑可搜到 ukey"),
    ("M11", "插线抢占", "无线连接中插入 USB 线", "自动切到 USB 模式，无线断开，USB 使用正常"),
    ("M12", "拔线恢复", "USB 模式下拔线", "恢复拨档对应的无线模式并恢复广播，可再次连接"),
    ("M13", "切换稳定性", "两档间快速来回拨动 10 次后停留",
     "不死机、不重启，最终档位工作正常"),
])

note = doc.add_paragraph()
note.paragraph_format.space_before = Pt(10)
nr = note.add_run("判定说明：全部用例结果勾选为正常方为通过；异常项在表格行内空白处记录现象与串口日志。蓝牙与 2.4G 测试用电池或充电头供电，不要插 USB 数据线；蓝牙经电脑蓝牙连接测试。")
nr.font.size = Pt(9); nr.font.color.rgb = RGBColor.from_string("606060")
set_eastasia(nr, 'SimSun')

doc.save(OUT)
print("saved:", OUT)
