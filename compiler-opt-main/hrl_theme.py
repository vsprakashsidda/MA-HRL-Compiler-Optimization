#!/usr/bin/env python3
"""
hrl_theme.py - shared design system for the HRL desktop apps
(HRL Compiler Optimizer monitor and HRL Studio).

Design notes
------------
* One accent (ice cyan) for identity and primary actions. Green / red / violet / amber
  are reserved for *status* (reduced / expanded / vectorized / working).
* Sentence-case labels in the UI face, monospace only for data that has to line up.
* The signature element is the "staircase": every optimisation pass is drawn as a
  floating bar on one shared axis, so the trace table reads as IR size stepping down.
* Register pressure is drawn as register-file cells, not generic progress bars.

Everything here is plain customtkinter + tkinter Canvas. No extra dependencies.
"""

from __future__ import annotations

import tkinter as tk
import tkinter.font as tkfont
from typing import Callable, Iterable, List, Optional, Sequence, Tuple

import customtkinter as ctk


# =============================================================================
# TOKENS
# =============================================================================
class C:
    # surfaces
    INK = "#0E131B"        # window
    PANEL = "#151C27"      # primary surface
    RAISED = "#1C2536"     # inputs, chips, inspector
    HOVER = "#243049"      # hover / selected row
    SELECT = "#1F2B42"
    LINE = "#2A3549"       # hairlines

    # text
    TEXT = "#E9EEF6"
    DIM = "#A3AFC2"
    FAINT = "#7787A1"

    # brand
    ACCENT = "#5CD6FF"
    ACCENT_HOVER = "#8BE3FF"
    ACCENT_BG = "#12324A"
    ON_ACCENT = "#06222F"

    # status
    GAIN = "#45DBA3"
    GAIN_BG = "#10342B"
    LOSS = "#FF7088"
    LOSS_BG = "#3C1822"
    VECTOR = "#B79CFF"
    VECTOR_BG = "#2B2150"
    WARN = "#FFC35C"
    WARN_BG = "#3A2A0E"


TONES = {
    "neutral": (C.DIM, C.RAISED),
    "accent": (C.ACCENT, C.ACCENT_BG),
    "gain": (C.GAIN, C.GAIN_BG),
    "loss": (C.LOSS, C.LOSS_BG),
    "vector": (C.VECTOR, C.VECTOR_BG),
    "warn": (C.WARN, C.WARN_BG),
}

STATUS_TONE = {"REDUCED": "gain", "EXPANDED": "loss", "VECTORIZED": "vector"}
STATUS_LABEL = {"REDUCED": "Reduced", "EXPANDED": "Expanded", "VECTORIZED": "Vectorized"}


def status_key(status: str) -> str:
    s = (status or "").upper()
    for k in STATUS_TONE:
        if k[:5] in s:
            return k
    return "REDUCED"


def status_style(status: str) -> Tuple[str, str, str]:
    """-> (label, text colour, background colour)"""
    k = status_key(status)
    fg, bg = TONES[STATUS_TONE[k]]
    return STATUS_LABEL[k], fg, bg


# =============================================================================
# FONTS
# =============================================================================
_F = {"ui": "Segoe UI", "semi": None, "light": None, "mono": "Consolas"}
_FONT_CACHE: dict = {}


def init_fonts(root) -> None:
    """Pick the best installed faces. Call once, right after the root window exists."""
    try:
        fams = {f for f in tkfont.families(root)}
    except Exception:
        fams = set()

    def pick(cands: Sequence[str], default: Optional[str]) -> Optional[str]:
        for c in cands:
            if c in fams:
                return c
        return default

    _F["ui"] = pick(["Segoe UI", "SF Pro Text", "Helvetica Neue", "Inter", "Cantarell", "DejaVu Sans"], "Segoe UI")
    _F["semi"] = "Segoe UI Semibold" if "Segoe UI Semibold" in fams else None
    _F["light"] = "Segoe UI Light" if "Segoe UI Light" in fams else None
    _F["mono"] = pick(["Cascadia Mono", "Cascadia Code", "JetBrains Mono", "Consolas", "Menlo", "DejaVu Sans Mono"], "Consolas")
    _FONT_CACHE.clear()


def _font(family: str, size: int, weight: str) -> ctk.CTkFont:
    key = (family, size, weight)
    f = _FONT_CACHE.get(key)
    if f is None:
        f = ctk.CTkFont(family=family, size=size, weight=weight)
        _FONT_CACHE[key] = f
    return f


def f_ui(size: int = 12, weight: str = "normal") -> ctk.CTkFont:
    """weight: normal | semibold | bold"""
    if weight == "semibold":
        if _F["semi"]:
            return _font(_F["semi"], size, "normal")
        return _font(_F["ui"], size, "bold")
    return _font(_F["ui"], size, weight)


def f_display(size: int = 40) -> ctk.CTkFont:
    """Large numerals: light where available, semibold otherwise."""
    if _F["light"] and size >= 30:
        return _font(_F["light"], size, "normal")
    return f_ui(size, "semibold")


def f_mono(size: int = 12, weight: str = "normal") -> ctk.CTkFont:
    return _font(_F["mono"], size, weight)


def _cfont(size: int, bold: bool = False, mono: bool = False, scale: float = 1.0):
    """Font tuple for raw tk Canvas text (negative size == pixels, like customtkinter)."""
    fam = _F["mono"] if mono else _F["ui"]
    return (fam, -max(8, int(round(size * scale))), "bold" if bold else "normal")


# =============================================================================
# SMALL HELPERS
# =============================================================================
def dpi_scale(widget) -> float:
    """Widget scaling factor customtkinter applies (needed for raw Canvas pixels)."""
    try:
        return float(ctk.ScalingTracker.get_widget_scaling(widget))
    except Exception:
        try:
            return max(1.0, float(widget.winfo_fpixels("1i")) / 96.0)
        except Exception:
            return 1.0


def mix(a: str, b: str, t: float) -> str:
    """Blend colour a toward b by t (0..1)."""
    ar, ag, ab = int(a[1:3], 16), int(a[3:5], 16), int(a[5:7], 16)
    br, bg, bb = int(b[1:3], 16), int(b[3:5], 16), int(b[5:7], 16)
    return "#%02X%02X%02X" % (round(ar + (br - ar) * t), round(ag + (bg - ag) * t), round(ab + (bb - ab) * t))


def fmt_int(v) -> str:
    return f"{int(round(v)):,}"


def fmt_pct(v: float, digits: int = 1) -> str:
    """Signed percentage with a real minus sign; near-zero shows as plain 0.0%."""
    if abs(v) < 0.5 * 10 ** (-digits):
        return f"{0:.{digits}f}%"
    sign = "+" if v > 0 else "\u2212"
    return f"{sign}{abs(v):.{digits}f}%"


def status_sentence(status: str, delta: float) -> str:
    k = status_key(status)
    if abs(delta) < 0.05:
        return "no net change in IR size"
    if k == "EXPANDED":
        return f"added {abs(delta):.1f}% IR"
    if k == "VECTORIZED":
        return f"vectorized, IR {fmt_pct(delta)}"
    return f"removed {abs(delta):.1f}% of the IR"


def round_rect(cv: tk.Canvas, x1, y1, x2, y2, r, **kw):
    """Rounded rectangle on a Canvas (smoothed polygon)."""
    r = min(r, (x2 - x1) / 2.0, (y2 - y1) / 2.0)
    if r < 1.0:
        kw.setdefault("outline", "")
        return cv.create_rectangle(x1, y1, x2, y2, **kw)
    pts = [x1 + r, y1, x1 + r, y1, x2 - r, y1, x2 - r, y1, x2, y1, x2, y1 + r, x2, y1 + r,
           x2, y2 - r, x2, y2 - r, x2, y2, x2 - r, y2, x2 - r, y2, x1 + r, y2, x1 + r, y2,
           x1, y2, x1, y2 - r, x1, y2 - r, x1, y1 + r, x1, y1 + r, x1, y1]
    kw.setdefault("outline", "")
    return cv.create_polygon(pts, smooth=True, **kw)


class Tween:
    """Tiny ease-out animator. One per animated value; a new run cancels the previous one."""

    def __init__(self, widget):
        self.w = widget
        self._id = None

    def cancel(self):
        if self._id is not None:
            try:
                self.w.after_cancel(self._id)
            except Exception:
                pass
            self._id = None

    def run(self, start: float, end: float, setter: Callable[[float], None], ms: int = 380, steps: int = 16):
        self.cancel()
        if abs(end - start) < 1e-9 or ms <= 0:
            setter(end)
            return
        state = {"i": 0}

        def tick():
            state["i"] += 1
            t = state["i"] / steps
            eased = 1.0 - (1.0 - t) ** 3
            try:
                setter(start + (end - start) * eased)
                if state["i"] < steps:
                    self._id = self.w.after(max(1, ms // steps), tick)
                else:
                    self._id = None
            except tk.TclError:
                self._id = None

        tick()


# =============================================================================
# CANVAS WIDGETS (the bespoke visual elements)
# =============================================================================
class _Cv(tk.Canvas):
    def __init__(self, parent, bg: str, height: int, width: Optional[int] = None, **kw):
        s = dpi_scale(parent)
        super().__init__(parent, bg=bg, height=int(height * s), width=int((width or 10) * s),
                         highlightthickness=0, bd=0, **kw)
        self.s = s
        self._h = int(height * s)
        self._fixed_w = width is not None
        self.bind("<Configure>", lambda e: self.redraw())

    def W(self) -> float:
        return float(max(1, self.winfo_width()))

    def redraw(self):  # pragma: no cover - overridden
        pass


class LogoMark(_Cv):
    """Rounded tile with three descending bars: IR getting smaller."""

    def __init__(self, parent, bg: str = C.INK, size: int = 30):
        super().__init__(parent, bg, size, size)
        self._size = size
        self.redraw()

    def redraw(self):
        self.delete("all")
        s, n = self.s, self._size
        round_rect(self, 0, 0, n * s, n * s, 8 * s, fill=C.ACCENT)
        bw = n * 0.15 * s
        base = n * 0.76 * s
        for i, h in enumerate((0.52, 0.36, 0.20)):
            x = (n * 0.20 + i * n * 0.22) * s
            round_rect(self, x, base - h * n * s, x + bw, base, 1.5 * s, fill=C.ON_ACCENT)


class ReductionBar(_Cv):
    """How much of the original IR is left. Solid = remaining, ticks = removed."""

    def __init__(self, parent, bg: str = C.PANEL, height: int = 50):
        super().__init__(parent, bg, height)
        self._rem = 1.0
        self._base = 1.0
        self._show_labels = True

    def render(self, remaining: float, baseline: float):
        self._rem = float(remaining)
        self._base = float(max(1.0, baseline))
        self.redraw()

    def redraw(self):
        self.delete("all")
        W, s = self.W(), self.s
        if W < 20:
            return
        y0, y1 = 3 * s, 21 * s
        r = 6 * s
        frac = max(0.0, min(1.0, self._rem / self._base))
        split = W * frac
        round_rect(self, 0, y0, W, y1, r, fill=C.RAISED)
        tick = mix(C.GAIN, C.RAISED, 0.55)
        step = max(4, int(5 * s))
        for x in range(int(split) + step, int(W - 4 * s), step):
            self.create_line(x, y0 + 5 * s, x, y1 - 5 * s, fill=tick)
        if split > 2:
            round_rect(self, 0, y0, max(split, 2 * r), y1, r, fill=C.ACCENT)
        # marker + labels
        self.create_line(split, y0 - 2 * s, split, y1 + 4 * s, fill=C.TEXT, width=max(1, int(s)))
        lx = min(max(split, 34 * s), W - 34 * s)
        self.create_text(lx, y1 + 7 * s, text=fmt_int(self._rem), fill=C.TEXT, anchor="n",
                         font=_cfont(11, True, True, s))
        if split < W - 190 * s:
            self.create_text(W, y1 + 7 * s, text=f"{fmt_int(self._base)} at -O0", fill=C.FAINT, anchor="ne",
                             font=_cfont(11, False, False, s))


class StepBar(_Cv):
    """Floating bar from `after` to `before` on a shared axis: the staircase."""

    def __init__(self, parent, bg: str, width: int = 170, height: int = 18):
        super().__init__(parent, bg, height, width)
        self._a = None

    def show(self, lo: float, hi: float, before: float, after: float, color: str):
        self._a = (lo, hi, before, after, color)
        self.redraw()

    def redraw(self):
        self.delete("all")
        if not self._a:
            return
        W, H, s = self.W(), float(self._h), self.s
        lo, hi, before, after, color = self._a
        span = max(1e-9, hi - lo)
        pad = 3 * s
        usable = max(1.0, W - 2 * pad)
        xa = pad + (min(before, after) - lo) / span * usable
        xb = pad + (max(before, after) - lo) / span * usable
        if xb - xa < 4 * s:
            mid = (xa + xb) / 2.0
            xa, xb = mid - 2 * s, mid + 2 * s
        cy = H / 2.0
        self.create_line(pad, cy, W - pad, cy, fill=C.LINE)
        round_rect(self, xa, cy - 4 * s, xb, cy + 4 * s, 3 * s, fill=color)


class RegisterCells(_Cv):
    """Register file occupancy, one cell per register."""

    def __init__(self, parent, total: int, color: str, bg: str = C.PANEL, height: int = 12):
        super().__init__(parent, bg, height)
        self.total = int(total)
        self.color = color
        self._used = 0

    def set(self, used: float):
        self._used = max(0, min(self.total, int(round(used))))
        self.redraw()

    def set_ratio(self, ratio: float):
        self.set(ratio * self.total)

    def redraw(self):
        self.delete("all")
        W, H, s = self.W(), float(self._h), self.s
        if W < 20:
            return
        gap = 3 * s
        cw = (W - gap * (self.total - 1)) / self.total
        for i in range(self.total):
            x = i * (cw + gap)
            round_rect(self, x, 0, x + cw, H, 2.5 * s, fill=self.color if i < self._used else C.RAISED)


class Sparkline(_Cv):
    """Line + soft area chart. `labels=True` adds min/max and faint grid (used as a chart)."""

    def __init__(self, parent, color: str, bg: str = C.PANEL, height: int = 40, labels: bool = False,
                 fmt: Callable[[float], str] = lambda v: f"{v:.3f}", empty_text: str = ""):
        super().__init__(parent, bg, height)
        self.color = color
        self.bg_color = bg
        self.labels = labels
        self.fmt = fmt
        self.empty_text = empty_text
        self._vals: List[float] = []

    def set(self, values: Sequence[float]):
        self._vals = list(values)[-240:]
        self.redraw()

    def redraw(self):
        self.delete("all")
        W, H, s = self.W(), float(self._h), self.s
        if W < 20:
            return
        left = 46 * s if self.labels else 2 * s
        top, bot = 6 * s, H - 6 * s
        if self.labels:
            for frac in (0.0, 0.5, 1.0):
                y = top + (bot - top) * frac
                self.create_line(left, y, W - 2 * s, y, fill=C.LINE, dash=(2, 4))
        vals = self._vals
        if len(vals) < 2:
            if self.empty_text:
                self.create_text(W / 2, H / 2, text=self.empty_text, fill=C.FAINT, font=_cfont(12, False, False, s))
            return
        vmin, vmax = min(vals), max(vals)
        if vmax - vmin < 1e-9:
            vmin, vmax = vmin - 0.5, vmax + 0.5
        pad = (vmax - vmin) * 0.08
        vmin, vmax = vmin - pad, vmax + pad
        n = len(vals)
        x_of = lambda i: left + (W - 2 * s - left) * i / (n - 1)
        y_of = lambda v: bot - (bot - top) * (v - vmin) / (vmax - vmin)
        pts: List[float] = []
        for i, v in enumerate(vals):
            pts += [x_of(i), y_of(v)]
        area = pts + [x_of(n - 1), bot, x_of(0), bot]
        self.create_polygon(area, fill=mix(self.color, self.bg_color, 0.86), outline="")
        self.create_line(pts, fill=self.color, width=max(1.5, 2 * s), capstyle="round", joinstyle="round")
        self.create_oval(x_of(n - 1) - 3 * s, y_of(vals[-1]) - 3 * s, x_of(n - 1) + 3 * s, y_of(vals[-1]) + 3 * s,
                         fill=self.color, outline=self.bg_color, width=max(1, int(s)))
        if self.labels:
            self.create_text(left - 6 * s, top, text=self.fmt(vmax), fill=C.FAINT, anchor="e",
                             font=_cfont(10, False, True, s))
            self.create_text(left - 6 * s, bot, text=self.fmt(vmin), fill=C.FAINT, anchor="e",
                             font=_cfont(10, False, True, s))


class MiniBar(_Cv):
    """Inline value bar for table cells: bar on the left, value text on the right."""

    def __init__(self, parent, bg: str, width: int = 160, height: int = 22):
        super().__init__(parent, bg, height, width)
        self._a = None

    def show(self, frac: float, text: str, color: str):
        self._a = (frac, text, color)
        self.redraw()

    def redraw(self):
        self.delete("all")
        if not self._a:
            return
        frac, text, color = self._a
        W, H, s = self.W(), float(self._h), self.s
        bar_w = W * 0.52
        cy = H / 2.0
        round_rect(self, 0, cy - 3 * s, bar_w, cy + 3 * s, 3 * s, fill=C.RAISED)
        if frac > 0.01:
            round_rect(self, 0, cy - 3 * s, max(6 * s, bar_w * min(1.0, frac)), cy + 3 * s, 3 * s, fill=color)
        self.create_text(W, cy, text=text, fill=color, anchor="e", font=_cfont(12, True, True, s))


# =============================================================================
# CTk WIDGET FACTORIES
# =============================================================================
def panel(parent, radius: int = 12, border: bool = True, fg: str = C.PANEL) -> ctk.CTkFrame:
    return ctk.CTkFrame(parent, fg_color=fg, corner_radius=radius,
                        border_width=1 if border else 0, border_color=C.LINE)


def divider(parent, vertical: bool = False) -> ctk.CTkFrame:
    if vertical:
        return ctk.CTkFrame(parent, width=1, fg_color=C.LINE, corner_radius=0)
    return ctk.CTkFrame(parent, height=1, fg_color=C.LINE, corner_radius=0)


def title(parent, text: str, size: int = 15, color: str = C.TEXT) -> ctk.CTkLabel:
    return ctk.CTkLabel(parent, text=text, font=f_ui(size, "semibold"), text_color=color, anchor="w", height=size + 10)


def caption(parent, text: str = "", size: int = 11, color: str = C.DIM, **kw) -> ctk.CTkLabel:
    return ctk.CTkLabel(parent, text=text, font=f_ui(size), text_color=color, anchor="w", height=size + 8, **kw)


def pill(parent, text: str = "", tone: str = "neutral", dot: bool = False, height: int = 24, size: int = 11) -> ctk.CTkLabel:
    fg, bg = TONES[tone]
    return ctk.CTkLabel(parent, text=("\u25cf  " if dot else "") + text, font=f_ui(size, "semibold"),
                        text_color=fg, fg_color=bg, corner_radius=height // 2, height=height, padx=10)


def set_pill(lbl: ctk.CTkLabel, text: str, tone: str = "neutral", dot: bool = False) -> None:
    fg, bg = TONES[tone]
    lbl.configure(text=("\u25cf  " if dot else "") + text, text_color=fg, fg_color=bg)


def button(parent, text: str, command: Optional[Callable] = None, kind: str = "secondary",
           width: Optional[int] = None, height: int = 34, size: int = 12) -> ctk.CTkButton:
    """kind: primary | secondary | ghost | danger | stop"""
    width = width or max(76, int(len(text) * 7.4) + 34)
    common = dict(width=width, height=height, corner_radius=8, command=command, font=f_ui(size, "semibold"))
    if kind == "primary":
        return ctk.CTkButton(parent, text=text, fg_color=C.ACCENT, hover_color=C.ACCENT_HOVER,
                             text_color=C.ON_ACCENT, **common)
    if kind == "ghost":
        return ctk.CTkButton(parent, text=text, fg_color="transparent", hover_color=C.RAISED,
                             text_color=C.DIM, **common)
    if kind == "danger":
        return ctk.CTkButton(parent, text=text, fg_color="transparent", hover_color=C.LOSS_BG,
                             text_color=C.LOSS, **common)
    if kind == "stop":
        return ctk.CTkButton(parent, text=text, fg_color=C.LOSS, hover_color=mix(C.LOSS, "#FFFFFF", 0.18),
                             text_color="#2B0A12", **common)
    return ctk.CTkButton(parent, text=text, fg_color=C.RAISED, hover_color=C.HOVER, text_color=C.TEXT,
                         border_width=1, border_color=C.LINE, **common)


def restyle_button(btn: ctk.CTkButton, kind: str) -> None:
    """Swap an existing button between looks (e.g. Play <-> Pause)."""
    if kind == "primary":
        btn.configure(fg_color=C.ACCENT, hover_color=C.ACCENT_HOVER, text_color=C.ON_ACCENT, border_width=0)
    elif kind == "stop":
        btn.configure(fg_color=C.LOSS, hover_color=mix(C.LOSS, "#FFFFFF", 0.18), text_color="#2B0A12", border_width=0)
    else:
        btn.configure(fg_color=C.RAISED, hover_color=C.HOVER, text_color=C.TEXT, border_width=1, border_color=C.LINE)


def option_menu(parent, values: List[str], command: Optional[Callable] = None, width: int = 220,
                height: int = 34, size: int = 12) -> ctk.CTkOptionMenu:
    return ctk.CTkOptionMenu(
        parent, values=values, command=command, width=width, height=height, corner_radius=8,
        fg_color=C.RAISED, button_color=C.RAISED, button_hover_color=C.HOVER,
        text_color=C.TEXT, dropdown_fg_color=C.PANEL, dropdown_hover_color=C.HOVER,
        dropdown_text_color=C.TEXT, font=f_ui(size), dropdown_font=f_ui(size),
        dynamic_resizing=False, anchor="w")


def segmented(parent, values: List[str], command: Optional[Callable] = None, width: int = 0,
              height: int = 32, size: int = 12) -> ctk.CTkSegmentedButton:
    kw = dict(values=values, command=command, height=height, corner_radius=8, border_width=3,
              fg_color=C.RAISED, selected_color="#34486B", selected_hover_color="#3C5279",
              unselected_color=C.RAISED, unselected_hover_color=C.HOVER, text_color=C.TEXT,
              font=f_ui(size, "semibold"))
    if width:
        kw["width"] = width
    return ctk.CTkSegmentedButton(parent, **kw)


def switch(parent, text: str, command: Optional[Callable] = None, size: int = 12) -> ctk.CTkSwitch:
    return ctk.CTkSwitch(parent, text=text, command=command, font=f_ui(size), text_color=C.DIM,
                         progress_color=C.ACCENT, fg_color=C.LINE, button_color=C.TEXT,
                         button_hover_color="#FFFFFF", switch_width=38, switch_height=20)


def console(parent, size: int = 11, wrap: str = "word") -> ctk.CTkTextbox:
    return ctk.CTkTextbox(parent, fg_color=C.INK, text_color=C.DIM, font=f_mono(size), corner_radius=8,
                          border_width=0, scrollbar_button_color=C.LINE, scrollbar_button_hover_color=C.FAINT,
                          wrap=wrap)


def kv(parent, label: str, value: str = "--", mono: bool = True, color: str = C.TEXT, pad_x: int = 16) -> ctk.CTkLabel:
    """Label on the left, value on the right. Returns the value label."""
    row = ctk.CTkFrame(parent, fg_color="transparent")
    row.pack(fill="x", padx=pad_x, pady=2)
    ctk.CTkLabel(row, text=label, font=f_ui(12), text_color=C.DIM, height=22).pack(side="left")
    v = ctk.CTkLabel(row, text=value, font=f_mono(12, "bold") if mono else f_ui(12, "semibold"),
                     text_color=color, height=22)
    v.pack(side="right")
    return v


# =============================================================================
# COMPOSITE WIDGETS
# =============================================================================
class StatBlock(ctk.CTkFrame):
    """Flat metric: small label, big value, quiet caption. No card chrome."""

    def __init__(self, parent, label: str, value: str = "--", cap: str = "", color: str = C.TEXT,
                 size: int = 26, spark_color: Optional[str] = None, spark_bg: str = C.PANEL):
        super().__init__(parent, fg_color="transparent")
        self._lbl = ctk.CTkLabel(self, text=label, font=f_ui(12), text_color=C.DIM, anchor="w", height=20)
        self._lbl.pack(anchor="w")
        self._val = ctk.CTkLabel(self, text=value, font=f_ui(size, "semibold"), text_color=color,
                                 anchor="w", height=size + 12)
        self._val.pack(anchor="w")
        self._cap = ctk.CTkLabel(self, text=cap, font=f_ui(11), text_color=C.FAINT, anchor="w", height=18)
        self._cap.pack(anchor="w")
        self.spark: Optional[Sparkline] = None
        if spark_color:
            self.spark = Sparkline(self, spark_color, bg=spark_bg, height=34)
            self.spark.pack(fill="x", pady=(6, 0))

    def set(self, value: Optional[str] = None, cap: Optional[str] = None, color: Optional[str] = None):
        if value is not None:
            self._val.configure(text=value)
        if cap is not None:
            self._cap.configure(text=cap)
        if color is not None:
            self._val.configure(text_color=color)

    def configure(self, require_redraw=False, **kw):  # compat: stat.configure(text=...)
        if "text" in kw:
            self._val.configure(text=kw.pop("text"))
        if kw:
            super().configure(require_redraw=require_redraw, **kw)


def stat_strip(parent, blocks: List[StatBlock], pad_x: int = 22) -> None:
    """Lay StatBlocks out in one row separated by hairlines. Parent must be empty."""
    for i, b in enumerate(blocks):
        parent.grid_columnconfigure(i * 2, weight=1, uniform="stat")
        b.grid(row=0, column=i * 2, sticky="ew", padx=(0 if i == 0 else pad_x, pad_x if i < len(blocks) - 1 else 0))
        if i < len(blocks) - 1:
            parent.grid_columnconfigure(i * 2 + 1, weight=0)
            divider(parent, vertical=True).grid(row=0, column=i * 2 + 1, sticky="ns", pady=4)


class HoverRow(ctk.CTkFrame):
    """Table row with hover + selected states that also recolours raw canvases inside it."""

    def __init__(self, parent, base: str = C.PANEL, hover: str = C.RAISED, height: int = 38, radius: int = 8):
        super().__init__(parent, fg_color=base, corner_radius=radius, height=height)
        self._orig = base
        self.base = base
        self.hover_c = hover
        self._cv: List[tk.Canvas] = []
        self.selected = False

    def adopt(self, widgets: Iterable, on_click: Optional[Callable] = None) -> None:
        for w in [self, *widgets]:
            if isinstance(w, tk.Canvas):
                self._cv.append(w)
            w.bind("<Enter>", self._enter)
            w.bind("<Leave>", self._leave)
            if on_click:
                w.bind("<Button-1>", lambda e: on_click())

    def _paint(self, color: str):
        self.configure(fg_color=color)
        for c in self._cv:
            try:
                c.configure(bg=color)
            except tk.TclError:
                pass

    def _inside(self) -> bool:
        try:
            x, y = self.winfo_pointerxy()
            w = self.winfo_containing(x, y)
            while w is not None:
                if w is self:
                    return True
                w = w.master
        except Exception:
            pass
        return False

    def _enter(self, _e=None):
        self._paint(self.hover_c)

    def _leave(self, _e=None):
        if not self._inside():
            self._paint(self.base)

    def select(self, flag: bool):
        self.selected = flag
        self.base = C.SELECT if flag else self._orig
        self._paint(self.base)


class Tabs(ctk.CTkFrame):
    """Underline tab bar with stacked content frames."""

    def __init__(self, parent):
        super().__init__(parent, fg_color="transparent")
        self.grid_columnconfigure(0, weight=1)
        self.grid_rowconfigure(2, weight=1)
        self._nav = ctk.CTkFrame(self, fg_color="transparent")
        self._nav.grid(row=0, column=0, sticky="w")
        divider(self).grid(row=1, column=0, sticky="ew")
        self._body = ctk.CTkFrame(self, fg_color="transparent")
        self._body.grid(row=2, column=0, sticky="nsew", pady=(10, 0))
        self._body.grid_columnconfigure(0, weight=1)
        self._body.grid_rowconfigure(0, weight=1)
        self._tabs: dict = {}
        self._current: Optional[str] = None

    def add(self, name: str) -> ctk.CTkFrame:
        holder = ctk.CTkFrame(self._nav, fg_color="transparent")
        holder.pack(side="left", padx=(0, 6))
        btn = ctk.CTkButton(holder, text=name, width=max(96, len(name) * 8 + 28), height=34, corner_radius=8,
                            fg_color="transparent", hover_color=C.RAISED, text_color=C.DIM,
                            font=f_ui(13, "semibold"), command=lambda n=name: self.set(n))
        btn.pack()
        bar = ctk.CTkFrame(holder, height=2, fg_color="transparent", corner_radius=0)
        bar.pack(fill="x", padx=10, pady=(2, 0))
        frame = ctk.CTkFrame(self._body, fg_color="transparent")
        frame.grid_columnconfigure(0, weight=1)
        self._tabs[name] = (frame, btn, bar)
        if self._current is None:
            self.set(name)
        return frame

    def set(self, name: str) -> None:
        if name not in self._tabs:
            return
        for n, (frame, btn, bar) in self._tabs.items():
            if n == name:
                frame.grid(row=0, column=0, sticky="nsew")
                btn.configure(text_color=C.TEXT)
                bar.configure(fg_color=C.ACCENT)
            else:
                frame.grid_remove()
                btn.configure(text_color=C.DIM)
                bar.configure(fg_color="transparent")
        self._current = name

    def get(self) -> Optional[str]:
        return self._current


class PassFlow(ctk.CTkFrame):
    """The discovered pass pipeline as chips, a few per line, latest highlighted."""

    def __init__(self, parent, per_row: int = 3, empty_text: str = "No passes applied yet."):
        super().__init__(parent, fg_color="transparent")
        self.per_row = per_row
        self.empty_text = empty_text
        self.set([])

    def set(self, names: Sequence[str]) -> None:
        for w in self.winfo_children():
            w.destroy()
        if not names:
            ctk.CTkLabel(self, text=self.empty_text, font=f_ui(12), text_color=C.FAINT, anchor="w",
                         height=24).pack(anchor="w")
            return
        for start in range(0, len(names), self.per_row):
            row = ctk.CTkFrame(self, fg_color="transparent")
            row.pack(anchor="w", pady=3)
            chunk = names[start:start + self.per_row]
            for j, n in enumerate(chunk):
                latest = (start + j) == len(names) - 1
                ctk.CTkLabel(row, text=n, font=f_mono(11, "bold" if latest else "normal"),
                             text_color=C.GAIN if latest else C.TEXT,
                             fg_color=C.GAIN_BG if latest else C.RAISED,
                             corner_radius=6, height=26, padx=9).pack(side="left")
                if j < len(chunk) - 1 or (start + j) < len(names) - 1:
                    ctk.CTkLabel(row, text="\u203a", font=f_ui(14), text_color=C.FAINT, width=18,
                                 height=26).pack(side="left")


# Pass trace table -----------------------------------------------------------
TRACE_COLS = [(34, 0), (150, 3), (84, 1), (84, 1), (186, 0), (76, 1), (76, 1), (112, 0)]
TRACE_HEAD = [("#", "w"), ("Pass", "w"), ("Before", "e"), ("After", "e"), ("IR shift", "w"),
              ("Change", "e"), ("Total", "e"), ("Result", "e")]


def _trace_columns(frame) -> None:
    for i, (minsize, weight) in enumerate(TRACE_COLS):
        frame.grid_columnconfigure(i, minsize=minsize, weight=weight)


class TraceTable(ctk.CTkFrame):
    """Header + scrolling rows for the optimisation pass trace, drawn as a staircase."""

    def __init__(self, parent, placeholder: str, on_select: Optional[Callable] = None):
        super().__init__(parent, fg_color="transparent")
        self.on_select = on_select
        self.placeholder = placeholder
        self.grid_rowconfigure(1, weight=1)
        self.grid_columnconfigure(0, weight=1)

        head = ctk.CTkFrame(self, fg_color="transparent")
        head.grid(row=0, column=0, sticky="ew", padx=(0, 16), pady=(0, 2))
        _trace_columns(head)
        for i, (text, anchor) in enumerate(TRACE_HEAD):
            ctk.CTkLabel(head, text=text, font=f_ui(11, "semibold"), text_color=C.FAINT, height=22,
                         anchor=anchor).grid(row=0, column=i, sticky="ew" if anchor == "e" else "w",
                                             padx=(10 if i == 0 else 6, 6))
        divider(self).grid(row=0, column=0, sticky="sew", padx=(0, 0))

        self.scroll = ctk.CTkScrollableFrame(self, fg_color="transparent", corner_radius=0,
                                             scrollbar_button_color=C.LINE,
                                             scrollbar_button_hover_color=C.FAINT)
        self.scroll.grid(row=1, column=0, sticky="nsew")
        _trace_columns(self.scroll)
        self._lo, self._hi = 0.0, 1.0
        self._sel: Optional[HoverRow] = None
        self._ph: Optional[ctk.CTkLabel] = None
        self.clear()

    # -- data ---------------------------------------------------------------
    def set_axis(self, passes: Sequence[tuple]) -> None:
        vals = [v for p in passes for v in (p[1], p[2])]
        if not vals:
            self._lo, self._hi = 0.0, 1.0
            return
        lo, hi = float(min(vals)), float(max(vals))
        span = max(1.0, hi - lo)
        self._lo, self._hi = lo - span * 0.04, hi + span * 0.02

    def clear(self, show_placeholder: bool = True) -> None:
        for w in self.scroll.winfo_children():
            w.destroy()
        self._sel = None
        self._ph = None
        if show_placeholder:
            self._ph = ctk.CTkLabel(self.scroll, text=self.placeholder, font=f_ui(13), text_color=C.FAINT,
                                    justify="center")
            self._ph.pack(pady=56)

    def add_row(self, idx: int, p: tuple, select: bool = True) -> HoverRow:
        if self._ph is not None:
            self._ph.destroy()
            self._ph = None
        name, before, after, delta, cumul, status = p[0], p[1], p[2], p[3], p[4], p[5]
        desc = p[8] if len(p) > 8 else p[-1]
        label, fg, bg = status_style(status)

        row = HoverRow(self.scroll, base=C.PANEL, hover=C.RAISED, height=38, radius=8)
        row.pack(fill="x", pady=1)
        _trace_columns(row)

        c0 = ctk.CTkLabel(row, text=str(idx + 1), font=f_mono(11), text_color=C.FAINT, height=22)
        c1 = ctk.CTkLabel(row, text=name, font=f_mono(12, "bold"), text_color=C.TEXT, anchor="w", height=22)
        c2 = ctk.CTkLabel(row, text=fmt_int(before), font=f_mono(12), text_color=C.DIM, anchor="e", height=22)
        c3 = ctk.CTkLabel(row, text=fmt_int(after), font=f_mono(12), text_color=C.TEXT, anchor="e", height=22)
        sb = StepBar(row, bg=C.PANEL, width=170, height=20)
        sb.show(self._lo, self._hi, before, after, fg)
        dcol = C.GAIN if delta < -0.04 else (C.LOSS if delta > 0.04 else C.FAINT)
        c4 = ctk.CTkLabel(row, text=fmt_pct(delta), font=f_mono(12, "bold"), text_color=dcol, anchor="e", height=22)
        c5 = ctk.CTkLabel(row, text=fmt_pct(-cumul), font=f_mono(12), text_color=C.DIM, anchor="e", height=22)
        c6 = ctk.CTkLabel(row, text=label, font=f_ui(11, "semibold"), text_color=fg, fg_color=bg,
                          corner_radius=10, height=22, width=92)

        c0.grid(row=0, column=0, padx=(10, 4), pady=8, sticky="w")
        c1.grid(row=0, column=1, padx=6, sticky="w")
        c2.grid(row=0, column=2, padx=6, sticky="e")
        c3.grid(row=0, column=3, padx=6, sticky="e")
        sb.grid(row=0, column=4, padx=6, sticky="w")
        c4.grid(row=0, column=5, padx=6, sticky="e")
        c5.grid(row=0, column=6, padx=6, sticky="e")
        c6.grid(row=0, column=7, padx=(6, 10), sticky="e")

        def clicked(r=row, n=name, d=desc, s=status, dl=delta):
            self._select(r)
            if self.on_select:
                self.on_select(n, d, s, dl)

        row.adopt([c0, c1, c2, c3, c4, c5, c6, sb], on_click=clicked)
        if select:
            self._select(row)
        self.scroll_to_end()
        return row

    def _select(self, row: HoverRow) -> None:
        if self._sel is not None and self._sel is not row:
            try:
                self._sel.select(False)
            except tk.TclError:
                pass
        row.select(True)
        self._sel = row

    def scroll_to_end(self) -> None:
        try:
            self.after(40, lambda: self.scroll._parent_canvas.yview_moveto(1.0))
        except Exception:
            pass


class Inspector(ctk.CTkFrame):
    """Callout under the trace: coloured edge, title, explanation."""

    def __init__(self, parent):
        super().__init__(parent, fg_color=C.RAISED, corner_radius=10)
        self.grid_columnconfigure(1, weight=1)
        self._edge = ctk.CTkFrame(self, width=4, fg_color=C.ACCENT, corner_radius=2)
        self._edge.grid(row=0, column=0, sticky="ns", padx=(10, 0), pady=12)
        body = ctk.CTkFrame(self, fg_color="transparent")
        body.grid(row=0, column=1, sticky="ew", padx=(12, 16), pady=(10, 12))
        self._title = ctk.CTkLabel(body, text="", font=f_ui(13, "semibold"), text_color=C.TEXT, anchor="w", height=22)
        self._title.pack(anchor="w", fill="x")
        self._desc = ctk.CTkLabel(body, text="", font=f_ui(12), text_color=C.DIM, anchor="w", justify="left",
                                  wraplength=640)
        self._desc.pack(anchor="w", fill="x", pady=(2, 0))
        self.bind("<Configure>", self._rewrap)

    def _rewrap(self, e):
        try:
            self._desc.configure(wraplength=max(280, int(e.width / dpi_scale(self)) - 60))
        except Exception:
            pass

    def show(self, title_text: str, desc: str, tone: str = "accent") -> None:
        fg, _ = TONES[tone]
        self._edge.configure(fg_color=fg)
        self._title.configure(text=title_text, text_color=fg if tone != "neutral" else C.TEXT)
        self._desc.configure(text=desc)
