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

static lv_obj_t * segbar_create(int32_t w, int32_t h, int32_t value)
{
    lv_obj_t * bar = lv_segbar_create(active_screen);
    lv_obj_set_size(bar, w, h);
    lv_obj_set_style_pad_column(bar, 3, 0);
    lv_obj_set_style_pad_row(bar, 3, 0);
    lv_obj_set_style_bg_color(bar, lv_palette_main(LV_PALETTE_GREEN), LV_PART_INDICATOR);
    lv_obj_set_style_bg_opa(bar, LV_OPA_COVER, LV_PART_INDICATOR);
    lv_obj_set_style_bg_color(bar, lv_palette_main(LV_PALETTE_GREY), LV_PART_ITEMS);
    lv_obj_set_style_bg_opa(bar, LV_OPA_30, LV_PART_ITEMS);
    lv_segbar_set_value(bar, value);
    return bar;
}

static void recolor_high_segments_cb(lv_event_t * e)
{
    lv_draw_dsc_t * base_dsc = lv_event_get_draw_dsc(e);
    if(base_dsc->part != LV_PART_INDICATOR || base_dsc->id1 < 7) return;

    lv_draw_fill_dsc_t * fill_dsc = lv_draw_dsc_get_fill_dsc(base_dsc);
    if(fill_dsc) fill_dsc->color = lv_palette_main(LV_PALETTE_RED);
}

void test_segbar_render(void)
{
    lv_obj_t * bar = segbar_create(400, 20, 0);
    lv_obj_align(bar, LV_ALIGN_TOP_MID, 0, 20);

    bar = segbar_create(400, 20, 55);
    lv_obj_align(bar, LV_ALIGN_TOP_MID, 0, 60);

    bar = segbar_create(400, 20, 100);
    lv_obj_align(bar, LV_ALIGN_TOP_MID, 0, 100);
    lv_obj_add_event_cb(bar, recolor_high_segments_cb, LV_EVENT_DRAW_DSC_BEGIN, NULL);
    lv_obj_set_send_draw_dsc_events(bar, true);

    bar = segbar_create(30, 200, 70);
    lv_obj_align(bar, LV_ALIGN_BOTTOM_MID, 0, -20);
    lv_segbar_set_segment_count(bar, 8);

    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/segbar_1.png");
}

void test_segbar_value(void)
{
    lv_obj_t * bar = lv_segbar_create(active_screen);
    TEST_ASSERT_EQUAL_INT32(0, lv_segbar_get_min_value(bar));
    TEST_ASSERT_EQUAL_INT32(100, lv_segbar_get_max_value(bar));
    TEST_ASSERT_EQUAL_UINT32(10, lv_segbar_get_segment_count(bar));

    lv_segbar_set_value(bar, 34);
    TEST_ASSERT_EQUAL_INT32(34, lv_segbar_get_value(bar));
    TEST_ASSERT_EQUAL_UINT32(3, lv_segbar_get_lit_count(bar));

    lv_segbar_set_value(bar, 35);
    TEST_ASSERT_EQUAL_UINT32(4, lv_segbar_get_lit_count(bar));

    lv_segbar_set_value(bar, 1000);
    TEST_ASSERT_EQUAL_INT32(100, lv_segbar_get_value(bar));
    TEST_ASSERT_EQUAL_UINT32(10, lv_segbar_get_lit_count(bar));

    lv_segbar_set_range(bar, -50, 50);
    TEST_ASSERT_EQUAL_INT32(50, lv_segbar_get_value(bar));
    lv_segbar_set_value(bar, -100);
    TEST_ASSERT_EQUAL_INT32(-50, lv_segbar_get_value(bar));
    TEST_ASSERT_EQUAL_UINT32(0, lv_segbar_get_lit_count(bar));

    lv_segbar_set_segment_count(bar, 4);
    lv_segbar_set_value(bar, 0);
    TEST_ASSERT_EQUAL_UINT32(2, lv_segbar_get_lit_count(bar));
}

#endif
