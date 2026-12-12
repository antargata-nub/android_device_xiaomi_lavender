Copyright (C) 2019 Android Open Source Project

The Redmi Note 7 (codenamed _"lavender"_) is a high-end mid-range smartphone from Xiaomi.

Xiaomi Redmi Note 7 was announced and released in January 2019.

## Device specifications

| Device       | Xiaomi Redmi Note 7                             |
| -----------: | :---------------------------------------------- |
| SoC          | Qualcomm SDM660 Snapdragon 660                  |
| CPU          | 8x Qualcomm® Kryo™ 260 up to 1.8GHz             |
| GPU          | Adreno 512                                      |
| Memory       | 3GB / 4GB RAM (LPDDR4X)                         |
| Shipped Android version | 9.0.0                                |
| Storage      | 64GB eMMC 5.1 flash storage                     |
| Battery      | Non-removable Li-Po 4000 mAh                    |
| Dimensions   | 159.21 x 75.21 x 8.1 mm                         |
| Display      | 2340 x 1080 (19.5:9), 6.3 inch                  |
| Rear camera 1 | 12 MP, f/2.2, (wide), 1/2.9", 1.25µm, PDAF (Indian) or 48 MP, f/1.8, (wide), 1/2", 0.8µm, PDAF (Indian/Global)    | 
| Rear camera 2 | 2 MP, f/2.4, depth sensor or 5 MP, f/2.2, depth sensor                    |
| Front camera | 13 MP, f/2.0, 1.12µm|

## Device picture

![Xiaomi Redmi Note 7](https://i01.appmifile.com/webfile/globalimg/products/pc/redmi-note7/gallery1-2.jpg)

## Leica Camera on Android 13

The device tree enables a lavender-only Leica Universal 5.0 Beta 8.3 integration.
Sync the accompanying vendor port to `vendor/xiaomi/lavender/miuicamera` and fetch
its Git LFS objects before building. This is a separate repository; pushing this
device tree alone does not include the APK or the vendor port changes.

The integration is inherited only by lavender. Its namespace, properties, overlay
and SELinux policy are not added to `sdm660-common` or other products. To build
with Aperture instead, set `WITH_LAVENDER_LEICA_CAMERA=false`.

See the vendor port's `README.md` for build requirements, device test coverage and
log collection. Runtime operation, including portrait, night and 48 MP modes,
must be verified on the physical device after flashing the complete ROM.

Rear video EIS uses the existing QCamera EIS 2.0 implementation. The vendor
properties select `persist.vendor.camera.is_type=4` and
`persist.vendor.camera.is_type_preview=4`; the HAL3 capability flag is initialized
and reset before querying sensor support. Matching Leica resource defaults enable
normal video stabilization. Test rear 1080p30 after flashing, and check persistent
property values when upgrading an older build. The vendor port's `CHANGELOG.md`
and `BLOB_AUDIT.md` record both repositories' changes and blob provenance.

The device `Android.mk` explicitly includes the camera port's Make rules so its
MiuiExtraPhoto and calibration library symlinks are installed despite the parent
vendor repository's `Android.mk` stopping the automatic directory scan.
