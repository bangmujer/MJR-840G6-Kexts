<h1 align="center">MJR-840G6-Kexts</h1>

<p align="center">
  <a href="https://github.com/bangmujer/MJR-840G6-Kexts/releases"><img src="https://img.shields.io/github/v/release/bangmujer/MJR-840G6-Kexts?style=flat-square&color=1f6feb" alt="Latest release"></a>
  <img src="https://img.shields.io/badge/macOS-26.4-black?style=flat-square&logo=apple" alt="macOS 26.4">
  <img src="https://img.shields.io/badge/HP-EliteBook%20840%20G6-0096d6?style=flat-square" alt="HP EliteBook 840 G6">
  <img src="https://img.shields.io/badge/license-GPLv2%20%2B%20BSD--3--Clause-green?style=flat-square" alt="License">
</p>

Ini kext yang saya pakai sendiri di HP EliteBook 840 G6, macOS 26.4, Wi-Fi Intel AX200.
Isinya tiga hal yang dulu tidak jalan di laptop ini: AirDrop, kamera, mic.
Sekarang tiga-tiganya jalan. Saya taruh di sini biar gampang update dan tidak hilang.

## Status di mesin saya

| Fitur | Keadaan |
| --- | --- |
| AirDrop | Jalan, dites 29 Des 2026 |
| Handoff / Universal Clipboard | Jalan, copy di iPhone paste di Mac |
| Instant Hotspot | Jalan, nyambung sendiri ke hotspot iPhone |
| Kamera internal Quanta `0408:5343` | Jalan sejak 27 Des 2026 |
| Mic internal ALC215 | Jalan, layout 6 |
| Wi-Fi | Di 5 GHz stabil. Di 2,4 GHz masih putus-putus, ini PR-nya |

## Isinya

### ForbiddenItlwm versi MJR

Fork dari [retropineaple/ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm).
Upstream-nya untuk macOS 26.7, laptop saya masih 26.4, jadi pola `bluetoothd`-nya saya port sendiri:

- `BTLEAdvFixup/BTLEAdvPatches.hpp` — pola byte bluetoothd 26.4, plus IRK wrapper buat Instant Hotspot.
- `ForbiddenItlwm/AWDLBuildGuard.cpp` — tanpa ini boot hang.
- `tools/build-cross.py` — build tanpa Xcode, ini yang saya pakai.

Boot-args di mesin saya:

```
-btleadv -itlawdlanybuild -btleadvnodupfilter -btleadvlocalkeys -btleadvirklist
itlwm_scanout=240 itlwm_lqmint=10 -itlawdlunassoc -itlwmlidwake
```

Catatan: jangan tambah `-btleadvswirk` di AX200. Itu buat kartu lain (`8087:0AAA`), di sini malah rusak.
Kalau mau update macOS, boot sekali tanpa flag `-btleadv*` dulu.

### HPQuantaUVCFix

Di `extras/HPQuantaUVCFix`. Kameranya jawab probe 48 byte, macOS minta 34, hasilnya preview hitam.
Kext ini balikin 34 byte pertama saja. Matikan pakai `-hpquantauvcoff` kalau mau bandingkan.

### IntelSSTDMIC

Di `extras/IntelSSTDMIC`. Mic laptop ini nempel di DSP Intel, bukan di codec ALC215, makanya bawaan macOS diam saja.
Pakai layout 6: `-sstdmiclayout=6`, `alcid=18` tetap.

## Cara pakai

1. Ambil zip di [Releases](https://github.com/bangmujer/MJR-840G6-Kexts/releases). Isinya kext persis dari EFI yang lagi jalan di laptop saya.
2. Backup EFI dulu, selalu. Tes dari EFI-backup, kalau aman baru pindah ke EFI utama.
3. Kalau masih pakai injeksi Wi-Fi legacy OCLP (`IOSkywalkFamily` / `IO80211FamilyLegacy`), matikan. ForbiddenItlwm tidak akur sama itu.
4. Pasang boot-args di atas, reboot, tes sendiri.

## Build sendiri

Firmware Intel tidak saya ikutkan di repo. Ambil dari upstream, lihat `itlwm/firmware/README.md`.
Siapkan juga [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK) di root repo.
Build pakai Xcode seperti upstream, atau `tools/build-cross.py --target tahoe`.

## Kredit

Repo ini berdiri di atas kerja orang lain. Kreditnya:

- [retropineaple](https://github.com/retropineaple) — [ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm) dan BTLEAdvFixup, basis fork ini.
- [OpenIntelWireless](https://github.com/OpenIntelWireless) / [zxystd](https://github.com/zxystd) — [itlwm](https://github.com/OpenIntelWireless/itlwm), driver Intel Wi-Fi-nya.
- [Qonfused (Cory Bennett)](https://github.com/Qonfused) — [AzureWaveUVCFix](https://github.com/Qonfused/AzureWaveUVCFix), pola fix kamera yang saya ikuti.
- [qqaoshi888](https://github.com/qqaoshi888) — [IntelSSTDMIC](https://github.com/qqaoshi888/IntelSSTDMIC) dan [TGLDmicEx](https://github.com/qqaoshi888/TGLDmicEx).
- [labrouss](https://github.com/labrouss) — [TGLDmic](https://github.com/labrouss/TGLDmic).
- [acidanthera](https://github.com/acidanthera) — [Lilu](https://github.com/acidanthera/Lilu) dan [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK).
- [thesofproject](https://github.com/thesofproject) — [sof-bin](https://github.com/thesofproject/sof-bin), firmware SOF buat mic.
- [MJR](https://github.com/bangmujer) — port 26.4, IRK wrapper, AWDL guard, config kamera/mic, dan tes di 840 G6.

## Lisensi

ForbiddenItlwm/BTLEAdvFixup ikut upstream: GPLv2, lihat [LICENSE](LICENSE).
HPQuantaUVCFix dan IntelSSTDMIC BSD-3-Clause, lisensinya ada di folder masing-masing.
Firmware Intel/SOF lisensi pemiliknya.

Pakai di hardware sendiri, risiko sendiri. Simpan rescue EFI di USB, jangan cuma percaya satu EFI.
