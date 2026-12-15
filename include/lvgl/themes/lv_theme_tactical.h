/**
 * @file lv_theme_tactical.h
 *
 */

#ifndef LV_THEME_TACTICAL_H
#define LV_THEME_TACTICAL_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "lv_theme.h"
#include "../display/lv_display.h"

#if LV_USE_THEME_TACTICAL

/*********************
 *      DEFINES
 *********************/

/**********************
 *      TYPEDEFS
 **********************/

/**********************
 * GLOBAL PROTOTYPES
 **********************/

/**
 * Initialize the tactical theme: a dark, high-contrast theme for control room and alarm UIs.
 * Widgets get square corners, thin outlines and the signal colors on an almost black background.
 * Checked items and the cells of hex grids in `LV_STATE_USER_2` use the alert color.
 * @param disp              pointer to display
 * @param color_primary     main signal color, used for text, outlines and indicators
 * @param color_alert       color of alarms, e.g. the lit segments of seven-segment displays
 * @param font              pointer to a font to use
 * @return                  a pointer to reference this theme later
 */
lv_theme_t * lv_theme_tactical_init(lv_display_t * disp, lv_color_t color_primary, lv_color_t color_alert,
                                    const lv_font_t * font);

/**
 * Check if the tactical theme is initialized
 * @return true if the tactical theme is initialized, false otherwise
 */
bool lv_theme_tactical_is_inited(void);

/**
 * Get the tactical theme
 * @return a pointer to the tactical theme, or NULL if it is not initialized
 */
lv_theme_t * lv_theme_tactical_get(void);

/**
 * Deinitialize the tactical theme
 */
void lv_theme_tactical_deinit(void);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_THEME_TACTICAL*/

#ifdef __cplusplus
} /*extern "C"*/
#endif

#endif /*LV_THEME_TACTICAL_H*/
