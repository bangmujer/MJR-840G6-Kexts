<h1 align="center">MJR-840G6-Kexts</h1>

<p align="center">
  <a href="https://github.com/bangmujer/MJR-840G6-Kexts/releases"><img src="https://img.shields.io/github/v/release/bangmujer/MJR-840G6-Kexts?style=flat-square&color=1f6feb" alt="Latest release"></a>
  <img src="https://img.shields.io/badge/macOS-26.4-black?style=flat-square&logo=apple" alt="macOS 26.4">
  <img src="https://img.shields.io/badge/HP-EliteBook%20840%20G6-0096d6?style=flat-square" alt="HP EliteBook 840 G6">
  <img src="https://img.shields.io/badge/license-GPLv2%20%2B%20BSD--3--Clause-green?style=flat-square" alt="License">
</p>

Kernel extensions for the HP EliteBook 840 G6 running macOS 26.4 with an Intel AX200 wireless card. This repository collects the fixes required to enable AirDrop, the internal camera, and the internal microphone on this machine.

## Status

All features below were verified on physical hardware on 29 December 2026.

| Feature | Status |
| --- | --- |
| AirDrop | Working |
| Handoff / Universal Clipboard | Working |
| Instant Hotspot | Working, automatic join |
| Internal camera (Quanta `0408:5343`) | Working |
| Internal microphone (ALC215) | Working, layout 6 |
| Wi-Fi | Stable on 5 GHz. Periodic drops on 2.4 GHz remain under investigation |
| OpenCore picker theme | MJR-Dev, full-screen circuit background, blue icons |

## Components

### ForbiddenItlwm (MJR fork)

A fork of [retropineaple/ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm). Upstream targets macOS 26.7; this fork ports the required `bluetoothd` patterns to macOS 26.4:

- `BTLEAdvFixup/BTLEAdvPatches.hpp` — macOS 26.4 `bluetoothd` byte patterns and IRK wrappers for Instant Hotspot.
- `ForbiddenItlwm/AWDLBuildGuard.cpp` — AWDL guard fix; without it, boot hangs on this machine.
- `tools/build-cross.py` — cross-build script used for the release binaries.

Boot arguments used on the reference machine:

```
-btleadv -itlawdlanybuild -btleadvnodupfilter -btleadvlocalkeys -btleadvirklist
itlwm_scanout=240 itlwm_lqmint=10 -itlawdlunassoc -itlwmlidwake
```

Do not add `-btleadvswirk` on the AX200. That flag targets a different controller (`8087:0AAA`) and breaks functionality here. Before a macOS update, boot once without the `-btleadv*` flags.

### HPQuantaUVCFix

Located in `extras/HPQuantaUVCFix`. The camera returns a 48-byte UVC probe response where macOS expects 34 bytes, resulting in a black preview. This kext returns the first 34 bytes. It can be disabled with `-hpquantauvcoff` for comparison.

### IntelSSTDMIC

Located in `extras/IntelSSTDMIC`. The internal microphone is attached to the Intel SST DSP rather than the ALC215 codec, so it is not detected by macOS by default. Use layout 6 with `-sstdmiclayout=6` and keep `alcid=18`.

## Installation

1. Download the kext archive from [Releases](https://github.com/bangmujer/MJR-840G6-Kexts/releases). It contains the exact binaries running on the reference machine.
2. Back up the existing EFI first. Test from a backup EFI and move to the primary EFI only after verification.
3. Disable any OCLP legacy Wi-Fi injection (`IOSkywalkFamily` / `IO80211FamilyLegacy`). ForbiddenItlwm is incompatible with that stack.
4. Apply the boot arguments above, reboot, and verify each feature.

## OpenCore Theme (MJR-Dev)

Located in `extras/opencore-theme/MJR/MJR-Dev`. This is the boot picker theme used on the reference machine: a blue circuit background (full-screen at 1920×1080, with a 3840×2160 Retina variant in the same `.icns`) and matching blue icons for macOS, Recovery, Shell, Reset NVRAM, and Windows.

To install, copy the `MJR` folder into `EFI/OC/Resources/Image/` on the EFI partition, then set the following in `config.plist`:

```xml
<key>Misc</key>
<dict>
    <key>Boot</key>
    <dict>
        <key>HideAuxiliary</key>
        <true/>
        <key>PickerVariant</key>
        <string>MJR\MJR-Dev</string>
        <key>Timeout</key>
        <integer>5</integer>
    </dict>
</dict>
```

`Timeout` is the picker countdown in seconds before the default entry boots. `HideAuxiliary` keeps auxiliary entries (Shell, Reset NVRAM, backup EFI) hidden; press Space in the picker to reveal them. The theme requires OpenCanopy; set `Misc > Boot > PickerMode` to `External` and ensure the `OpenCanopy.efi` driver is present and enabled.

Theme design and icons by [MJR](https://github.com/bangmujer).

## Building from Source

Intel firmware is not vendored in this repository. Obtain it from upstream as described in `itlwm/firmware/README.md`, and place [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK) at the repository root. Build with Xcode as upstream does, or with `tools/build-cross.py --target tahoe`.

## Credits

- [retropineaple](https://github.com/retropineaple) — [ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm) and BTLEAdvFixup, the basis of this fork.
- [OpenIntelWireless](https://github.com/OpenIntelWireless) / [zxystd](https://github.com/zxystd) — [itlwm](https://github.com/OpenIntelWireless/itlwm), the Intel Wi-Fi driver.
- [Qonfused (Cory Bennett)](https://github.com/Qonfused) — [AzureWaveUVCFix](https://github.com/Qonfused/AzureWaveUVCFix), the pattern followed by the camera fix.
- [qqaoshi888](https://github.com/qqaoshi888) — [IntelSSTDMIC](https://github.com/qqaoshi888/IntelSSTDMIC) and [TGLDmicEx](https://github.com/qqaoshi888/TGLDmicEx).
- [labrouss](https://github.com/labrouss) — [TGLDmic](https://github.com/labrouss/TGLDmic).
- [acidanthera](https://github.com/acidanthera) — [Lilu](https://github.com/acidanthera/Lilu) and [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK).
- [thesofproject](https://github.com/thesofproject) — [sof-bin](https://github.com/thesofproject/sof-bin), SOF firmware for the microphone.
- [MJR](https://github.com/bangmujer) — macOS 26.4 port, IRK wrappers, AWDL guard, camera/microphone configuration, MJR-Dev picker theme, and hardware testing on the 840 G6.

## License

ForbiddenItlwm and BTLEAdvFixup are licensed under GPLv2, following upstream. See [LICENSE](LICENSE). HPQuantaUVCFix and IntelSSTDMIC are licensed under BSD-3-Clause; their license texts are in their respective directories. Intel and SOF firmware remain under their owners' licenses.

Use on hardware you own, at your own risk. Keep a rescue EFI on USB media.
