# Every build needs pointing enabled, so both halves have the same split transactions.
# The custom driver does nothing until a pointing module (Cirque, TrackPoint) sets its own.
POINTING_DEVICE_ENABLE = yes
POINTING_DEVICE_DRIVER = custom

# May need to be changed when adding more displays
QUANTUM_PAINTER_ENABLE = yes
QUANTUM_PAINTER_DRIVERS += st7789_spi surface

BACKLIGHT_ENABLE = yes
BACKLIGHT_DRIVER = pwm

VPATH += $(USER_PATH)/splitkb/
SRC += $(USER_PATH)/splitkb/halcyon.c
SRC += $(USER_PATH)/splitkb/halcyon_buttons.c
HALCONFDIR += $(USER_PATH)/splitkb/halconf.h
POST_CONFIG_H += $(USER_PATH)/splitkb/config.h

ifdef HLC_NONE
  include $(USER_PATH)/splitkb/hlc_none/rules.mk
endif

ifeq ($(filter 1, $(HLC_ENCODER) $(HLC_ENCODER_REV2)), 1)
  include $(USER_PATH)/splitkb/hlc_encoder/rules.mk
endif

ifdef HLC_TFT_DISPLAY
  include $(USER_PATH)/splitkb/hlc_tft_display/rules.mk
endif

ifdef HLC_CIRQUE_TRACKPAD
  include $(USER_PATH)/splitkb/hlc_cirque_trackpad/rules.mk
endif

ifdef HLC_2SWITCH
  include $(USER_PATH)/splitkb/hlc_2switch/rules.mk
endif

ifdef HLC_TRACKPOINT
  include $(USER_PATH)/splitkb/hlc_trackpoint/rules.mk
endif

HLC_OPTIONS := $(HLC_NONE) $(HLC_CIRQUE_TRACKPAD) $(HLC_ENCODER) $(HLC_TFT_DISPLAY) $(HLC_ENCODER_REV2) $(HLC_2SWITCH) $(HLC_TRACKPOINT)

ifeq ($(filter 1, $(HLC_OPTIONS)), )
$(error Halcyon_modules used but wrong or no module specified. Please specify one by adding `-e <module_name>=1` to your compile command where <module_name> can be: HLC_NONE, HLC_CIRQUE_TRACKPAD, HLC_ENCODER, HLC_ENCODER_REV2 or HLC_TFT_DISPLAY)
endif
