// SPDX-License-Identifier: MIT
// Historical rules derived from Zeus/Hopium pos.cpp:
// Copyright (c) 2014-2018 The Zeus and Hopium Developers
// Copyright (c) 2011-2013 The PPCoin developers
#pragma once
#include <array>
#include <algorithm>
#include <cstdint>

namespace xnuva { namespace pos {
using HashBytes = std::array<std::uint8_t, 32>; // internal serialization order, NOT display hex
using ModifierPreimage = std::array<std::uint8_t, 64>;
using KernelPreimage = std::array<std::uint8_t, 76>;

inline bool legacy_timestamp(std::int64_t block_time, std::int64_t tx_time,
                             bool protocol_v2, std::uint32_t mask) noexcept {
    return block_time == tx_time &&
           (!protocol_v2 || (static_cast<std::uint64_t>(tx_time) & mask) == 0);
}
inline bool legacy_kernel_time(std::uint32_t source, std::uint32_t candidate) noexcept {
    return candidate >= source;
}
inline ModifierPreimage legacy_modifier_preimage(const HashBytes& kernel,
                                                const HashBytes& previous) noexcept {
    ModifierPreimage out{};
    std::copy(kernel.begin(), kernel.end(), out.begin());
    std::copy(previous.begin(), previous.end(), out.begin()+32);
    return out;
}
inline void write_le32(KernelPreimage& out, std::size_t offset, std::uint32_t value) noexcept {
    for (unsigned i=0; i<4; ++i) out[offset+i]=static_cast<std::uint8_t>(value >> (8*i));
}
inline KernelPreimage legacy_kernel_preimage(const HashBytes& modifier, std::uint32_t source_time,
                                            const HashBytes& prev_tx, std::uint32_t index,
                                            std::uint32_t candidate_time) noexcept {
    KernelPreimage out{};
    std::copy(modifier.begin(), modifier.end(), out.begin());
    write_le32(out,32,source_time);
    std::copy(prev_tx.begin(),prev_tx.end(),out.begin()+36);
    write_le32(out,68,index);
    write_le32(out,72,candidate_time);
    return out;
}
// Hashing, target arithmetic, genesis handling and chain context remain caller-owned.
}}
