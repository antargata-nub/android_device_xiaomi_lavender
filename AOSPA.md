# AOSPA (calcite / Android 17) port notes

This device tree was rebased from LineageOS 24.0 to **AOSPA calcite** while
keeping the existing Lineage-derived device/vendor/kernel layout.

## Build target

```bash
source build/envsetup.sh
lunch aospa_lavender-userdebug
m
```

Product name: `aospa_lavender` (Redmi Note 7 / `lavender`).

A local manifest with the required repositories is provided at the workspace
root in `local_manifests/aospa_lavender.xml`; place it under
`.repo/local_manifests/` before syncing. Its device/vendor/kernel revisions
still point at the pre-rebase branches until the `aospa/calcite-*` branches
are pushed to the remotes.

## Changes made

### `device/xiaomi/lavender`
- Added `aospa_lavender.mk` with the AOSPA product guard, product metadata,
  and AOSPA build fingerprint override
  (`V12.5.3.0.QFGCNXM` / `QKQ1.190910.002`).
- Updated `AndroidProducts.mk` to point at `aospa_lavender.mk`.
- Removed `lineage_lavender.mk`.
- `device.mk`: removed Lineage overlay path (`overlay-lineage`), removed the
  duplicate AOSP device block, and retained the Dolby inherit.
- `BoardConfig.mk`: removed the Lineage `project-set-path,qcom-camera` macro
  and switched to the merged kernel defconfig:
  `KERNEL_DEFCONFIG := vendor/xiaomi/lavender_defconfig`, which maps to
  `kernel/xiaomi/sdm660/arch/arm64/configs/vendor/xiaomi/lavender_defconfig`
  (888 lines) in AOSPA's kernel build.
- `extract-files.py`: updated `namespace_imports` for AOSPA paths.

### `device/xiaomi/sdm660-common`
- Removed `doze/` (XiaomiDoze) and `DeviceSettings/` because AOSPA does not
  provide `org.lineageos.settings.resources`; AOSPA's `ParanoidDoze` replaces
  XiaomiDoze.
- `sdm660.mk`:
  - Set product-phase platform vars required by AOSPA QCOM common:
    `TARGET_BOARD_PLATFORM := sdm660`, `TARGET_KERNEL_VERSION := 4.19`,
    `QCOM_BOARD_PLATFORMS += sdm660`,
    `TARGET_COMMON_QTI_COMPONENTS := av perf bt`.
  - Removed the Lineage `core_64_bit`, `full_base_telephony`, `embedded`, and
    `hardware/qcom-caf/common` inherits; kept `emulated_storage` and vendor
    inherits.
  - Replaced the 32-bit Lineage camera provider with AOSPA's
    `android.hardware.camera.provider@2.4-service`.
  - Replaced `XiaomiDoze` with `ParanoidDoze`.
  - Replaced the Lineage light service with AOSPA
    `android.hardware.light-service.xiaomi`; removed Lineage livedisplay
    services/config.
  - Removed Lineage libperfmgr power packages/copies; power is handled by the
    AOSPA QTI power HAL.
  - Removed product-phase `libinit` soong config; init lib is now set in
    `BoardConfigCommon.mk`.
  - Removed the `overlay-lineage` path.
  - Trimmed `PRODUCT_SOONG_NAMESPACES` to `sdm660-common`,
    `hardware/google/interfaces`, `hardware/xiaomi`, and
    `hardware/qcom/wlan/qcwcn`.
  - Removed `DeviceSettings` from `PRODUCT_PACKAGES`.
  - Removed `vendor.qti.hardware.memtrack-service`; no matching service is
    present in the AOSPA calcite sources and the device manifest does not
    declare memtrack.
  - DRM packages now match AOSPA devices: `android.hardware.drm@1.4.vendor`,
    `android.hardware.drm@latest-service.clearkey` (AOSPA `frameworks/av`
    phony that pulls in the `com.android.hardware.drm.clearkey` APEX), and
    `libdrm.vendor`. The local vendor tree already provides the Widevine
    `android.hardware.drm@1.4-service.widevine` blobs and sets
    `drm.service.enabled=true`.
  - WLAN packages include AOSPA's `android.hardware.wifi-service`,
    `android.hardware.wifi.supplicant-V1-ndk.vendor`,
    `vendor.qti.hardware.wifi.supplicant-V1-ndk.vendor`,
    `libwifi-hal-qcom`, `libwpa_client`, `hostapd`, `hostapd_cli`,
    `wpa_supplicant`, and `wpa_supplicant.conf`, with the
    `hardware/qcom/wlan/qcwcn` Soong namespace. Local hostapd/Wi-Fi configs are
    retained instead of inheriting the full AOSPA `qti-wlan` component because
    its per-platform `device/qcom/wlan/$(TARGET_BOARD_PLATFORM)/wlan.mk`
    (`sdm660`) is not present in the available AOSPA tree.
- `BoardConfigCommon.mk`:
  - Changed `TARGET_FS_CONFIG_GEN`, `DEVICE_FRAMEWORK_COMPATIBILITY_MATRIX_FILE`,
    `DEVICE_FRAMEWORK_MANIFEST_FILE`, and `DEVICE_MANIFEST_FILE` to `+=` so
    AOSPA product/board additions are preserved.
  - Removed `hardware/qcom-caf/common` VINTF matrix references; retained the
    Dolby include and VINTF entries.
  - SELinux uses AOSPA
    `vendor/aospa/sepolicy/libion/sepolicy.mk` plus the local common sepolicy
    directories; the obsolete `device/qcom/sepolicy-legacy-um/SEPolicy.mk` and
    Lineage libperfmgr sepolicy includes were removed.
  - Added `TARGET_INIT_VENDOR_LIB := //$(COMMON_PATH):libinit_sdm660` and
    `TARGET_RECOVERY_DEVICE_MODULES := libinit_sdm660`.
  - Switched kernel vars to `KERNEL_DEFCONFIG :=
    vendor/xiaomi/sdm660_defconfig`, `KERNEL_FULL_LLVM := true`,
    `KERNEL_LLVM_SUPPORT := true`; the lavender product overrides the defconfig
    to `vendor/xiaomi/lavender_defconfig`. Removed old Lineage kernel vars.
  - Removed `TARGET_PROVIDES_POWERHAL := true`.
  - Added `TARGET_HEALTH_CHARGING_CONTROL_SUPPORTS_BYPASS := false`.
  - WLAN: added `BOARD_HAS_QCOM_WLAN := true` and fully qualified the private
    driver libraries:
    `//hardware/qcom/wlan/qcwcn/wpa_supplicant_8_lib:lib_driver_cmd_qcwcn`.
  - A/B: the `ENABLE_AB` block is kept. AOSPA calcite does not set `ENABLE_AB`
    for this port, so `AB_OTA_UPDATER` resolves to `false` (non-A/B). Only
    enable the flow after verifying A/B partitions and recovery support.
- `Android.bp`: removed the missing `hardware/google/pixel` namespace import.
- `extract-files.py`: updated `namespace_imports` for AOSPA paths.

### Vendor blobs
- `vendor/xiaomi/sdm660-common/Android.bp`: pruned/repointed Soong namespace
  imports to repositories present in AOSPA:
  - removed `hardware/qcom-caf/common/libqti-perfd-client`,
    `hardware/qcom-caf/sdm660`, `hardware/qcom-caf/wlan`,
    `vendor/qcom/opensource/commonsys/display`,
    `vendor/qcom/opensource/commonsys-intf/display`,
    `vendor/qcom/opensource/dataservices`, `vendor/qcom/opensource/display`;
  - changed `vendor/qcom/opensource/data-ipa-cfg-mgr-legacy-um` to
    `vendor/qcom/opensource/data-ipa-cfg-mgr-legacy`;
  - kept `device/xiaomi/sdm660-common` and `hardware/xiaomi` (the removed
    display paths do not define AOSPA `soong_namespace` modules).

## Platform notes

- `hardware/xiaomi` must come from `AOSPA/android_hardware_xiaomi@calcite`
  (the Lineage fork uses different HAL expectations and `hardware/xiaomi` is
  not present in the AOSPA calcite manifest).
- AOSPA calcite `hardware/interfaces` provides the legacy HIDL audio modules
  used by `sdm660.mk`. QCOM audio/media sources come from CodeLinaro through
  the main AOSPA manifest, so the local manifest must not substitute the old
  Lineage CAF repositories.
- AOSPA calcite provides `vendor.lineage.health-service.default` through
  `vendor/aospa`, and the Xiaomi light service through
  `AOSPA/android_hardware_xiaomi`; the obsolete legacy-UM sepolicy include is
  not required.
- The rebased tree has not been compiled yet in this environment (no full
  AOSPA/CLO source tree is available). The merged kernel defconfig file is
  currently untracked and must be committed and pushed with the kernel branch.
- Dolby support is enabled via `vendor/lunaris/dolby` (`antargata-nub/vendor_lunaris_dolby`
  @ `main`): `device.mk` inherits `vendor/lunaris/dolby/dolby.mk` and
  `BoardConfigCommon.mk` includes `vendor/lunaris/dolby/BoardConfigDolby.mk`.
- `vendor/xiaomi/MiuiCamera` is optional and not included by default.
- `local_manifests/aospa_lavender.xml` still references pre-rebase remote
  revisions; update those branches after pushing the rebased repositories.
