// Copyright 2026 splitkb.com (support@splitkb.com)
// SPDX-License-Identifier: GPL-2.0-or-later

// TrackPoint on the VIK connector, as a custom pointing device driver.
//
// QMK's PS2_MOUSE_ENABLE sends its reports straight to the host, so it only works
// on the half that is plugged into USB. Going through the pointing device framework
// lets the split transport carry the reports, so the TrackPoint works on either half.

#include QMK_KEYBOARD_H
#include "ps2.h"
#include "pointing_device.h"

#define TP_CMD_RESET 0xFF
#define TP_CMD_SET_DEFAULTS 0xF6
#define TP_CMD_ENABLE_DATA_REPORTING 0xF4
#define TP_CMD_SET_STREAM_MODE 0xEA
#define TP_BAT_OK 0xAA

// Byte 0 of a standard 3 byte PS/2 mouse packet
#define TP_PACKET_BUTTONS 0x07
#define TP_PACKET_ALWAYS_ONE 0x08
#define TP_PACKET_X_SIGN 0x10
#define TP_PACKET_Y_SIGN 0x20
#define TP_PACKET_X_OVERFLOW 0x40
#define TP_PACKET_Y_OVERFLOW 0x80

static bool tp_ready = false;

// There are no physical pull-ups on CLK and DATA, and PS/2 only ever pulls the lines low.
// Use the RP2040's internal pull-ups (around 50k) instead, and turn off the default pull-down.
#define TP_PAD_PDE (1U << 2)
#define TP_PAD_PUE (1U << 3)
static void tp_enable_pull_up(pin_t pin) {
    PADS_BANK0->GPIO[pin] = (PADS_BANK0->GPIO[pin] & ~TP_PAD_PDE) | TP_PAD_PUE;
}

// Waits for the self test result the TrackPoint sends after a reset
static bool tp_wait_for_bat(uint16_t timeout_ms) {
    uint16_t start = timer_read();
    while (timer_elapsed(start) < timeout_ms) {
        ps2_error    = PS2_ERR_NONE;
        uint8_t data = ps2_host_recv_response(); // Waits up to 100 ms
        if (ps2_error == PS2_ERR_NONE && data == TP_BAT_OK) {
            ps2_host_recv_response(); // Device ID, 0x00 for a mouse
            return true;
        }
    }
    return false;
}

static bool tp_send(uint8_t command) {
    ps2_error = PS2_ERR_NONE;
    return ps2_host_send(command) == PS2_ACK && ps2_error == PS2_ERR_NONE;
}

static void tp_flush(void) {
    while (pbuf_has_data()) {
        ps2_host_recv();
    }
}

void pointing_device_driver_init(void) {
    // RESET is active high: hold the TrackPoint in reset, then let it start
    gpio_set_pin_output(HLC_TRACKPOINT_RESET_PIN);
    gpio_write_pin_high(HLC_TRACKPOINT_RESET_PIN);
    wait_ms(HLC_TRACKPOINT_RESET_TIME);
    gpio_write_pin_low(HLC_TRACKPOINT_RESET_PIN);

    ps2_host_init();
    tp_enable_pull_up(PS2_CLOCK_PIN);
    tp_enable_pull_up(PS2_DATA_PIN);

    // Self test after the reset pin is released
    tp_wait_for_bat(HLC_TRACKPOINT_BAT_TIMEOUT);
    tp_flush();

    // Reset again over PS/2, so it also works if the reset pin did nothing
    if (!tp_send(TP_CMD_RESET) || !tp_wait_for_bat(HLC_TRACKPOINT_BAT_TIMEOUT)) {
        dprintf("trackpoint: no response to reset\n");
        return;
    }

    tp_send(TP_CMD_SET_DEFAULTS);
    tp_send(TP_CMD_SET_STREAM_MODE);
    tp_ready = tp_send(TP_CMD_ENABLE_DATA_REPORTING);

    dprintf("trackpoint: %s\n", tp_ready ? "ready" : "failed to enable data reporting");
}

// Converts a 9 bit PS/2 value (sign bit in byte 0) to a signed value
static int16_t tp_axis(uint8_t value, bool negative, bool overflow) {
    int16_t v = negative ? (int16_t)value - 256 : (int16_t)value;
    if (overflow) {
        v = negative ? -255 : 255;
    }
    return v;
}

static mouse_xy_report_t tp_clamp(int32_t v) {
    return v < -MOUSE_REPORT_XY_MAX ? -MOUSE_REPORT_XY_MAX : (v > MOUSE_REPORT_XY_MAX ? MOUSE_REPORT_XY_MAX : v);
}

report_mouse_t pointing_device_driver_get_report(report_mouse_t mouse_report) {
    if (!tp_ready) {
        return mouse_report;
    }

    int32_t x = 0;
    int32_t y = 0;

    while (pbuf_has_data()) {
        ps2_error      = PS2_ERR_NONE;
        uint8_t status = ps2_host_recv();

        // Bit 3 is always set in the first byte; skip bytes until the packets line up again
        if (ps2_error != PS2_ERR_NONE || !(status & TP_PACKET_ALWAYS_ONE)) {
            continue;
        }

        uint8_t dx = ps2_host_recv_response();
        uint8_t dy = ps2_host_recv_response();
        if (ps2_error != PS2_ERR_NONE) {
            break;
        }

        x += tp_axis(dx, status & TP_PACKET_X_SIGN, status & TP_PACKET_X_OVERFLOW);
        y += tp_axis(dy, status & TP_PACKET_Y_SIGN, status & TP_PACKET_Y_OVERFLOW);

        // Buttons wired to the TrackPoint itself (if any) next to the keymap's mouse buttons
        mouse_report.buttons = (mouse_report.buttons & ~TP_PACKET_BUTTONS) | (status & TP_PACKET_BUTTONS);
    }

    // The TrackPoint is mounted upside down, which flips both axes. PS/2 also counts Y the
    // other way round from HID, which flips Y back, so only X needs flipping.
    x = -x;

    // The master always rotates the left half's report 180 degrees, as it expects the
    // left Cirque trackpad (mounted upside down) there. Undo that for the TrackPoint.
    if (is_keyboard_left() && !is_keyboard_master()) {
        x = -x;
        y = -y;
    }

    mouse_report.x = tp_clamp(x * HLC_TRACKPOINT_MULTIPLIER);
    mouse_report.y = tp_clamp(y * HLC_TRACKPOINT_MULTIPLIER);
    return mouse_report;
}

uint16_t pointing_device_driver_get_cpi(void) {
    return 0;
}

void pointing_device_driver_set_cpi(uint16_t cpi) {}
