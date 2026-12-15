/**
 * @file lv_segbar_private.h
 *
 */

#ifndef LV_SEGBAR_PRIVATE_H
#define LV_SEGBAR_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "../../core/lv_obj_private.h"
#include "../../lvgl_public.h"

#if LV_USE_SEGBAR

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/** Data of segmented bar */
struct _lv_segbar_t {
    lv_obj_t obj;
    int32_t value;
    int32_t min_value;
    int32_t max_value;
    uint32_t seg_cnt;
};

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#endif /* LV_USE_SEGBAR */

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_SEGBAR_PRIVATE_H*/
