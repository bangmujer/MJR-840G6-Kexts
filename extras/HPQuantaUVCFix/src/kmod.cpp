/** @file
  Copyright (c) 2026, Cory Bennett. All rights reserved.
  SPDX-License-Identifier: BSD-3-Clause
**/

#include <mach/kmod.h>

extern "C" {
kern_return_t _start(kmod_info_t *, void *);
kern_return_t _stop(kmod_info_t *, void *);
kern_return_t HPQuantaUVCFix_kern_start(kmod_info_t *, void *);
// IOUSBHostFamily can call the registered handler until shutdown.
static kern_return_t refuseUnload(kmod_info_t *, void *) {
    return KERN_FAILURE;
}

KMOD_EXPLICIT_DECL(com.mjr.HPQuantaUVCFix, KEXT_VERSION, _start, _stop)
__attribute__((visibility("hidden"))) kmod_start_func_t *_realmain =
    HPQuantaUVCFix_kern_start;
__attribute__((visibility("hidden"))) kmod_stop_func_t *_antimain =
    refuseUnload;
__attribute__((visibility("hidden"))) int _kext_apple_cc = __APPLE_CC__;
}
