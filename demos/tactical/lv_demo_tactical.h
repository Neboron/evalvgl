/**
 * @file lv_demo_tactical.h
 *
 */

#ifndef LV_DEMO_TACTICAL_H
#define LV_DEMO_TACTICAL_H

#ifdef __cplusplus
extern "C" {
#endif

/*********************
 *      INCLUDES
 *********************/
#include "../lv_demos.h"

#if LV_USE_DEMO_TACTICAL

#if LV_USE_FLEX == 0
#error "LV_USE_FLEX needs to be enabled"
#endif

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
 * Create a control room dashboard on the active screen.
 * It uses the tactical theme and shows the seven-segment display, stripes,
 * hex grid and segmented bar widgets together with live, simulated data.
 */
void lv_demo_tactical(void);

/**********************
 *      MACROS
 **********************/

#endif /*LV_USE_DEMO_TACTICAL*/

#ifdef __cplusplus
} /* extern "C" */
#endif

#endif /*LV_DEMO_TACTICAL_H*/
