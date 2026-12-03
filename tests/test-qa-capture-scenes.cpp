#include "../src/platform/startup_qa_capture_scenes.h"
#include <cassert>
#include <string>
int main(){QACaptureScenes s;assert(!s.enabled&&!s.due(1,0));assert(s.parse("1,300,18446744073709551615"));assert(s.due(1,0)&&!s.due(2,0)&&s.missed(2,0));assert(s.due(300,1)&&s.contains(300)&&!s.contains(301));assert(!s.parse("2"));for(auto text:{"","0","1,1","2,1","1,","1,,2","-1","+1","1 2","1,x","18446744073709551616"}){QACaptureScenes bad;assert(!bad.parse(text));assert(!bad.enabled&&bad.scenes.empty());}std::string list;for(unsigned i=1;i<=120;++i){if(i>1)list+=",";list+=std::to_string(i);}QACaptureScenes max;assert(max.parse(list.c_str())&&max.scenes.size()==120);QACaptureScenes too;list+=",121";assert(!too.parse(list.c_str()));}
