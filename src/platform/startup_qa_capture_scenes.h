#ifndef GH_STARTUP_QA_CAPTURE_SCENES_H
#define GH_STARTUP_QA_CAPTURE_SCENES_H
#include <vector>
#include <cstdint>
#include <cerrno>
#include <cstdlib>
#include <algorithm>
struct QACaptureScenes {
 bool enabled=false;std::vector<uint64_t> scenes;
 bool parse(const char *text){
  if(enabled||!text||!*text)return false;std::vector<uint64_t> values;
  const char *p=text;
  while(*p){
   if(*p<'0'||*p>'9')return false;const char *first=p;
   while(*p>='0'&&*p<='9')++p;
   if(*p&&*p!=',')return false;char *end=nullptr;errno=0;
   uint64_t n=std::strtoull(first,&end,10);
   if(errno||end!=p||!n||(!values.empty()&&n<=values.back())||values.size()>=120)return false;
   values.push_back(n);if(!*p)break;++p;if(!*p)return false;
  }
  scenes.swap(values);enabled=true;return true;
 }
 bool due(uint64_t serial,unsigned captured)const{return enabled&&captured<scenes.size()&&serial==scenes[captured];}
 bool missed(uint64_t serial,unsigned captured)const{return enabled&&captured<scenes.size()&&serial>scenes[captured];}
 bool contains(uint64_t serial)const{return std::binary_search(scenes.begin(),scenes.end(),serial);}
};
#endif
