<h1 align="center">MJR-840G6-Kexts</h1>

<p align="center">
  <a href="https://github.com/bangmujer/MJR-840G6-Kexts/releases"><img src="https://img.shields.io/github/v/release/bangmujer/MJR-840G6-Kexts?style=flat-square&color=1f6feb" alt="Latest release"></a>
  <img src="https://img.shields.io/badge/macOS-26.4-black?style=flat-square&logo=apple" alt="macOS 26.4">
  <img src="https://img.shields.io/badge/HP-EliteBook%20840%20G6-0096d6?style=flat-square" alt="HP EliteBook 840 G6">
  <img src="https://img.shields.io/badge/license-GPLv2%20%2B%20BSD--3--Clause-green?style=flat-square" alt="License">
</p>

Kext yang gw pakai sendiri di HP EliteBook 840 G6, macOS 26.4, Wi-Fi Intel AX200.
Dulu AirDrop, kamera, sama mic nggak jalan di laptop ini. Sekarang jalan semua bro.
Gw taruh di sini biar gampang update, sekalian nggak hilang.

## Status

| Fitur | Keadaan |
| --- | --- |
| AirDrop | Work, dites 29 Des 2026 |
| Handoff / Universal Clipboard | Work, copy di iPhone paste di Mac |
| Instant Hotspot | Work, nyambung sendiri ke hotspot iPhone |
| Kamera internal Quanta `0408:5343` | Work sejak 27 Des 2026 |
| Mic internal ALC215 | Work, layout 6 |
| Wi-Fi | 5 GHz stabil bro. 2,4 GHz masih putus-putus, ini PR-nya |

## Isinya

### ForbiddenItlwm versi MJR

Fork dari [retropineaple/ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm).
Upstream buat macOS 26.7, laptop gw masih 26.4, jadi pola `bluetoothd`-nya gw port sendiri:

- `BTLEAdvFixup/BTLEAdvPatches.hpp` — pola byte bluetoothd 26.4 + IRK wrapper buat Instant Hotspot.
- `ForbiddenItlwm/AWDLBuildGuard.cpp` — tanpa ini boot hang bro.
- `tools/build-cross.py` — build tanpa Xcode, ini yang gw pakai.

Boot-args di mesin gw:

```
-btleadv -itlawdlanybuild -btleadvnodupfilter -btleadvlocalkeys -btleadvirklist
itlwm_scanout=240 itlwm_lqmint=10 -itlawdlunassoc -itlwmlidwake
```

Jangan tambah `-btleadvswirk` di AX200 bro. Itu buat kartu lain (`8087:0AAA`), di sini malah rusak.
Mau update macOS? Boot sekali tanpa flag `-btleadv*` dulu.

### HPQuantaUVCFix

Ada di `extras/HPQuantaUVCFix`. Kameranya jawab probe 48 byte, macOS minta 34, preview jadi hitam.
Kext ini balikin 34 byte pertama aja. Mau bandingin? Matikan pakai `-hpquantauvcoff`.

### IntelSSTDMIC

Ada di `extras/IntelSSTDMIC`. Mic laptop ini nempel di DSP Intel, bukan di codec ALC215, makanya bawaan macOS diam aja.
Pakai layout 6: `-sstdmiclayout=6`, `alcid=18` tetap.

## Cara pakai

1. Ambil zip di [Releases](https://github.com/bangmujer/MJR-840G6-Kexts/releases). Isinya kext persis dari EFI yang lagi jalan di laptop gw.
2. Backup EFI dulu bro, selalu. Tes dari EFI-backup, aman baru pindah ke EFI utama.
3. Masih pakai injeksi Wi-Fi legacy OCLP (`IOSkywalkFamily` / `IO80211FamilyLegacy`)? Matikan. ForbiddenItlwm nggak akur sama itu.
4. Pasang boot-args di atas, reboot, tes sendiri.

## Build sendiri

Firmware Intel nggak gw ikutkan di repo. Ambil dari upstream, cek `itlwm/firmware/README.md`.
Siapkan juga [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK) di root repo.
Build pakai Xcode kayak upstream, atau `tools/build-cross.py --target tahoe`.

## Kredit

Repo ini berdiri di atas kerja orang lain bro. Kreditnya:

- [retropineaple](https://github.com/retropineaple) — [ForbiddenItlwm](https://github.com/retropineaple/ForbiddenItlwm) + BTLEAdvFixup, basis fork ini.
- [OpenIntelWireless](https://github.com/OpenIntelWireless) / [zxystd](https://github.com/zxystd) — [itlwm](https://github.com/OpenIntelWireless/itlwm), driver Intel Wi-Fi-nya.
- [Qonfused (Cory Bennett)](https://github.com/Qonfused) — [AzureWaveUVCFix](https://github.com/Qonfused/AzureWaveUVCFix), pola fix kamera yang gw ikuti.
- [qqaoshi888](https://github.com/qqaoshi888) — [IntelSSTDMIC](https://github.com/qqaoshi888/IntelSSTDMIC) + [TGLDmicEx](https://github.com/qqaoshi888/TGLDmicEx).
- [labrouss](https://github.com/labrouss) — [TGLDmic](https://github.com/labrouss/TGLDmic).
- [acidanthera](https://github.com/acidanthera) — [Lilu](https://github.com/acidanthera/Lilu) + [MacKernelSDK](https://github.com/acidanthera/MacKernelSDK).
- [thesofproject](https://github.com/thesofproject) — [sof-bin](https://github.com/thesofproject/sof-bin), firmware SOF buat mic.
- [MJR](https://github.com/bangmujer) — port 26.4, IRK wrapper, AWDL guard, config kamera/mic, tes di 840 G6.

## Lisensi

ForbiddenItlwm/BTLEAdvFixup ikut upstream: GPLv2, cek [LICENSE](LICENSE).
HPQuantaUVCFix + IntelSSTDMIC BSD-3-Clause, lisensinya di folder masing-masing.
Firmware Intel/SOF lisensi pemiliknya.

Pakai di hardware sendiri, risiko sendiri bro. Simpan rescue EFI di USB, jangan cuma percaya satu EFI.
