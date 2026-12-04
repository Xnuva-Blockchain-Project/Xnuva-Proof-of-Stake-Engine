// SPDX-License-Identifier: MIT
// Historical weighted target rule: Zeus/Hopium pos.cpp.
// Copyright (c) 2014-2018 The Zeus and Hopium Developers
// Copyright (c) 2011-2013 The PPCoin developers
#pragma once
#include <cstdint>
namespace xnuva { namespace pos {
// Target is the consumer's native unsigned fixed-width arithmetic type.
// Preserve historical compact decoding (including ignored sign/overflow flags)
// and modulo multiplication. Zero weight is the historical explicit rejection.
// Never use this function to approve a new policy or untrusted chain context.
template<class Target>
bool legacy_weighted_target(std::uint32_t bits, std::int64_t amount, Target& out) {
    out = Target(0);
    if (amount == 0) return false;
    out.SetCompact(bits);
    out *= Target(static_cast<std::uint64_t>(amount));
    return true;
}
template<class Target>
bool legacy_target_accepts(const Target& proof, const Target& weighted) {
    return !(proof > weighted); // equality is accepted
}
// Candidate-only validation of inputs; deliberately NOT called from legacy replay.
// Product overflow policy and network target limits remain coin-owned.
template<class Target>
bool candidate_positive_base(std::uint32_t bits, std::int64_t amount, Target& out) {
    out = Target(0);
    if (amount <= 0) return false;
    bool negative=false, overflow=false;
    Target candidate;
    candidate.SetCompact(bits, &negative, &overflow);
    if (negative || overflow || candidate == Target(0)) return false;
    out = candidate;
    return true;
}
// Historical height formula, widened before addition/subtraction. The caller
// must establish source ancestry, UTXO ownership and protocol maturity.
inline bool legacy_mature(std::int32_t parent_height, std::int32_t source_height,
                          std::int32_t maturity) noexcept {
    return static_cast<std::int64_t>(parent_height)+1-source_height >= maturity;
}
// Optional forward-only policy input. Provenance is provided by the coin adapter;
// no inferred eligibility from value, address or age alone.
inline bool candidate_eligible(bool provenance_allowed, bool unspent, bool active_ancestor,
                               std::int32_t parent_height, std::int32_t source_height,
                               std::int32_t maturity) noexcept {
    return provenance_allowed && unspent && active_ancestor &&
           parent_height >= 0 && source_height >= 0 &&
           source_height <= parent_height && maturity >= 0 &&
           legacy_mature(parent_height, source_height, maturity);
}
}}
