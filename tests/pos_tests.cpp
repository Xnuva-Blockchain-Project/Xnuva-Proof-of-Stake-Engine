#include "xnuva/pos.hpp"
#include <iostream>
#include <cstdlib>
using namespace xnuva::pos;
void require(bool b){if(!b){std::cerr<<"test failed\n";std::exit(1);}}
int main(){
 Kernel k{}; k.origin_time=0x01020304; k.index=0x11223344; k.time=0x55667788;
 k.modifier[0]=1; k.txid[31]=2; auto b=serialize(k);
 require(b[0]==1 && b[32]==4 && b[35]==1 && b[67]==2 && b[68]==0x44 && b[75]==0x55);
 require(modifier({},std::nullopt)==Hash{});
 require(!legacy_kernel(k,0x1d00ffff,0)); require(!legacy_kernel(k,0x1d00ffff,-1));
 k.time=0; require(!legacy_kernel(k,0x1d00ffff,1));
 require(timestamp(16,16,true,15)); require(!timestamp(17,17,true,15)); require(timestamp(17,17,false,15)); require(!timestamp(16,32,true,15));
 require(mainnet(Coin::Sestovi).spacing==300); require(mainnet(Coin::Asveru).spacing==120);
 require(legacy_subsidy(Coin::Sestovi,1000000)==1400000000); require(legacy_subsidy(Coin::Sestovi,1000001)==0);
 require(legacy_subsidy(Coin::Asveru,100000001)==500000000); require(!legacy_subsidy(Coin::Asveru,0));
 constexpr std::int64_t cap=110000000LL*100000000;
 require(asveru_cap(cap-1,500000000)==1); require(asveru_cap(cap,1)==0); require(!asveru_cap(cap+1,1)); require(!asveru_cap(-1,1)); require(!asveru_cap(0,-1));
}
