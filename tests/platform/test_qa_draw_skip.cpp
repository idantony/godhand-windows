#include "../../src/platform/startup_qa_draw_skip.h"
#include <cassert>
#include <initializer_list>
int main(){
 QADrawSkip s;assert(s.valid(0,false,false,false,false));
 s.enabled=true;s.first=800;s.end=8750;
 assert(s.valid(9012,true,true,true,true));
 assert(!s.contains(799)&&s.contains(800)&&s.contains(8749)&&!s.contains(8750)&&!s.contains(9012));
 assert(!s.valid(8765,true,true,true,true));assert(!s.valid(9012,false,true,true,true));
 assert(!s.valid(9012,true,false,true,true));assert(!s.valid(9012,true,true,false,true));
 assert(!s.valid(9012,true,true,true,false));
 uint64_t n;assert(QADrawSkip::number("8750",n)&&n==8750);
 for(const char*x:{"-1","+1","0x10","1x","","18446744073709551616"})assert(!QADrawSkip::number(x,n));
 QADrawSkip multiple;
 assert(multiple.append(800,900)&&multiple.append(932,1000));
 assert(!multiple.append(999,1100)&&!multiple.append(1031,1100));
 assert(multiple.contains(800)&&!multiple.contains(900)&&!multiple.contains(931)&&multiple.contains(932));
 assert(multiple.valid(1016,true,true,true,true)&&!multiple.valid(1015,true,true,true,true));
 for(unsigned i=0;i<6;++i)assert(multiple.append(1100+i*100,1150+i*100));
 assert(!multiple.append(1800,1900));
 QADrawSkip bounded;
 assert(!bounded.append(800,UINT64_MAX)&&!bounded.append(800,100001));
 assert(!bounded.enabled&&bounded.count==0);
 assert(bounded.append(800,99999));
 assert(!bounded.append(900,1000));
 return 0;
}
