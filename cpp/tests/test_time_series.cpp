#include "time_series.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <stdexcept>
int main(){using namespace cleanroom;
 auto v=normalize({{86400,4},{0,2},{0,99},{90000,6}});
 assert(v.size()==3&&v[0].value==2&&v[1].value==4);
 auto d=summarize(v);assert(d.size()==2&&d[0].count==1&&d[1].count==2);
 assert(std::fabs(d[1].mean-5)<1e-9&&d[1].minimum==4&&d[1].maximum==6);
 bool bad=false;try{normalize({{0,std::numeric_limits<double>::infinity()}});}catch(const std::invalid_argument&){bad=true;}assert(bad);
 return 0;
}