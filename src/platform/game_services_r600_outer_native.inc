#include "../core/game_r600_outer_sound.h"
static int room_r600_outer_sound(gh_game_services *s, uint8_t stamp, int16_t program, uint32_t *pc)
{
  gh_game_title_player *actor = NULL;
  uint32_t handle = 0;
  gh_enemy_ems_live live;
  if (gh_enemy_manager_get_00290868(s->b.init, stamp, &actor) || !actor ||
      gh_enemy_ems_handle_for_actor(s->enemies, actor, &handle) || !handle ||
      gh_enemy_ems_live_at(s->enemies, handle, &live) || live.actor != actor ||
      !gh_r600_outer_sound_resource(live.model, stamp)) {
    *pc = 0x290868;
    return 1;
  }
  const gh_motion_sound_request sound = {
      .model = live.model, .actor = &actor->view, .bank = 2, .program = program};
  if (live.model->r600_outer_sound_request) {
    *pc = 0x2cba48;
    return 1;
  }
  live.model->r600_outer_sound_request = &sound;
  const gh_actor_motion_status status =
      gh_actor_attached_sound_motion(&s->enemy_sound, &sound, &handle, pc);
  live.model->r600_outer_sound_request = NULL;
  if (status) {
    if (!*pc)
      *pc = 0x2cba48;
    return 1;
  }
  return 0;
}
