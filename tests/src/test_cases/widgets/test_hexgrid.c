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

static lv_obj_t * hexgrid_create(void)
{
    lv_obj_t * grid = lv_hexgrid_create(active_screen);
    lv_obj_set_style_pad_column(grid, 4, 0);
    lv_obj_set_style_pad_row(grid, 4, 0);
    lv_obj_set_style_bg_color(grid, lv_palette_main(LV_PALETTE_GREY), LV_PART_ITEMS);
    lv_obj_set_style_bg_opa(grid, LV_OPA_COVER, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(grid, lv_palette_main(LV_PALETTE_GREEN), LV_PART_ITEMS | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(grid, lv_palette_main(LV_PALETTE_AMBER), LV_PART_ITEMS | LV_STATE_USER_1);
    lv_obj_set_style_bg_color(grid, lv_palette_main(LV_PALETTE_RED), LV_PART_ITEMS | LV_STATE_USER_2);
    return grid;
}

void test_hexgrid_render(void)
{
    lv_obj_t * grid = hexgrid_create();
    lv_obj_set_size(grid, 460, 300);
    lv_obj_center(grid);
    lv_hexgrid_set_grid_size(grid, 8, 5);

    lv_hexgrid_set_cell_state(grid, 0, 0, LV_HEXGRID_CELL_HIDDEN);
    lv_hexgrid_set_cell_state(grid, 7, 4, LV_HEXGRID_CELL_HIDDEN);
    lv_hexgrid_set_cell_state(grid, 1, 1, LV_HEXGRID_CELL_ON);
    lv_hexgrid_set_cell_state(grid, 2, 1, LV_HEXGRID_CELL_ON);
    lv_hexgrid_set_cell_state(grid, 3, 2, LV_HEXGRID_CELL_WARNING);
    lv_hexgrid_set_cell_state(grid, 4, 2, LV_HEXGRID_CELL_ALERT);
    lv_hexgrid_set_cell_state(grid, 6, 3, LV_HEXGRID_CELL_ALERT);

    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/hexgrid_1.png");
}

void test_hexgrid_single_row(void)
{
    lv_obj_t * grid = hexgrid_create();
    lv_obj_set_size(grid, 400, 100);
    lv_obj_center(grid);
    lv_hexgrid_set_grid_size(grid, 6, 1);
    lv_hexgrid_set_all_cells_state(grid, LV_HEXGRID_CELL_ON);

    TEST_ASSERT_EQUAL_SCREENSHOT("widgets/hexgrid_2.png");
}

void test_hexgrid_cells(void)
{
    lv_obj_t * grid = lv_hexgrid_create(active_screen);
    TEST_ASSERT_EQUAL_UINT32(0, lv_hexgrid_get_col_count(grid));
    TEST_ASSERT_EQUAL_UINT32(0, lv_hexgrid_get_row_count(grid));

    lv_hexgrid_set_grid_size(grid, 4, 3);
    TEST_ASSERT_EQUAL_UINT32(4, lv_hexgrid_get_col_count(grid));
    TEST_ASSERT_EQUAL_UINT32(3, lv_hexgrid_get_row_count(grid));
    TEST_ASSERT_EQUAL(LV_HEXGRID_CELL_OFF, lv_hexgrid_get_cell_state(grid, 3, 2));

    lv_hexgrid_set_cell_state(grid, 3, 2, LV_HEXGRID_CELL_ALERT);
    TEST_ASSERT_EQUAL(LV_HEXGRID_CELL_ALERT, lv_hexgrid_get_cell_state(grid, 3, 2));
    TEST_ASSERT_EQUAL(LV_HEXGRID_CELL_OFF, lv_hexgrid_get_cell_state(grid, 2, 2));

    lv_hexgrid_set_all_cells_state(grid, LV_HEXGRID_CELL_WARNING);
    TEST_ASSERT_EQUAL(LV_HEXGRID_CELL_WARNING, lv_hexgrid_get_cell_state(grid, 0, 0));
    TEST_ASSERT_EQUAL(LV_HEXGRID_CELL_WARNING, lv_hexgrid_get_cell_state(grid, 3, 2));

    /*Resizing the grid resets the cells*/
    lv_hexgrid_set_grid_size(grid, 2, 2);
    TEST_ASSERT_EQUAL(LV_HEXGRID_CELL_OFF, lv_hexgrid_get_cell_state(grid, 1, 1));

    lv_hexgrid_set_grid_size(grid, 0, 5);
    TEST_ASSERT_EQUAL_UINT32(0, lv_hexgrid_get_col_count(grid));
    TEST_ASSERT_EQUAL_UINT32(0, lv_hexgrid_get_row_count(grid));
}

#endif
