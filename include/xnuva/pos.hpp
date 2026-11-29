// SPDX-License-Identifier: MIT
#pragma once
#include <array>
#include <cstdint>
#include <optional>
namespace xnuva::pos {
using Hash = std::array<std::uint8_t,32>;
using KernelBytes = std::array<std::uint8_t,76>;
struct Kernel { Hash modifier; std::uint32_t origin_time; Hash txid; std::uint32_t index; std::uint32_t time; };
KernelBytes serialize(const Kernel&);
Hash digest(const Kernel&);
Hash modifier(const Hash& kernel, const std::optional<Hash>& previous);
bool legacy_kernel(const Kernel&, std::uint32_t bits, std::int64_t amount);
bool timestamp(std::int64_t block, std::int64_t stake, bool v2, std::uint32_t mask);
enum class Coin { Sestovi, Asveru };
struct Mainnet { std::int64_t spacing, timespan, maturity, endpoint; std::uint32_t mask; std::int64_t v1fix,v2,v3,v31; };
Mainnet mainnet(Coin);
std::optional<std::int64_t> legacy_subsidy(Coin, std::int64_t height);
// Prospective hard cap only. Input supply must be verified cumulative issuance.
std::optional<std::int64_t> asveru_cap(std::int64_t issued, std::int64_t requested);
}
