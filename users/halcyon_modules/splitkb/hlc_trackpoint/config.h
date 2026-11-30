// Copyright 2024 splitkb.com (support@splitkb.com)
// SPDX-License-Identifier: GPL-2.0-or-later

// Any QMK options should go here

#pragma once

#define HLC_TRACKPOINT

#define PS2_DATA_PIN 16
#define PS2_CLOCK_PIN 17

// RESET on VIK GPIO1
#define HLC_TRACKPOINT_RESET_PIN 27
#define HLC_TRACKPOINT_RESET_TIME 600 // ms
#define HLC_TRACKPOINT_BAT_TIMEOUT 1000 // ms

#ifndef HLC_TRACKPOINT_MULTIPLIER
#    define HLC_TRACKPOINT_MULTIPLIER 1
#endif
