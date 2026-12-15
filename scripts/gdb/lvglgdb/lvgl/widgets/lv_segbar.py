"""
Auto-generated wrapper for lv_segbar_t.

Do not edit manually. Regenerate from the GDB script root with:
    python3 scripts/generate_all.py
"""

from lvglgdb.lvgl.core.lv_obj import LVObject


class LVSegbar(LVObject):
    """LVGL segbar widget (lv_segbar_t)."""

    def __init__(self, obj):
        super().__init__(obj)
        self._wv_lv_segbar_t = self.cast("lv_segbar_t", ptr=True) or self
        self._wv = self._wv_lv_segbar_t

    @property
    def value(self):
        return int(self._wv_lv_segbar_t.safe_field("value", 0))

    @property
    def min_value(self):
        return int(self._wv_lv_segbar_t.safe_field("min_value", 0))

    @property
    def max_value(self):
        return int(self._wv_lv_segbar_t.safe_field("max_value", 0))

    @property
    def seg_cnt(self):
        return int(self._wv_lv_segbar_t.safe_field("seg_cnt", 0))

    def snapshot(self, include_children=False, include_styles=False):
        """Snapshot with widget-specific fields in widget_data."""
        s = super().snapshot(include_children=include_children, include_styles=include_styles)
        d = s.get('widget_data') or {}
        d["value"] = self.value
        d["min_value"] = self.min_value
        d["max_value"] = self.max_value
        d["seg_cnt"] = self.seg_cnt
        s['widget_data'] = d
        return s
