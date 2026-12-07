#ifndef GH_NATIVE_ENEMY_OBSERVATION_TRACE_H
#define GH_NATIVE_ENEMY_OBSERVATION_TRACE_H
#include "startup_host.h"
#include <cstdio>
#include <cstring>
#ifdef GH_NATIVE_STARTUP_QA
#include <cfenv>
#include <cerrno>
#endif
#ifdef GH_NATIVE_STARTUP_QA
inline void gh_native_resource_observation_print(std::FILE *output,const gh_native_resource_observation &r)
{
 std::fprintf(output,",\"resources\":{\"known\":%s,\"heat\":",r.known?"true":"false");
 if(!r.known)std::fprintf(output,"null,\"save\":null,\"last_award_kind\":null");
 else std::fprintf(output,"{\"max_bits\":%u,\"current_bits\":%u,\"peak_bits\":%u,\"mode\":%u,\"level\":%u},"
  "\"save\":{\"money\":%u,\"ledger_count\":%u},\"last_award_kind\":%u",
  r.heat_bits[0],r.heat_bits[1],r.heat_bits[2],(unsigned)r.heat_mode,r.heat_level,r.money,r.ledger_count,r.last_award_kind);
 std::fprintf(output,",\"player_known\":%s,\"player\":",r.player_known?"true":"false");
 if(!r.player_known)std::fprintf(output,"null}");
 else std::fprintf(output,"{\"event4f0\":%u,\"flags15f4\":%u}}",r.player_event4f0,r.player_flags15f4);
}
#endif
struct GhNativeEnemyTrace {std::FILE *output;const gh_startup_snapshot *snapshot;};
/* Shared read-only output. Does not advance the host or poll input. */
inline void gh_native_enemy_observation_trace(gh_startup_host *host,
    const gh_startup_snapshot &snapshot,std::FILE *output=stderr)
{
#ifdef GH_NATIVE_STARTUP_QA
    const int saved_errno=errno;std::fenv_t env;const bool have_env=std::fegetenv(&env)==0;
    gh_native_resource_observation resources{};
    const auto resource_status=gh_startup_host_observe_resources(host,&resources);
    if(resource_status!=GH_HOST_OK)resources={};
#endif
    GhNativeEnemyTrace trace{output,&snapshot};
    const auto emit=[](void *context,const gh_native_enemy_observation *row){
        const auto &trace=*static_cast<const GhNativeEnemyTrace *>(context);
        const auto &snapshot=*trace.snapshot;
        std::fprintf(trace.output,"NATIVE_ENEMY_STATE {\"tick\":%llu,\"room\":%u,\"room_epoch\":%llu,"
            "\"handle\":%u,\"kind\":%u,\"dependency\":%u,\"stamp\":%u,\"hp\":%u,"
            "\"state\":[%u,%u,%u],\"position_bits\":[%u,%u,%u],"
            "\"yaw_bits\":%u,\"actor_flags\":%u,\"cooldown_bits\":%u}\n",
            (unsigned long long)snapshot.ticks,(unsigned)snapshot.current_room,
            (unsigned long long)row->room_epoch,row->handle,row->kind,row->dependency,
            (unsigned)row->stamp,(unsigned)row->hp,(unsigned)row->state[0],
            (unsigned)row->state[1],(unsigned)row->state[2],row->position_bits[0],
            row->position_bits[1],row->position_bits[2],row->yaw_bits,row->actor_flags,row->cooldown_bits);
    };
    uint64_t epoch=0;size_t count=0;
    const auto status=gh_startup_host_observe_enemies(host,emit,&trace,&epoch,&count);
    uint32_t player_yaw_bits=0;std::memcpy(&player_yaw_bits,&snapshot.player_yaw,4);
    std::fprintf(trace.output,"NATIVE_ENEMY_ROSTER {\"tick\":%llu,\"room\":%u,\"room_epoch\":%llu,"
        "\"count\":%llu,\"status\":%u,\"player_yaw_bits\":%u",(unsigned long long)snapshot.ticks,
        (unsigned)snapshot.current_room,(unsigned long long)epoch,(unsigned long long)count,(unsigned)status,player_yaw_bits);
#ifdef GH_NATIVE_STARTUP_QA
    gh_native_resource_observation_print(output,resources);
#endif
    std::fprintf(output,"}\n");
#ifdef GH_NATIVE_STARTUP_QA
    if(have_env)std::fesetenv(&env);errno=saved_errno;
#endif
}
#ifdef GH_NATIVE_STARTUP_QA
/* Single explicitly requested tick only. Preserve caller FEnv/errno, including IO. */
inline void gh_native_enemy_context_trace(gh_startup_host *host,
 const gh_startup_snapshot &snapshot,std::FILE *output=stderr)
{
 const int saved_errno=errno;std::fenv_t env;const bool have_env=std::fegetenv(&env)==0;
 GhNativeEnemyTrace trace{output,&snapshot};
 const auto emit=[](void*context,const gh_native_enemy_context*r){
  const auto&t=*static_cast<const GhNativeEnemyTrace*>(context);
  if(!r->actor_known){
   std::fprintf(t.output,"QA_ENEMY_CONTEXT {\"tick\":%llu,\"room\":%u,\"room_epoch\":%llu,\"handle\":%u,\"context_known\":0,\"context\":null,\"typed_known\":0,\"typed\":null}\n",
    (unsigned long long)t.snapshot->ticks,t.snapshot->current_room,(unsigned long long)r->room_epoch,r->handle);return;
  }
  std::fprintf(t.output,"QA_ENEMY_CONTEXT {\"tick\":%llu,\"room\":%u,\"room_epoch\":%llu,\"handle\":%u,"
   "\"context_known\":1,\"appearance\":%u,\"home16c4\":%u,\"drop560\":%u,\"behavior16d0\":%u,\"status16d4\":%u,\"seq3ac\":%u,"
   "\"selectors17b9_17c3\":[%u,%u,%u,%u,%u,%u,%u,%u,%u,%u,%u],"
   "\"timer173c\":%u,\"timer1740\":%u,\"timer17cc\":%u,\"raw1644\":%u,\"manager53e\":%u,\"typed_known\":%u,\"typed\":",
   (unsigned long long)t.snapshot->ticks,t.snapshot->current_room,(unsigned long long)r->room_epoch,r->handle,
   r->appearance,r->home16c4,r->drop560,r->behavior16d0,r->status16d4,r->seq3ac,
   r->selectors[0],r->selectors[1],r->selectors[2],r->selectors[3],r->selectors[4],r->selectors[5],
   r->selectors[6],r->selectors[7],r->selectors[8],r->selectors[9],r->selectors[10],
   r->timer173c,r->timer1740,r->timer17cc,r->raw1644,r->manager53e,r->typed);
  if(!r->typed)std::fprintf(t.output,"null");
  else std::fprintf(t.output,"{\"md_occurrence\":%u,\"request_dependency\":%u,\"request_appearance\":%u,\"request_flags\":%u,"
   "\"resource_size\":%llu,\"resource_extent_known\":%u,\"resource_extent\":%llu}",r->md_occurrence,r->request_dependency,r->request_appearance,
   r->request_flags,(unsigned long long)r->resource_size,r->extent_known,(unsigned long long)r->resource_extent);
  std::fprintf(t.output,"}\n");
 };
 uint64_t epoch=0;int completed=0;
 const auto status=gh_startup_host_observe_enemy_context(host,emit,&trace,&epoch,&completed);
 std::fprintf(output,"QA_ENEMY_CONTEXT_ROSTER {\"tick\":%llu,\"room\":%u,\"completed\":%u,\"room_known\":%u,\"room_epoch\":%llu,\"status\":%u}\n",
  (unsigned long long)snapshot.ticks,snapshot.current_room,completed!=0,epoch!=0,(unsigned long long)epoch,(unsigned)status);
 if(have_env)std::fesetenv(&env);errno=saved_errno;
}
#endif
#endif
