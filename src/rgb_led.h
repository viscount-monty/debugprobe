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

#ifndef RGB_LED_H_
#define RGB_LED_H_

#include <stdbool.h>
#include "probe_config.h"

#ifdef PROBE_RGB_LED_PIN

void rgb_led_init(void);
void rgb_led_set_cdc_connected(bool connected);
void rgb_led_set_uart_activity(bool tx_active, bool rx_active);
void rgb_led_set_tx(bool active);
void rgb_led_set_rx(bool active);
void rgb_led_set_suspended(bool suspended);

#else

static inline void rgb_led_init(void) {}
static inline void rgb_led_set_cdc_connected(bool connected) { (void)connected; }
static inline void rgb_led_set_uart_activity(bool tx_active, bool rx_active) {
    (void)tx_active;
    (void)rx_active;
}
static inline void rgb_led_set_tx(bool active) { (void)active; }
static inline void rgb_led_set_rx(bool active) { (void)active; }
static inline void rgb_led_set_suspended(bool suspended) { (void)suspended; }

#endif

#endif
