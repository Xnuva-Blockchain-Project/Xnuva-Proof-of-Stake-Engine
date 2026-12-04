// SPDX-License-Identifier: MIT
// Legacy algorithm provenance: Zeus/Hopium, PPCoin and Qtum developers; see docs/legacy-audit.md.
#include "xnuva/pos.hpp"
#include <algorithm>
#include <boost/multiprecision/cpp_int.hpp>
#include <openssl/sha.h>
namespace xnuva::pos {
namespace {
using boost::multiprecision::uint256_t;
void le32(KernelBytes& b, unsigned off, std::uint32_t v) {
 for(unsigned i=0;i<4;++i) b[off+i]=static_cast<std::uint8_t>(v>>(8*i));
}
Hash sha2(const std::uint8_t* p, std::size_t n) {
 Hash a{},b{}; SHA256(p,n,a.data()); SHA256(a.data(),a.size(),b.data()); return b;
}
uint256_t numeric(const Hash& h) {
 uint256_t n=0; for(auto i=h.rbegin();i!=h.rend();++i){n<<=8;n|=*i;} return n;
}
uint256_t compact(std::uint32_t bits) {
 unsigned size=bits>>24; uint256_t n=bits&0x007fffffu;
 if(size<=3) n>>=8*(3-size); else if(size>=35) n=0; else n<<=8*(size-3);
 return n;
}
}
KernelBytes serialize(const Kernel& k) {
 KernelBytes b{}; std::copy(k.modifier.begin(),k.modifier.end(),b.begin());
 le32(b,32,k.origin_time); std::copy(k.txid.begin(),k.txid.end(),b.begin()+36);
 le32(b,68,k.index); le32(b,72,k.time); return b;
}
Hash digest(const Kernel& k) { auto b=serialize(k); return sha2(b.data(),b.size()); }
Hash modifier(const Hash& kernel,const std::optional<Hash>& prev) {
 if(!prev) return {}; std::array<std::uint8_t,64> b{};
 std::copy(kernel.begin(),kernel.end(),b.begin()); std::copy(prev->begin(),prev->end(),b.begin()+32);
 return sha2(b.data(),b.size());
}
bool legacy_kernel(const Kernel& k,std::uint32_t bits,std::int64_t amount) {
 // Only validated positive UTXOs are supported by this interface.
 if(amount<=0 || k.time<k.origin_time) return false;
 uint256_t target=compact(bits); target*=static_cast<std::uint64_t>(amount);
 return numeric(digest(k))<=target;
}
bool timestamp(std::int64_t block,std::int64_t stake,bool v2,std::uint32_t mask) {
 return block==stake && (!v2 || (static_cast<std::uint64_t>(stake)&mask)==0);
}
Mainnet mainnet(Coin c) {
 if(c==Coin::Sestovi) return {300,3600,100,1000000,15,1738936389,1738936390,1738936391,4102437600};
 return {120,3600,100,100000000,15,1739371451,1739371452,1739371453,4102437600};
}
std::optional<std::int64_t> legacy_subsidy(Coin c,std::int64_t height) {
 if(height<1) return std::nullopt;
 constexpr std::int64_t unit=100000000;
 if(c==Coin::Sestovi) return height>mainnet(c).endpoint?0:14*unit;
 return 5*unit;
}
std::optional<std::int64_t> asveru_cap(std::int64_t issued,std::int64_t requested) {
 constexpr std::int64_t cap=110000000LL*100000000;
 if(issued<0 || issued>cap || requested<0) return std::nullopt;
 return std::min(requested,cap-issued);
}
}
