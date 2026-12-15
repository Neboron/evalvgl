/**
 * @file lv_example_stripes_hazard.c
 */

#include "../../lv_examples.h"
#if LV_USE_STRIPES && LV_BUILD_EXAMPLES

static void offset_anim_cb(void * var, int32_t v)
{
    lv_stripes_set_offset(var, v);
}

/**
 * @title Moving hazard stripes
 * @brief A black and yellow warning band whose stripes move.
 *
 * The main part's background is behind the stripes and the indicator part colors the stripes.
 * Animating the offset from 0 to the stripe width plus the gap makes a seamless loop.
 */
void lv_example_stripes_hazard(void)
{
    lv_obj_t * stripes = lv_stripes_create(lv_screen_active());
    lv_obj_set_size(stripes, 260, 40);
    lv_obj_center(stripes);
    lv_obj_set_style_bg_color(stripes, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(stripes, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(stripes, lv_palette_main(LV_PALETTE_YELLOW), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(stripes, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_stripes_set_stripe_width(stripes, 16);
    lv_stripes_set_gap(stripes, 16);

    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, stripes);
    lv_anim_set_exec_cb(&a, offset_anim_cb);
    lv_anim_set_values(&a, 0, 32);
    lv_anim_set_duration(&a, 1000);
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_start(&a);
}
#endif
