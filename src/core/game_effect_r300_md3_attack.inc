#include "game_actor_motion_r300_md3_attack.h"
/* A born CORE58:66 retains its actual registered MD3 lender when
 * the attack C1 changes. Factory birth additionally checks114C's literal. */
static int r300_md3_trail_owner(const gh_actor_model *model, const gh_title_player_view *actor)
{
  return model && model->motion_owner && model->enemy_entry && actor == &model->enemy_entry->object.view &&
         gh_r300_md3_attack_resource(&model->motion_owner->b);
}
