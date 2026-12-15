"""
Auto-generated wrapper for lv_hexgrid_t.

Do not edit manually. Regenerate from the GDB script root with:
    python3 scripts/generate_all.py
"""

from lvglgdb.lvgl.core.lv_obj import LVObject
from ._helpers import ptr_or_none


class LVHexgrid(LVObject):
    """LVGL hexgrid widget (lv_hexgrid_t)."""

    def __init__(self, obj):
        super().__init__(obj)
        self._wv_lv_hexgrid_t = self.cast("lv_hexgrid_t", ptr=True) or self
        self._wv = self._wv_lv_hexgrid_t

    @property
    def cells(self):
        """State of each cell, row by row"""
        return ptr_or_none(self._wv_lv_hexgrid_t.safe_field("cells"))

    @property
    def col_cnt(self):
        return int(self._wv_lv_hexgrid_t.safe_field("col_cnt", 0))

    @property
    def row_cnt(self):
        return int(self._wv_lv_hexgrid_t.safe_field("row_cnt", 0))

    def snapshot(self, include_children=False, include_styles=False):
        """Snapshot with widget-specific fields in widget_data."""
        s = super().snapshot(include_children=include_children, include_styles=include_styles)
        d = s.get('widget_data') or {}
        d["cells"] = self.cells
        d["col_cnt"] = self.col_cnt
        d["row_cnt"] = self.row_cnt
        s['widget_data'] = d
        return s
