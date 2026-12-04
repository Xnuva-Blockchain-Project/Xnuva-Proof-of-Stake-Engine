// SPDX-License-Identifier: MIT
#pragma once
#include "xnuva/pos.hpp"
namespace xnuva::pos {
// Candidate interface, not historical consensus qualification.
struct StakeContext {
 Hash parent, modifier, txid;
 std::uint32_t output, time, block_time, bits;
 std::int64_t height, maturity;
 bool protocol_v2;
 std::uint32_t mask;
};
struct StakeOutput {
 std::int64_t height, amount;
 std::uint32_t tx_time, block_time;
};
// Host must resolve only unspent outputs on candidate parent's branch.
// Signature verification must bind to the exact candidate coinstake.
class Host {
public:
 virtual ~Host() = default;
 virtual std::optional<StakeOutput> lookup(const Hash& parent,const Hash& txid,std::uint32_t output) const=0;
 virtual bool verify_signature(const StakeContext&) const=0;
 virtual bool verify_target(const StakeContext&) const=0;
};
enum class StakeResult { accepted, invalid_context, missing_output, immature, signature, target, kernel };
inline StakeResult check_candidate(const Host& host,const StakeContext& c) {
 if(c.height<1 || c.maturity<0 || !timestamp(c.block_time,c.time,c.protocol_v2,c.mask)) return StakeResult::invalid_context;
 auto o=host.lookup(c.parent,c.txid,c.output);
 if(!o || o->amount<=0 || o->height<0 || o->height>=c.height) return StakeResult::missing_output;
 if(c.height-o->height<c.maturity) return StakeResult::immature;
 if(!host.verify_signature(c)) return StakeResult::signature;
 if(!host.verify_target(c)) return StakeResult::target;
 Kernel k{c.modifier,o->tx_time?o->tx_time:o->block_time,c.txid,c.output,c.time};
 return legacy_kernel(k,c.bits,o->amount)?StakeResult::accepted:StakeResult::kernel;
}
// No authoritative cache: cache invalidation by parent identity is mandatory.
// Any cached hit still requires fresh host lookup and validation before submission.
}
