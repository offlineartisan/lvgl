#if LV_BUILD_TEST
#include "../lvgl.h"
#include "../../lvgl_private.h"


#include "unity/unity.h"
#include <string.h>

/* NanoVG's GPU rasterization produces blur edges that differ between architectures
 * beyond a usable tolerance, so it keeps a per-architecture reference set. The SW
 * renderer is architecture-stable and shares a single reference image. */
#if LV_USE_DRAW_NANOVG
    #ifndef NON_AMD64_BUILD
        #define REF_IMG_EXT ".nvg.lp64.png"
    #else
        #define REF_IMG_EXT ".nvg.lp32.png"
    #endif
#else
    #define REF_IMG_EXT ".png"
#endif

void setUp(void)
{
    /* Function run before every test */
    lv_obj_set_flex_flow(lv_screen_active(), LV_FLEX_FLOW_ROW_WRAP);
    lv_obj_set_flex_align(lv_screen_active(), LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_SPACE_EVENLY);
}

void tearDown(void)
{
    /* Function run after every test */
    lv_obj_clean(lv_screen_active());
}

#define CANVAS_WIDTH 140
#define CANVAS_HEIGHT 100
#define CANVAS_BUF_SIZE (LV_TEST_WIDTH_TO_STRIDE(CANVAS_WIDTH, 4) * CANVAS_HEIGHT + LV_DRAW_BUF_ALIGN)

static void small_canvas_render(const char * name_sub, lv_color_format_t cf, void * canvas_buf, int32_t blur_radius,
                                uint32_t corner_radius)
{
    lv_obj_t * canvas = lv_canvas_create(lv_screen_active());
    lv_canvas_set_buffer(canvas, canvas_buf, CANVAS_BUF_SIZE, CANVAS_WIDTH, CANVAS_HEIGHT, cf);
    lv_canvas_fill_bg(canvas, lv_color_hex3(0xccc), LV_OPA_COVER);

    lv_layer_t layer;
    lv_canvas_init_layer(canvas, &layer);

    /*A label in the background*/
    lv_draw_label_dsc_t label_dsc;
    lv_draw_label_dsc_init(&label_dsc);
    label_dsc.color = lv_palette_main(LV_PALETTE_RED);
    label_dsc.font = &lv_font_montserrat_14;
    label_dsc.decor = LV_TEXT_DECOR_UNDERLINE;
    label_dsc.align = LV_TEXT_ALIGN_CENTER;
    label_dsc.text = "Lorem ipsum dolor sit amet, consectetur adipiscing elit. "
                     "Curabitur sed velit sed neque tristique sagittis vel et sapien.";

    lv_area_t label1_coords = {10, 10, CANVAS_WIDTH - 10, CANVAS_HEIGHT - 10};
    lv_draw_label(&layer, &label_dsc, &label1_coords);

    /*Blur the middle of the canvas*/
    lv_draw_blur_dsc_t blur_dsc;
    lv_draw_blur_dsc_init(&blur_dsc);
    blur_dsc.corner_radius = corner_radius;
    blur_dsc.blur_radius = blur_radius;

    lv_area_t fill_coords = {25, 20, CANVAS_WIDTH - 25, CANVAS_HEIGHT - 20};
    lv_draw_blur(&layer, &blur_dsc, &fill_coords);

    /*Draw a semi-transparent rectangle on the blurred area*/
    lv_draw_fill_dsc_t fill_dsc;
    lv_draw_fill_dsc_init(&fill_dsc);
    fill_dsc.color = lv_palette_lighten(LV_PALETTE_BLUE, 1);
    fill_dsc.radius = corner_radius;
    fill_dsc.opa = LV_OPA_30;

    lv_draw_fill(&layer, &fill_dsc, &fill_coords);

    /*Add label on the blurred area*/
    char buf[128];
    lv_snprintf(buf, sizeof(buf), "%s\nblur:%d", name_sub, blur_radius);

    lv_draw_label_dsc_init(&label_dsc);
    label_dsc.color = lv_color_black();
    label_dsc.font = &lv_font_montserrat_14;
    label_dsc.align = LV_TEXT_ALIGN_CENTER;
    label_dsc.text = buf;

    lv_area_t label2_coords = {30, 35, CANVAS_WIDTH - 30, CANVAS_HEIGHT - 35};
    lv_draw_label(&layer, &label_dsc, &label2_coords);

    lv_canvas_finish_layer(canvas, &layer);
}

void test_blur(void)
{
    static uint8_t canvas_buf[20][CANVAS_BUF_SIZE];
    uint32_t corner_radius_options[4] = {0, 4, 16, 32};
    uint32_t r;

    for(r = 0; r < 4; r++) {
        lv_obj_clean(lv_screen_active());

        uint32_t radius_current = corner_radius_options[r];
        small_canvas_render("l8", LV_COLOR_FORMAT_L8, canvas_buf[0], 6, radius_current);
        small_canvas_render("rgb565", LV_COLOR_FORMAT_RGB565, canvas_buf[1], 6, radius_current);
        small_canvas_render("rgb888", LV_COLOR_FORMAT_RGB888, canvas_buf[2], 6, radius_current);
        small_canvas_render("xrgb8888", LV_COLOR_FORMAT_XRGB8888, canvas_buf[3], 6, radius_current);
        small_canvas_render("argb8888", LV_COLOR_FORMAT_ARGB8888, canvas_buf[4], 6, radius_current);

        small_canvas_render("l8", LV_COLOR_FORMAT_L8, canvas_buf[5], 12, radius_current);
        small_canvas_render("rgb565", LV_COLOR_FORMAT_RGB565, canvas_buf[6], 12, radius_current);
        small_canvas_render("rgb888", LV_COLOR_FORMAT_RGB888, canvas_buf[7], 12, radius_current);
        small_canvas_render("xrgb8888", LV_COLOR_FORMAT_XRGB8888, canvas_buf[8], 12, radius_current);
        small_canvas_render("argb8888", LV_COLOR_FORMAT_ARGB8888, canvas_buf[9], 12, radius_current);

        small_canvas_render("l8", LV_COLOR_FORMAT_L8, canvas_buf[10], 24, radius_current);
        small_canvas_render("rgb565", LV_COLOR_FORMAT_RGB565, canvas_buf[11], 24, radius_current);
        small_canvas_render("rgb888", LV_COLOR_FORMAT_RGB888, canvas_buf[12], 24, radius_current);
        small_canvas_render("xrgb8888", LV_COLOR_FORMAT_XRGB8888, canvas_buf[13], 24, radius_current);
        small_canvas_render("argb8888", LV_COLOR_FORMAT_ARGB8888, canvas_buf[14], 24, radius_current);

        small_canvas_render("l8", LV_COLOR_FORMAT_L8, canvas_buf[15], 60, radius_current);
        small_canvas_render("rgb565", LV_COLOR_FORMAT_RGB565, canvas_buf[16], 60, radius_current);
        small_canvas_render("rgb888", LV_COLOR_FORMAT_RGB888, canvas_buf[17], 60, radius_current);
        small_canvas_render("xrgb8888", LV_COLOR_FORMAT_XRGB8888, canvas_buf[18], 60, radius_current);
        small_canvas_render("argb8888", LV_COLOR_FORMAT_ARGB8888, canvas_buf[19], 60, radius_current);

        char buf[128];
        lv_snprintf(buf, sizeof(buf), "draw/draw_blur_corner_%u" REF_IMG_EXT, radius_current);
        TEST_ASSERT_EQUAL_SCREENSHOT(buf);
    }
}

#if LV_USE_DRAW_SW

static void run_sw_blur_strip(uint32_t w, uint32_t h, lv_color_format_t cf, int32_t blur_radius,
                              lv_blur_quality_t quality)
{
    lv_draw_buf_t * draw_buf = lv_draw_buf_create_layer(lv_draw_buf_get_cpu_interface(), w, h, cf);
    TEST_ASSERT_NOT_NULL(draw_buf);

    lv_layer_t layer;
    lv_memzero(&layer, sizeof(layer));
    layer.draw_buf = draw_buf;
    layer.color_format = cf;
    layer.buf_area.x1 = 0;
    layer.buf_area.y1 = 0;
    layer.buf_area.x2 = (int32_t)w - 1;
    layer.buf_area.y2 = (int32_t)h - 1;

    uint32_t px_size = lv_color_format_get_size(cf);
    for(uint32_t y = 0; y < h; y++) {
        uint8_t * row = lv_draw_layer_go_to_xy(&layer, 0, (int32_t)y);
        lv_memset(row, 0x5A, w * px_size);
    }

    lv_draw_blur_dsc_t dsc;
    lv_draw_blur_dsc_init(&dsc);
    dsc.blur_radius = blur_radius;
    dsc.quality = quality;

    lv_area_t area = layer.buf_area;
    lv_draw_sw_blur(&layer, &area, &dsc, &area);

    lv_draw_buf_destroy(draw_buf);
}

void test_blur_small_clipped_strip_no_oob(void)
{
    const lv_color_format_t formats[] = {
        LV_COLOR_FORMAT_L8,
        LV_COLOR_FORMAT_RGB565,
        LV_COLOR_FORMAT_RGB888,
        LV_COLOR_FORMAT_XRGB8888,
        LV_COLOR_FORMAT_ARGB8888,
    };

    /* Wide 1-row strip whose stride exceeds lcm(LV_DRAW_BUF_ALIGN, cache_line),
     * ensuring an OOB row copy triggers ASan immediately even with aligned buffers. */
    run_sw_blur_strip(4096, 1, LV_COLOR_FORMAT_XRGB8888, 12, LV_BLUR_QUALITY_AUTO);

    for(size_t i = 0; i < sizeof(formats) / sizeof(formats[0]); i++) {
        /* 1-row and 2-row strips where y2 < skip_cnt - 1 (skip_cnt = 2 and 3) */
        run_sw_blur_strip(320, 1, formats[i], 12, LV_BLUR_QUALITY_AUTO);
        run_sw_blur_strip(320, 2, formats[i], 24, LV_BLUR_QUALITY_SPEED);

        /* 1-col and 2-col strips where x2 < skip_cnt - 1 (skip_cnt = 2 and 3) */
        run_sw_blur_strip(1, 16, formats[i], 12, LV_BLUR_QUALITY_AUTO);
        run_sw_blur_strip(2, 16, formats[i], 24, LV_BLUR_QUALITY_SPEED);

        /* Exact minimal non-empty aligned sizes (must succeed without OOB) */
        run_sw_blur_strip(2, 2, formats[i], 12, LV_BLUR_QUALITY_AUTO);
        run_sw_blur_strip(3, 3, formats[i], 24, LV_BLUR_QUALITY_SPEED);
    }

    /* Sentinel test: 1-col/2-col/1-row/2-row clipped strips inside a larger layer
     * must not overwrite pixels outside clip_area */
    for(size_t i = 0; i < sizeof(formats) / sizeof(formats[0]); i++) {
        const uint32_t w = 16;
        const uint32_t h = 16;
        lv_draw_buf_t * draw_buf = lv_draw_buf_create_layer(lv_draw_buf_get_cpu_interface(), w, h, formats[i]);
        TEST_ASSERT_NOT_NULL(draw_buf);

        lv_layer_t layer;
        lv_memzero(&layer, sizeof(layer));
        layer.draw_buf = draw_buf;
        layer.color_format = formats[i];
        layer.buf_area.x1 = 0;
        layer.buf_area.y1 = 0;
        layer.buf_area.x2 = (int32_t)w - 1;
        layer.buf_area.y2 = (int32_t)h - 1;

        uint32_t px_size = lv_color_format_get_size(formats[i]);
        const lv_area_t strips[4] = {
            {0, 0, 0, 15}, /* 1-col strip, skip_cnt=2 */
            {0, 0, 1, 15}, /* 2-col strip, skip_cnt=3 */
            {0, 0, 15, 0}, /* 1-row strip, skip_cnt=2 */
            {0, 0, 15, 1}, /* 2-row strip, skip_cnt=3 */
        };
        const int32_t radii[4] = {12, 24, 12, 24};
        const lv_blur_quality_t quals[4] = {
            LV_BLUR_QUALITY_AUTO,
            LV_BLUR_QUALITY_SPEED,
            LV_BLUR_QUALITY_AUTO,
            LV_BLUR_QUALITY_SPEED,
        };

        for(int s = 0; s < 4; s++) {
            for(uint32_t y = 0; y < h; y++) {
                uint8_t * row = lv_draw_layer_go_to_xy(&layer, 0, (int32_t)y);
                for(uint32_t x = 0; x < w; x++) {
                    bool inside = ((int32_t)x >= strips[s].x1 && (int32_t)x <= strips[s].x2 &&
                                   (int32_t)y >= strips[s].y1 && (int32_t)y <= strips[s].y2);
                    lv_memset(row + x * px_size, inside ? 0x20 : 0xA5, px_size);
                }
            }

            lv_draw_blur_dsc_t dsc;
            lv_draw_blur_dsc_init(&dsc);
            dsc.blur_radius = radii[s];
            dsc.quality = quals[s];
            lv_draw_sw_blur(&layer, &strips[s], &dsc, &strips[s]);

            for(uint32_t y = 0; y < h; y++) {
                const uint8_t * row = lv_draw_layer_go_to_xy(&layer, 0, (int32_t)y);
                for(uint32_t x = 0; x < w; x++) {
                    bool inside = ((int32_t)x >= strips[s].x1 && (int32_t)x <= strips[s].x2 &&
                                   (int32_t)y >= strips[s].y1 && (int32_t)y <= strips[s].y2);
                    if(!inside) {
                        for(uint32_t c = 0; c < px_size; c++) {
                            TEST_ASSERT_EQUAL_UINT8(0xA5, row[x * px_size + c]);
                        }
                    }
                }
            }
        }

        /* Also verify coords/clip extending outside layer->buf_area and non-positive blur_radius */
        layer.buf_area.x1 = 10;
        layer.buf_area.y1 = 10;
        layer.buf_area.x2 = 25;
        layer.buf_area.y2 = 25;
        lv_area_t big = {0, 0, 40, 40};
        lv_draw_blur_dsc_t dsc;
        lv_draw_blur_dsc_init(&dsc);
        dsc.blur_radius = 12;
        lv_draw_sw_blur(&layer, &big, &dsc, &big);

        /* Negative blur_radius must be a no-op (avoids uint32 wrap and div-by-zero when radius == -4) */
        for(uint32_t y = 0; y < h; y++) {
            uint8_t * row = lv_draw_layer_go_to_xy(&layer, 0, (int32_t)y);
            for(uint32_t x = 0; x < w; x++) {
                lv_memset(row + x * px_size, (x < w / 2) ? 0x10 : 0xF0, px_size);
            }
        }
        dsc.blur_radius = -4;
        dsc.quality = LV_BLUR_QUALITY_PRECISION;
        lv_draw_sw_blur(&layer, &layer.buf_area, &dsc, &layer.buf_area);
        for(uint32_t y = 0; y < h; y++) {
            const uint8_t * row = lv_draw_layer_go_to_xy(&layer, 0, (int32_t)y);
            for(uint32_t x = 0; x < w; x++) {
                uint8_t expected = (x < w / 2) ? 0x10 : 0xF0;
                for(uint32_t c = 0; c < px_size; c++) {
                    TEST_ASSERT_EQUAL_UINT8(expected, row[x * px_size + c]);
                }
            }
        }

        lv_draw_buf_destroy(draw_buf);
    }
}

#if LV_USE_PROFILER && LV_USE_PROFILER_BUILTIN && LV_PROFILER_DRAW
static uint32_t g_blur_prof_tick;
static int32_t g_blur_prof_begin;
static int32_t g_blur_prof_end;

static uint64_t blur_prof_tick_cb(void)
{
    return g_blur_prof_tick++;
}

static void blur_prof_flush_cb(const char * buf)
{
    if(strstr(buf, "|lv_draw_sw_blur\n") != NULL) {
        if(strstr(buf, "tracing_mark_write: B|") != NULL) {
            g_blur_prof_begin++;
        }
        else if(strstr(buf, "tracing_mark_write: E|") != NULL) {
            g_blur_prof_end++;
        }
    }
}

void test_blur_profiler_balanced_early_returns(void)
{
    lv_profiler_builtin_config_t config;
    lv_profiler_builtin_config_init(&config);
    config.buf_size = 4096;
    config.tick_per_sec = 1;
    config.tick_get_cb = blur_prof_tick_cb;
    config.flush_cb = blur_prof_flush_cb;
    lv_profiler_builtin_init(&config);
    lv_profiler_builtin_set_enable(true);

    g_blur_prof_tick = 0;
    g_blur_prof_begin = 0;
    g_blur_prof_end = 0;

    lv_draw_buf_t * draw_buf = lv_draw_buf_create_layer(lv_draw_buf_get_cpu_interface(), 16, 16,
                                                        LV_COLOR_FORMAT_XRGB8888);
    TEST_ASSERT_NOT_NULL(draw_buf);

    lv_layer_t layer;
    lv_memzero(&layer, sizeof(layer));
    layer.draw_buf = draw_buf;
    layer.color_format = LV_COLOR_FORMAT_XRGB8888;
    layer.buf_area.x1 = 0;
    layer.buf_area.y1 = 0;
    layer.buf_area.x2 = 15;
    layer.buf_area.y2 = 15;

    lv_draw_blur_dsc_t dsc;
    lv_draw_blur_dsc_init(&dsc);
    dsc.blur_radius = 12; /* skip_cnt = 2 */

    /* 1. Disjoint coords and clip_area */
    lv_area_t a1 = {0, 0, 5, 5};
    lv_area_t c1 = {10, 10, 15, 15};
    lv_draw_sw_blur(&layer, &c1, &dsc, &a1);

    /* 2. Coords/clip completely outside layer->buf_area */
    lv_area_t a2 = {20, 20, 30, 30};
    lv_draw_sw_blur(&layer, &a2, &dsc, &a2);

    /* 3. Aligned width <= 0 (x1=1 -> 2, x2=2 -> 0) */
    lv_area_t a3 = {1, 0, 2, 15};
    lv_draw_sw_blur(&layer, &a3, &dsc, &a3);

    /* 4. Aligned height <= 0 (y1=1 -> 2, y2=2 -> 0) */
    lv_area_t a4 = {0, 1, 15, 2};
    lv_draw_sw_blur(&layer, &a4, &dsc, &a4);

    /* 5. x2 < skip_cnt - 1 */
    lv_area_t a5 = {0, 0, 0, 15};
    lv_draw_sw_blur(&layer, &a5, &dsc, &a5);

    /* 6. y2 < skip_cnt - 1 */
    lv_area_t a6 = {0, 0, 15, 0};
    lv_draw_sw_blur(&layer, &a6, &dsc, &a6);

    /* 7. Normal non-empty blur */
    lv_area_t a7 = {0, 0, 15, 15};
    lv_draw_sw_blur(&layer, &a7, &dsc, &a7);

    lv_profiler_builtin_flush();
    lv_profiler_builtin_uninit();
    lv_draw_buf_destroy(draw_buf);

    TEST_ASSERT_EQUAL_INT32(7, g_blur_prof_begin);
    TEST_ASSERT_EQUAL_INT32(g_blur_prof_begin, g_blur_prof_end);
}
#endif

#endif

#endif
