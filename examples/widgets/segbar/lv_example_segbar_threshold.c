/**
 * @file lv_example_segbar_threshold.c
 */

#include "../../lv_examples.h"
#if LV_USE_SEGBAR && LV_BUILD_EXAMPLES

/*Color the lit segments above 70% red. `id1` of the draw descriptor is the segment's index.*/
static void draw_dsc_cb(lv_event_t * e)
{
    lv_obj_t * bar = lv_event_get_target_obj(e);
    lv_draw_dsc_t * base_dsc = lv_event_get_draw_dsc(e);
    if(base_dsc->part != LV_PART_INDICATOR) return;

    uint32_t threshold = (lv_segbar_get_segment_count(bar) * 7) / 10;
    if(base_dsc->id1 < threshold) return;

    lv_draw_fill_dsc_t * fill_dsc = lv_draw_dsc_get_fill_dsc(base_dsc);
    if(fill_dsc) fill_dsc->color = lv_palette_main(LV_PALETTE_RED);
}

static void value_anim_cb(void * var, int32_t v)
{
    lv_segbar_set_value(var, v);
}

/**
 * @title Segmented level meter
 * @brief A level meter whose high segments turn red.
 *
 * Unlit segments use the items part and lit segments the indicator part.
 * A draw descriptor event recolors the segments above a threshold.
 */
void lv_example_segbar_threshold(void)
{
    lv_obj_t * bar = lv_segbar_create(lv_screen_active());
    lv_obj_set_size(bar, 240, 24);
    lv_obj_center(bar);
    lv_segbar_set_segment_count(bar, 20);
    lv_obj_set_style_pad_column(bar, 2, 0);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(bar, lv_palette_main(LV_PALETTE_GREEN), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(bar, lv_palette_lighten(LV_PALETTE_GREY, 3), LV_PART_ITEMS);

    lv_obj_add_event_cb(bar, draw_dsc_cb, LV_EVENT_DRAW_DSC_BEGIN, NULL);
    lv_obj_set_send_draw_dsc_events(bar, true);

    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, bar);
    lv_anim_set_exec_cb(&a, value_anim_cb);
    lv_anim_set_values(&a, 0, 100);
    lv_anim_set_duration(&a, 1500);
    lv_anim_set_reverse_duration(&a, 1500);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&a);
}
#endif
