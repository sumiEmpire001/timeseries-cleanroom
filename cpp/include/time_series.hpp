#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <stdexcept>
#include <vector>
namespace cleanroom {
struct Sample { std::int64_t utc_seconds; double value; };
struct Daily { std::int64_t utc_day; std::size_t count; double minimum,maximum,mean; };
inline std::vector<Sample> normalize(std::vector<Sample> in) {
 if(in.size()>100000) throw std::invalid_argument("sample limit exceeded");
 for(const auto& s:in) if(!std::isfinite(s.value)) throw std::invalid_argument("non-finite sample");
 std::stable_sort(in.begin(),in.end(),[](const Sample&a,const Sample&b){return a.utc_seconds<b.utc_seconds;});
 std::vector<Sample> out; out.reserve(in.size());
 for(const auto& s:in) if(out.empty()||out.back().utc_seconds!=s.utc_seconds) out.push_back(s);
 return out;
}
inline std::vector<Daily> summarize(const std::vector<Sample>& samples) {
 const auto v=normalize(samples); std::vector<Daily> out;
 for(const auto& s:v) {
  const std::int64_t day=s.utc_seconds>=0?s.utc_seconds/86400:(s.utc_seconds-86399)/86400;
  if(out.empty()||out.back().utc_day!=day) out.push_back({day,0,s.value,s.value,0.0});
  Daily& d=out.back(); ++d.count; d.minimum=std::min(d.minimum,s.value); d.maximum=std::max(d.maximum,s.value); d.mean += (s.value-d.mean)/static_cast<double>(d.count);
 }
 return out;
}
}