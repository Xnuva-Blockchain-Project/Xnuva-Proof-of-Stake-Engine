// SPDX-License-Identifier: MIT
#pragma once
#include "xnuva/pos.hpp"
#include <boost/multiprecision/cpp_int.hpp>
#include <limits>
namespace xnuva::pos {
// Pure candidate retarget arithmetic. Host selects same-proof ancestors and
// historical protocol predicates, including target-limit selection.
using Target = boost::multiprecision::uint256_t;
inline Target decode_compact(std::uint32_t bits) {
 unsigned size=bits>>24; Target v=bits&0x007fffffu;
 if(size<=3) v>>=8*(3-size); else if(size>=35) v=0; else v<<=8*(size-3);
 return v;
}
inline std::uint32_t encode_compact(Target v) {
 if(v==0) return 0;
 unsigned size=(boost::multiprecision::msb(v)+8)/8;
 Target m=v;
 if(size<=3) m<<=8*(3-size); else m>>=8*(size-3);
 auto n=static_cast<std::uint32_t>(m);
 if(n&0x00800000u){n>>=8;++size;}
 return n|(size<<24);
}
struct Retarget {
 std::uint32_t prior_bits;
 std::int64_t spacing,timespan,actual;
 Target limit;
 bool no_retarget,negative_fix,upper_clamp;
};
inline std::optional<std::uint32_t> next_target(Retarget r) {
 if(r.spacing<=0 || r.timespan<r.spacing || r.limit==0) return std::nullopt;
 if(r.no_retarget) return r.prior_bits;
 using boost::multiprecision::cpp_int;
 cpp_int actual=r.actual;
 if(r.negative_fix && actual<0) actual=r.spacing;
 if(r.upper_clamp && actual>cpp_int(r.spacing)*10) actual=cpp_int(r.spacing)*10;
 cpp_int interval=r.timespan/r.spacing;
 cpp_int numerator=(interval-1)*r.spacing+2*actual;
 cpp_int denominator=(interval+1)*r.spacing;
 // Legacy signed arithmetic domain needs replay; reject out-of-range inputs.
 if(numerator<0 || numerator>std::numeric_limits<std::int64_t>::max() ||
 denominator>std::numeric_limits<std::int64_t>::max()) return std::nullopt;
 Target v=decode_compact(r.prior_bits);
 v*=static_cast<std::uint64_t>(numerator); v/=static_cast<std::uint64_t>(denominator);
 if(v==0 || v>r.limit) v=r.limit;
 return encode_compact(v);
}
}
