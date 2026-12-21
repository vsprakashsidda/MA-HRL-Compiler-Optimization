import os
import sys
import re
from pathlib import Path
from reportlab.lib.pagesizes import letter
from reportlab.lib import colors
from reportlab.platypus import (
    SimpleDocTemplate, Paragraph, Spacer, Table, TableStyle, PageBreak, KeepTogether, HRFlowable
)
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.lib.units import inch

def markdown_to_flowables(md_path: Path):
    text = md_path.read_text(encoding="utf-8")
    lines = text.split("\n")
    
    styles = getSampleStyleSheet()
    
    # Custom styles
    title_style = ParagraphStyle(
        'DocTitle',
        parent=styles['Heading1'],
        fontName='Helvetica-Bold',
        fontSize=20,
        leading=24,
        textColor=colors.HexColor("#0f172a"),
        spaceAfter=10
    )
    
    meta_style = ParagraphStyle(
        'MetaText',
        parent=styles['Normal'],
        fontName='Helvetica',
        fontSize=9.5,
        leading=14,
        textColor=colors.HexColor("#334155")
    )

    h1_style = ParagraphStyle(
        'Heading1Custom',
        parent=styles['Heading1'],
        fontName='Helvetica-Bold',
        fontSize=14,
        leading=18,
        textColor=colors.HexColor("#1e293b"),
        spaceBefore=14,
        spaceAfter=6,
        keepWithNext=True
    )
    
    h2_style = ParagraphStyle(
        'Heading2Custom',
        parent=styles['Heading2'],
        fontName='Helvetica-Bold',
        fontSize=11.5,
        leading=15,
        textColor=colors.HexColor("#0284c7"),
        spaceBefore=10,
        spaceAfter=4,
        keepWithNext=True
    )

    h3_style = ParagraphStyle(
        'Heading3Custom',
        parent=styles['Heading3'],
        fontName='Helvetica-Bold',
        fontSize=10,
        leading=13,
        textColor=colors.HexColor("#0369a1"),
        spaceBefore=8,
        spaceAfter=3,
        keepWithNext=True
    )

    body_style = ParagraphStyle(
        'BodyCustom',
        parent=styles['Normal'],
        fontName='Helvetica',
        fontSize=9,
        leading=13,
        textColor=colors.HexColor("#1e293b"),
        spaceAfter=5
    )

    bullet_style = ParagraphStyle(
        'BulletCustom',
        parent=styles['Normal'],
        fontName='Helvetica',
        fontSize=8.5,
        leading=12,
        textColor=colors.HexColor("#334155"),
        leftIndent=15,
        firstLineIndent=-10,
        spaceAfter=3
    )

    code_style = ParagraphStyle(
        'CodeBlock',
        parent=styles['Normal'],
        fontName='Courier',
        fontSize=7.5,
        leading=10,
        textColor=colors.HexColor("#0f172a"),
        backColor=colors.HexColor("#f1f5f9"),
        borderPadding=6,
        spaceBefore=4,
        spaceAfter=6
    )

    table_cell_style = ParagraphStyle(
        'TableCell',
        parent=styles['Normal'],
        fontName='Helvetica',
        fontSize=7.5,
        leading=10,
        textColor=colors.HexColor("#1e293b")
    )

    table_hdr_style = ParagraphStyle(
        'TableHdr',
        parent=styles['Normal'],
        fontName='Helvetica-Bold',
        fontSize=7.5,
        leading=10,
        textColor=colors.white
    )

    flowables = []
    
    i = 0
    in_code_block = False
    code_lines = []

    while i < len(lines):
        line = lines[i].rstrip()
        
        # Handle code blocks
        if line.startswith("```"):
            if in_code_block:
                in_code_block = False
                code_text = "<br/>".join(code_lines).replace(" ", "&nbsp;")
                flowables.append(Paragraph(code_text, code_style))
                code_lines = []
            else:
                in_code_block = True
                code_lines = []
            i += 1
            continue

        if in_code_block:
            safe_line = line.replace("&", "&amp;").replace("<", "&lt;").replace(">", "&gt;")
            code_lines.append(safe_line)
            i += 1
            continue

        # Handle horizontal rule
        if line.strip() in ["---", "***", "___"]:
            flowables.append(Spacer(1, 4))
            flowables.append(HRFlowable(width="100%", thickness=0.8, color=colors.HexColor("#cbd5e1"), spaceBefore=4, spaceAfter=8))
            i += 1
            continue

        # Handle markdown tables
        if "|" in line and i + 1 < len(lines) and "|---" in lines[i+1]:
            table_data = []
            header_row = [Paragraph(f"<b>{c.strip()}</b>", table_hdr_style) for c in line.split("|")[1:-1]]
            table_data.append(header_row)
            i += 2 # Skip header separator
            
            while i < len(lines) and "|" in lines[i]:
                row_raw = lines[i].strip()
                if not row_raw:
                    break
                row_cells = [Paragraph(c.strip().replace("`", "").replace("**", "<b>").replace("</b>", "</b>"), table_cell_style) for c in row_raw.split("|")[1:-1]]
                table_data.append(row_cells)
                i += 1
            
            # Estimate column widths
            num_cols = len(table_data[0])
            avail_width = 7.0 * inch
            col_w = avail_width / num_cols

            t = Table(table_data, colWidths=[col_w] * num_cols)
            t.setStyle(TableStyle([
                ('BACKGROUND', (0, 0), (-1, 0), colors.HexColor("#1e293b")),
                ('TEXTCOLOR', (0, 0), (-1, 0), colors.white),
                ('ALIGN', (0, 0), (-1, -1), 'LEFT'),
                ('VALIGN', (0, 0), (-1, -1), 'TOP'),
                ('ROWBACKGROUNDS', (0, 1), (-1, -1), [colors.HexColor("#ffffff"), colors.HexColor("#f8fafc")]),
                ('GRID', (0, 0), (-1, -1), 0.5, colors.HexColor("#cbd5e1")),
                ('TOPPADDING', (0, 0), (-1, -1), 4),
                ('BOTTOMPADDING', (0, 0), (-1, -1), 4),
            ]))
            flowables.append(Spacer(1, 4))
            flowables.append(t)
            flowables.append(Spacer(1, 6))
            continue

        # Headings
        if line.startswith("# "):
            flowables.append(Paragraph(line[2:].strip(), title_style))
        elif line.startswith("## "):
            flowables.append(Paragraph(line[3:].strip(), h1_style))
        elif line.startswith("### "):
            flowables.append(Paragraph(line[4:].strip(), h2_style))
        elif line.startswith("#### "):
            flowables.append(Paragraph(line[5:].strip(), h3_style))
        elif line.startswith("- ") or line.startswith("* "):
            bullet_text = line[2:].strip()
            # Clean formatting
            bullet_text = re.sub(r'\*\*(.*?)\*\*', r'<b>\1</b>', bullet_text)
            bullet_text = re.sub(r'`(.*?)`', r'<font face="Courier">\1</font>', bullet_text)
            flowables.append(Paragraph(f"• {bullet_text}", bullet_style))
        elif line.startswith("  - ") or line.startswith("    - "):
            bullet_text = line.strip()[2:].strip()
            bullet_text = re.sub(r'\*\*(.*?)\*\*', r'<b>\1</b>', bullet_text)
            bullet_text = re.sub(r'`(.*?)`', r'<font face="Courier">\1</font>', bullet_text)
            sub_style = ParagraphStyle('SubBullet', parent=bullet_style, leftIndent=25)
            flowables.append(Paragraph(f"– {bullet_text}", sub_style))
        elif line.strip():
            body_text = line.strip()
            body_text = re.sub(r'\*\*(.*?)\*\*', r'<b>\1</b>', body_text)
            body_text = re.sub(r'`(.*?)`', r'<font face="Courier">\1</font>', body_text)
            flowables.append(Paragraph(body_text, body_style))
        else:
            flowables.append(Spacer(1, 3))
        
        i += 1
        
    return flowables

def build_pdf(md_file: Path, out_pdf: Path):
    doc = SimpleDocTemplate(
        str(out_pdf),
        pagesize=letter,
        leftMargin=0.6 * inch,
        rightMargin=0.6 * inch,
        topMargin=0.6 * inch,
        bottomMargin=0.6 * inch
    )
    flowables = markdown_to_flowables(md_file)
    doc.build(flowables)
    print(f"Generated PDF: {out_pdf} ({out_pdf.stat().st_size / 1024:.1f} KB)")

if __name__ == "__main__":
    root = Path(__file__).resolve().parent.parent.parent
    f1 = root / "Work_Done_Until_Now.md"
    p1 = root / "Work_Done_Until_Now.pdf"
    f2 = root / "Work_That_Has_To_Be_Done.md"
    p2 = root / "Work_That_Has_To_Be_Done.pdf"
    
    if f1.exists():
        build_pdf(f1, p1)
    if f2.exists():
        build_pdf(f2, p2)
