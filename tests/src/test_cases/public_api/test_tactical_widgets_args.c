#if LV_BUILD_TEST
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

void test_sevenseg_rejects_invalid_arguments(void)
{
#if LV_USE_SEVENSEG
    lv_obj_t * seg = lv_sevenseg_create(active_screen);
    lv_sevenseg_set_text(seg, "42");
    lv_sevenseg_set_segment_width(seg, 6);
    lv_sevenseg_set_digit_width(seg, 30);

    lv_sevenseg_set_text(seg, NULL);
    lv_sevenseg_set_segment_width(seg, 0);
    lv_sevenseg_set_segment_width(seg, -3);
    lv_sevenseg_set_digit_width(seg, 0);

    TEST_ASSERT_EQUAL_STRING("42", lv_sevenseg_get_text(seg));
    TEST_ASSERT_EQUAL_INT32(6, lv_sevenseg_get_segment_width(seg));
    TEST_ASSERT_EQUAL_INT32(30, lv_sevenseg_get_digit_width(seg));
#endif
}

void test_stripes_rejects_invalid_arguments(void)
{
#if LV_USE_STRIPES
    lv_obj_t * stripes = lv_stripes_create(active_screen);
    lv_stripes_set_stripe_width(stripes, 10);
    lv_stripes_set_gap(stripes, 4);

    lv_stripes_set_stripe_width(stripes, 0);
    lv_stripes_set_gap(stripes, -1);
    lv_stripes_set_direction(stripes, (lv_stripes_dir_t)7);

    TEST_ASSERT_EQUAL_INT32(10, lv_stripes_get_stripe_width(stripes));
    TEST_ASSERT_EQUAL_INT32(4, lv_stripes_get_gap(stripes));
    TEST_ASSERT_EQUAL(LV_STRIPES_DIR_RIGHT, lv_stripes_get_direction(stripes));
#endif
}

void test_hexgrid_rejects_invalid_arguments(void)
{
#if LV_USE_HEXGRID
    lv_obj_t * grid = lv_hexgrid_create(active_screen);
    lv_hexgrid_set_grid_size(grid, 3, 2);

    lv_hexgrid_set_grid_size(grid, UINT16_MAX + 1, 2);
    TEST_ASSERT_EQUAL_UINT32(3, lv_hexgrid_get_col_count(grid));

    /*Out of range cells are ignored and read as off*/
    lv_hexgrid_set_cell_state(grid, 3, 0, LV_HEXGRID_CELL_ON);
    lv_hexgrid_set_cell_state(grid, 0, 2, LV_HEXGRID_CELL_ON);
    TEST_ASSERT_EQUAL(LV_HEXGRID_CELL_OFF, lv_hexgrid_get_cell_state(grid, 3, 0));

    lv_hexgrid_set_cell_state(grid, 0, 0, (lv_hexgrid_cell_state_t)9);
    lv_hexgrid_set_all_cells_state(grid, (lv_hexgrid_cell_state_t)9);
    TEST_ASSERT_EQUAL(LV_HEXGRID_CELL_OFF, lv_hexgrid_get_cell_state(grid, 0, 0));
#endif
}

void test_segbar_rejects_invalid_arguments(void)
{
#if LV_USE_SEGBAR
    lv_obj_t * bar = lv_segbar_create(active_screen);
    lv_segbar_set_range(bar, 10, 20);
    lv_segbar_set_segment_count(bar, 5);

    lv_segbar_set_range(bar, 20, 20);
    lv_segbar_set_range(bar, 30, 0);
    lv_segbar_set_segment_count(bar, 0);

    TEST_ASSERT_EQUAL_INT32(10, lv_segbar_get_min_value(bar));
    TEST_ASSERT_EQUAL_INT32(20, lv_segbar_get_max_value(bar));
    TEST_ASSERT_EQUAL_UINT32(5, lv_segbar_get_segment_count(bar));
#endif
}

void test_theme_tactical_rejects_invalid_arguments(void)
{
#if LV_USE_THEME_TACTICAL
    TEST_ASSERT_NULL(lv_theme_tactical_init(NULL, lv_color_white(), lv_color_black(), LV_FONT_DEFAULT));
    TEST_ASSERT_NULL(lv_theme_tactical_init(lv_display_get_default(), lv_color_white(), lv_color_black(), NULL));
#endif
}

#endif
