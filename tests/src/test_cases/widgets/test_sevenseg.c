#if LV_BUILD_TEST
#include "../lvgl.h"
#include "../../lvgl_private.h"

#include "unity/unity.h"

static lv_obj_t * active_screen = NULL;

void setUp(void)
{
    active_screen = lv_screen_active();
}

void tearDown(void)
{
    lv_obj_clean(active_screen);
}

void test_sevenseg_render(void)
{
    lv_obj_set_flex_flow(active_screen, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_flex_align(active_screen, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);

    lv_obj_t * seg = lv_sevenseg_create(active_screen);
    lv_sevenseg_set_text(seg, "0123456789");
    lv_obj_set_style_bg_color(seg, lv_palette_main(LV_PALETTE_RED), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(seg, LV_OPA_COVER, LV_PART_INDICATOR);

    seg = lv_sevenseg_create(active_screen);
    lv_obj_set_height(seg, 120);
    lv_sevenseg_set_digit_width(seg, 64);
    lv_sevenseg_set_segment_width(seg, 12);
    lv_obj_set_style_pad_column(seg, 8, 0);
    lv_sevenseg_set_text(seg, "-12:3A.b");
    lv_obj_set_style_bg_color(seg, lv_palette_main(LV_PALETTE_ORANGE), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(seg, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(seg, lv_palette_main(LV_PALETTE_ORANGE), LV_PART_ITEMS);
    lv_obj_set_style_bg_opa(seg, LV_OPA_20, LV_PART_ITEMS);

    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/sevenseg_1.png");
}

void test_sevenseg_text(void)
{
    lv_obj_t * seg = lv_sevenseg_create(active_screen);
    TEST_ASSERT_EQUAL_STRING("0", lv_sevenseg_get_text(seg));

    lv_sevenseg_set_text(seg, "12:34");
    TEST_ASSERT_EQUAL_STRING("12:34", lv_sevenseg_get_text(seg));

    /*The text is copied*/
    char buf[8] = "88";
    lv_sevenseg_set_text(seg, buf);
    buf[0] = '1';
    TEST_ASSERT_EQUAL_STRING("88", lv_sevenseg_get_text(seg));
}

void test_sevenseg_content_width(void)
{
    lv_obj_t * seg = lv_sevenseg_create(active_screen);
    lv_obj_set_style_pad_all(seg, 0, 0);
    lv_obj_set_style_border_width(seg, 0, 0);
    lv_obj_set_style_pad_column(seg, 4, 0);
    lv_sevenseg_set_digit_width(seg, 20);
    lv_sevenseg_set_segment_width(seg, 5);

    /*Two digits, a colon and two more digits: 4 * 20 + 2 * 5 + 4 gaps * 4*/
    lv_sevenseg_set_text(seg, "12:34");
    lv_obj_update_layout(seg);
    TEST_ASSERT_EQUAL_INT32(4 * 20 + 2 * 5 + 4 * 4, lv_obj_get_width(seg));

    /*A dot is narrow too*/
    lv_sevenseg_set_text(seg, "1.5");
    lv_obj_update_layout(seg);
    TEST_ASSERT_EQUAL_INT32(2 * 20 + 2 * 5 + 2 * 4, lv_obj_get_width(seg));

    TEST_ASSERT_EQUAL_INT32(20, lv_sevenseg_get_digit_width(seg));
    TEST_ASSERT_EQUAL_INT32(5, lv_sevenseg_get_segment_width(seg));
}

#endif
