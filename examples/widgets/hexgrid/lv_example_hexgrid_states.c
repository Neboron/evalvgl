/**
 * @file lv_example_hexgrid_states.c
 */

#include "../../lv_examples.h"
#if LV_USE_HEXGRID && LV_BUILD_EXAMPLES

/**
 * @title Hex grid cell states
 * @brief A field of hexagons with on, warning, alert, and hidden cells.
 *
 * Each cell state uses the items part in a widget state: on is `LV_STATE_CHECKED`,
 * warning is `LV_STATE_USER_1`, and alert is `LV_STATE_USER_2`.
 * Hidden cells are not drawn, which cuts the corners of the field.
 */
void lv_example_hexgrid_states(void)
{
    lv_obj_t * grid = lv_hexgrid_create(lv_screen_active());
    lv_obj_set_size(grid, 280, 180);
    lv_obj_center(grid);
    lv_obj_set_style_pad_column(grid, 3, 0);
    lv_obj_set_style_pad_row(grid, 3, 0);

    lv_obj_set_style_bg_opa(grid, LV_OPA_COVER, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(grid, lv_palette_lighten(LV_PALETTE_GREY, 2), LV_PART_ITEMS);
    lv_obj_set_style_bg_color(grid, lv_palette_main(LV_PALETTE_GREEN), LV_PART_ITEMS | LV_STATE_CHECKED);
    lv_obj_set_style_bg_color(grid, lv_palette_main(LV_PALETTE_AMBER), LV_PART_ITEMS | LV_STATE_USER_1);
    lv_obj_set_style_bg_color(grid, lv_palette_main(LV_PALETTE_RED), LV_PART_ITEMS | LV_STATE_USER_2);

    lv_hexgrid_set_grid_size(grid, 7, 5);
    lv_hexgrid_set_cell_state(grid, 0, 0, LV_HEXGRID_CELL_HIDDEN);
    lv_hexgrid_set_cell_state(grid, 6, 0, LV_HEXGRID_CELL_HIDDEN);
    lv_hexgrid_set_cell_state(grid, 0, 4, LV_HEXGRID_CELL_HIDDEN);
    lv_hexgrid_set_cell_state(grid, 6, 4, LV_HEXGRID_CELL_HIDDEN);

    lv_hexgrid_set_cell_state(grid, 2, 1, LV_HEXGRID_CELL_ON);
    lv_hexgrid_set_cell_state(grid, 3, 1, LV_HEXGRID_CELL_ON);
    lv_hexgrid_set_cell_state(grid, 3, 2, LV_HEXGRID_CELL_WARNING);
    lv_hexgrid_set_cell_state(grid, 4, 3, LV_HEXGRID_CELL_ALERT);
}
#endif
