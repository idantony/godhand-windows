#ifndef GH_STARTUP_QA_DRAW_SKIP_H
#define GH_STARTUP_QA_DRAW_SKIP_H
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cerrno>
struct QADrawSkip {
 bool enabled=false;uint64_t first=0,end=0,skipped=0,presented=0;
 static bool number(const char *s,uint64_t &out){
  if(!s||!*s)return false;for(const char*p=s;*p;++p)if(*p<'0'||*p>'9')return false;
  char *tail=nullptr;errno=0;out=std::strtoull(s,&tail,10);return !errno&&tail&&!*tail;
 }
 bool valid(uint64_t cap,bool raw,bool measured,bool hidden_muted,bool trace)const{
  return !enabled||(first>=800&&first<end&&cap<=100000&&end<=cap&&cap-end>=16&&
                    raw&&measured&&hidden_muted&&trace);
 }
 bool contains(uint64_t tick)const{return enabled&&tick>=first&&tick<end;}
 void skip(uint64_t tick,uint64_t scene,uint64_t last_presented){
  ++skipped;std::fprintf(stderr,"QA_DRAW_SKIP {\"tick\":%llu,\"scene\":%llu,\"ordinal\":%llu,\"last_presented_scene\":%llu}\n",
   (unsigned long long)tick,(unsigned long long)scene,(unsigned long long)skipped,(unsigned long long)last_presented);
 }
 void present(uint64_t tick,uint64_t scene){
  if(!enabled)return;++presented;std::fprintf(stderr,"QA_DRAW_PRESENT {\"tick\":%llu,\"scene\":%llu,\"ordinal\":%llu}\n",
   (unsigned long long)tick,(unsigned long long)scene,(unsigned long long)presented);
 }
 void finish()const{
  if(enabled)std::fprintf(stderr,"QA_DRAW_SKIP_END {\"first\":%llu,\"end_exclusive\":%llu,\"skipped\":%llu,\"presented\":%llu}\n",
   (unsigned long long)first,(unsigned long long)end,(unsigned long long)skipped,(unsigned long long)presented);
 }
};
#endif
