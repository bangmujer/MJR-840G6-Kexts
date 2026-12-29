<p align="center">
  <img src="https://img.shields.io/badge/MJR-840G6%20Kexts-1f6feb?style=for-the-badge" alt="MJR 840G6 Kexts">
</p>

<h1 align="center">MJR-840G6-Kexts</h1>

<p align="center"><em>AirDrop, kamera, dan mic yang katanya tidak bisa — sekarang bisa.</em></p>

<p align="center">
  <a href="https://github.com/bangmujer/MJR-840G6-Kexts/releases"><img src="https://img.shields.io/github/v/release/bangmujer/MJR-840G6-Kexts?style=flat-square&color=1f6feb" alt="Latest release"></a>
  <img src="https://img.shields.io/badge/macOS-26.4-black?style=flat-square&logo=apple" alt="macOS 26.4">
  <img src="https://img.shields.io/badge/HP-EliteBook%20840%20G6-0096d6?style=flat-square" alt="HP EliteBook 840 G6">
  <img src="https://img.shields.io/badge/license-GPLv2%20%2B%20BSD--3--Clause-green?style=flat-square" alt="License">
</p>

<p align="center">
  Kext fixes by <strong>MJR</strong> untuk HP EliteBook 840 G6 di macOS 26.4.<br>
  ForbiddenItlwm fork (AirDrop/Handoff/Instant Hotspot di Intel AX200), HPQuantaUVCFix (kamera), IntelSSTDMIC (mic internal).
</p>

---

## Status

| Fix | Status | Bukti |
| --- | --- | --- |
| AirDrop native (Intel AX200) | ✅ | Device-confirmed 2026-12-29 |
| Handoff / Universal Clipboard | ✅ | Copy iPhone → paste Mac, 2026-12-29 |
| Instant Hotspot auto-join | ✅ | Nyambung sendiri ke hotspot iPhone, 2026-12-29 |
| Kamera internal Quanta `0408:5343` | ✅ | Photo Booth terang, 2026-12-27 |
| Mic internal ALC215 layout 6 | ✅ | Voice Memos −17,9 dB, 2026-12-27 |
| Wi-Fi stabilitas | ⚠️ | Putus ~30 detik berkala hanya di 2,4 GHz; di 5 GHz stabil (device-confirmed 2026-12-29) |

## Isi repo

### 1. ForbiddenItlwm-MJR — AirDrop di Intel Wi-Fi

Fork dari [retropineaple/ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm) (upstream target macOS 26.7.x), di-port ke **macOS 26.4** oleh MJR:

- `BTLEAdvFixup/BTLEAdvPatches.hpp` — pola byte `bluetoothd` 26.4 + tiga IRK wrapper (`irkAdd/Remove/Clear264`, opcode `0xFCE9`) untuk Instant Hotspot.
- `ForbiddenItlwm/AWDLBuildGuard.cpp` — guard fix, boot tidak lagi hang di `ifnet_attach gif0`.
- `tools/build-cross.py` — cross-build di luar Xcode.
- README upstream asli: [`docs/UPSTREAM-README.md`](docs/UPSTREAM-README.md).

Boot-args yang dipakai di mesin tes:

```
-btleadv -itlawdlanybuild -btleadvnodupfilter -btleadvlocalkeys -btleadvirklist
itlwm_scanout=240 itlwm_lqmint=10 -itlawdlunassoc -itlwmlidwake
```

Jangan tambah `-btleadvswirk` di AX200 (`8087:0029`) — itu untuk `8087:0AAA` dan merusak mesin ini. Sebelum update macOS, boot sekali tanpa flag `-btleadv*`.

### 2. HPQuantaUVCFix — kamera internal

Di [`extras/HPQuantaUVCFix`](extras/HPQuantaUVCFix). Kamera Quanta UVC 1.5 menjawab probe 48 byte, macOS minta 34 byte, preview hitam. Plugin ini mengembalikan prefix 34 byte. Matikan dengan `-hpquantauvcoff`.

### 3. IntelSSTDMIC — mic internal

Di [`extras/IntelSSTDMIC`](extras/IntelSSTDMIC). Mic PDM ALC215 di DSP Intel SST, layout 6: boot-arg `-sstdmiclayout=6`, `alcid=18` dipertahankan. Catatan MJR: [`extras/IntelSSTDMIC/MJR-NOTES.md`](extras/IntelSSTDMIC/MJR-NOTES.md).

## Cara pakai

1. Download zip dari [Releases](https://github.com/bangmujer/MJR-840G6-Kexts/releases) — isinya `ForbiddenItlwm.kext`, `BTLEAdvFixup.kext`, `HPQuantaUVCFix.kext`, `IntelSSTDMIC.kext` persis dari EFI yang work.
2. Backup EFI dulu. Tes dari rescue EFI (`EFI-backup`) sebelum promosi ke EFI utama.
3. Matikan injeksi legacy Wi-Fi stack OCLP (`IOSkywalkFamily`/`IO80211FamilyLegacy`) saat memakai ForbiddenItlwm.
4. Pasang boot-args di atas, reboot, tes AirDrop/Handoff/kamera/mic.

## Build dari source

1. Firmware Intel tidak di-vendor: salin `itlwm/firmware/*.ucode` dari upstream (lihat `itlwm/firmware/README.md`), firmware SOF mic dari upstream IntelSSTDMIC.
2. Sediakan `MacKernelSDK` di root repo.
3. Xcode seperti dokumentasi upstream, atau `tools/build-cross.py --target tahoe`.

## Credits

- [retropineaple](https://github.com/retropineaple) — ForbiddenItlwm / BTLEAdvFixup upstream
- OpenIntelWireless / zxystd — fondasi itlwm
- Qonfused — pola AzureWaveUVCFix (kamera)
- qqaoshi888 — TGLDmicEx, asal IntelSSTDMIC; Konstantinos (labrouss) & kontributor TGLDmic
- Cory Bennett — copyright HPQuantaUVCFix
- **MJR** — port 26.4, IRK wrappers, AWDL guard, kamera/mic config, testing 840 G6

## Disclaimer

Driver eksperimental untuk hardware milik sendiri. Selalu simpan rescue EFI di USB. Wi-Fi putus berkala hanya di 2,4 GHz (5 GHz stabil) adalah known issue, bukan ditutup-tutupi.

## License

- ForbiddenItlwm/BTLEAdvFixup: **GPLv2** seperti upstream — [`LICENSE`](LICENSE).
- HPQuantaUVCFix & IntelSSTDMIC: **BSD-3-Clause** masing-masing — lihat `LICENSE` di folder extras-nya.
- Firmware Intel/SOF: lisensi masing-masing pemiliknya.
