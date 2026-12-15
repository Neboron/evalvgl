/**
 * @file lv_segbar.h
 *
 */

#ifndef LV_SEGBAR_H
#define LV_SEGBAR_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "../core/lv_obj.h"

#if LV_USE_SEGBAR

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_segbar_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a segmented bar. It shows a value as a row of lit segments, like an LED level meter.
 * It is horizontal if it is wider than tall, else vertical and fills from the bottom.
 * @param parent    pointer to a parent widget @nullable. When NULL, the widget
 *                  is created as a screen on the default display.
 * @return          pointer to the created segmented bar
 */
lv_obj_t * lv_segbar_create(lv_obj_t * parent);

/**
 * Set the value. It is clamped to the range.
 * @param obj       pointer to a segmented bar
 * @param value     the new value
 */
void lv_segbar_set_value(lv_obj_t * obj, int32_t value);

/**
 * Set the range
 * @param obj       pointer to a segmented bar
 * @param min       minimum value
 * @param max       maximum value, must be greater than `min`
 */
void lv_segbar_set_range(lv_obj_t * obj, int32_t min, int32_t max);

/**
 * Set the number of segments
 * @param obj       pointer to a segmented bar
 * @param cnt       number of segments, at least 1
 */
void lv_segbar_set_segment_count(lv_obj_t * obj, uint32_t cnt);

/**
 * Get the value
 * @param obj       pointer to a segmented bar
 * @return          the value
 */
int32_t lv_segbar_get_value(const lv_obj_t * obj);

/**
 * Get the minimum value
 * @param obj       pointer to a segmented bar
 * @return          the minimum value
 */
int32_t lv_segbar_get_min_value(const lv_obj_t * obj);

/**
 * Get the maximum value
 * @param obj       pointer to a segmented bar
 * @return          the maximum value
 */
int32_t lv_segbar_get_max_value(const lv_obj_t * obj);

/**
 * Get the number of segments
 * @param obj       pointer to a segmented bar
 * @return          number of segments
 */
uint32_t lv_segbar_get_segment_count(const lv_obj_t * obj);

/**
 * Get the number of lit segments for the current value
 * @param obj       pointer to a segmented bar
 * @return          number of lit segments
 */
uint32_t lv_segbar_get_lit_count(const lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_SEGBAR*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_SEGBAR_H*/
