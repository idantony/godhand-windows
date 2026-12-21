#ifndef GH_GAME_OM_R202_DAGGER_H
#define GH_GAME_OM_R202_DAGGER_H
#include "game_om_factory.h"
#include "game_actor_motion.h"
#include "game_effect_create.h"
#include "game_enemy_entry.h"
/* One original 26AA30 + conditional26B240. Separate companions for parts10/16;
 * reset only for a NEW authored mark, never to retry a suspended sound. */
typedef struct {
 gh_om_runtime_create create;
 gh_om_object *object;
 gh_om_factory *factory;
 const gh_enemy_entry *source;
 const gh_title_player_view *player;
 uint32_t source_handle;
 unsigned part;
 float origin[3],velocity[3];
 gh_motion_sound_request sound;
 uint8_t stage,complete;
} gh_om_r202_dagger_call;
gh_actor_motion_status gh_om_r202_escort_dagger_0026aa30(gh_om_r202_dagger_call *,
 gh_om_factory *,gh_enemy_entry *,const gh_title_player_view *player,unsigned part,
 gh_motion_sound_consumer,void *sound_context,uint32_t *frontier);
const gh_om_object *gh_om_r202_dagger_owner(const gh_actor_model *,const gh_om_factory **);
int gh_om_r202_dagger_give(const gh_room_pools *,const gh_boot_work *,const gh_title_player_view *);
int gh_om_r202_dagger_effect_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om_r202_dagger_impact_request(const gh_actor_model *,const gh_effect_create_call *);
int gh_om_r202_dagger_sound_request(const gh_actor_model *,const gh_motion_sound_request *);
#endif
