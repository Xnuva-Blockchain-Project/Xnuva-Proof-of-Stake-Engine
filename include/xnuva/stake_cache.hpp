// SPDX-License-Identifier: MIT
#pragma once
#include "xnuva/host.hpp"
#include <map>
#include <tuple>
namespace xnuva::pos {
// Wallet search hint only. Never use to authorize a block.
class StakeCache {
 using Key=std::tuple<Hash,std::uint32_t>;
 std::optional<Hash> parent_;
 std::map<Key,StakeOutput> entries_;
 std::size_t limit_;
public:
 explicit StakeCache(std::size_t limit=4096):limit_(limit){}
 void clear(){entries_.clear();parent_.reset();}
 void set_parent(const Hash& parent){if(!parent_ || *parent_!=parent){clear();parent_=parent;}}
 void put(const Hash& parent,const Hash& tx,std::uint32_t n,const StakeOutput& out){
  set_parent(parent); if(!limit_) return;
  if(entries_.size()>=limit_) entries_.erase(entries_.begin());
  entries_[{tx,n}]=out;
 }
 std::optional<StakeOutput> hint(const Hash& parent,const Hash& tx,std::uint32_t n) const {
  if(!parent_ || *parent_!=parent) return std::nullopt;
  auto i=entries_.find({tx,n}); if(i==entries_.end()) return std::nullopt;
  return i->second;
 }
};
}
