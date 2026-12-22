#include "game_enemy_shadow.h"
#include "game_enemy_row2.h"
gh_actor_motion_status gh_enemy_shadow_initialize_00204b10(gh_enemy_shadow*s,gh_enemy_pose*pose){
 if(!s||!pose||pose->stage!=3||!pose->motion||!pose->motion->hp||!pose->motion->hp->tail||!pose->motion->hp->tail->entry)return GH_ACTOR_MOTION_ARGUMENT;
 if(s->stage&&s->pose!=pose)return GH_ACTOR_MOTION_BUSY;gh_enemy_entry*e=pose->motion->hp->tail->entry;
 /* Original204B10 selects the ordinary shadow pattern for own220;
  * its constructor flags and room are not read at this operation. */
 const int devil=gh_enemy_entry_has_registered_transform_resource(e);
 if((e->request.object_kind==0x220||e->request.dependency_kind==0x220)&&!devil)
  return GH_ACTOR_MOTION_ARGUMENT;
 if (!devil && !gh_enemy_entry_model_is_em1f_clone(&e->initialize.model.model) &&
     !gh_enemy_is_cem00_placement(&e->request, e->b.work->room) &&
     !(gh_enemy203_is_r104_entry(&e->request, e->b.work->room) ||
       gh_enemy203_is_r202_entry(&e->request, e->b.work->room)) &&
     !gh_enemy204_is_r103_entry(&e->request, e->b.work->room) && e->request.dependency_kind != 0x20a &&
     !gh_enemy202_is_room_supported_profile(&e->request, e->b.work->room))
   return GH_ACTOR_MOTION_ARGUMENT;
 if(!s->stage){gh_title_player_status status=gh_game_actor_shadow_initialize_0014ef50(&s->shadow,&e->object.view,0x780,0x3c3f68);if(status){s->frontier=0x14ef50;return GH_ACTOR_MOTION_UNSUPPORTED;}s->pose=pose;s->stage=1;}
 /* Next2022D0 scalar/AI initializer prefix pending. */
 s->frontier=0x204b4c;e->frontier=s->frontier;return GH_ACTOR_MOTION_UNSUPPORTED;
}
