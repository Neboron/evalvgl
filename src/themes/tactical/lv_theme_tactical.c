/**
 * @file lv_theme_tactical.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "../../lvgl_public.h"

#if LV_USE_THEME_TACTICAL

#include "../lv_theme_private.h"
#include "../../core/lv_global.h"

/*********************
 *      DEFINES
 *********************/

struct _my_theme_t;
typedef struct _my_theme_t my_theme_t;

#define theme_def (*(my_theme_t **)(&LV_GLOBAL_DEFAULT()->theme_tactical))

#define COLOR_SCR       lv_color_hex(0x07090B)
#define COLOR_PANEL     lv_color_hex(0x0D1014)
#define COLOR_INK       lv_color_hex(0x07090B)  /*Text on filled (checked) surfaces*/

#define OPA_OUTLINE     LV_OPA_60
#define OPA_DIM         LV_OPA_20
#define OPA_GHOST       LV_OPA_10

#define PAD_DEF         8
#define PAD_SMALL       4
#define SCROLLBAR_WIDTH 2

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    lv_style_t scr;
    lv_style_t panel;
    lv_style_t transp;
    lv_style_t outline;
    lv_style_t pad_small;
    lv_style_t pad_zero;
    lv_style_t scrollbar;
    lv_style_t pressed;
    lv_style_t checked;
    lv_style_t disabled;
    lv_style_t focus;
    lv_style_t dim;
    lv_style_t ghost;
    lv_style_t primary;
    lv_style_t alert;
#if LV_USE_ARC || LV_USE_SPINNER
    lv_style_t arc_line;
#endif
#if LV_USE_SLIDER || LV_USE_ARC
    lv_style_t knob;
#endif
#if LV_USE_CHECKBOX
    lv_style_t cb_marker;
#endif
#if LV_USE_TABLE
    lv_style_t table_cell;
#endif
#if LV_USE_CHART
    lv_style_t chart_series;
#endif
#if LV_USE_TEXTAREA
    lv_style_t ta_cursor;
#endif
#if LV_USE_HEXGRID
    lv_style_t hex_warning;
#endif
} my_theme_styles_t;

struct _my_theme_t {
    lv_theme_t base;
    my_theme_styles_t styles;
    bool inited;
};

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void style_init_reset(lv_style_t * style);
static void theme_apply(lv_theme_t * th, lv_obj_t * obj);

/**********************
 *  STATIC VARIABLES
 **********************/

/**********************
 *      MACROS
 **********************/

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void style_init(my_theme_t * theme, lv_color_t primary, lv_color_t alert, const lv_font_t * font)
{
    my_theme_styles_t * s = &theme->styles;

    style_init_reset(&s->scr);
    lv_style_set_bg_opa(&s->scr, LV_OPA_COVER);
    lv_style_set_bg_color(&s->scr, COLOR_SCR);
    lv_style_set_text_color(&s->scr, primary);
    lv_style_set_text_font(&s->scr, font);
    lv_style_set_pad_all(&s->scr, PAD_DEF);
    lv_style_set_pad_gap(&s->scr, PAD_DEF);

    style_init_reset(&s->panel);
    lv_style_set_bg_opa(&s->panel, LV_OPA_COVER);
    lv_style_set_bg_color(&s->panel, COLOR_PANEL);
    lv_style_set_border_width(&s->panel, 1);
    lv_style_set_border_color(&s->panel, primary);
    lv_style_set_border_opa(&s->panel, OPA_OUTLINE);
    lv_style_set_text_color(&s->panel, primary);
    lv_style_set_pad_all(&s->panel, PAD_DEF);
    lv_style_set_pad_gap(&s->panel, PAD_SMALL);
    lv_style_set_line_color(&s->panel, primary);
    lv_style_set_line_opa(&s->panel, OPA_DIM);
    lv_style_set_line_width(&s->panel, 1);

    style_init_reset(&s->transp);
    lv_style_set_bg_opa(&s->transp, LV_OPA_TRANSP);
    lv_style_set_border_width(&s->transp, 0);

    style_init_reset(&s->outline);
    lv_style_set_bg_opa(&s->outline, LV_OPA_TRANSP);
    lv_style_set_border_width(&s->outline, 1);
    lv_style_set_border_color(&s->outline, primary);
    lv_style_set_border_opa(&s->outline, OPA_OUTLINE);
    lv_style_set_text_color(&s->outline, primary);
    lv_style_set_pad_ver(&s->outline, PAD_SMALL);
    lv_style_set_pad_hor(&s->outline, PAD_DEF);

    style_init_reset(&s->pad_small);
    lv_style_set_pad_all(&s->pad_small, PAD_SMALL);
    lv_style_set_pad_gap(&s->pad_small, PAD_SMALL);

    style_init_reset(&s->pad_zero);
    lv_style_set_pad_all(&s->pad_zero, 0);
    lv_style_set_pad_gap(&s->pad_zero, 2);

    style_init_reset(&s->scrollbar);
    lv_style_set_bg_opa(&s->scrollbar, OPA_OUTLINE);
    lv_style_set_bg_color(&s->scrollbar, primary);
    lv_style_set_width(&s->scrollbar, SCROLLBAR_WIDTH);
    lv_style_set_pad_right(&s->scrollbar, 2);
    lv_style_set_pad_top(&s->scrollbar, 2);

    style_init_reset(&s->pressed);
    lv_style_set_bg_opa(&s->pressed, LV_OPA_40);
    lv_style_set_bg_color(&s->pressed, primary);

    style_init_reset(&s->checked);
    lv_style_set_bg_opa(&s->checked, LV_OPA_COVER);
    lv_style_set_bg_color(&s->checked, primary);
    lv_style_set_border_opa(&s->checked, LV_OPA_COVER);
    lv_style_set_text_color(&s->checked, COLOR_INK);

    style_init_reset(&s->disabled);
    lv_style_set_opa(&s->disabled, LV_OPA_40);

    style_init_reset(&s->focus);
    lv_style_set_outline_width(&s->focus, 1);
    lv_style_set_outline_pad(&s->focus, 2);
    lv_style_set_outline_color(&s->focus, primary);

    /*Track of bars and switches, inactive segments and cells*/
    style_init_reset(&s->dim);
    lv_style_set_bg_opa(&s->dim, OPA_DIM);
    lv_style_set_bg_color(&s->dim, primary);
    lv_style_set_arc_opa(&s->dim, OPA_DIM);
    lv_style_set_arc_color(&s->dim, primary);

    /*Unlit segments of seven-segment displays: barely visible, like a real LED*/
    style_init_reset(&s->ghost);
    lv_style_set_bg_opa(&s->ghost, OPA_GHOST);
    lv_style_set_bg_color(&s->ghost, alert);

    style_init_reset(&s->primary);
    lv_style_set_bg_opa(&s->primary, LV_OPA_COVER);
    lv_style_set_bg_color(&s->primary, primary);
    lv_style_set_arc_color(&s->primary, primary);
    lv_style_set_line_color(&s->primary, primary);

    style_init_reset(&s->alert);
    lv_style_set_bg_opa(&s->alert, LV_OPA_COVER);
    lv_style_set_bg_color(&s->alert, alert);
    lv_style_set_border_color(&s->alert, alert);
    lv_style_set_text_color(&s->alert, alert);

#if LV_USE_ARC || LV_USE_SPINNER
    style_init_reset(&s->arc_line);
    lv_style_set_arc_width(&s->arc_line, 6);
    lv_style_set_arc_rounded(&s->arc_line, false);
#endif

#if LV_USE_SLIDER || LV_USE_ARC
    style_init_reset(&s->knob);
    lv_style_set_bg_opa(&s->knob, LV_OPA_COVER);
    lv_style_set_bg_color(&s->knob, COLOR_SCR);
    lv_style_set_border_width(&s->knob, 2);
    lv_style_set_border_color(&s->knob, primary);
    lv_style_set_pad_all(&s->knob, PAD_SMALL);
#endif

#if LV_USE_CHECKBOX
    style_init_reset(&s->cb_marker);
    lv_style_set_bg_opa(&s->cb_marker, LV_OPA_TRANSP);
    lv_style_set_border_width(&s->cb_marker, 1);
    lv_style_set_border_color(&s->cb_marker, primary);
    lv_style_set_pad_all(&s->cb_marker, 2);
    lv_style_set_text_color(&s->cb_marker, COLOR_INK);
#endif

#if LV_USE_TABLE
    style_init_reset(&s->table_cell);
    lv_style_set_bg_opa(&s->table_cell, LV_OPA_TRANSP);
    lv_style_set_border_width(&s->table_cell, 1);
    lv_style_set_border_side(&s->table_cell, LV_BORDER_SIDE_BOTTOM);
    lv_style_set_border_color(&s->table_cell, primary);
    lv_style_set_border_opa(&s->table_cell, OPA_DIM);
    lv_style_set_pad_ver(&s->table_cell, PAD_SMALL);
    lv_style_set_pad_hor(&s->table_cell, PAD_DEF);
#endif

#if LV_USE_CHART
    style_init_reset(&s->chart_series);
    lv_style_set_line_width(&s->chart_series, 2);
    lv_style_set_width(&s->chart_series, 0);
    lv_style_set_height(&s->chart_series, 0);
    lv_style_set_radius(&s->chart_series, 0);
    lv_style_set_pad_column(&s->chart_series, 2);
#endif

#if LV_USE_TEXTAREA
    style_init_reset(&s->ta_cursor);
    lv_style_set_border_side(&s->ta_cursor, LV_BORDER_SIDE_LEFT);
    lv_style_set_border_color(&s->ta_cursor, primary);
    lv_style_set_border_width(&s->ta_cursor, 2);
    lv_style_set_bg_opa(&s->ta_cursor, LV_OPA_TRANSP);
    lv_style_set_anim_duration(&s->ta_cursor, 500);
#endif

#if LV_USE_HEXGRID
    style_init_reset(&s->hex_warning);
    lv_style_set_bg_opa(&s->hex_warning, LV_OPA_COVER);
    lv_style_set_bg_color(&s->hex_warning, lv_color_mix(alert, primary, LV_OPA_50));
#endif
}

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_theme_t * lv_theme_tactical_init(lv_display_t * disp, lv_color_t color_primary, lv_color_t color_alert,
                                    const lv_font_t * font)
{
    LV_CHECK_ARG(disp != NULL, return NULL);
    LV_CHECK_ARG(font != NULL, return NULL);

    /*This trick is required only to avoid the garbage collection of
     *styles' data if LVGL is used in a binding (e.g. MicroPython)
     *In a general case styles could be in a simple `static lv_style_t my_style...` variables*/
    if(!lv_theme_tactical_is_inited()) {
        theme_def = lv_malloc_zeroed(sizeof(my_theme_t));
        LV_ASSERT_MALLOC(theme_def);
        if(theme_def == NULL) return NULL;
    }

    my_theme_t * theme = theme_def;

    theme->base.disp = disp;
    theme->base.color_primary = color_primary;
    theme->base.color_secondary = color_alert;
    theme->base.font_small = font;
    theme->base.font_normal = font;
    theme->base.font_large = font;
    theme->base.apply_cb = theme_apply;
#if LV_USE_EXT_DATA
    theme->base.ext_data.free_cb = NULL;
    theme->base.ext_data.data = NULL;
#endif

    style_init(theme, color_primary, color_alert, font);

    if(lv_display_get_theme(disp) == (lv_theme_t *)theme) {
        lv_obj_report_style_change(NULL);
    }

    theme->inited = true;

    return (lv_theme_t *)theme_def;
}

bool lv_theme_tactical_is_inited(void)
{
    my_theme_t * theme = theme_def;
    if(theme == NULL) return false;
    return theme->inited;
}

lv_theme_t * lv_theme_tactical_get(void)
{
    if(!lv_theme_tactical_is_inited()) {
        return NULL;
    }

    return (lv_theme_t *)theme_def;
}

void lv_theme_tactical_deinit(void)
{
    my_theme_t * theme = theme_def;
    if(theme) {
        if(theme->inited) {
            lv_style_t * theme_styles = (lv_style_t *)(&(theme->styles));
            uint32_t i;
            for(i = 0; i < sizeof(my_theme_styles_t) / sizeof(lv_style_t); i++) {
                lv_style_reset(theme_styles + i);
            }
        }
#if LV_USE_EXT_DATA
        if(theme->base.ext_data.free_cb) {
            theme->base.ext_data.free_cb(theme->base.ext_data.data);
            theme->base.ext_data.data = NULL;
        }
#endif
        lv_free(theme_def);
        theme_def = NULL;
    }
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void theme_apply(lv_theme_t * th, lv_obj_t * obj)
{
    LV_UNUSED(th);

    my_theme_t * theme = theme_def;
    my_theme_styles_t * s = &theme->styles;
    lv_obj_t * parent = lv_obj_get_parent(obj);

    if(parent == NULL) {
        lv_obj_add_style(obj, &s->scr, 0);
        lv_obj_add_style(obj, &s->scrollbar, LV_PART_SCROLLBAR);
        return;
    }

    if(lv_obj_check_type(obj, &lv_obj_class)) {
#if LV_USE_TABVIEW
        lv_obj_t * grandparent = lv_obj_get_parent(parent);
        /*Tabview content area*/
        if(lv_obj_check_type(parent, &lv_tabview_class)) {
            lv_obj_add_style(obj, &s->transp, 0);
            return;
        }
        /*Tabview pages*/
        else if(grandparent && lv_obj_check_type(grandparent, &lv_tabview_class)) {
            lv_obj_add_style(obj, &s->transp, 0);
            lv_obj_add_style(obj, &s->scrollbar, LV_PART_SCROLLBAR);
            return;
        }
#endif
        lv_obj_add_style(obj, &s->panel, 0);
        lv_obj_add_style(obj, &s->scrollbar, LV_PART_SCROLLBAR);
    }
#if LV_USE_BUTTON
    else if(lv_obj_check_type(obj, &lv_button_class)) {
        lv_obj_add_style(obj, &s->outline, 0);
        lv_obj_add_style(obj, &s->pressed, LV_STATE_PRESSED);
        lv_obj_add_style(obj, &s->checked, LV_STATE_CHECKED);
        lv_obj_add_style(obj, &s->disabled, LV_STATE_DISABLED);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
    }
#endif

#if LV_USE_BUTTONMATRIX
    else if(lv_obj_check_type(obj, &lv_buttonmatrix_class)) {
#if LV_USE_MSGBOX
        if(lv_obj_check_type(parent, &lv_msgbox_class)) {
            lv_obj_add_style(obj, &s->transp, 0);
            lv_obj_add_style(obj, &s->pad_zero, 0);
            lv_obj_add_style(obj, &s->outline, LV_PART_ITEMS);
            lv_obj_add_style(obj, &s->pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
            return;
        }
#endif
#if LV_USE_TABVIEW
        if(lv_obj_check_type(parent, &lv_tabview_class)) {
            lv_obj_add_style(obj, &s->transp, 0);
            lv_obj_add_style(obj, &s->pad_zero, 0);
            lv_obj_add_style(obj, &s->outline, LV_PART_ITEMS);
            lv_obj_add_style(obj, &s->pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
            lv_obj_add_style(obj, &s->checked, LV_PART_ITEMS | LV_STATE_CHECKED);
            return;
        }
#endif
        lv_obj_add_style(obj, &s->transp, 0);
        lv_obj_add_style(obj, &s->pad_zero, 0);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
        lv_obj_add_style(obj, &s->outline, LV_PART_ITEMS);
        lv_obj_add_style(obj, &s->pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_style(obj, &s->checked, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(obj, &s->disabled, LV_PART_ITEMS | LV_STATE_DISABLED);
    }
#endif

#if LV_USE_BAR
    else if(lv_obj_check_type(obj, &lv_bar_class)) {
        lv_obj_add_style(obj, &s->dim, 0);
        lv_obj_add_style(obj, &s->primary, LV_PART_INDICATOR);
    }
#endif

#if LV_USE_SLIDER
    else if(lv_obj_check_type(obj, &lv_slider_class)) {
        lv_obj_add_style(obj, &s->dim, 0);
        lv_obj_add_style(obj, &s->primary, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &s->knob, LV_PART_KNOB);
        lv_obj_add_style(obj, &s->pressed, LV_PART_KNOB | LV_STATE_PRESSED);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
    }
#endif

#if LV_USE_TABLE
    else if(lv_obj_check_type(obj, &lv_table_class)) {
        lv_obj_add_style(obj, &s->panel, 0);
        lv_obj_add_style(obj, &s->pad_zero, 0);
        lv_obj_add_style(obj, &s->scrollbar, LV_PART_SCROLLBAR);
        lv_obj_add_style(obj, &s->table_cell, LV_PART_ITEMS);
        lv_obj_add_style(obj, &s->pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
    }
#endif

#if LV_USE_CHECKBOX
    else if(lv_obj_check_type(obj, &lv_checkbox_class)) {
        lv_obj_add_style(obj, &s->pad_small, 0);
        lv_obj_add_style(obj, &s->cb_marker, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &s->checked, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(obj, &s->pressed, LV_PART_INDICATOR | LV_STATE_PRESSED);
        lv_obj_add_style(obj, &s->disabled, LV_STATE_DISABLED);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
    }
#endif

#if LV_USE_SWITCH
    else if(lv_obj_check_type(obj, &lv_switch_class)) {
        lv_obj_add_style(obj, &s->dim, 0);
        lv_obj_add_style(obj, &s->primary, LV_PART_INDICATOR | LV_STATE_CHECKED);
        lv_obj_add_style(obj, &s->knob, LV_PART_KNOB);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
    }
#endif

#if LV_USE_CHART
    else if(lv_obj_check_type(obj, &lv_chart_class)) {
        lv_obj_add_style(obj, &s->panel, 0);
        lv_obj_add_style(obj, &s->scrollbar, LV_PART_SCROLLBAR);
        lv_obj_add_style(obj, &s->chart_series, LV_PART_ITEMS);
        lv_obj_add_style(obj, &s->chart_series, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &s->primary, LV_PART_CURSOR);
    }
#endif

#if LV_USE_SCALE
    else if(lv_obj_check_type(obj, &lv_scale_class)) {
        lv_obj_add_style(obj, &s->primary, LV_PART_MAIN);
        lv_obj_add_style(obj, &s->transp, LV_PART_MAIN);
        lv_obj_add_style(obj, &s->primary, LV_PART_ITEMS);
        lv_obj_add_style(obj, &s->primary, LV_PART_INDICATOR);
    }
#endif

#if LV_USE_ROLLER
    else if(lv_obj_check_type(obj, &lv_roller_class)) {
        lv_obj_add_style(obj, &s->panel, 0);
        lv_obj_add_style(obj, &s->checked, LV_PART_SELECTED);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
    }
#endif

#if LV_USE_DROPDOWN
    else if(lv_obj_check_type(obj, &lv_dropdown_class)) {
        lv_obj_add_style(obj, &s->outline, 0);
        lv_obj_add_style(obj, &s->pressed, LV_STATE_PRESSED);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
    }
    else if(lv_obj_check_type(obj, &lv_dropdownlist_class)) {
        lv_obj_add_style(obj, &s->panel, 0);
        lv_obj_add_style(obj, &s->scrollbar, LV_PART_SCROLLBAR);
        lv_obj_add_style(obj, &s->pressed, LV_PART_SELECTED | LV_STATE_PRESSED);
        lv_obj_add_style(obj, &s->checked, LV_PART_SELECTED | LV_STATE_CHECKED);
    }
#endif

#if LV_USE_ARC
    else if(lv_obj_check_type(obj, &lv_arc_class)) {
        lv_obj_add_style(obj, &s->dim, 0);
        lv_obj_add_style(obj, &s->transp, 0);
        lv_obj_add_style(obj, &s->arc_line, 0);
        lv_obj_add_style(obj, &s->primary, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &s->arc_line, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &s->knob, LV_PART_KNOB);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
    }
#endif

#if LV_USE_SPINNER
    else if(lv_obj_check_type(obj, &lv_spinner_class)) {
        lv_obj_add_style(obj, &s->dim, 0);
        lv_obj_add_style(obj, &s->transp, 0);
        lv_obj_add_style(obj, &s->arc_line, 0);
        lv_obj_add_style(obj, &s->primary, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &s->arc_line, LV_PART_INDICATOR);
    }
#endif

#if LV_USE_TEXTAREA
    else if(lv_obj_check_type(obj, &lv_textarea_class)) {
        lv_obj_add_style(obj, &s->panel, 0);
        lv_obj_add_style(obj, &s->scrollbar, LV_PART_SCROLLBAR);
        lv_obj_add_style(obj, &s->ta_cursor, LV_PART_CURSOR | LV_STATE_FOCUSED);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
    }
#endif

#if LV_USE_CALENDAR
    else if(lv_obj_check_type(obj, &lv_calendar_class)) {
        lv_obj_add_style(obj, &s->panel, 0);
    }
#endif

#if LV_USE_KEYBOARD
    else if(lv_obj_check_type(obj, &lv_keyboard_class)) {
        lv_obj_add_style(obj, &s->panel, 0);
        lv_obj_add_style(obj, &s->pad_small, 0);
        lv_obj_add_style(obj, &s->outline, LV_PART_ITEMS);
        lv_obj_add_style(obj, &s->pressed, LV_PART_ITEMS | LV_STATE_PRESSED);
        lv_obj_add_style(obj, &s->checked, LV_PART_ITEMS | LV_STATE_CHECKED);
    }
#endif

#if LV_USE_MSGBOX
    else if(lv_obj_check_type(obj, &lv_msgbox_class)) {
        lv_obj_add_style(obj, &s->panel, 0);
        return;
    }
#endif

#if LV_USE_SPINBOX
    else if(lv_obj_check_type(obj, &lv_spinbox_class)) {
        lv_obj_add_style(obj, &s->panel, 0);
        lv_obj_add_style(obj, &s->primary, LV_PART_CURSOR);
        lv_obj_add_style(obj, &s->focus, LV_STATE_FOCUS_KEY);
    }
#endif

#if LV_USE_TILEVIEW
    else if(lv_obj_check_type(obj, &lv_tileview_class)) {
        lv_obj_add_style(obj, &s->scr, 0);
        lv_obj_add_style(obj, &s->scrollbar, LV_PART_SCROLLBAR);
    }
    else if(lv_obj_check_type(obj, &lv_tileview_tile_class)) {
        lv_obj_add_style(obj, &s->scrollbar, LV_PART_SCROLLBAR);
    }
#endif

#if LV_USE_LED
    else if(lv_obj_check_type(obj, &lv_led_class)) {
        lv_obj_add_style(obj, &s->primary, 0);
    }
#endif

#if LV_USE_SEVENSEG
    else if(lv_obj_check_type(obj, &lv_sevenseg_class)) {
        lv_obj_add_style(obj, &s->pad_zero, 0);
        lv_obj_add_style(obj, &s->alert, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &s->ghost, LV_PART_ITEMS);
    }
#endif

#if LV_USE_STRIPES
    else if(lv_obj_check_type(obj, &lv_stripes_class)) {
        lv_obj_add_style(obj, &s->primary, LV_PART_INDICATOR);
    }
#endif

#if LV_USE_HEXGRID
    else if(lv_obj_check_type(obj, &lv_hexgrid_class)) {
        lv_obj_add_style(obj, &s->pad_zero, 0);
        lv_obj_add_style(obj, &s->dim, LV_PART_ITEMS);
        lv_obj_add_style(obj, &s->primary, LV_PART_ITEMS | LV_STATE_CHECKED);
        lv_obj_add_style(obj, &s->hex_warning, LV_PART_ITEMS | LV_STATE_USER_1);
        lv_obj_add_style(obj, &s->alert, LV_PART_ITEMS | LV_STATE_USER_2);
    }
#endif

#if LV_USE_SEGBAR
    else if(lv_obj_check_type(obj, &lv_segbar_class)) {
        lv_obj_add_style(obj, &s->pad_zero, 0);
        lv_obj_add_style(obj, &s->primary, LV_PART_INDICATOR);
        lv_obj_add_style(obj, &s->dim, LV_PART_ITEMS);
    }
#endif
}

static void style_init_reset(lv_style_t * style)
{
    if(lv_theme_tactical_is_inited()) {
        lv_style_reset(style);
    }
    else {
        lv_style_init(style);
    }
}

#endif /*LV_USE_THEME_TACTICAL*/
