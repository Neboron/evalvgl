/**
 * @file lv_stripes.h
 *
 */

#ifndef LV_STRIPES_H
#define LV_STRIPES_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "../core/lv_obj.h"

#if LV_USE_STRIPES

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/** Slant of the stripes */
typedef enum {
    LV_STRIPES_DIR_RIGHT,   /**< Stripes lean to the right: `/` */
    LV_STRIPES_DIR_LEFT,    /**< Stripes lean to the left: `\` */
} lv_stripes_dir_t;

LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_stripes_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a stripes widget. It fills its content area with 45 degree stripes,
 * for example to draw hazard or warning markings.
 * @param parent    pointer to a parent widget @nullable. When NULL, the widget
 *                  is created as a screen on the default display.
 * @return          pointer to the created stripes widget
 */
lv_obj_t * lv_stripes_create(lv_obj_t * parent);

/**
 * Set the width of one stripe
 * @param obj       pointer to a stripes widget
 * @param width     width of a stripe in pixels, measured horizontally
 */
void lv_stripes_set_stripe_width(lv_obj_t * obj, int32_t width);

/**
 * Set the gap between the stripes
 * @param obj       pointer to a stripes widget
 * @param gap       gap in pixels, measured horizontally
 */
void lv_stripes_set_gap(lv_obj_t * obj, int32_t gap);

/**
 * Set the slant of the stripes
 * @param obj       pointer to a stripes widget
 * @param dir       `LV_STRIPES_DIR_RIGHT` or `LV_STRIPES_DIR_LEFT`
 */
void lv_stripes_set_direction(lv_obj_t * obj, lv_stripes_dir_t dir);

/**
 * Shift the stripes horizontally. Animate it to make the stripes move.
 * @param obj       pointer to a stripes widget
 * @param offset    shift in pixels. Only `offset % (stripe width + gap)` matters.
 */
void lv_stripes_set_offset(lv_obj_t * obj, int32_t offset);

/**
 * Get the width of one stripe
 * @param obj       pointer to a stripes widget
 * @return          width of a stripe in pixels
 */
int32_t lv_stripes_get_stripe_width(const lv_obj_t * obj);

/**
 * Get the gap between the stripes
 * @param obj       pointer to a stripes widget
 * @return          gap in pixels
 */
int32_t lv_stripes_get_gap(const lv_obj_t * obj);

/**
 * Get the slant of the stripes
 * @param obj       pointer to a stripes widget
 * @return          `LV_STRIPES_DIR_RIGHT` or `LV_STRIPES_DIR_LEFT`
 */
lv_stripes_dir_t lv_stripes_get_direction(const lv_obj_t * obj);

/**
 * Get the shift of the stripes
 * @param obj       pointer to a stripes widget
 * @return          shift in pixels, as it was set
 */
int32_t lv_stripes_get_offset(const lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_STRIPES*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_STRIPES_H*/
