CONFIG_H += $(USER_PATH)/splitkb/hlc_trackpoint/config.h
SRC += $(USER_PATH)/splitkb/hlc_trackpoint/hlc_trackpoint.c

# The TrackPoint is a pointing device, so its reports go over the split link like the Cirque's
POINTING_DEVICE_DRIVER = custom

PS2_ENABLE = yes
PS2_DRIVER = vendor
