#include <cstdio>
#include "../../src/platform/startup_qa_actor_draw_trace.h"
#include <cassert>
static unsigned node_calls=0;
extern "C" gh_actor_model_status gh_actor_model_node_at(const gh_actor_model*,unsigned,const uint8_t**,size_t*){++node_calls;return GH_ACTOR_MODEL_ARGUMENT;}
int main(){
 const char* bad[]={nullptr,"","9047","9047:9049:418:490x","0:2:418:490","9049:9047:418:490","1:65:418:490","9047:9049:0:490","-1:2:1:2","1:2:4294967297:2","18446744073709551616:2:1:2"};
 for(auto s:bad){errno=EINTR;fesetround(FE_DOWNWARD);GhQaActorDrawTrace q(s);assert(!q.enabled);assert(errno==EINTR);assert(fegetround()==FE_DOWNWARD);}
 errno=EINTR;GhQaActorDrawTrace q("9047:9049:418:490");assert(q.enabled&&q.first==9047&&q.last==9049&&q.a==418&&q.b==490);assert(errno==EINTR);assert(fegetround()==FE_DOWNWARD);
 gh_actor_draw_command bad_command={};bad_command.model=reinterpret_cast<gh_actor_model*>(uintptr_t(1));
 gh_model_draw_state state={};gh_actor_world_packet packet={};
 // Scene/cap filters must return BEFORE touching an invalid borrowed model.
 q.draw(1,9046,0,0,0,bad_command,state,packet);assert(q.ordinal==0);
 q.ordinal=4096;q.draw(1,9047,0,0,0,bad_command,state,packet);assert(q.ordinal==4096);
 GhQaActorDrawTrace off(nullptr);off.draw(1,9047,0,0,0,bad_command,state,packet);
 static uint8_t bytes[0x1800]={};static gh_enemy_entry actor={};static gh_actor_model model={};
 actor.handle=418;model.enemy_entry=&actor;model.root.bytes=bytes;model.root.size=sizeof(bytes);
 gh_actor_draw_command command={};command.model=&model;command.node_index=SIZE_MAX;
 GhQaActorDrawTrace emit("9047:9049:418:490");uint8_t before[sizeof(bytes)];std::memcpy(before,bytes,sizeof(bytes));
 errno=EINTR;emit.draw(9199,9049,4,1,0,command,state,packet);
 assert(emit.ordinal==1&&errno==EINTR&&fegetround()==FE_DOWNWARD&&!std::memcmp(bytes,before,sizeof(bytes))&&node_calls==0);
 actor.handle=419;emit.draw(9199,9049,4,1,0,command,state,packet);assert(emit.ordinal==1);
 std::puts("PASS bounded actor trace tuple/default-off and errno/FEnv preservation");
}

