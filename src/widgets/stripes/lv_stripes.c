/**
 * @file lv_stripes.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "lv_stripes_private.h"

#if LV_USE_STRIPES

#include "../../core/lv_obj_private.h"
#include "../../core/lv_obj_class_private.h"
#include "../../misc/lv_area_private.h"
#include "../../draw/lv_draw_private.h"

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS (&lv_stripes_class)

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_stripes_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_stripes_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void draw_main(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t lv_stripes_class  = {
    .base_class = &lv_obj_class,
    .constructor_cb = lv_stripes_constructor,
    .event_cb = lv_stripes_event,
    .width_def = LV_DPI_DEF,
    .height_def = LV_DPI_DEF / 4,
    .instance_size = sizeof(lv_stripes_t),
    .name = "lv_stripes",
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_stripes_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}

/*=====================
 * Setter functions
 *====================*/

void lv_stripes_set_stripe_width(lv_obj_t * obj, int32_t width)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(width > 0, return);

    lv_stripes_t * stripes = (lv_stripes_t *)obj;
    if(stripes->stripe_width == width) return;

    stripes->stripe_width = width;
    lv_obj_invalidate(obj);
}

void lv_stripes_set_gap(lv_obj_t * obj, int32_t gap)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(gap >= 0, return);

    lv_stripes_t * stripes = (lv_stripes_t *)obj;
    if(stripes->gap == gap) return;

    stripes->gap = gap;
    lv_obj_invalidate(obj);
}

void lv_stripes_set_direction(lv_obj_t * obj, lv_stripes_dir_t dir)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(dir == LV_STRIPES_DIR_RIGHT || dir == LV_STRIPES_DIR_LEFT, return);

    lv_stripes_t * stripes = (lv_stripes_t *)obj;
    if(stripes->dir == dir) return;

    stripes->dir = dir;
    lv_obj_invalidate(obj);
}

void lv_stripes_set_offset(lv_obj_t * obj, int32_t offset)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);

    lv_stripes_t * stripes = (lv_stripes_t *)obj;
    if(stripes->offset == offset) return;

    stripes->offset = offset;
    lv_obj_invalidate(obj);
}

/*=====================
 * Getter functions
 *====================*/

int32_t lv_stripes_get_stripe_width(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_stripes_t *)obj)->stripe_width;
}

int32_t lv_stripes_get_gap(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_stripes_t *)obj)->gap;
}

lv_stripes_dir_t lv_stripes_get_direction(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return LV_STRIPES_DIR_RIGHT);

    return ((const lv_stripes_t *)obj)->dir;
}

int32_t lv_stripes_get_offset(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_stripes_t *)obj)->offset;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_stripes_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_stripes_t * stripes = (lv_stripes_t *)obj;
    stripes->stripe_width = LV_DPI_DEF / 8;
    stripes->gap = LV_DPI_DEF / 8;
    stripes->offset = 0;
    stripes->dir = LV_STRIPES_DIR_RIGHT;

    lv_obj_set_clickable(obj, false);
    lv_obj_set_scrollable(obj, false);
}

static void lv_stripes_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res = lv_obj_event_base(MY_CLASS, e);
    if(res != LV_RESULT_OK) return;

    if(lv_event_get_code(e) == LV_EVENT_DRAW_MAIN) {
        draw_main(e);
    }
}

static void draw_main(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_current_target(e);
    lv_stripes_t * stripes = (lv_stripes_t *)obj;
    lv_layer_t * layer = lv_event_get_layer(e);

    lv_area_t content;
    lv_obj_get_content_coords(obj, &content);

    lv_area_t clip_area;
    if(!lv_area_intersect(&clip_area, &content, &layer->_clip_area)) return;

    /*Use the indicator's background as the stripes' color, the same way bars and sliders do*/
    lv_draw_line_dsc_t line_dsc;
    lv_draw_line_dsc_init(&line_dsc);
    line_dsc.base.layer = layer;
    line_dsc.color = lv_obj_get_style_bg_color(obj, LV_PART_INDICATOR);
    line_dsc.opa = LV_OPA_MIX2(lv_obj_get_style_bg_opa(obj, LV_PART_INDICATOR),
                               lv_obj_get_style_opa_recursive(obj, LV_PART_INDICATOR));
    if(line_dsc.opa <= LV_OPA_MIN) return;

    int32_t w = stripes->stripe_width;
    int32_t h = lv_area_get_height(&content);
    int32_t period = w + stripes->gap;

    /*A 45 degree stripe that is `w` wide horizontally is `w / sqrt(2)` thick*/
    line_dsc.width = (w * 181 + 128) >> 8;
    if(line_dsc.width < 1) line_dsc.width = 1;

    /*Extend the lines beyond the content area so that their flat ends are clipped away*/
    int32_t ext = w;

    /*`x` is where the stripe's center line crosses the bottom (RIGHT) or the top (LEFT) edge.
     *Start with the first stripe whose top or bottom end is still visible.*/
    int32_t ofs = stripes->offset % period;
    if(ofs > 0) ofs -= period;
    int32_t x = content.x1 + ofs + w / 2;
    x -= ((h + w) / period + 1) * period;

    const lv_area_t clip_area_ori = layer->_clip_area;
    layer->_clip_area = clip_area;

    uint32_t i = 0;
    for(; x - w <= clip_area.x2; x += period, i++) {
        if(x + h + w < clip_area.x1) continue;

        line_dsc.base.id1 = i;
        if(stripes->dir == LV_STRIPES_DIR_RIGHT) {
            line_dsc.p1.x = x - ext;
            line_dsc.p1.y = content.y2 + 1 + ext;
            line_dsc.p2.x = x + h + ext;
            line_dsc.p2.y = content.y1 - ext;
        }
        else {
            line_dsc.p1.x = x - ext;
            line_dsc.p1.y = content.y1 - ext;
            line_dsc.p2.x = x + h + ext;
            line_dsc.p2.y = content.y2 + 1 + ext;
        }
        lv_draw_line(layer, &line_dsc);
    }

    layer->_clip_area = clip_area_ori;
}

#endif /*LV_USE_STRIPES*/
