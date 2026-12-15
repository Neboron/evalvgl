/**
 * @file lv_sevenseg.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "lv_sevenseg_private.h"

#if LV_USE_SEVENSEG

#include "../../core/lv_obj_private.h"
#include "../../core/lv_obj_class_private.h"
#include "../../misc/lv_area_private.h"
#include "../../draw/lv_draw_private.h"

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS (&lv_sevenseg_class)

#define SEG_A   0x01
#define SEG_B   0x02
#define SEG_C   0x04
#define SEG_D   0x08
#define SEG_E   0x10
#define SEG_F   0x20
#define SEG_G   0x40
#define SEG_ALL 0x7F

/**********************
 *      TYPEDEFS
 **********************/

typedef enum {
    CELL_DIGIT,
    CELL_COLON,
    CELL_DOT,
} cell_type_t;

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_sevenseg_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_sevenseg_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_sevenseg_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void draw_main(lv_event_t * e);
static uint8_t get_segments(char c);
static cell_type_t get_cell_type(char c);
static int32_t get_cell_width(const lv_sevenseg_t * sevenseg, cell_type_t type);
static void draw_digit(lv_layer_t * layer, const lv_area_t * area, uint8_t mask, int32_t t,
                       lv_draw_rect_dsc_t * rect_dsc, lv_draw_triangle_dsc_t * tri_dsc);
static void draw_segment(lv_layer_t * layer, bool hor, int32_t start, int32_t end, int32_t center, int32_t t,
                         lv_draw_rect_dsc_t * rect_dsc, lv_draw_triangle_dsc_t * tri_dsc);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t lv_sevenseg_class  = {
    .base_class = &lv_obj_class,
    .constructor_cb = lv_sevenseg_constructor,
    .destructor_cb = lv_sevenseg_destructor,
    .event_cb = lv_sevenseg_event,
    .width_def = LV_SIZE_CONTENT,
    .height_def = LV_DPI_DEF / 2,
    .instance_size = sizeof(lv_sevenseg_t),
    .name = "lv_sevenseg",
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_sevenseg_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}

/*=====================
 * Setter functions
 *====================*/

void lv_sevenseg_set_text(lv_obj_t * obj, const char * text)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(text != NULL, return);

    lv_sevenseg_t * sevenseg = (lv_sevenseg_t *)obj;
    if(sevenseg->text && lv_streq(sevenseg->text, text)) return;

    char * new_text = lv_strdup(text);
    LV_ASSERT_MALLOC(new_text);
    if(new_text == NULL) return;

    lv_free(sevenseg->text);
    sevenseg->text = new_text;

    lv_obj_refresh_self_size(obj);
    lv_obj_invalidate(obj);
}

void lv_sevenseg_set_segment_width(lv_obj_t * obj, int32_t width)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(width > 0, return);

    lv_sevenseg_t * sevenseg = (lv_sevenseg_t *)obj;
    if(sevenseg->seg_width == width) return;

    sevenseg->seg_width = width;
    lv_obj_refresh_self_size(obj);
    lv_obj_invalidate(obj);
}

void lv_sevenseg_set_digit_width(lv_obj_t * obj, int32_t width)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(width > 0, return);

    lv_sevenseg_t * sevenseg = (lv_sevenseg_t *)obj;
    if(sevenseg->digit_width == width) return;

    sevenseg->digit_width = width;
    lv_obj_refresh_self_size(obj);
    lv_obj_invalidate(obj);
}

/*=====================
 * Getter functions
 *====================*/

const char * lv_sevenseg_get_text(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return NULL);

    return ((const lv_sevenseg_t *)obj)->text;
}

int32_t lv_sevenseg_get_segment_width(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_sevenseg_t *)obj)->seg_width;
}

int32_t lv_sevenseg_get_digit_width(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_sevenseg_t *)obj)->digit_width;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_sevenseg_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_sevenseg_t * sevenseg = (lv_sevenseg_t *)obj;
    sevenseg->text = lv_strdup("0");
    LV_ASSERT_MALLOC(sevenseg->text);
    sevenseg->seg_width = LV_DPI_DEF / 20;
    sevenseg->digit_width = LV_DPI_DEF / 4;

    lv_obj_set_clickable(obj, false);
    lv_obj_set_scrollable(obj, false);
}

static void lv_sevenseg_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_sevenseg_t * sevenseg = (lv_sevenseg_t *)obj;
    lv_free(sevenseg->text);
    sevenseg->text = NULL;
}

static void lv_sevenseg_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res = lv_obj_event_base(MY_CLASS, e);
    if(res != LV_RESULT_OK) return;

    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t * obj = lv_event_get_current_target(e);

    if(code == LV_EVENT_DRAW_MAIN) {
        draw_main(e);
    }
    else if(code == LV_EVENT_GET_SELF_SIZE) {
        lv_sevenseg_t * sevenseg = (lv_sevenseg_t *)obj;
        lv_point_t * p = lv_event_get_param(e);
        if(sevenseg->text == NULL) return;

        int32_t gap = lv_obj_get_style_pad_column(obj, LV_PART_MAIN);
        int32_t w = 0;
        const char * c;
        for(c = sevenseg->text; *c != '\0'; c++) {
            if(c != sevenseg->text) w += gap;
            w += get_cell_width(sevenseg, get_cell_type(*c));
        }
        p->x = LV_MAX(p->x, w);
    }
    else if(code == LV_EVENT_STYLE_CHANGED) {
        lv_obj_refresh_self_size(obj);
    }
}

static void draw_main(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_current_target(e);
    lv_sevenseg_t * sevenseg = (lv_sevenseg_t *)obj;
    lv_layer_t * layer = lv_event_get_layer(e);
    if(sevenseg->text == NULL) return;

    lv_area_t content;
    lv_obj_get_content_coords(obj, &content);
    int32_t h = lv_area_get_height(&content);
    int32_t t = LV_MIN(sevenseg->seg_width, h / 5);
    if(t <= 0) return;

    /*The ON segments use the indicator part, the OFF segments the items part.
     *Read the styles once here so that drawing a digit doesn't touch the style system.*/
    lv_draw_rect_dsc_t on_rect_dsc;
    lv_draw_rect_dsc_init(&on_rect_dsc);
    on_rect_dsc.base.layer = layer;
    lv_obj_init_draw_rect_dsc(obj, LV_PART_INDICATOR, &on_rect_dsc);

    lv_draw_rect_dsc_t off_rect_dsc;
    lv_draw_rect_dsc_init(&off_rect_dsc);
    off_rect_dsc.base.layer = layer;
    lv_obj_init_draw_rect_dsc(obj, LV_PART_ITEMS, &off_rect_dsc);

    bool draw_on = on_rect_dsc.bg_opa > LV_OPA_MIN;
    bool draw_off = off_rect_dsc.bg_opa > LV_OPA_MIN;
    if(!draw_on && !draw_off) return;

    lv_draw_triangle_dsc_t on_tri_dsc;
    lv_draw_triangle_dsc_init(&on_tri_dsc);
    on_tri_dsc.base.layer = layer;
    on_tri_dsc.color = on_rect_dsc.bg_color;
    on_tri_dsc.opa = on_rect_dsc.bg_opa;

    lv_draw_triangle_dsc_t off_tri_dsc;
    lv_draw_triangle_dsc_init(&off_tri_dsc);
    off_tri_dsc.base.layer = layer;
    off_tri_dsc.color = off_rect_dsc.bg_color;
    off_tri_dsc.opa = off_rect_dsc.bg_opa;

    int32_t gap = lv_obj_get_style_pad_column(obj, LV_PART_MAIN);
    lv_area_t cell = content;
    uint32_t i = 0;
    const char * c;
    for(c = sevenseg->text; *c != '\0'; c++, i++) {
        cell_type_t type = get_cell_type(*c);
        cell.x2 = cell.x1 + get_cell_width(sevenseg, type) - 1;

        if(cell.x1 > layer->_clip_area.x2) break;

        if(cell.x2 >= layer->_clip_area.x1) {
            on_rect_dsc.base.id1 = i;
            off_rect_dsc.base.id1 = i;
            if(type == CELL_DIGIT) {
                /*Keep a little space on the sides so that the digits don't touch even without `pad_column`*/
                lv_area_t digit = cell;
                digit.x1 += t / 2;
                digit.x2 -= t / 2;
                uint8_t on = get_segments(*c);
                if(draw_off && on != SEG_ALL) draw_digit(layer, &digit, (uint8_t)(~on & SEG_ALL), t, &off_rect_dsc, &off_tri_dsc);
                if(draw_on && on) draw_digit(layer, &digit, on, t, &on_rect_dsc, &on_tri_dsc);
            }
            else if(draw_on) {
                /*Colons and dots are always on as they don't carry information on their own*/
                lv_area_t dot;
                dot.x1 = cell.x1 + (lv_area_get_width(&cell) - t) / 2;
                dot.x2 = dot.x1 + t - 1;
                if(type == CELL_DOT) {
                    dot.y2 = cell.y2;
                    dot.y1 = dot.y2 - t + 1;
                    lv_draw_rect(layer, &on_rect_dsc, &dot);
                }
                else {
                    dot.y1 = cell.y1 + h / 3 - t / 2;
                    dot.y2 = dot.y1 + t - 1;
                    lv_draw_rect(layer, &on_rect_dsc, &dot);
                    dot.y1 = cell.y1 + (2 * h) / 3 - t / 2;
                    dot.y2 = dot.y1 + t - 1;
                    lv_draw_rect(layer, &on_rect_dsc, &dot);
                }
            }
        }

        cell.x1 = cell.x2 + 1 + gap;
    }
}

static void draw_digit(lv_layer_t * layer, const lv_area_t * area, uint8_t mask, int32_t t,
                       lv_draw_rect_dsc_t * rect_dsc, lv_draw_triangle_dsc_t * tri_dsc)
{
    /*Center lines of the segments*/
    int32_t half = t / 2;
    int32_t xl = area->x1 + half;
    int32_t xr = area->x2 - half;
    int32_t yt = area->y1 + half;
    int32_t ym = area->y1 + lv_area_get_height(area) / 2;
    int32_t yb = area->y2 - half;

    if(mask & SEG_A) draw_segment(layer, true, xl, xr, yt, t, rect_dsc, tri_dsc);
    if(mask & SEG_B) draw_segment(layer, false, yt, ym, xr, t, rect_dsc, tri_dsc);
    if(mask & SEG_C) draw_segment(layer, false, ym, yb, xr, t, rect_dsc, tri_dsc);
    if(mask & SEG_D) draw_segment(layer, true, xl, xr, yb, t, rect_dsc, tri_dsc);
    if(mask & SEG_E) draw_segment(layer, false, ym, yb, xl, t, rect_dsc, tri_dsc);
    if(mask & SEG_F) draw_segment(layer, false, yt, ym, xl, t, rect_dsc, tri_dsc);
    if(mask & SEG_G) draw_segment(layer, true, xl, xr, ym, t, rect_dsc, tri_dsc);
}

/**
 * Draw a segment as a rectangle with a pointed tip on both ends.
 * @param hor       true: the segment is horizontal
 * @param start     start of the segment's center line (x for horizontal, y for vertical)
 * @param end       end of the segment's center line
 * @param center    position of the center line (y for horizontal, x for vertical)
 */
static void draw_segment(lv_layer_t * layer, bool hor, int32_t start, int32_t end, int32_t center, int32_t t,
                         lv_draw_rect_dsc_t * rect_dsc, lv_draw_triangle_dsc_t * tri_dsc)
{
    int32_t half = t / 2;
    int32_t gap = LV_MAX(1, t / 5);
    int32_t s = start + gap;
    int32_t e = end - gap;
    int32_t body_s = s + half;
    int32_t body_e = e - half;
    int32_t side1 = center - half;
    int32_t side2 = side1 + t;

    if(body_e < body_s) return;

    lv_area_t body;
    if(hor) lv_area_set(&body, body_s, side1, body_e, side2 - 1);
    else lv_area_set(&body, side1, body_s, side2 - 1, body_e);
    lv_draw_rect(layer, rect_dsc, &body);

    if(half == 0) return;

    /*The tips overlap the body by one pixel to avoid an anti-aliased seam*/
    tri_dsc->base.id1 = rect_dsc->base.id1;
    if(hor) {
        tri_dsc->p[0].x = s;
        tri_dsc->p[0].y = center;
        tri_dsc->p[1].x = body_s + 1;
        tri_dsc->p[1].y = side1;
        tri_dsc->p[2].x = body_s + 1;
        tri_dsc->p[2].y = side2;
        lv_draw_triangle(layer, tri_dsc);

        tri_dsc->p[0].x = e + 1;
        tri_dsc->p[1].x = body_e;
        tri_dsc->p[2].x = body_e;
        lv_draw_triangle(layer, tri_dsc);
    }
    else {
        tri_dsc->p[0].x = center;
        tri_dsc->p[0].y = s;
        tri_dsc->p[1].x = side1;
        tri_dsc->p[1].y = body_s + 1;
        tri_dsc->p[2].x = side2;
        tri_dsc->p[2].y = body_s + 1;
        lv_draw_triangle(layer, tri_dsc);

        tri_dsc->p[0].y = e + 1;
        tri_dsc->p[1].y = body_e;
        tri_dsc->p[2].y = body_e;
        lv_draw_triangle(layer, tri_dsc);
    }
}

static cell_type_t get_cell_type(char c)
{
    if(c == ':') return CELL_COLON;
    if(c == '.') return CELL_DOT;
    return CELL_DIGIT;
}

static int32_t get_cell_width(const lv_sevenseg_t * sevenseg, cell_type_t type)
{
    if(type == CELL_DIGIT) return sevenseg->digit_width;
    return sevenseg->seg_width * 2;
}

static uint8_t get_segments(char c)
{
    static const uint8_t digits[10] = {
        SEG_A | SEG_B | SEG_C | SEG_D | SEG_E | SEG_F,          /*0*/
        SEG_B | SEG_C,                                          /*1*/
        SEG_A | SEG_B | SEG_D | SEG_E | SEG_G,                  /*2*/
        SEG_A | SEG_B | SEG_C | SEG_D | SEG_G,                  /*3*/
        SEG_B | SEG_C | SEG_F | SEG_G,                          /*4*/
        SEG_A | SEG_C | SEG_D | SEG_F | SEG_G,                  /*5*/
        SEG_A | SEG_C | SEG_D | SEG_E | SEG_F | SEG_G,          /*6*/
        SEG_A | SEG_B | SEG_C,                                  /*7*/
        SEG_ALL,                                                /*8*/
        SEG_A | SEG_B | SEG_C | SEG_D | SEG_F | SEG_G,          /*9*/
    };

    if(c >= '0' && c <= '9') return digits[c - '0'];

    switch(c) {
        case 'A':
        case 'a':
            return SEG_A | SEG_B | SEG_C | SEG_E | SEG_F | SEG_G;
        case 'B':
        case 'b':
            return SEG_C | SEG_D | SEG_E | SEG_F | SEG_G;
        case 'C':
            return SEG_A | SEG_D | SEG_E | SEG_F;
        case 'c':
            return SEG_D | SEG_E | SEG_G;
        case 'D':
        case 'd':
            return SEG_B | SEG_C | SEG_D | SEG_E | SEG_G;
        case 'E':
        case 'e':
            return SEG_A | SEG_D | SEG_E | SEG_F | SEG_G;
        case 'F':
        case 'f':
            return SEG_A | SEG_E | SEG_F | SEG_G;
        case 'H':
            return SEG_B | SEG_C | SEG_E | SEG_F | SEG_G;
        case 'L':
            return SEG_D | SEG_E | SEG_F;
        case 'P':
            return SEG_A | SEG_B | SEG_E | SEG_F | SEG_G;
        case 'U':
            return SEG_B | SEG_C | SEG_D | SEG_E | SEG_F;
        case 'n':
            return SEG_C | SEG_E | SEG_G;
        case 'o':
            return SEG_C | SEG_D | SEG_E | SEG_G;
        case 'r':
            return SEG_E | SEG_G;
        case 't':
            return SEG_D | SEG_E | SEG_F | SEG_G;
        case '-':
            return SEG_G;
        case '_':
            return SEG_D;
        default:
            return 0;
    }
}

#endif /*LV_USE_SEVENSEG*/
