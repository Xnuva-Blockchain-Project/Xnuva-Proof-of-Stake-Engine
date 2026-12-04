// SPDX-License-Identifier: MIT
#include <xnuva/pos/target.h>
#include <array>
#include <iostream>
#include <cstdlib>
#include <limits>
using namespace xnuva::pos;
#define CHECK(x) do { if (!(x)) { std::cerr << "failed: " << #x << '\n'; return EXIT_FAILURE; } } while (false)
// Independent test-only byte arithmetic model. Production consumers supply
// their own existing arith_uint256; native equivalence is a separate gate.
struct Model {
    std::array<unsigned char,32> b{};
    Model(std::uint64_t n=0) { for(unsigned i=0;i<8;++i) b[i]=static_cast<unsigned char>(n>>(8*i)); }
    void SetCompact(std::uint32_t bits,bool* neg=nullptr,bool* over=nullptr) {
        *this=Model();
        unsigned size=bits>>24; auto word=bits&0x007fffffu;
        if(size<=3) word>>=8*(3-size);
        unsigned offset=size>3?size-3:0;
        for(unsigned i=0;i<3 && offset+i<32;++i) b[offset+i]=static_cast<unsigned char>(word>>(8*i));
        if(neg) *neg=word!=0 && (bits&0x00800000u)!=0;
        if(over) *over=word!=0 && (size>34 || (word>0xff && size>33) || (word>0xffff && size>32));
    }
    Model& operator*=(const Model& other) {
        auto a=b; auto c=other.b; b.fill(0);
        for(unsigned i=0;i<32;++i) {
            unsigned carry=0;
            for(unsigned j=0;i+j<32;++j) {
                unsigned v=b[i+j]+unsigned(a[i])*unsigned(c[j])+carry;
                b[i+j]=static_cast<unsigned char>(v); carry=v>>8;
            }
        }
        return *this;
    }
    bool operator==(const Model& other) const {return b==other.b;}
    bool operator>(const Model& other) const {
        for(int i=31;i>=0;--i) if(b[i]!=other.b[i]) return b[i]>other.b[i];
        return false;
    }
};
int main() {
    Model t;
    CHECK(legacy_weighted_target(0x03012345,2,t));
    CHECK(t==Model(0x2468a));
    CHECK(legacy_target_accepts(Model(0x2468a),t));
    CHECK(!legacy_target_accepts(Model(0x2468b),t));
    CHECK(!legacy_weighted_target(0x03012345,0,t));
    CHECK(t==Model(0));
    CHECK(legacy_weighted_target(0x03812345,2,t)); // ignored historical sign
    CHECK(t==Model(0x2468a));
    CHECK(legacy_weighted_target(0x21010000,1,t)); // 2^256 truncates
    CHECK(t==Model(0));
    CHECK(legacy_weighted_target(0x21008000,2,t)); // 2^255 * 2 wraps
    CHECK(t==Model(0));
    CHECK(legacy_weighted_target(0x01010000,-1,t)); // historical uint64 conversion
    CHECK(t==Model(std::numeric_limits<std::uint64_t>::max()));
    CHECK(candidate_positive_base(0x03012345,1,t));
    CHECK(t==Model(0x12345));
    CHECK(!candidate_positive_base(0x03812345,1,t));
    CHECK(!candidate_positive_base(0x21010000,1,t));
    CHECK(!candidate_positive_base(0,1,t));
    CHECK(!candidate_positive_base(0x03012345,-1,t));
    CHECK(legacy_mature(99,0,100));
    CHECK(!legacy_mature(98,0,100));
    CHECK(legacy_mature(std::numeric_limits<std::int32_t>::max(),0,100));
    CHECK(candidate_eligible(true,true,true,99,0,100));
    CHECK(!candidate_eligible(false,true,true,99,0,100));
    CHECK(!candidate_eligible(true,false,true,99,0,100));
    CHECK(!candidate_eligible(true,true,false,99,0,100));
    CHECK(!candidate_eligible(true,true,true,98,0,100));
    CHECK(!candidate_eligible(true,true,true,99,100,0));
    CHECK(!candidate_eligible(true,true,true,99,0,-1));
    return EXIT_SUCCESS;
}
