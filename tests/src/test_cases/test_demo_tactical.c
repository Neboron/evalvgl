#if LV_BUILD_TEST
#include "../lvgl.h"
#include "../../lvgl_private.h"
#include "../demos/lv_demos.h"

#include "unity/unity.h"

void test_demo_tactical(void)
{
#if LV_USE_DEMO_TACTICAL
    lv_demo_tactical();
    TEST_ASSERT_EQUAL_SCREENSHOT("demo_tactical.png");

    /*The demo frees its own state when the screen is cleaned*/
    lv_obj_clean(lv_screen_active());
    lv_obj_delete(lv_screen_active());
#endif
}

#endif
