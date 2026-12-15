/**
 * @file lv_hexgrid_private.h
 *
 */

#ifndef LV_HEXGRID_PRIVATE_H
#define LV_HEXGRID_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "../../core/lv_obj_private.h"
#include "../../lvgl_public.h"

#if LV_USE_HEXGRID

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/** Data of hex grid */
struct _lv_hexgrid_t {
    lv_obj_t obj;
    uint8_t * cells;        /**< State of each cell, row by row */
    uint32_t col_cnt;
    uint32_t row_cnt;
};

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#endif /* LV_USE_HEXGRID */

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_HEXGRID_PRIVATE_H*/
