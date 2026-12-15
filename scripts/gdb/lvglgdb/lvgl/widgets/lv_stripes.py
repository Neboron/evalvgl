"""
Auto-generated wrapper for lv_stripes_t.

Do not edit manually. Regenerate from the GDB script root with:
    python3 scripts/generate_all.py
"""

from lvglgdb.lvgl.core.lv_obj import LVObject


class LVStripes(LVObject):
    """LVGL stripes widget (lv_stripes_t)."""

    def __init__(self, obj):
        super().__init__(obj)
        self._wv_lv_stripes_t = self.cast("lv_stripes_t", ptr=True) or self
        self._wv = self._wv_lv_stripes_t

    @property
    def stripe_width(self):
        """Horizontal width of a stripe"""
        return int(self._wv_lv_stripes_t.safe_field("stripe_width", 0))

    @property
    def gap(self):
        """Horizontal gap between the stripes"""
        return int(self._wv_lv_stripes_t.safe_field("gap", 0))

    @property
    def offset(self):
        """Horizontal shift of the stripes"""
        return int(self._wv_lv_stripes_t.safe_field("offset", 0))

    @property
    def dir(self):
        """Slant of the stripes"""
        return int(self._wv_lv_stripes_t.safe_field("dir", 0))

    def snapshot(self, include_children=False, include_styles=False):
        """Snapshot with widget-specific fields in widget_data."""
        s = super().snapshot(include_children=include_children, include_styles=include_styles)
        d = s.get('widget_data') or {}
        d["stripe_width"] = self.stripe_width
        d["gap"] = self.gap
        d["offset"] = self.offset
        d["dir"] = self.dir
        s['widget_data'] = d
        return s
