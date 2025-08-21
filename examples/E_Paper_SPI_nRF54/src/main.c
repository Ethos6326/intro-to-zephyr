/*
 * Copyright (c) 2024 Open Pixel Systems
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#include <zephyr/kernel.h>
#include <zephyr/sys/printk.h>
#include <zephyr/device.h>
#include <zephyr/devicetree.h>
#include <zephyr/drivers/display.h>
#include <lvgl.h>

#define PANEL_HOR_RES 200U
#define PANEL_VER_RES 200U

#define SCREEN_PARTIAL 1  // Use 10 for 1/10 screen partial buffer and 1 for full buffer
 

static const struct device *display_dev = DEVICE_DT_GET(DT_CHOSEN(zephyr_display));
static uint8_t buf[((PANEL_HOR_RES * PANEL_VER_RES) / 8 / SCREEN_PARTIAL) + 8U];
static uint8_t *buf_ptr = buf;
uint32_t delay = 5;

static uint32_t get_millis(void) {
    return (uint32_t)k_uptime_get();
}

void my_flush_cb(lv_display_t *disp, const lv_area_t *area, uint8_t *px_buf) {
    int32_t width = area->x2 - area->x1 + 1;
    int32_t height = area->y2 - area->y1 + 1;    

    struct display_buffer_descriptor desc = {
			.width = width,
			.height = height,
			.pitch = width, 
			.buf_size = (PANEL_HOR_RES * PANEL_VER_RES) / 8 / SCREEN_PARTIAL,
    };

    display_write(display_dev, area->x1, area->y1, &desc, buf_ptr);
    lv_display_flush_ready(disp);
}

int main(void) {
    if (!device_is_ready(display_dev)) {
        printk("E-paper device not ready!\n");
        return 0;
    }
    printk("Display device ready: %p\n", display_dev);  
    
    lv_init();
    lv_tick_set_cb(get_millis);

    lv_display_t *disp = lv_display_create(PANEL_HOR_RES, PANEL_VER_RES);


    lv_display_set_buffers(disp, buf, NULL, sizeof(buf), LV_DISPLAY_RENDER_MODE_FULL);

    lv_display_set_flush_cb(disp, my_flush_cb);

    lv_obj_t *label = lv_label_create(lv_screen_active());
    lv_label_set_text(label, "HI!");

    display_blanking_off(display_dev);

    while (1) {
        lv_timer_handler();
        k_msleep(delay);
    }

    return 0;
}
