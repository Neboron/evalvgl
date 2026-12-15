/**
 * @file lv_hexgrid.h
 *
 */

#ifndef LV_HEXGRID_H
#define LV_HEXGRID_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "../core/lv_obj.h"

#if LV_USE_HEXGRID

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**
 * State of a cell. Each state is drawn with the `LV_PART_ITEMS` style of a widget state:
 * - `LV_HEXGRID_CELL_OFF`: `LV_STATE_DEFAULT`
 * - `LV_HEXGRID_CELL_ON`: `LV_STATE_CHECKED`
 * - `LV_HEXGRID_CELL_WARNING`: `LV_STATE_USER_1`
 * - `LV_HEXGRID_CELL_ALERT`: `LV_STATE_USER_2`
 * - `LV_HEXGRID_CELL_HIDDEN`: not drawn, use it to make fields of any shape
 */
typedef enum {
    LV_HEXGRID_CELL_OFF,
    LV_HEXGRID_CELL_ON,
    LV_HEXGRID_CELL_WARNING,
    LV_HEXGRID_CELL_ALERT,
    LV_HEXGRID_CELL_HIDDEN,
} lv_hexgrid_cell_state_t;

LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_hexgrid_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a hex grid. It shows a field of hexagon cells, each with its own state.
 * The cells are as large as possible while they fit the content area, and the grid is centered.
 * @param parent    pointer to a parent widget @nullable. When NULL, the widget
 *                  is created as a screen on the default display.
 * @return          pointer to the created hex grid
 */
lv_obj_t * lv_hexgrid_create(lv_obj_t * parent);

/**
 * Set the number of columns and rows. Every cell is set to `LV_HEXGRID_CELL_OFF`.
 * Odd rows are shifted right by half a cell.
 * @param obj       pointer to a hex grid
 * @param col_cnt   number of columns
 * @param row_cnt   number of rows
 */
void lv_hexgrid_set_grid_size(lv_obj_t * obj, uint32_t col_cnt, uint32_t row_cnt);

/**
 * Set the state of a cell
 * @param obj       pointer to a hex grid
 * @param col       column index of the cell
 * @param row       row index of the cell
 * @param state     the new state
 */
void lv_hexgrid_set_cell_state(lv_obj_t * obj, uint32_t col, uint32_t row, lv_hexgrid_cell_state_t state);

/**
 * Set the state of every cell
 * @param obj       pointer to a hex grid
 * @param state     the new state
 */
void lv_hexgrid_set_all_cells_state(lv_obj_t * obj, lv_hexgrid_cell_state_t state);

/**
 * Get the state of a cell
 * @param obj       pointer to a hex grid
 * @param col       column index of the cell
 * @param row       row index of the cell
 * @return          the state of the cell
 */
lv_hexgrid_cell_state_t lv_hexgrid_get_cell_state(const lv_obj_t * obj, uint32_t col, uint32_t row);

/**
 * Get the number of columns
 * @param obj       pointer to a hex grid
 * @return          number of columns
 */
uint32_t lv_hexgrid_get_col_count(const lv_obj_t * obj);

/**
 * Get the number of rows
 * @param obj       pointer to a hex grid
 * @return          number of rows
 */
uint32_t lv_hexgrid_get_row_count(const lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_HEXGRID*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_HEXGRID_H*/
