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
 return 0;
}
