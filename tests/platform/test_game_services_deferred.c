#include "game_services.h"
#include "game_enemy_retire.h"
#include "game_object_sound.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define C(x) do{if(!(x)){fprintf(stderr,"FAIL %d %s\n",__LINE__,#x);exit(1);}}while(0)
#include "../../src/platform/game_services_deferred_types.inc"
/* This fixture tests native scheduling against a controllable existing API.
 * game-enemy-2ad separately exercises that API with real ISO owners/Effects. */
struct gh_game_services {
 gh_game_services_bindings b;gh_enemy_ems *enemies;gh_room_pools pools;
 gh_game_effects effects;gh_scene_dynamic_owner dynamic_objects;
 gh_actor_render_call *enemy_renders;gh_services_deferred_enemy *deferred_enemies;
};
static gh_game_title_player actors[2];static uint8_t raw[2][0x1980];
static gh_enemy_deferred_2ad *identities[2];static unsigned calls[2],collects;
static int fail_defer,fail_collect,borrowed=1;
static gh_actor_motion_status release_actor_motion_effect(gh_game_services *s,const gh_title_player_view *a,
 int32_t kind,uint32_t mode,uint32_t *pc){(void)s;(void)a;(void)kind;(void)mode;*pc=0;return GH_ACTOR_MOTION_OK;}
static gh_game_services_status enemy_retire_status(gh_actor_motion_status e,uint32_t pc,uint32_t *f)
{if(e&&!*f)*f=pc;return e==GH_ACTOR_MOTION_UNSUPPORTED?GH_SERVICES_FRONTIER:e?GH_SERVICES_ASSET:GH_SERVICES_OK;}
gh_scene_placement_status gh_enemy_ems_live_at(gh_enemy_ems *owner,uint32_t handle,gh_enemy_ems_live *out)
{if(owner!=(gh_enemy_ems*)1||handle<10||handle>11)return GH_PLACE_ARGUMENT;*out=(gh_enemy_ems_live){.actor=&actors[handle-10],.enemy2ad=(void*)1,.physical_row=0};return GH_PLACE_OK;}
gh_actor_motion_status gh_enemy_ems_remove_00290770(gh_enemy_ems *owner,gh_enemy_manager_remove *call,
 uint32_t handle,gh_se_voice_engine *voices,int *original,uint32_t *pc)
{(void)voices;C(owner==(gh_enemy_ems*)1&&handle>=10&&handle<=11);call->stage=2;*original=0;*pc=0;return GH_ACTOR_MOTION_OK;}
gh_actor_motion_status gh_enemy_ems_defer_2ad_mode3(gh_enemy_ems *owner,gh_enemy_deferred_2ad *call,
 uint32_t handle,const gh_title_player_view *detached,const gh_enemy_retire_bindings *b,uint32_t *pc)
{
 unsigned i=handle-10;C(owner==(gh_enemy_ems*)1&&i<2&&b->sound_context&&(!detached||detached==&actors[i].view));
 if(identities[i])C(identities[i]==call);else identities[i]=call;calls[i]++;
 call->identity=call;call->owner=owner;call->handle=handle;call->stage=1;
 if(fail_defer){fail_defer=0;*pc=0x28e068;return GH_ACTOR_MOTION_UNSUPPORTED;}
 call->stage=2;*pc=0;return GH_ACTOR_MOTION_OK;
}
gh_actor_motion_status gh_enemy_ems_collect_deferred_2ad(gh_enemy_ems *owner,gh_enemy_deferred_2ad *call,
 int *collected,uint32_t *pc)
{
 C(owner==(gh_enemy_ems*)1&&call->identity==call&&identities[call->handle-10]==call);collects++;*collected=0;*pc=0;
 if(fail_collect){fail_collect=0;*pc=0x1496c0;return GH_ACTOR_MOTION_UNSUPPORTED;}
 if(borrowed)return GH_ACTOR_MOTION_OK;
 call->stage=3;*collected=1;return GH_ACTOR_MOTION_OK;
}
gh_object_status gh_sound_object_slot_release_002cb340(void *context,int32_t slot,uint32_t *pc)
{(void)context;(void)slot;*pc=0;return GH_OBJECT_OK;}
static unsigned room_quiesces;static int quiesce_fails,prepare_fails,refs_fail;
gh_effect_status gh_effect_create_prepare_actor_retirement(gh_game_effects *effects,const gh_title_player_view *actor)
{C(effects&&actor);return prepare_fails?GH_EFFECT_UNSUPPORTED:GH_EFFECT_OK;}
gh_effect_status gh_effect_create_actor_has_live_refs(const gh_game_effects *effects,const gh_title_player_view *actor,int *out)
{C(effects&&actor&&out);*out=borrowed;return refs_fail?GH_EFFECT_ARGUMENT:GH_EFFECT_OK;}
gh_effect_status gh_effect_create_quiesce_actor_room_exit(gh_game_effects *effects,const gh_title_player_view *actor)
{C(effects&&actor);room_quiesces++;return quiesce_fails?GH_EFFECT_UNSUPPORTED:GH_EFFECT_OK;}
#include "../../src/platform/game_services_deferred.inc"
int main(void)
{
 gh_room_object_binding slots[2]={0};gh_actor_render_call renders[2]={{0}};
 gh_game_services s={.enemies=(gh_enemy_ems*)1,.pools={.objects=slots,.object_slots=2},.enemy_renders=renders};
 for(unsigned i=0;i<2;i++){actors[i].view=(gh_title_player_view){.bytes=raw[i],.size=sizeof(raw[i])};
  slots[i]=(gh_room_object_binding){.handle=10+i,.kind=GH_ROOM_OBJECT_ENEMY,.object=actors+i,.owner=raw[i]};}
 uint32_t pc;C(!gh_game_services_collect_deferred_enemies(&s,&pc)&&!pc&&!collects);
 C(gh_game_services_collect_deferred_enemies(NULL,&pc)==GH_SERVICES_ARGUMENT);
 C(gh_game_services_collect_deferred_enemies(&s,NULL)==GH_SERVICES_ARGUMENT);
 C(defer_enemy_backing(&s,99,NULL,1,&pc)==GH_ACTOR_MOTION_ARGUMENT&&!s.deferred_enemies);
 fail_defer=1;C(defer_enemy_backing(&s,10,&actors[0].view,0,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x28e068);
 gh_services_deferred_enemy *first=s.deferred_enemies;C(first&&first->token.stage==1);
 C(gh_game_services_collect_deferred_enemies(&s,&pc)==GH_SERVICES_FRONTIER&&pc==0x28e068&&s.deferred_enemies==first);
 C(!defer_enemy_backing(&s,10,&actors[0].view,0,&pc)&&s.deferred_enemies==first&&calls[0]==2&&first->token.stage==2);
 C(!gh_game_services_collect_deferred_enemies(&s,&pc)&&s.deferred_enemies==first&&first->token.stage==2);
 /* A stopped room exit must detach proven paused borrowers BEFORE handoff;
  * failed validation cannot mint a token or consume the underlying defer. */
 prepare_fails=1;C(scene_defer_enemy_backing(&s,11,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x305b90&&!calls[1]);prepare_fails=0;
 refs_fail=1;C(scene_defer_enemy_backing(&s,11,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x305b90&&!calls[1]);refs_fail=0;
 quiesce_fails=1;C(scene_defer_enemy_backing(&s,11,&pc)==GH_ACTOR_MOTION_UNSUPPORTED&&pc==0x305b90&&!calls[1]&&room_quiesces==1);quiesce_fails=0;
 C(!scene_defer_enemy_backing(&s,11,&pc)&&room_quiesces==2);gh_services_deferred_enemy *second=s.deferred_enemies;
 C(second!=first&&second->next==first&&second->acknowledged&&first->row==second->row&&identities[0]!=identities[1]);
 C(!defer_enemy_backing(&s,10,&actors[0].view,0,&pc)&&calls[0]==2);
 fail_collect=1;C(gh_game_services_collect_deferred_enemies(&s,&pc)==GH_SERVICES_FRONTIER&&pc==0x1496c0&&s.deferred_enemies==second);
 borrowed=0;C(!gh_game_services_collect_deferred_enemies(&s,&pc)&&s.deferred_enemies==first&&first->token.stage==3&&!first->acknowledged);
 first->acknowledged=1;C(!gh_game_services_collect_deferred_enemies(&s,&pc)&&!s.deferred_enemies);
 C(!gh_game_services_collect_deferred_enemies(&s,&pc)&&!pc);
 puts("PASS actual host token queue: same-address prefix retry, borrowed no-free, reused physical row, preserved error, Trans acknowledgement, idempotent empty collect");return 0;
}
