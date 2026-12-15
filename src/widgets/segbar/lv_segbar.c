/**
 * @file lv_segbar.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "lv_segbar_private.h"

#if LV_USE_SEGBAR

#include "../../core/lv_obj_private.h"
#include "../../core/lv_obj_class_private.h"
#include "../../misc/lv_area_private.h"
#include "../../draw/lv_draw_private.h"

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS (&lv_segbar_class)

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_segbar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_segbar_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void draw_main(lv_event_t * e);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t lv_segbar_class  = {
    .base_class = &lv_obj_class,
    .constructor_cb = lv_segbar_constructor,
    .event_cb = lv_segbar_event,
    .width_def = LV_DPI_DEF * 2,
    .height_def = LV_DPI_DEF / 8,
    .instance_size = sizeof(lv_segbar_t),
    .name = "lv_segbar",
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_segbar_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}

/*=====================
 * Setter functions
 *====================*/

void lv_segbar_set_value(lv_obj_t * obj, int32_t value)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);

    lv_segbar_t * segbar = (lv_segbar_t *)obj;
    value = LV_CLAMP(segbar->min_value, value, segbar->max_value);
    if(segbar->value == value) return;

    uint32_t lit_ori = lv_segbar_get_lit_count(obj);
    segbar->value = value;
    if(lv_segbar_get_lit_count(obj) != lit_ori) lv_obj_invalidate(obj);
}

void lv_segbar_set_range(lv_obj_t * obj, int32_t min, int32_t max)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(min < max, return);

    lv_segbar_t * segbar = (lv_segbar_t *)obj;
    segbar->min_value = min;
    segbar->max_value = max;
    segbar->value = LV_CLAMP(min, segbar->value, max);
    lv_obj_invalidate(obj);
}

void lv_segbar_set_segment_count(lv_obj_t * obj, uint32_t cnt)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(cnt > 0, return);

    lv_segbar_t * segbar = (lv_segbar_t *)obj;
    if(segbar->seg_cnt == cnt) return;

    segbar->seg_cnt = cnt;
    lv_obj_invalidate(obj);
}

/*=====================
 * Getter functions
 *====================*/

int32_t lv_segbar_get_value(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_segbar_t *)obj)->value;
}

int32_t lv_segbar_get_min_value(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_segbar_t *)obj)->min_value;
}

int32_t lv_segbar_get_max_value(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_segbar_t *)obj)->max_value;
}

uint32_t lv_segbar_get_segment_count(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_segbar_t *)obj)->seg_cnt;
}

uint32_t lv_segbar_get_lit_count(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    const lv_segbar_t * segbar = (const lv_segbar_t *)obj;
    int64_t range = (int64_t)segbar->max_value - segbar->min_value;
    int64_t lit = (((int64_t)segbar->value - segbar->min_value) * segbar->seg_cnt + range / 2) / range;
    return (uint32_t)lit;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_segbar_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_segbar_t * segbar = (lv_segbar_t *)obj;
    segbar->min_value = 0;
    segbar->max_value = 100;
    segbar->value = 0;
    segbar->seg_cnt = 10;

    lv_obj_set_clickable(obj, false);
    lv_obj_set_scrollable(obj, false);
}

static void lv_segbar_event(const lv_obj_class_t * class_p, lv_event_t * e)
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
    lv_segbar_t * segbar = (lv_segbar_t *)obj;
    lv_layer_t * layer = lv_event_get_layer(e);

    lv_area_t content;
    lv_obj_get_content_coords(obj, &content);
    int32_t w = lv_area_get_width(&content);
    int32_t h = lv_area_get_height(&content);
    bool hor = w >= h;
    int32_t len = hor ? w : h;
    int32_t gap = hor ? lv_obj_get_style_pad_column(obj, LV_PART_MAIN) : lv_obj_get_style_pad_row(obj, LV_PART_MAIN);
    int32_t cnt = (int32_t)segbar->seg_cnt;

    /*The segments' total length is distributed with integer math so the last segment ends exactly at the edge*/
    int32_t seg_total = len - (cnt - 1) * gap;
    if(seg_total < cnt) return;

    lv_draw_rect_dsc_t on_dsc;
    lv_draw_rect_dsc_init(&on_dsc);
    on_dsc.base.layer = layer;
    lv_obj_init_draw_rect_dsc(obj, LV_PART_INDICATOR, &on_dsc);

    lv_draw_rect_dsc_t off_dsc;
    lv_draw_rect_dsc_init(&off_dsc);
    off_dsc.base.layer = layer;
    lv_obj_init_draw_rect_dsc(obj, LV_PART_ITEMS, &off_dsc);

    int32_t lit = (int32_t)lv_segbar_get_lit_count(obj);
    int32_t i;
    for(i = 0; i < cnt; i++) {
        int32_t start = (seg_total * i) / cnt + i * gap;
        int32_t end = (seg_total * (i + 1)) / cnt + i * gap - 1;

        lv_area_t seg;
        if(hor) {
            lv_area_set(&seg, content.x1 + start, content.y1, content.x1 + end, content.y2);
        }
        else {
            lv_area_set(&seg, content.x1, content.y2 - end, content.x2, content.y2 - start);
        }
        if(!lv_area_is_on(&seg, &layer->_clip_area)) continue;

        lv_draw_rect_dsc_t * dsc = i < lit ? &on_dsc : &off_dsc;
        dsc->base.id1 = (uint32_t)i;
        lv_draw_rect(layer, dsc, &seg);
    }
}

#endif /*LV_USE_SEGBAR*/
