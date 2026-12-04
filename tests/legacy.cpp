// SPDX-License-Identifier: MIT
#include <xnuva/pos/legacy.h>
#include <iostream>
#include <cstdlib>
using namespace xnuva::pos;
#define CHECK(x) do { if (!(x)) { std::cerr << "failed: " << #x << '\n'; return EXIT_FAILURE; } } while (false)
int main() {
    CHECK(legacy_timestamp(17,17,false,15));
    CHECK(!legacy_timestamp(17,17,true,15));
    CHECK(legacy_timestamp(16,16,true,15));
    CHECK(!legacy_timestamp(16,32,true,15));
    CHECK(legacy_timestamp(0,0,true,15));
    CHECK(!legacy_timestamp(-1,-1,true,15));
    CHECK(legacy_kernel_time(100,100));
    CHECK(!legacy_kernel_time(100,99));
    CHECK(legacy_kernel_time(0,0xffffffffu));
    HashBytes a{}, b{};
    for (unsigned i=0;i<32;++i) { a[i]=i; b[i]=0x80+i; }
    auto m=legacy_modifier_preimage(a,b);
    for(unsigned i=0;i<32;++i) { CHECK(m[i]==i); CHECK(m[32+i]==0x80+i); }
    auto k=legacy_kernel_preimage(a,0x01020304,b,0x11223344,0xaabbccdd);
    for(unsigned i=0;i<32;++i) { CHECK(k[i]==i); CHECK(k[36+i]==0x80+i); }
    CHECK(k[32]==4 && k[33]==3 && k[34]==2 && k[35]==1);
    CHECK(k[68]==0x44 && k[69]==0x33 && k[70]==0x22 && k[71]==0x11);
    CHECK(k[72]==0xdd && k[73]==0xcc && k[74]==0xbb && k[75]==0xaa);
    return EXIT_SUCCESS;
}
