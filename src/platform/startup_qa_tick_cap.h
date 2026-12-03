#ifndef GH_STARTUP_QA_TICK_CAP_H
#define GH_STARTUP_QA_TICK_CAP_H
#include <cstdint>

// QA only: finish an already queued display before consuming another update.
// This policy never creates/prepares a display or depends on capture selection.
struct QATickCap {
 enum Action { running, drain, complete, invalid };
 static int exit_code(bool require_captures,uint64_t captured,uint64_t expected){
  return require_captures&&captured!=expected?5:3;
 }
 bool waiting=false,scene_frame=false;
 uint64_t tick=0,serial=0,presents_before=0;
 Action after_update(uint64_t now,uint64_t cap,bool pending,bool scene,
                     uint64_t prepared,uint64_t presents){
  if(!cap||now<cap)return running;
  if(waiting||now!=cap)return invalid;
  if(!pending)return complete;
  waiting=true;scene_frame=scene;tick=now;serial=prepared;presents_before=presents;
  return drain;
 }
 Action after_present(uint64_t now,bool scene,uint64_t prepared,uint64_t presents){
  if(!waiting)return running;
  if(now!=tick||scene!=scene_frame||prepared!=serial||
     presents_before==UINT64_MAX||presents!=presents_before+1)return invalid;
  waiting=false;return complete;
 }
};
#endif
