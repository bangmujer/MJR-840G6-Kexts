// SPDX-License-Identifier: BSD-3-Clause
#include "usb_request.hpp"
#include <Headers/kern_api.hpp>
#include <Headers/kern_disasm.hpp>
#include <Headers/plugin_start.hpp>
#include <IOKit/IOBufferMemoryDescriptor.h>
#include <IOKit/usb/IOUSBHostDevice.h>

namespace {
constexpr uint16_t uvc11Size = 34;
constexpr uint16_t uvc15Size = 48;

using DeviceRequest = StandardUSB::DeviceRequest;
using Submit = IOReturn (*)(IOUSBHostDevice *, IOService *, DeviceRequest &,
                            void *, IOMemoryDescriptor *, uint32_t &,
                            IOUSBHostCompletion *, uint32_t);
Submit submit;

bool isColorProbe(IOUSBHostDevice *device, const DeviceRequest &request) {
    // GET_CUR(VS_PROBE_CONTROL) on the color streaming interface.
    if (request.bmRequestType != 0xa1 || request.bRequest != 0x81 ||
        request.wValue != 0x0100 ||
        request.wLength != uvc11Size)
        return false;

    const auto *usb = device->getDeviceDescriptor();
    return usb && USBToHost16(usb->idVendor) == 0x0408 &&
           USBToHost16(usb->idProduct) == 0x5343;
}

IOReturn submitColorProbe(IOUSBHostDevice *device, IOService *client,
        DeviceRequest &request, void *bytes, IOMemoryDescriptor *memory,
        uint32_t &transferred, IOUSBHostCompletion *completion, uint32_t timeout) {
    if (completion || !isColorProbe(device, request) ||
        (bytes == nullptr) == (memory == nullptr) ||
        (memory && memory->getLength() < uvc11Size))
        return submit(device, client, request, bytes, memory, transferred, completion, timeout);

    // A 34-byte transfer overruns on this camera. Read the whole UVC 1.5
    // block into wired storage before returning the prefix requested by macOS.
    transferred = 0;
    auto reply = IOBufferMemoryDescriptor::withCapacity(uvc15Size, kIODirectionIn);
    if (!reply)
        return kIOReturnNoMemory;

    auto probe = request;
    probe.wLength = uvc15Size;
    uint32_t received = 0;
    // Hard timeout cap: never let a stalled camera wedge the kernel.
    uint32_t capped = (timeout == 0 || timeout > 1000) ? 1000 : timeout;
    IOReturn status = submit(device, client, probe, nullptr, reply, received, nullptr, capped);
    if (status == kIOReturnSuccess && received < uvc11Size)
        status = kIOReturnUnderrun;
    if (status == kIOReturnSuccess) {
        const void *data = reply->getBytesNoCopy();
        if (bytes)
            memcpy(bytes, data, uvc11Size);
        else {
            // Caller descriptor may be unwired (user client): prepare before
            // writeBytes or the kernel panics in dmaCommandOperation.
            if (memory->prepare() != kIOReturnSuccess)
                status = kIOReturnNotWritable;
            else {
                if (memory->writeBytes(0, data, uvc11Size) != uvc11Size)
                    status = kIOReturnIOError;
                memory->complete();
            }
        }
        if (status == kIOReturnSuccess)
            transferred = uvc11Size;
    }
    reply->release();
    return status;
}

const char *paths[] = {
    "/System/Library/Extensions/IOUSBHostFamily.kext/Contents/MacOS/IOUSBHostFamily"
};
KernelPatcher::KextInfo usbHost{
    "com.apple.iokit.IOUSBHostFamily", paths, 1, {true}, {}, 0
};

void attach(void *, KernelPatcher &patcher, size_t index,
            mach_vm_address_t base, size_t size) {
    if (submit)
        return;
    const auto address = patcher.solveSymbol(index, azurewave::requestSymbol, base, size);
    if (address && address >= base && address - base < size &&
        azurewave::canWrapHandler(address, size - (address - base), Disassembler::hdeDisasm)) {
        KernelPatcher::RouteRequest route{azurewave::requestSymbol, submitColorProbe, submit};
        if (patcher.routeMultiple(index, &route, 1, base, size))
            return;
    }
    SYSLOG("camera", "unable to register the UVC probe handler");
    patcher.clearError();
}

void start() {
    if (lilu.onKextLoad(&usbHost, 1, attach, nullptr) != LiluAPI::Error::NoError)
        SYSLOG("camera", "unable to observe IOUSBHostFamily");
}
const char *disable[] = {"-hpquantauvcoff"};
} // namespace

PluginConfiguration ADDPR(config){
    xStringify(PRODUCT_NAME), parseModuleVersion(KEXT_VERSION), LiluAPI::AllowNormal,
    disable, 1, nullptr, 0, nullptr, 0, KernelVersion::ElCapitan,
    static_cast<KernelVersion>(KernelPatcher::KernelAny), start
};
