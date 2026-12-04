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

#ifndef BOARD_WAVESHARE_RP2040_ZERO_CONFIG_H_
#define BOARD_WAVESHARE_RP2040_ZERO_CONFIG_H_

#define PROBE_IO_RAW
#define PROBE_CDC_UART

// PIO config (SWD on right edge header: GP2, GP3)
#define PROBE_SM 0
#define PROBE_PIN_OFFSET 2
#define PROBE_PIN_SWCLK (PROBE_PIN_OFFSET + 0) // GP2
#define PROBE_PIN_SWDIO (PROBE_PIN_OFFSET + 1) // GP3
// Target reset config (open-drain active-low)
#define PROBE_PIN_RESET 1                      // GP1

// UART config (UART1 on right edge header: GP4, GP5)
#define PROBE_UART_TX 4
#define PROBE_UART_RX 5
#define PROBE_UART_INTERFACE uart1
#define PROBE_UART_BAUDRATE 115200

// Onboard WS2812 RGB status LED (GP16 via waveshare_rp2040_zero.h)
#define PROBE_RGB_LED_PIN PICO_DEFAULT_WS2812_PIN
// Brightness level (0-255); 32 is clearly visible without excessive glare
#define PROBE_RGB_LED_BRIGHTNESS 32
// Color byte order: 0 = GRB (standard WS2812), 1 = RGB (some RP2040-Zero clones)
#define PROBE_RGB_LED_ORDER_RGB 0

// Keep <= 31 chars (USB string descriptor cap in usb_descriptors.c) and include "CMSIS-DAP"
#define PROBE_PRODUCT_STRING "RP2040-Zero Probe (CMSIS-DAP)"

#endif
