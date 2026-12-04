/*
 * The MIT License (MIT)
 *
 * Copyright (c) 2023 Raspberry Pi (Trading) Ltd.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 *
 */

#include "rgb_led.h"

#ifdef PROBE_RGB_LED_PIN

#include <stdint.h>
#include "pico/critical_section.h"
#include "hardware/pio.h"
#include "ws2812.pio.h"

#ifndef PROBE_RGB_LED_BRIGHTNESS
#define PROBE_RGB_LED_BRIGHTNESS 32
#endif

#ifndef PROBE_RGB_LED_ORDER_RGB
#define PROBE_RGB_LED_ORDER_RGB 0
#endif

#define WS2812_FREQ_HZ 800000.0f

static PIO const rgb_pio = pio1;
static uint rgb_sm;
static bool rgb_initted;
static critical_section_t rgb_cs;

static struct {
    bool cdc_connected;
    bool tx_active;
    bool rx_active;
    bool usb_suspended;
    uint32_t last_word;
} rgb_state;

static inline uint32_t rgb_pack_word(uint8_t r, uint8_t g, uint8_t b) {
#if PROBE_RGB_LED_ORDER_RGB
    uint32_t color = ((uint32_t)r << 16) | ((uint32_t)g << 8) | (uint32_t)b;
#else
    uint32_t color = ((uint32_t)g << 16) | ((uint32_t)r << 8) | (uint32_t)b;
#endif
    return color << 8u;
}

static uint32_t rgb_compute_word_locked(void) {
    const uint8_t b = (uint8_t)PROBE_RGB_LED_BRIGHTNESS;

    if (rgb_state.usb_suspended) {
        return rgb_pack_word(0, 0, 0);
    }
    if (!rgb_state.cdc_connected) {
        // Red: serial port not currently open on host
        return rgb_pack_word(b, 0, 0);
    }
    if (rgb_state.tx_active || rgb_state.rx_active) {
        return rgb_pack_word(
            0,
            rgb_state.tx_active ? b : 0, // Green: TX activity
            rgb_state.rx_active ? b : 0  // Blue: RX activity (Cyan when both)
        );
    }
    // Yellow: serial port open on host and idle (warm yellow distinct from TX Green)
    uint8_t yellow_g = (b > 1u) ? (uint8_t)(b / 2u) : b;
    return rgb_pack_word(b, yellow_g, 0);
}

static void rgb_refresh_locked(void) {
    uint32_t word = rgb_compute_word_locked();
    if (word != rgb_state.last_word && !pio_sm_is_tx_fifo_full(rgb_pio, rgb_sm)) {
        pio_sm_put(rgb_pio, rgb_sm, word);
        rgb_state.last_word = word;
    }
}

void rgb_led_init(void) {
    if (rgb_initted) {
        return;
    }

    int sm = pio_claim_unused_sm(rgb_pio, false);
    if (sm < 0 || !pio_can_add_program(rgb_pio, &ws2812_program)) {
        if (sm >= 0) {
            pio_sm_unclaim(rgb_pio, (uint)sm);
        }
        return;
    }

    rgb_sm = (uint)sm;
    uint offset = pio_add_program(rgb_pio, &ws2812_program);
    ws2812_program_init(rgb_pio, rgb_sm, offset, PROBE_RGB_LED_PIN, WS2812_FREQ_HZ);

    critical_section_init(&rgb_cs);
    rgb_initted = true;

    critical_section_enter_blocking(&rgb_cs);
    rgb_state.cdc_connected = false;
    rgb_state.tx_active = false;
    rgb_state.rx_active = false;
    rgb_state.usb_suspended = false;
    rgb_state.last_word = UINT32_MAX; // Sentinel != any valid (color << 8)
    rgb_refresh_locked();
    critical_section_exit(&rgb_cs);
}

void rgb_led_set_cdc_connected(bool connected) {
    if (!rgb_initted) {
        return;
    }
    critical_section_enter_blocking(&rgb_cs);
    rgb_state.cdc_connected = connected;
    if (!connected) {
        rgb_state.tx_active = false;
        rgb_state.rx_active = false;
    }
    rgb_refresh_locked();
    critical_section_exit(&rgb_cs);
}

void rgb_led_set_uart_activity(bool tx_active, bool rx_active) {
    if (!rgb_initted) {
        return;
    }
    critical_section_enter_blocking(&rgb_cs);
    rgb_state.tx_active = tx_active;
    rgb_state.rx_active = rx_active;
    rgb_refresh_locked();
    critical_section_exit(&rgb_cs);
}

void rgb_led_set_tx(bool active) {
    if (!rgb_initted) {
        return;
    }
    critical_section_enter_blocking(&rgb_cs);
    rgb_state.tx_active = active;
    rgb_refresh_locked();
    critical_section_exit(&rgb_cs);
}

void rgb_led_set_rx(bool active) {
    if (!rgb_initted) {
        return;
    }
    critical_section_enter_blocking(&rgb_cs);
    rgb_state.rx_active = active;
    rgb_refresh_locked();
    critical_section_exit(&rgb_cs);
}

void rgb_led_set_suspended(bool suspended) {
    if (!rgb_initted) {
        return;
    }
    critical_section_enter_blocking(&rgb_cs);
    rgb_state.usb_suspended = suspended;
    rgb_refresh_locked();
    critical_section_exit(&rgb_cs);
}

#else
typedef int rgb_led_unused_t;
#endif
