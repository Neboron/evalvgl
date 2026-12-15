/**
 * @file lv_demo_tactical.c
 *
 */

/*********************
 *      INCLUDES
 *********************/
#include "lv_demo_tactical.h"

#if LV_USE_DEMO_TACTICAL

/*********************
 *      DEFINES
 *********************/
#define COLOR_PRIMARY   lv_color_hex(0xFFB000)
#define COLOR_ALERT     lv_color_hex(0xFF3355)
#define COLOR_OK        lv_color_hex(0x2EE6C8)

#define RESERVE_START_CS    (5 * 60 * 100)  /*Reserve time at start in centiseconds*/
#define RESERVE_LOW_CS      (60 * 100)      /*Below this the low reserve alarm is shown*/

#define HEX_COLS        13
#define HEX_ROWS        7
#define CHART_POINTS    48
#define METRIC_CNT      4
#define CHECK_CNT       4
#define MODE_DEFAULT    2               /*CRUISE*/

/**********************
 *      TYPEDEFS
 **********************/
typedef struct {
    const char * title;
    const char * unit;
    int32_t value;          /*In tenths*/
    int32_t min;
    int32_t max;
    lv_obj_t * value_label;
    lv_obj_t * segbar;
} metric_t;

typedef struct {
    lv_obj_t * status_btnm;
    lv_obj_t * mode_btnm;
    lv_obj_t * countdown;
    lv_obj_t * alarm_banner;
    lv_obj_t * source_int;
    lv_obj_t * source_ext;
    lv_obj_t * drain_bar;
    lv_obj_t * hexgrid;
    lv_obj_t * chart;
    lv_chart_series_t * ser[3];
    lv_obj_t * table;
    lv_obj_t * checks[CHECK_CNT];
    lv_obj_t * armed_label;
    lv_timer_t * fast_timer;
    lv_timer_t * slow_timer;
    metric_t metrics[METRIC_CNT];
    int32_t reserve_cs;
    uint32_t mode;
    uint32_t phase;
    uint32_t scan_col;
} demo_ctx_t;

/**********************
 *  STATIC PROTOTYPES
 **********************/
static lv_obj_t * panel_create(lv_obj_t * parent, const char * title);
static lv_obj_t * caption_create(lv_obj_t * parent, const char * text);
static void header_create(lv_obj_t * parent);
static void reserve_create(lv_obj_t * parent);
static void metrics_create(lv_obj_t * parent);
static void scan_create(lv_obj_t * parent);
static void trace_create(lv_obj_t * parent);
static void telemetry_create(lv_obj_t * parent);
static void sequence_create(lv_obj_t * parent);
static void fast_timer_cb(lv_timer_t * t);
static void slow_timer_cb(lv_timer_t * t);
static void stripes_anim_cb(void * var, int32_t v);
static void blink_anim_cb(void * var, int32_t v);
static void mode_event_cb(lv_event_t * e);
static void check_event_cb(lv_event_t * e);
static void screen_delete_event_cb(lv_event_t * e);
static void metric_update(metric_t * m);
static void trace_push(void);

/**********************
 *  STATIC VARIABLES
 **********************/
static demo_ctx_t * ctx;

static const char * status_map[] = {"NOMINAL", "TRACK", "ALERT", "LOCK", ""};
static const char * mode_map[] = {"HOLD", "LOW", "CRUISE", "BOOST", "LIMIT", ""};

/*Speed of the reserve countdown in each mode, in centiseconds per 50 ms tick*/
static const int32_t mode_drain[] = {0, 2, 5, 10, 20};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

void lv_demo_tactical(void)
{
    ctx = lv_malloc_zeroed(sizeof(demo_ctx_t));
    LV_ASSERT_MALLOC(ctx);
    if(ctx == NULL) return;

    lv_display_t * disp = lv_display_get_default();
    lv_theme_t * th = lv_theme_tactical_init(disp, COLOR_PRIMARY, COLOR_ALERT, &lv_font_montserrat_12);
    lv_display_set_theme(disp, th);

    lv_obj_t * scr = lv_screen_active();
    lv_obj_clean(scr);
    lv_obj_report_style_change(NULL);
    lv_obj_set_flex_flow(scr, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_style_pad_all(scr, 4, 0);
    lv_obj_set_style_pad_gap(scr, 4, 0);
    lv_obj_add_event_cb(scr, screen_delete_event_cb, LV_EVENT_DELETE, NULL);

    ctx->reserve_cs = RESERVE_START_CS;
    ctx->mode = MODE_DEFAULT;

    header_create(scr);
    reserve_create(scr);
    metrics_create(scr);
    scan_create(scr);
    trace_create(scr);
    sequence_create(scr);
    telemetry_create(scr);

    ctx->fast_timer = lv_timer_create(fast_timer_cb, 50, NULL);
    ctx->slow_timer = lv_timer_create(slow_timer_cb, 250, NULL);
    slow_timer_cb(ctx->slow_timer);
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static lv_obj_t * panel_create(lv_obj_t * parent, const char * title)
{
    lv_obj_t * panel = lv_obj_create(parent);
    lv_obj_set_height(panel, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_scrollable(panel, false);

    if(title) {
        lv_obj_t * label = lv_label_create(panel);
        lv_label_set_text(label, title);
        lv_obj_set_style_text_opa(label, LV_OPA_70, 0);
    }

    return panel;
}

static lv_obj_t * caption_create(lv_obj_t * parent, const char * text)
{
    lv_obj_t * label = lv_label_create(parent);
    lv_label_set_text(label, text);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_16, 0);
    return label;
}

static void header_create(lv_obj_t * parent)
{
    lv_obj_t * panel = panel_create(parent, NULL);
    lv_obj_set_width(panel, lv_pct(100));
    lv_obj_set_flex_flow(panel, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(panel, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_set_style_pad_column(panel, 12, 0);

    lv_obj_t * title = caption_create(panel, "SENTRY-9 // GRID CONTROL");
    lv_obj_set_flex_grow(title, 1);

    lv_obj_t * unit = lv_label_create(panel);
    lv_label_set_text(unit, "NODE 4 // ONLINE");
    lv_obj_set_style_text_color(unit, COLOR_OK, 0);

    ctx->status_btnm = lv_buttonmatrix_create(panel);
    lv_buttonmatrix_set_map(ctx->status_btnm, status_map);
    lv_buttonmatrix_set_button_ctrl_all(ctx->status_btnm, LV_BUTTONMATRIX_CTRL_CHECKABLE | LV_BUTTONMATRIX_CTRL_NO_REPEAT);
    lv_buttonmatrix_set_one_checked(ctx->status_btnm, true);
    lv_buttonmatrix_set_button_ctrl(ctx->status_btnm, 0, LV_BUTTONMATRIX_CTRL_CHECKED);
    lv_obj_set_size(ctx->status_btnm, 300, 24);

    lv_obj_t * abort_btn = lv_button_create(panel);
    lv_obj_set_style_border_color(abort_btn, COLOR_ALERT, 0);
    lv_obj_set_style_text_color(abort_btn, COLOR_ALERT, 0);
    lv_obj_set_style_bg_color(abort_btn, COLOR_ALERT, LV_STATE_PRESSED);
    lv_obj_t * abort_label = lv_label_create(abort_btn);
    lv_label_set_text(abort_label, "ABORT");
}

static void reserve_create(lv_obj_t * parent)
{
    lv_obj_t * panel = panel_create(parent, NULL);
    lv_obj_set_width(panel, 1);
    lv_obj_set_flex_grow(panel, 3);
    lv_obj_set_style_min_width(panel, 440, 0);
    lv_obj_set_style_border_color(panel, COLOR_ALERT, 0);
    lv_obj_set_style_pad_gap(panel, 6, 0);

    lv_obj_t * stripes = lv_stripes_create(panel);
    lv_obj_set_size(stripes, lv_pct(100), 6);
    lv_stripes_set_stripe_width(stripes, 8);
    lv_stripes_set_gap(stripes, 8);
    lv_obj_set_style_bg_color(stripes, COLOR_ALERT, LV_PART_INDICATOR);

    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, stripes);
    lv_anim_set_exec_cb(&a, stripes_anim_cb);
    lv_anim_set_values(&a, 0, 16);
    lv_anim_set_duration(&a, 800);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&a);

    lv_obj_t * row = lv_obj_create(panel);
    lv_obj_remove_style_all(row);
    lv_obj_set_size(row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * caption = caption_create(row, "RESERVE CELL // TIME TO DEPLETION");
    lv_obj_set_style_text_color(caption, COLOR_ALERT, 0);

    ctx->alarm_banner = lv_label_create(row);
    lv_label_set_text(ctx->alarm_banner, "LOW RESERVE");
    lv_obj_set_style_bg_opa(ctx->alarm_banner, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(ctx->alarm_banner, COLOR_ALERT, 0);
    lv_obj_set_style_text_color(ctx->alarm_banner, lv_color_black(), 0);
    lv_obj_set_style_pad_hor(ctx->alarm_banner, 6, 0);
    lv_obj_set_hidden(ctx->alarm_banner, true);

    lv_anim_init(&a);
    lv_anim_set_var(&a, ctx->alarm_banner);
    lv_anim_set_exec_cb(&a, blink_anim_cb);
    lv_anim_set_values(&a, LV_OPA_20, LV_OPA_COVER);
    lv_anim_set_duration(&a, 400);
    lv_anim_set_reverse_duration(&a, 400);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&a);

    lv_obj_t * body = lv_obj_create(panel);
    lv_obj_remove_style_all(body);
    lv_obj_set_size(body, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(body, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_pad_column(body, 10, 0);

    ctx->countdown = lv_sevenseg_create(body);
    lv_obj_set_height(ctx->countdown, 46);
    lv_sevenseg_set_digit_width(ctx->countdown, 36);
    lv_sevenseg_set_segment_width(ctx->countdown, 7);
    lv_obj_set_style_pad_column(ctx->countdown, 2, 0);
    lv_sevenseg_set_text(ctx->countdown, "05:00.00");

    /*Power source column*/
    lv_obj_t * sources = lv_obj_create(body);
    lv_obj_remove_style_all(sources);
    lv_obj_set_flex_grow(sources, 1);
    lv_obj_set_height(sources, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(sources, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_row(sources, 4, 0);

    ctx->source_int = lv_button_create(sources);
    lv_obj_set_width(ctx->source_int, lv_pct(100));
    lv_obj_set_checkable(ctx->source_int, true);
    lv_obj_add_state(ctx->source_int, LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(ctx->source_int, COLOR_ALERT, LV_STATE_CHECKED);
    lv_obj_set_style_border_color(ctx->source_int, COLOR_ALERT, 0);
    lv_obj_set_style_text_color(ctx->source_int, COLOR_ALERT, 0);
    lv_obj_set_style_text_color(ctx->source_int, lv_color_black(), LV_STATE_CHECKED);
    lv_obj_t * label = lv_label_create(ctx->source_int);
    lv_label_set_text(label, "CELL // INT");

    ctx->source_ext = lv_button_create(sources);
    lv_obj_set_width(ctx->source_ext, lv_pct(100));
    lv_obj_add_state(ctx->source_ext, LV_STATE_DISABLED);
    label = lv_label_create(ctx->source_ext);
    lv_label_set_text(label, "GRID // EXT");

    ctx->drain_bar = lv_segbar_create(sources);
    lv_obj_set_size(ctx->drain_bar, lv_pct(100), 10);
    lv_segbar_set_segment_count(ctx->drain_bar, 20);
    lv_segbar_set_value(ctx->drain_bar, 100);
    lv_obj_set_style_bg_color(ctx->drain_bar, COLOR_ALERT, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(ctx->drain_bar, COLOR_ALERT, LV_PART_ITEMS);

    ctx->mode_btnm = lv_buttonmatrix_create(panel);
    lv_buttonmatrix_set_map(ctx->mode_btnm, mode_map);
    lv_buttonmatrix_set_button_ctrl_all(ctx->mode_btnm, LV_BUTTONMATRIX_CTRL_CHECKABLE | LV_BUTTONMATRIX_CTRL_NO_REPEAT);
    lv_buttonmatrix_set_one_checked(ctx->mode_btnm, true);
    lv_buttonmatrix_set_button_ctrl(ctx->mode_btnm, MODE_DEFAULT, LV_BUTTONMATRIX_CTRL_CHECKED);
    lv_obj_set_size(ctx->mode_btnm, lv_pct(100), 24);
    lv_obj_add_event_cb(ctx->mode_btnm, mode_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
}

static void metrics_create(lv_obj_t * parent)
{
    static const metric_t defs[METRIC_CNT] = {
        {"FLUX STABILITY", "%", 921, 0, 1000, NULL, NULL},
        {"HULL INTEGRITY", "%", 780, 0, 1000, NULL, NULL},
        {"CONTACT RANGE", "KM", 4120, 0, 9000, NULL, NULL},
        {"COOLANT DELTA", "K", -42, -200, 200, NULL, NULL},
    };

    lv_obj_t * col = lv_obj_create(parent);
    lv_obj_remove_style_all(col);
    lv_obj_set_width(col, 1);
    lv_obj_set_flex_grow(col, 2);
    lv_obj_set_style_min_width(col, 260, 0);
    lv_obj_set_height(col, LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(col, LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(col, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_START);
    lv_obj_set_style_pad_row(col, 4, 0);

    uint32_t i;
    for(i = 0; i < METRIC_CNT; i++) {
        metric_t * m = &ctx->metrics[i];
        *m = defs[i];

        lv_obj_t * panel = panel_create(col, m->title);
        lv_obj_set_width(panel, lv_pct(48));

        m->value_label = lv_label_create(panel);
        lv_obj_set_style_text_font(m->value_label, &lv_font_montserrat_16, 0);

        m->segbar = lv_segbar_create(panel);
        lv_obj_set_size(m->segbar, lv_pct(100), 6);
        lv_segbar_set_segment_count(m->segbar, 16);
        lv_segbar_set_range(m->segbar, m->min, m->max);

        metric_update(m);
    }
}

static void scan_create(lv_obj_t * parent)
{
    lv_obj_t * panel = panel_create(parent, "SECTOR SCAN // 13 x 7");
    lv_obj_set_width(panel, 1);
    lv_obj_set_flex_grow(panel, 1);
    lv_obj_set_style_min_width(panel, 240, 0);

    ctx->hexgrid = lv_hexgrid_create(panel);
    lv_obj_set_size(ctx->hexgrid, lv_pct(100), 90);
    lv_hexgrid_set_grid_size(ctx->hexgrid, HEX_COLS, HEX_ROWS);
    lv_obj_set_style_pad_column(ctx->hexgrid, 3, 0);
    lv_obj_set_style_pad_row(ctx->hexgrid, 3, 0);

    /*Cut the corners to make the field look like a sensor footprint*/
    lv_hexgrid_set_cell_state(ctx->hexgrid, 0, 0, LV_HEXGRID_CELL_HIDDEN);
    lv_hexgrid_set_cell_state(ctx->hexgrid, HEX_COLS - 1, 0, LV_HEXGRID_CELL_HIDDEN);
    lv_hexgrid_set_cell_state(ctx->hexgrid, 0, HEX_ROWS - 1, LV_HEXGRID_CELL_HIDDEN);
    lv_hexgrid_set_cell_state(ctx->hexgrid, HEX_COLS - 1, HEX_ROWS - 1, LV_HEXGRID_CELL_HIDDEN);
}

static void trace_create(lv_obj_t * parent)
{
    lv_obj_t * panel = panel_create(parent, "PHASE TRACE // 3 CHANNELS");
    lv_obj_set_width(panel, 1);
    lv_obj_set_flex_grow(panel, 1);
    lv_obj_set_style_min_width(panel, 240, 0);

    ctx->chart = lv_chart_create(panel);
    lv_obj_set_size(ctx->chart, lv_pct(100), 90);
    lv_chart_set_point_count(ctx->chart, CHART_POINTS);
    lv_chart_set_axis_range(ctx->chart, LV_CHART_AXIS_PRIMARY_Y, -100, 100);
    lv_chart_set_div_line_count(ctx->chart, 5, 8);
    lv_chart_set_update_mode(ctx->chart, LV_CHART_UPDATE_MODE_SHIFT);

    ctx->ser[0] = lv_chart_add_series(ctx->chart, COLOR_PRIMARY, LV_CHART_AXIS_PRIMARY_Y);
    ctx->ser[1] = lv_chart_add_series(ctx->chart, COLOR_OK, LV_CHART_AXIS_PRIMARY_Y);
    ctx->ser[2] = lv_chart_add_series(ctx->chart, COLOR_ALERT, LV_CHART_AXIS_PRIMARY_Y);

    uint32_t i;
    for(i = 0; i < CHART_POINTS; i++) trace_push();
}

static void telemetry_create(lv_obj_t * parent)
{
    static const char * const rows[][5] = {
        {"ID", "SUBSYSTEM", "TEMP", "LOAD", "STATE"},
        {"N4-01", "Forward array", "48.2 C", "62%", "NOMINAL"},
        {"N4-02", "Coolant loop B", "93.6 C", "88%", "ALERT"},
        {"N4-03", "Gyro housing", "39.0 C", "41%", "NOMINAL"},
        {"N4-04", "Relay bus 2", "121.4 C", "97%", "CRITICAL"},
    };

    lv_obj_t * panel = panel_create(parent, "SUBSYSTEM TELEMETRY");
    lv_obj_set_width(panel, lv_pct(100));

    ctx->table = lv_table_create(panel);
    lv_obj_set_width(ctx->table, lv_pct(100));
    lv_obj_set_style_border_width(ctx->table, 0, 0);
    lv_obj_set_style_pad_ver(ctx->table, 1, LV_PART_ITEMS);
    lv_table_set_column_count(ctx->table, 5);
    lv_table_set_column_width(ctx->table, 0, 110);
    lv_table_set_column_width(ctx->table, 1, 250);
    lv_table_set_column_width(ctx->table, 2, 140);
    lv_table_set_column_width(ctx->table, 3, 120);
    lv_table_set_column_width(ctx->table, 4, 140);

    uint32_t r, c;
    for(r = 0; r < sizeof(rows) / sizeof(rows[0]); r++) {
        for(c = 0; c < 5; c++) {
            lv_table_set_cell_value(ctx->table, r, c, rows[r][c]);
        }
    }
}

static void sequence_create(lv_obj_t * parent)
{
    static const char * const steps[CHECK_CNT] = {
        "Cooling loop primed",
        "Guidance link verified",
        "Blast doors sealed",
        "Release docking clamps",
    };

    lv_obj_t * panel = panel_create(parent, NULL);
    lv_obj_set_width(panel, 1);
    lv_obj_set_flex_grow(panel, 1);
    lv_obj_set_style_min_width(panel, 220, 0);
    lv_obj_set_style_pad_row(panel, 0, 0);

    lv_obj_t * title_row = lv_obj_create(panel);
    lv_obj_remove_style_all(title_row);
    lv_obj_set_size(title_row, lv_pct(100), LV_SIZE_CONTENT);
    lv_obj_set_flex_flow(title_row, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_align(title_row, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * title = lv_label_create(title_row);
    lv_label_set_text(title, "LAUNCH SEQUENCE");
    lv_obj_set_style_text_opa(title, LV_OPA_70, 0);
    ctx->armed_label = lv_label_create(title_row);

    uint32_t i;
    for(i = 0; i < CHECK_CNT; i++) {
        ctx->checks[i] = lv_checkbox_create(panel);
        lv_checkbox_set_text_static(ctx->checks[i], steps[i]);
        lv_obj_set_style_pad_ver(ctx->checks[i], 1, 0);
        if(i < 2) lv_obj_add_state(ctx->checks[i], LV_STATE_CHECKED);
        lv_obj_add_event_cb(ctx->checks[i], check_event_cb, LV_EVENT_VALUE_CHANGED, NULL);
    }

    check_event_cb(NULL);
}

static void fast_timer_cb(lv_timer_t * t)
{
    LV_UNUSED(t);

    int32_t drain = mode_drain[ctx->mode];
    if(drain == 0) return;

    ctx->reserve_cs -= drain;
    if(ctx->reserve_cs <= 0) ctx->reserve_cs = RESERVE_START_CS;

    char buf[16];
    int32_t cs = ctx->reserve_cs;
    lv_snprintf(buf, sizeof(buf), "%02" LV_PRId32 ":%02" LV_PRId32 ".%02" LV_PRId32,
                cs / 6000, (cs / 100) % 60, cs % 100);
    lv_sevenseg_set_text(ctx->countdown, buf);

    bool low = ctx->reserve_cs < RESERVE_LOW_CS;
    if(low == lv_obj_is_hidden(ctx->alarm_banner)) {
        lv_obj_set_hidden(ctx->alarm_banner, !low);
        lv_buttonmatrix_set_button_ctrl(ctx->status_btnm, low ? 2 : 0, LV_BUTTONMATRIX_CTRL_CHECKED);
    }

    lv_segbar_set_value(ctx->drain_bar, (ctx->reserve_cs * 100) / RESERVE_START_CS);
}

static void slow_timer_cb(lv_timer_t * t)
{
    LV_UNUSED(t);

    /*A scan line sweeps the grid and leaves contacts behind*/
    uint32_t row;
    for(row = 0; row < HEX_ROWS; row++) {
        uint32_t col;
        for(col = 0; col < HEX_COLS; col++) {
            if(lv_hexgrid_get_cell_state(ctx->hexgrid, col, row) == LV_HEXGRID_CELL_HIDDEN) continue;

            lv_hexgrid_cell_state_t state = LV_HEXGRID_CELL_OFF;
            if(col == ctx->scan_col) state = LV_HEXGRID_CELL_ON;
            else if(lv_rand(0, 100) < 4) state = LV_HEXGRID_CELL_WARNING;
            else if(lv_rand(0, 100) < 2) state = LV_HEXGRID_CELL_ALERT;
            else if(lv_hexgrid_get_cell_state(ctx->hexgrid, col, row) != LV_HEXGRID_CELL_ON &&
                    lv_rand(0, 100) < 85) {
                state = lv_hexgrid_get_cell_state(ctx->hexgrid, col, row);
            }
            lv_hexgrid_set_cell_state(ctx->hexgrid, col, row, state);
        }
    }
    ctx->scan_col = (ctx->scan_col + 1) % HEX_COLS;

    trace_push();

    uint32_t i;
    for(i = 0; i < METRIC_CNT; i++) {
        metric_t * m = &ctx->metrics[i];
        int32_t span = (m->max - m->min) / 50;
        m->value = LV_CLAMP(m->min, m->value + (int32_t)lv_rand(0, (uint32_t)span * 2) - span, m->max);
        metric_update(m);
    }
}

static void trace_push(void)
{
    /*Three channels drifting around the same phase*/
    ctx->phase++;
    int32_t base = lv_trigo_sin((int16_t)((ctx->phase * 12) % 360)) / (LV_TRIGO_SIN_MAX / 70);
    lv_chart_set_next_value(ctx->chart, ctx->ser[0], base + (int32_t)lv_rand(0, 10) - 5);
    lv_chart_set_next_value(ctx->chart, ctx->ser[1], base / 2 + (int32_t)lv_rand(0, 20) - 10);
    lv_chart_set_next_value(ctx->chart, ctx->ser[2], -base + (int32_t)lv_rand(0, 30) - 15);
}

static void metric_update(metric_t * m)
{
    int32_t v = m->value;
    const char * sign = v < 0 ? "-" : "";
    if(v < 0) v = -v;
    lv_label_set_text_fmt(m->value_label, "%s%" LV_PRId32 ".%" LV_PRId32 " %s", sign, v / 10, v % 10, m->unit);
    lv_segbar_set_value(m->segbar, m->value);
}

static void stripes_anim_cb(void * var, int32_t v)
{
    lv_stripes_set_offset(var, v);
}

static void blink_anim_cb(void * var, int32_t v)
{
    lv_obj_set_style_bg_opa(var, (lv_opa_t)v, 0);
}

static void mode_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    /*The selected button is the one just pressed, and it's checked as only one can be*/
    uint32_t mode = lv_buttonmatrix_get_selected_button(ctx->mode_btnm);
    if(mode >= sizeof(mode_drain) / sizeof(mode_drain[0])) return;
    ctx->mode = mode;

    /*Boost and limit draw more than the cell can give: switch to the external feed*/
    bool high = mode >= 3;
    lv_obj_set_state(ctx->source_ext, LV_STATE_DISABLED, !high);
    lv_obj_set_state(ctx->source_ext, LV_STATE_CHECKED, high);
}

static void check_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    uint32_t armed = 0;
    uint32_t i;
    for(i = 0; i < CHECK_CNT; i++) {
        if(lv_obj_has_state(ctx->checks[i], LV_STATE_CHECKED)) armed++;
    }

    lv_label_set_text_fmt(ctx->armed_label, "ARMED %" LV_PRIu32 " / %d", armed, CHECK_CNT);
    lv_obj_set_style_text_color(ctx->armed_label, armed == CHECK_CNT ? COLOR_OK : COLOR_PRIMARY, 0);
}

static void screen_delete_event_cb(lv_event_t * e)
{
    LV_UNUSED(e);
    if(ctx == NULL) return;

    lv_timer_delete(ctx->fast_timer);
    lv_timer_delete(ctx->slow_timer);
    lv_free(ctx);
    ctx = NULL;
}

#endif /*LV_USE_DEMO_TACTICAL*/
