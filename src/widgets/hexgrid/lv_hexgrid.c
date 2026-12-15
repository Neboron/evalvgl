/**
 * @file lv_hexgrid.c
 *
 */

/*********************
 *      INCLUDES
 *********************/

#include "lv_hexgrid_private.h"

#if LV_USE_HEXGRID

#include "../../core/lv_obj_private.h"
#include "../../core/lv_obj_class_private.h"
#include "../../misc/lv_area_private.h"
#include "../../draw/lv_draw_private.h"

/*********************
 *      DEFINES
 *********************/
#define MY_CLASS (&lv_hexgrid_class)

/*Height / width of a regular pointy-top hexagon is 2 / sqrt(3), i.e. 296 / 256*/
#define HEX_RATIO_NUM   296
#define HEX_RATIO_DEN   256

#define STATE_CNT       LV_HEXGRID_CELL_HIDDEN

/**********************
 *      TYPEDEFS
 **********************/

typedef struct {
    int32_t x0;         /**< Left of the first cell, in absolute coordinates */
    int32_t y0;         /**< Top of the first cell, in absolute coordinates */
    int32_t cell_w;
    int32_t cell_h;
    int32_t step_x;     /**< Distance between the left of two neighbor cells in a row */
    int32_t step_y;     /**< Distance between the top of two rows */
} grid_layout_t;

/**********************
 *  STATIC PROTOTYPES
 **********************/
static void lv_hexgrid_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_hexgrid_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj);
static void lv_hexgrid_event(const lv_obj_class_t * class_p, lv_event_t * e);
static void draw_main(lv_event_t * e);
static bool get_layout(lv_obj_t * obj, grid_layout_t * layout);
static void get_cell_area(const grid_layout_t * layout, uint32_t col, uint32_t row, lv_area_t * area);

/**********************
 *  STATIC VARIABLES
 **********************/

const lv_obj_class_t lv_hexgrid_class  = {
    .base_class = &lv_obj_class,
    .constructor_cb = lv_hexgrid_constructor,
    .destructor_cb = lv_hexgrid_destructor,
    .event_cb = lv_hexgrid_event,
    .width_def = LV_DPI_DEF * 2,
    .height_def = (LV_DPI_DEF * 3) / 2,
    .instance_size = sizeof(lv_hexgrid_t),
    .name = "lv_hexgrid",
};

/**********************
 *      MACROS
 **********************/

/**********************
 *   GLOBAL FUNCTIONS
 **********************/

lv_obj_t * lv_hexgrid_create(lv_obj_t * parent)
{
    LV_LOG_INFO("begin");
    lv_obj_t * obj = lv_obj_class_create_obj(MY_CLASS, parent);
    lv_obj_class_init_obj(obj);
    return obj;
}

/*=====================
 * Setter functions
 *====================*/

void lv_hexgrid_set_grid_size(lv_obj_t * obj, uint32_t col_cnt, uint32_t row_cnt)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(col_cnt <= UINT16_MAX && row_cnt <= UINT16_MAX, return);

    lv_hexgrid_t * hexgrid = (lv_hexgrid_t *)obj;

    uint8_t * cells = NULL;
    uint32_t cnt = col_cnt * row_cnt;
    if(cnt > 0) {
        cells = lv_malloc_zeroed(cnt);
        LV_ASSERT_MALLOC(cells);
        if(cells == NULL) return;
    }

    lv_free(hexgrid->cells);
    hexgrid->cells = cells;
    hexgrid->col_cnt = cnt > 0 ? col_cnt : 0;
    hexgrid->row_cnt = cnt > 0 ? row_cnt : 0;

    lv_obj_invalidate(obj);
}

void lv_hexgrid_set_cell_state(lv_obj_t * obj, uint32_t col, uint32_t row, lv_hexgrid_cell_state_t state)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(state <= LV_HEXGRID_CELL_HIDDEN, return);

    lv_hexgrid_t * hexgrid = (lv_hexgrid_t *)obj;
    LV_CHECK_ARG(col < hexgrid->col_cnt && row < hexgrid->row_cnt, return);

    uint8_t * cell = &hexgrid->cells[row * hexgrid->col_cnt + col];
    if(*cell == state) return;
    *cell = (uint8_t)state;

    /*Redraw only this cell. It keeps the refresh cheap when a few cells change often.*/
    grid_layout_t layout;
    if(!get_layout(obj, &layout)) return;

    lv_area_t area;
    get_cell_area(&layout, col, row, &area);
    lv_obj_invalidate_area(obj, &area);
}

void lv_hexgrid_set_all_cells_state(lv_obj_t * obj, lv_hexgrid_cell_state_t state)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return);
    LV_CHECK_ARG(state <= LV_HEXGRID_CELL_HIDDEN, return);

    lv_hexgrid_t * hexgrid = (lv_hexgrid_t *)obj;
    if(hexgrid->cells == NULL) return;

    lv_memset(hexgrid->cells, (uint8_t)state, hexgrid->col_cnt * hexgrid->row_cnt);
    lv_obj_invalidate(obj);
}

/*=====================
 * Getter functions
 *====================*/

lv_hexgrid_cell_state_t lv_hexgrid_get_cell_state(const lv_obj_t * obj, uint32_t col, uint32_t row)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return LV_HEXGRID_CELL_OFF);

    const lv_hexgrid_t * hexgrid = (const lv_hexgrid_t *)obj;
    LV_CHECK_ARG(col < hexgrid->col_cnt && row < hexgrid->row_cnt, return LV_HEXGRID_CELL_OFF);

    return (lv_hexgrid_cell_state_t)hexgrid->cells[row * hexgrid->col_cnt + col];
}

uint32_t lv_hexgrid_get_col_count(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_hexgrid_t *)obj)->col_cnt;
}

uint32_t lv_hexgrid_get_row_count(const lv_obj_t * obj)
{
    LV_CHECK_OBJ(obj, MY_CLASS, return 0);

    return ((const lv_hexgrid_t *)obj)->row_cnt;
}

/**********************
 *   STATIC FUNCTIONS
 **********************/

static void lv_hexgrid_constructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_hexgrid_t * hexgrid = (lv_hexgrid_t *)obj;
    hexgrid->cells = NULL;
    hexgrid->col_cnt = 0;
    hexgrid->row_cnt = 0;

    lv_obj_set_clickable(obj, false);
    lv_obj_set_scrollable(obj, false);
}

static void lv_hexgrid_destructor(const lv_obj_class_t * class_p, lv_obj_t * obj)
{
    LV_UNUSED(class_p);
    lv_hexgrid_t * hexgrid = (lv_hexgrid_t *)obj;
    lv_free(hexgrid->cells);
    hexgrid->cells = NULL;
}

static void lv_hexgrid_event(const lv_obj_class_t * class_p, lv_event_t * e)
{
    LV_UNUSED(class_p);

    lv_result_t res = lv_obj_event_base(MY_CLASS, e);
    if(res != LV_RESULT_OK) return;

    if(lv_event_get_code(e) == LV_EVENT_DRAW_MAIN) {
        draw_main(e);
    }
}

static void draw_main(lv_event_t * e)
{
    lv_obj_t * obj = lv_event_get_current_target(e);
    lv_hexgrid_t * hexgrid = (lv_hexgrid_t *)obj;
    lv_layer_t * layer = lv_event_get_layer(e);

    grid_layout_t layout;
    if(!get_layout(obj, &layout)) return;

    /*Read the style of each cell state once, as the buttonmatrix does for its buttons*/
    static const lv_state_t states[STATE_CNT] = {
        LV_STATE_DEFAULT, LV_STATE_CHECKED, LV_STATE_USER_1, LV_STATE_USER_2
    };
    lv_color_t colors[STATE_CNT];
    lv_opa_t opas[STATE_CNT];

    const lv_state_t state_ori = obj->state;
    lv_draw_rect_dsc_t rect_dsc;
    uint32_t s;
    for(s = 0; s < STATE_CNT; s++) {
        obj->state = states[s];
        obj->skip_trans = 1;
        lv_draw_rect_dsc_init(&rect_dsc);
        lv_obj_init_draw_rect_dsc(obj, LV_PART_ITEMS, &rect_dsc);
        colors[s] = rect_dsc.bg_color;
        opas[s] = rect_dsc.bg_opa;
    }
    obj->state = state_ori;
    obj->skip_trans = 0;

    /*Draw only the background of the cells. Borders and shadows of the
     *items part would be drawn around the rectangle body, not the hexagon.*/
    lv_draw_rect_dsc_init(&rect_dsc);
    rect_dsc.base.layer = layer;

    lv_draw_triangle_dsc_t tri_dsc;
    lv_draw_triangle_dsc_init(&tri_dsc);
    tri_dsc.base.layer = layer;

    int32_t q = layout.cell_h / 4;

    uint32_t row;
    for(row = 0; row < hexgrid->row_cnt; row++) {
        int32_t y = layout.y0 + (int32_t)row * layout.step_y;
        if(y > layer->_clip_area.y2) break;
        if(y + layout.cell_h - 1 < layer->_clip_area.y1) continue;

        uint32_t col;
        for(col = 0; col < hexgrid->col_cnt; col++) {
            uint8_t state = hexgrid->cells[row * hexgrid->col_cnt + col];
            if(state >= STATE_CNT || opas[state] <= LV_OPA_MIN) continue;

            lv_area_t area;
            get_cell_area(&layout, col, row, &area);
            if(area.x1 > layer->_clip_area.x2) break;
            if(area.x2 < layer->_clip_area.x1) continue;

            rect_dsc.bg_color = colors[state];
            rect_dsc.bg_opa = opas[state];
            rect_dsc.base.id1 = col;
            rect_dsc.base.id2 = row;
            tri_dsc.color = colors[state];
            tri_dsc.opa = opas[state];
            tri_dsc.base.id1 = col;
            tri_dsc.base.id2 = row;

            lv_area_t body = area;
            body.y1 += q;
            body.y2 -= q;
            lv_draw_rect(layer, &rect_dsc, &body);

            /*The caps overlap the body by one pixel to avoid an anti-aliased seam*/
            int32_t xm = area.x1 + layout.cell_w / 2;
            tri_dsc.p[0].x = area.x1;
            tri_dsc.p[0].y = body.y1 + 1;
            tri_dsc.p[1].x = xm;
            tri_dsc.p[1].y = area.y1;
            tri_dsc.p[2].x = area.x2 + 1;
            tri_dsc.p[2].y = body.y1 + 1;
            lv_draw_triangle(layer, &tri_dsc);

            tri_dsc.p[0].y = body.y2;
            tri_dsc.p[1].y = area.y2 + 1;
            tri_dsc.p[2].y = body.y2;
            lv_draw_triangle(layer, &tri_dsc);
        }
    }
}

static bool get_layout(lv_obj_t * obj, grid_layout_t * layout)
{
    lv_hexgrid_t * hexgrid = (lv_hexgrid_t *)obj;
    int32_t cols = (int32_t)hexgrid->col_cnt;
    int32_t rows = (int32_t)hexgrid->row_cnt;
    if(cols == 0 || rows == 0) return false;

    lv_area_t content;
    lv_obj_get_content_coords(obj, &content);
    int32_t w = lv_area_get_width(&content);
    int32_t h = lv_area_get_height(&content);
    int32_t gap_x = lv_obj_get_style_pad_column(obj, LV_PART_MAIN);
    int32_t gap_y = lv_obj_get_style_pad_row(obj, LV_PART_MAIN);

    /*With more than one row the odd rows stick out by half a step*/
    bool shifted = rows > 1;
    int32_t cell_w = (2 * (w - (cols - 1) * gap_x) - (shifted ? gap_x : 0)) / (2 * cols + (shifted ? 1 : 0));
    /*Rows overlap by a quarter of the cell height*/
    int32_t cell_h = (4 * (h - (rows - 1) * gap_y)) / (3 * rows + 1);

    /*Keep the hexagons regular*/
    if(cell_h * HEX_RATIO_DEN > cell_w * HEX_RATIO_NUM) cell_h = (cell_w * HEX_RATIO_NUM) / HEX_RATIO_DEN;
    else cell_w = (cell_h * HEX_RATIO_DEN) / HEX_RATIO_NUM;

    if(cell_w < 2 || cell_h < 4) return false;

    layout->cell_w = cell_w;
    layout->cell_h = cell_h;
    layout->step_x = cell_w + gap_x;
    layout->step_y = cell_h - cell_h / 4 + gap_y;

    int32_t total_w = cols * cell_w + (cols - 1) * gap_x + (shifted ? layout->step_x / 2 : 0);
    int32_t total_h = (rows - 1) * layout->step_y + cell_h;
    layout->x0 = content.x1 + (w - total_w) / 2;
    layout->y0 = content.y1 + (h - total_h) / 2;

    return true;
}

static void get_cell_area(const grid_layout_t * layout, uint32_t col, uint32_t row, lv_area_t * area)
{
    area->x1 = layout->x0 + (int32_t)col * layout->step_x + ((row & 1) ? layout->step_x / 2 : 0);
    area->y1 = layout->y0 + (int32_t)row * layout->step_y;
    area->x2 = area->x1 + layout->cell_w - 1;
    area->y2 = area->y1 + layout->cell_h - 1;
}

#endif /*LV_USE_HEXGRID*/
