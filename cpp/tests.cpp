#include "core.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <stdexcept>
int main() {
 using namespace lord_sumi;
 Aggregator a;
 assert(a.add(10,3.0)); assert(!a.add(10,99.0)); assert(a.add(20,5.0));
 Summary s=a.summarize(0,30);
 assert(s.count==2 && s.minimum==3.0 && s.maximum==5.0 && s.mean==4.0);
 assert(a.summarize(30,40).count==0);
 bool bad=false;
 try { a.add(30,std::numeric_limits<double>::infinity()); } catch(const std::invalid_argument&) { bad=true; }
 assert(bad);
 bad=false; try { a.summarize(20,20); } catch(const std::invalid_argument&) { bad=true; }
 assert(bad);
 Aggregator edge;
 const std::int64_t lo=std::numeric_limits<std::int64_t>::min();
 const std::int64_t hi=std::numeric_limits<std::int64_t>::max();
 assert(edge.add(lo,7.0)); assert(edge.add(hi-1,9.0));
 assert(edge.summarize(lo,lo+1).mean==7.0);
 assert(edge.summarize(hi-1,hi).mean==9.0);
 Aggregator overflow;
 assert(overflow.add(1,std::numeric_limits<double>::max()));
 assert(overflow.add(2,std::numeric_limits<double>::max()));
 bad=false; try { overflow.summarize(0,3); } catch(const std::overflow_error&) { bad=true; }
 assert(bad);
}
