#ifndef GH_STARTUP_QA_ACTOR_DRAW_TRACE_H
#define GH_STARTUP_QA_ACTOR_DRAW_TRACE_H
#include "../core/game_enemy_entry.h"
#include "actor_world_queue.h"
#include "model_renderer.h"
#include <cstdio>
#include <cerrno>
#include <cfenv>
#include <cstring>
/* Read-only QA submission receipt. Explicit scene span (<=64), two actor handles,
 * and a hard4096-record cap. Off unless the complete environment tuple parses. */
struct GhQaActorDrawTrace {
 uint64_t first=0,last=0,ordinal=0;unsigned a=0,b=0;bool enabled=false;
 GhQaActorDrawTrace(const char*s){
  if(!s||!*s)return; // no format/parser/FEnv access on default-off path
  uint64_t values[4]={};unsigned field=0;bool digit=false;
  for(const char*p=s;*p;++p){
   if(*p==':'){if(!digit||field==3)return;++field;digit=false;continue;}
   if(*p<'0'||*p>'9')return;unsigned d=*p-'0';
   uint64_t limit=field<2?UINT64_MAX:UINT32_MAX;
   if(values[field]>(limit-d)/10)return;
   values[field]=values[field]*10+d;digit=true;
  }
  if(field!=3||!digit||!values[0]||values[1]<values[0]||values[1]-values[0]>=64||!values[2]||!values[3])return;
  first=values[0];last=values[1];a=(unsigned)values[2];b=(unsigned)values[3];enabled=true;
 }
 void draw(uint64_t tick,uint64_t scene,size_t rank,size_t group,size_t packet,
  const gh_actor_draw_command&c,const gh_model_draw_state&s,const gh_actor_world_packet&p){
  if(!enabled||scene<first||scene>last||ordinal>=4096||!c.model||!c.model->enemy_entry)return;
  const auto*e=c.model->enemy_entry;unsigned handle=e->handle;if(handle!=a&&handle!=b)return;
  int saved=errno;fenv_t env;int held=fegetenv(&env);
  auto read=[](const uint8_t*x){uint32_t v;std::memcpy(&v,x,4);return v;};
  const auto&r=c.model->root;const uint8_t*n=nullptr;size_t mesh=0;
  bool node=c.node_index!=SIZE_MAX&&gh_actor_model_node_at(c.model,(unsigned)c.node_index,&n,&mesh)==GH_ACTOR_MODEL_OK;
  std::fprintf(stderr,"QA_ACTOR_SUBMISSION {\"tick\":%llu,\"scene\":%llu,\"ordinal\":%llu,\"handle\":%u,\"model_identity\":\"%p\",\"root_identity\":\"%p\",\"first_node_handle\":%u,\"part_count\":%u,\"world_rank\":%zu,\"group\":%zu,\"packet\":%zu,\"kind\":%u,\"node\":%zu,\"program\":%u,\"draw_succeeded\":true,\"raw_fields\":{",
   (unsigned long long)tick,(unsigned long long)scene,(unsigned long long)++ordinal,handle,(const void*)c.model,(const void*)r.bytes,c.model->first_node_handle,c.model->part_count,rank,group,packet,(unsigned)c.kind,c.node_index,c.selected_program);
  const unsigned offsets[]={0x24c,0x1704,0x250,0x16d0};for(unsigned i=0;i<4;i++){std::fprintf(stderr,"%s\"%X\":",i?",":"",offsets[i]);if(r.bytes&&r.size>=offsets[i]+4)std::fprintf(stderr,"\"%08X\"",read(r.bytes+offsets[i]));else std::fprintf(stderr,"null");}
  std::fprintf(stderr,"},\"node380\":");if(node)std::fprintf(stderr,"\"%08X\"",read(n+0x380));else std::fprintf(stderr,"null");
  std::fprintf(stderr,",\"test\":\"%016llX\",\"alpha\":\"%016llX\",\"frame_mask\":%u,\"tex0\":\"%016llX\",\"material\":",(unsigned long long)s.test,(unsigned long long)s.alpha,s.frame_mask,(unsigned long long)p.tex0);
  if(p.material)std::fprintf(stderr,"{\"cache_id\":%llu,\"source_tex0\":\"%016llX\",\"source_bytes\":%zu,\"width\":%u,\"height\":%u}",(unsigned long long)p.material->cache_id,(unsigned long long)p.material->source_tex0,p.material->source_bytes,p.material->width,p.material->height);else std::fprintf(stderr,"null");
  std::fprintf(stderr,",\"indices\":%zu,\"missing_means\":\"null is unavailable, not inferred\"}\n",p.triangles*3);
  if(!held)fesetenv(&env);errno=saved;
 }
};
#endif
