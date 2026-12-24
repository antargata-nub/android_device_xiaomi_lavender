#
# Copyright (C) 2018 The Xiaomi-SDM660 Project
#
# SPDX-License-Identifier: Apache-2.0
#

LOCAL_PATH := $(call my-dir)

ifeq ($(TARGET_DEVICE),lavender)
  subdir_makefiles=$(call first-makefiles-under,$(LOCAL_PATH))
  $(foreach mk,$(subdir_makefiles),$(info including $(mk) ...)$(eval include $(mk)))

# Make stops scanning at vendor/xiaomi/lavender/Android.mk. Include the nested
# camera port explicitly so its native library symlinks are installed.
ifneq ($(WITH_LAVENDER_LEICA_CAMERA),false)
include vendor/xiaomi/lavender/miuicamera/Android.mk
endif

include $(CLEAR_VARS)
endif
