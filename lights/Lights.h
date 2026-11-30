/*
 * Copyright (C) 2020 The Android Open Source Project
 * Copyright (C) 2020-2021 The LineageOS Project
 *
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <aidl/android/hardware/light/BnLights.h>
#include <hardware/hardware.h>
#include <hardware/lights.h>

#include <array>
#include <cstdint>
#include <functional>
#include <map>
#include <sstream>
#include <string>
#include <vector>

namespace aidl {
namespace android {
namespace hardware {
namespace light {

class Lights : public BnLights {
  public:
    Lights();
    ndk::ScopedAStatus setLightState(int id, const HwLightState& state) override;
    ndk::ScopedAStatus getLights(std::vector<HwLight>* lights) override;

  private:
    void setLightBacklight(int id, const HwLightState& state);
    void setLightButtons(int id, const HwLightState& state);
    void setLightNotification(int id, const HwLightState& state);
    void applyNotificationState(const HwLightState& state);

    uint32_t max_button_brightness_;
    uint32_t max_led_brightness_;
    uint32_t max_screen_brightness_;

    // The backlight node actually used by this kernel/init.rc is
    // /sys/class/backlight/panel0-backlight/brightness. Keep the legacy LED
    // class node as a fallback for older kernels.
    std::string backlight_path_;
    std::string backlight_max_path_;

    std::map<int, std::function<void(int id, const HwLightState&)>> mLights;
    std::vector<HwLight> mAvailableLights;

    // Keep sorted in the order of importance.
    std::array<std::pair<int, HwLightState>, 2> notif_states_ = {{
            {(int)LightType::NOTIFICATIONS, {}},
            {(int)LightType::BATTERY, {}},
    }};

    std::vector<std::string> buttons_;
};

}  // namespace light
}  // namespace hardware
}  // namespace android
}  // namespace aidl
