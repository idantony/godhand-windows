#ifndef GH_NATIVE_ENEMY_OBSERVATION_TRACE_H
#define GH_NATIVE_ENEMY_OBSERVATION_TRACE_H
#include "startup_host.h"
#include <cstdio>
#include <cstring>
struct GhNativeEnemyTrace {std::FILE *output;const gh_startup_snapshot *snapshot;};
/* Shared read-only output. Does not advance the host or poll input. */
inline void gh_native_enemy_observation_trace(gh_startup_host *host,
    const gh_startup_snapshot &snapshot,std::FILE *output=stderr)
{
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
        "\"count\":%llu,\"status\":%u,\"player_yaw_bits\":%u}\n",(unsigned long long)snapshot.ticks,
        (unsigned)snapshot.current_room,(unsigned long long)epoch,(unsigned long long)count,(unsigned)status,player_yaw_bits);
}
#endif
