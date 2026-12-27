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
	flush.desc.pitch = ROUND_UP(w * 2U, LV_DRAW_BUF_STRIDE_ALIGN) / 2U;
	flush.desc.height = h;
	/* buf_size 必须按对齐后的 pitch 计算 (pitch*2*height), 而不是紧凑的
	 * width*2*height: display_renesas_ra 等驱动校验
	 * pitch * pixel_size * height <= buf_size, 否则报
	 * "Input buffer too small" 拒收 (全屏直刷时该缓冲即 GLCDC 扫描源)。
	 * px_map 实际指向的 VDB 已按 LV_DRAW_BUF_STRIDE_ALIGN 分配, 大小足够。
	 */
	flush.desc.buf_size = flush.desc.pitch * 2U * h;
	flush.buf = (void *)px_map;

	lvgl_flush_display(&flush);
}
