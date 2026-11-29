#include "xnuva/pos.hpp"
#include "xnuva/retarget.hpp"
#include "xnuva/stake_cache.hpp"
#include <iostream>
#include <cstdlib>
using namespace xnuva::pos;
void require(bool b){if(!b){std::cerr<<"test failed\n";std::exit(1);}}
struct MockHost final: Host {
 bool present=true,signature=true,target=true;
 StakeOutput out{1,1,0,16};
 std::optional<StakeOutput> lookup(const Hash&,const Hash&,std::uint32_t) const override {if(!present)return std::nullopt;return out;}
 bool verify_signature(const StakeContext&) const override{return signature;}
 bool verify_target(const StakeContext&) const override{return target;}
};
int main(){
 require(encode_compact(decode_compact(0x1d00ffff))==0x1d00ffff);
 Retarget r{0x1d00ffff,300,3600,300,decode_compact(0x1e00ffff),false,true,true};
 require(next_target(r)==r.prior_bits); r.actual=-1;require(next_target(r)==r.prior_bits);
 r.spacing=0;require(!next_target(r));
 Hash a{},other{};other[0]=1;
 StakeCache cache(2);cache.put(a,a,0,{1,1,0,16});require(cache.hint(a,a,0).has_value());
 cache.set_parent(other);require(!cache.hint(a,a,0));require(!cache.hint(other,a,0));
 MockHost host;StakeContext c{};c.height=101;c.maturity=100;c.time=c.block_time=32;c.mask=15;c.protocol_v2=true;c.bits=0x2100ffff;
 host.present=false;require(check_candidate(host,c)==StakeResult::missing_output);
 host.present=true;c.height=100;require(check_candidate(host,c)==StakeResult::immature);
 c.height=101;host.signature=false;require(check_candidate(host,c)==StakeResult::signature);
 host.signature=true;host.target=false;require(check_candidate(host,c)==StakeResult::target);
 host.target=true;c.time=33;require(check_candidate(host,c)==StakeResult::invalid_context);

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
