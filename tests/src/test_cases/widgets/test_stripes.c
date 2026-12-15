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

static lv_obj_t * stripes_create(int32_t y, lv_stripes_dir_t dir, int32_t width, int32_t gap, int32_t offset)
{
    lv_obj_t * stripes = lv_stripes_create(active_screen);
    lv_obj_set_size(stripes, 400, 60);
    lv_obj_align(stripes, LV_ALIGN_TOP_MID, 0, y);
    lv_obj_set_style_bg_color(stripes, lv_color_black(), 0);
    lv_obj_set_style_bg_opa(stripes, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(stripes, lv_palette_main(LV_PALETTE_AMBER), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(stripes, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_stripes_set_direction(stripes, dir);
    lv_stripes_set_stripe_width(stripes, width);
    lv_stripes_set_gap(stripes, gap);
    lv_stripes_set_offset(stripes, offset);
    return stripes;
}

void test_stripes_render(void)
{
    stripes_create(20, LV_STRIPES_DIR_RIGHT, 20, 20, 0);
    stripes_create(100, LV_STRIPES_DIR_LEFT, 20, 20, 0);
    stripes_create(180, LV_STRIPES_DIR_RIGHT, 30, 10, 15);

    lv_obj_t * stripes = stripes_create(260, LV_STRIPES_DIR_LEFT, 8, 12, -5);
    lv_obj_set_style_pad_all(stripes, 6, 0);
    lv_obj_set_style_border_width(stripes, 2, 0);
    lv_obj_set_style_border_color(stripes, lv_palette_main(LV_PALETTE_AMBER), 0);

    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/stripes_1.png");
}

void test_stripes_offset_wraps(void)
{
    /*Shifting by a whole period gives the same image*/
    stripes_create(20, LV_STRIPES_DIR_RIGHT, 20, 20, 0);
    stripes_create(100, LV_STRIPES_DIR_RIGHT, 20, 20, 40);
    stripes_create(180, LV_STRIPES_DIR_RIGHT, 20, 20, -40);
    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/stripes_2.png");
}

void test_stripes_getters(void)
{
    lv_obj_t * stripes = lv_stripes_create(active_screen);
    lv_stripes_set_stripe_width(stripes, 7);
    lv_stripes_set_gap(stripes, 3);
    lv_stripes_set_direction(stripes, LV_STRIPES_DIR_LEFT);
    lv_stripes_set_offset(stripes, -12);

    TEST_ASSERT_EQUAL_INT32(7, lv_stripes_get_stripe_width(stripes));
    TEST_ASSERT_EQUAL_INT32(3, lv_stripes_get_gap(stripes));
    TEST_ASSERT_EQUAL(LV_STRIPES_DIR_LEFT, lv_stripes_get_direction(stripes));
    TEST_ASSERT_EQUAL_INT32(-12, lv_stripes_get_offset(stripes));
}

#endif
