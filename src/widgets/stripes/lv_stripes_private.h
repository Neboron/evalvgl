/**
 * @file lv_stripes_private.h
 *
 */

#ifndef LV_STRIPES_PRIVATE_H
#define LV_STRIPES_PRIVATE_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/

#include "../../core/lv_obj_private.h"
#include "../../lvgl_public.h"

#if LV_USE_STRIPES

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/** Data of stripes widget */
struct _lv_stripes_t {
    lv_obj_t obj;
    int32_t stripe_width;   /**< Horizontal width of a stripe */
    int32_t gap;            /**< Horizontal gap between the stripes */
    int32_t offset;         /**< Horizontal shift of the stripes */
    lv_stripes_dir_t dir;   /**< Slant of the stripes */
};

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**********************
 *      MACROS
 **********************/

#endif /* LV_USE_STRIPES */

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_STRIPES_PRIVATE_H*/
