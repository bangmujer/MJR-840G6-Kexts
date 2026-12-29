# MJR notes — IntelSSTDMIC on HP EliteBook 840 G6

ALC215 (`103c:8549`), two PDM DMICs on Intel SST DSP. Working config: layout 6, boot-arg `-sstdmiclayout=6`, `alcid=18` kept. Device-confirmed 2026-12-27 (Voice Memos, Internal Microphone Built-in).

Upstream: configuration-driven rewrite of qqaoshi888/TGLDmicEx; see `README.md` in this folder. License: BSD-3-Clause, see `LICENSE` (Copyright Konstantinos (labrouss) and TGLDmic contributors). SOF firmware binaries (`kext/Firmware/**/*.ri`) are not vendored here; take them from upstream before building.
