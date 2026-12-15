"""
Auto-generated wrapper for lv_sevenseg_t.

Do not edit manually. Regenerate from the GDB script root with:
    python3 scripts/generate_all.py
"""

from lvglgdb.lvgl.core.lv_obj import LVObject
from ._helpers import safe_string


class LVSevenseg(LVObject):
    """LVGL sevenseg widget (lv_sevenseg_t)."""

    def __init__(self, obj):
        super().__init__(obj)
        self._wv_lv_sevenseg_t = self.cast("lv_sevenseg_t", ptr=True) or self
        self._wv = self._wv_lv_sevenseg_t

    @property
    def text(self):
        """Shown text, allocated"""
        return safe_string(self._wv_lv_sevenseg_t, "text")

    @property
    def seg_width(self):
        """Thickness of a segment"""
        return int(self._wv_lv_sevenseg_t.safe_field("seg_width", 0))

    @property
    def digit_width(self):
        """Width of a full digit cell"""
        return int(self._wv_lv_sevenseg_t.safe_field("digit_width", 0))

    def snapshot(self, include_children=False, include_styles=False):
        """Snapshot with widget-specific fields in widget_data."""
        s = super().snapshot(include_children=include_children, include_styles=include_styles)
        d = s.get('widget_data') or {}
        d["text"] = self.text
        d["seg_width"] = self.seg_width
        d["digit_width"] = self.digit_width
        s['widget_data'] = d
        return s
