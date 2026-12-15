/**
 * @file lv_sevenseg_private.h
 *
 */

#ifndef LV_SEVENSEG_PRIVATE_H
#define LV_SEVENSEG_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "../../core/lv_obj_private.h"
#include "../../lvgl_public.h"

#if LV_USE_SEVENSEG

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/** Data of seven-segment display */
struct _lv_sevenseg_t {
    lv_obj_t obj;
    char * text;            /**< Shown text, allocated */
    int32_t seg_width;      /**< Thickness of a segment */
    int32_t digit_width;    /**< Width of a full digit cell */
};

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#endif /* LV_USE_SEVENSEG */

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_SEVENSEG_PRIVATE_H*/
