#include "core.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <iostream>
#define CHECK(expr) do { if (!(expr)) { std::cerr << "CHECK failed: " #expr << " at line " << __LINE__ << "\\n"; return 1; } } while (0)
int main() {
 using namespace lord_sumi;
 Aggregator a;
 CHECK(a.add(10,3.0)); CHECK(!a.add(10,99.0)); CHECK(a.add(20,5.0));
 Summary s=a.summarize(0,30);
 CHECK(s.count==2 && s.minimum==3.0 && s.maximum==5.0 && s.mean==4.0);
 CHECK(a.summarize(30,40).count==0);
 bool bad=false;
 try { a.add(30,std::numeric_limits<double>::infinity()); } catch(const std::invalid_argument&) { bad=true; }
 CHECK(bad);
 bad=false; try { a.summarize(20,20); } catch(const std::invalid_argument&) { bad=true; }
 CHECK(bad);
 Aggregator edge;
 const std::int64_t lo=std::numeric_limits<std::int64_t>::min();
 const std::int64_t hi=std::numeric_limits<std::int64_t>::max();
 CHECK(edge.add(lo,7.0)); CHECK(edge.add(hi-1,9.0));
 CHECK(edge.summarize(lo,lo+1).mean==7.0);
 CHECK(edge.summarize(hi-1,hi).mean==9.0);
 Aggregator overflow;
 CHECK(overflow.add(1,std::numeric_limits<double>::max()));
 CHECK(overflow.add(2,std::numeric_limits<double>::max()));
 bad=false; try { overflow.summarize(0,3); } catch(const std::overflow_error&) { bad=true; }
 CHECK(bad);
}
