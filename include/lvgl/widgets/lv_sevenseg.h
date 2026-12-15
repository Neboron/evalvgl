/**
 * @file lv_sevenseg.h
 *
 */

#ifndef LV_SEVENSEG_H
#define LV_SEVENSEG_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "../core/lv_obj.h"

#if LV_USE_SEVENSEG

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

LV_ATTRIBUTE_EXTERN_DATA extern const lv_obj_class_t lv_sevenseg_class;

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Create a seven-segment display
 * @param parent    pointer to a parent widget @nullable. When NULL, the widget
 *                  is created as a screen on the default display.
 * @return          pointer to the created seven-segment display
 */
lv_obj_t * lv_sevenseg_create(lv_obj_t * parent);

/**
 * Set the text to show. The text is copied.
 * Supported characters: `0-9`, `A-F` and `a-f`, `H`, `L`, `P`, `U`, `n`, `o`, `r`, `t`, `-`, `_` and space.
 * `:` and `.` take a narrow cell. Other characters are shown as a blank digit.
 * @param obj       pointer to a seven-segment display
 * @param text      the text to show
 */
void lv_sevenseg_set_text(lv_obj_t * obj, const char * text);

/**
 * Set the thickness of the segments
 * @param obj       pointer to a seven-segment display
 * @param width     segment thickness in pixels
 */
void lv_sevenseg_set_segment_width(lv_obj_t * obj, int32_t width);

/**
 * Set the width of one digit. The height of a digit is the content height of the widget.
 * @param obj       pointer to a seven-segment display
 * @param width     digit width in pixels
 */
void lv_sevenseg_set_digit_width(lv_obj_t * obj, int32_t width);

/**
 * Get the shown text
 * @param obj       pointer to a seven-segment display
 * @return          the text
 */
const char * lv_sevenseg_get_text(const lv_obj_t * obj);

/**
 * Get the thickness of the segments
 * @param obj       pointer to a seven-segment display
 * @return          segment thickness in pixels
 */
int32_t lv_sevenseg_get_segment_width(const lv_obj_t * obj);

/**
 * Get the width of one digit
 * @param obj       pointer to a seven-segment display
 * @return          digit width in pixels
 */
int32_t lv_sevenseg_get_digit_width(const lv_obj_t * obj);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_SEVENSEG*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_SEVENSEG_H*/
