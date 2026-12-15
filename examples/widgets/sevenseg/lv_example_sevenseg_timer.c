/**
 * @file lv_example_sevenseg_timer.c
 */

#include "../../lv_examples.h"
#if LV_USE_SEVENSEG && LV_BUILD_EXAMPLES

static void timer_cb(lv_timer_t * timer)
{
    static int32_t remaining = 90 * 10;
    lv_obj_t * seg = lv_timer_get_user_data(timer);

    remaining--;
    if(remaining < 0) remaining = 90 * 10;

    char buf[16];
    lv_snprintf(buf, sizeof(buf), "%02" LV_PRId32 ":%02" LV_PRId32 ".%" LV_PRId32,
                remaining / 600, (remaining / 10) % 60, remaining % 10);
    lv_sevenseg_set_text(seg, buf);
}

/**
 * @title Seven-segment countdown
 * @brief A countdown timer with dimmed unlit segments.
 *
 * The lit segments use the indicator part and the unlit segments the items part,
 * so a faint items color gives the look of a real LED display.
 * A timer updates the text every 100 ms.
 */
void lv_example_sevenseg_timer(void)
{
    lv_obj_t * seg = lv_sevenseg_create(lv_screen_active());
    lv_obj_set_height(seg, 64);
    lv_sevenseg_set_digit_width(seg, 36);
    lv_sevenseg_set_segment_width(seg, 7);
    lv_obj_set_style_bg_color(seg, lv_palette_main(LV_PALETTE_RED), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(seg, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(seg, lv_palette_main(LV_PALETTE_RED), LV_PART_ITEMS);
    lv_obj_set_style_bg_opa(seg, LV_OPA_10, LV_PART_ITEMS);
    lv_sevenseg_set_text(seg, "01:30.0");
    lv_obj_center(seg);

    lv_timer_create(timer_cb, 100, seg);
}
#endif
