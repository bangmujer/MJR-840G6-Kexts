# HPQuantaUVCFix (MJR)

Fixes the HP HD Camera (Quanta `0408:5343`, UVC 1.5) on the HP EliteBook 840 G6 under macOS: the camera answers a 48-byte probe while macOS asks for 34 bytes, giving a black preview. This Lilu plugin returns the 34-byte prefix. Device-confirmed working 2026-12-27. Disable with `-hpquantauvcoff`.

Pattern credit: Qonfused / AzureWaveUVCFix. License: BSD-3-Clause, see `LICENSE` (Copyright Cory Bennett).
