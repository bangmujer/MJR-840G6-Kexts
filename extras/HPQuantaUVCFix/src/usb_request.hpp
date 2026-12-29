// SPDX-License-Identifier: BSD-3-Clause
#pragma once
#include <stddef.h>
#include <stdint.h>
#include <Headers/hde64.h>

namespace azurewave {
constexpr char requestSymbol[] =
    "__ZN15IOUSBHostDevice21internalDeviceRequestEP9IOServiceRN11StandardUSB"
    "13DeviceRequestEPvP18IOMemoryDescriptorRjP19IOUSBHostCompletionj";

// Lilu copies whole instructions for a jump of up to 14 bytes. Register
// saves and frame setup can run from that copy, but a PC-relative operand
// would refer to a different address.
template <typename Decoder>
bool canWrapHandler(uintptr_t address, size_t available, Decoder decode) {
    size_t offset = 0;
    while (offset < 14) {
        // HDE requires at least 32 readable bytes at each instruction.
        if (available - offset < 32)
            return false;
        hde64s insn {};
        const auto length = decode(address + offset, &insn);
        if (!length || (insn.flags & F_ERROR))
            return false;
        const bool push = insn.opcode >= 0x50 && insn.opcode <= 0x57;
        const bool move = insn.opcode == 0x89 || insn.opcode == 0x8b;
        const bool ripRelative = insn.modrm_mod == 0 && insn.modrm_rm == 5;
        const bool subStack = (insn.opcode == 0x81 || insn.opcode == 0x83) &&
                              insn.modrm == 0xec;
        if (!(push || subStack || (move && !ripRelative)))
            return false;
        offset += length;
    }
    return true;
}
} // namespace azurewave
