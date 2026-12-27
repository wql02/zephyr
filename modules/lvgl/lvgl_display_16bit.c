/*
 * Copyright (c) 2019 Jan Van Winkel <jan.van_winkel@dxplore.eu>
 * Copyright 2023 NXP
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <lvgl.h>
#include "lvgl_display.h"

void lvgl_flush_cb_16bit(lv_display_t *display, const lv_area_t *area, uint8_t *px_map)
{
	uint16_t w;
	uint16_t h;
	struct lvgl_display_flush flush;

#if defined(CONFIG_LV_Z_DIRECT_RENDERING)
	if (lv_display_flush_is_last(display)) {
		/* For direct rendering, flush whole buffer */
		w = lv_display_get_original_horizontal_resolution(display);
		h = lv_display_get_original_vertical_resolution(display);
		flush.x = 0;
		flush.y = 0;
	} else {
		lv_display_flush_ready(display);
		return;
	}
#else
	w = lv_area_get_width(area);
	h = lv_area_get_height(area);
	flush.x = area->x1;
	flush.y = area->y1;
#endif
	flush.display = display;
	flush.desc.width = w;
	/* pitch is in pixels, rounded so that pitch * 2 bytes is a multiple of
	 * LV_DRAW_BUF_STRIDE_ALIGN (e.g. 64B for displays whose scanline stride
	 * must be 64B aligned, such as Renesas RA GLCDC). buf_size must cover
	 * the padded rows: pitch * bytes_per_pixel * height, otherwise the
	 * display driver rejects the frame ("Input buffer too small").
	 */
	flush.desc.pitch = ROUND_UP(w * 2U, LV_DRAW_BUF_STRIDE_ALIGN) / 2U;
	flush.desc.buf_size = flush.desc.pitch * 2U * h;
	flush.desc.height = h;
	flush.buf = (void *)px_map;

	lvgl_flush_display(&flush);
}
