/* REL 2AE8. The encounter task owns bits 2, 4 and the timed spawn.
 * The controller owns the player, camera, pad and countdown handoff. */
#include "game_services_r301_cannon_player_native.inc"
static int room_r301_fade(gh_game_services *s, unsigned frames, uint32_t from, uint32_t to, uint32_t *pc)
{
  const uint8_t *sys = (const uint8_t *)s->b.work;
  if (!s->b.fade || !s->b.display) {
    *pc = 0x307208;
    return 1;
  }
  const gh_screen_fade_context fade = {s->b.display->screen_width, s->b.display->gs_y_origin,
                                       u32(sys + 0x564), u32(sys + 0x5e0)};
  if (gh_screen_fade_start_00307208(s->b.fade, &fade, 0, frames, 0, from, to, 15)) {
    *pc = 0x307208;
    return 1;
  }
  return 0;
}
static int room_r301_start_2ae8(gh_game_services *s, uint32_t *pc)
{
  if (!s->title_player.ready)
    return 0;
  uint8_t *sys = (uint8_t *)s->b.work;
  switch (s->r301_cannon.step) {
  case 0: {
    if (room_r301_cannon_id_4238(s, pc))
      return 1;
    s->r301_cannon.round_timer = 0;
    s->r301_cannon.round_index = 0;
    s->r301_cannon.round_size = 0;
    s->r301_cannon.shots_fired = 0;
    s->r301_cannon.round_hits = 0;
    s->r301_cannon.mast_hits = 0;
    s->r301_cannon.hit_cooldown = 0;
    s->r301_cannon.shot_timer = 30;
    unsigned level;
    if (gh_core_save_game_level_001fa010(s->b.save, s->b.boot_elf, s->b.boot_elf_bytes, &level)) {
      *pc = 0x1fa010;
      return 1;
    }
    /* 4E50. Out-of-range difficulty takes the level-one branch. */
    static const uint8_t tuning[5][3] = {{15, 15, 3}, {15, 20, 3}, {15, 20, 4}, {12, 20, 4}, {11, 20, 5}};
    const uint8_t *row = tuning[level >= 1 && level <= 5 ? level - 1 : 0];
    s->r301_cannon.shot_interval = row[0];
    s->r301_cannon.goal_hits = row[1];
    s->r301_cannon.round_limit = row[2];
    s->r301_cannon.flags |= 0x40u;
    if (room_r301_cannon_player(s, 1, pc))
      return 1;
    ++s->r301_cannon.step;
    /* The original falls through to the first positioning call. */
  }
  /* fall through */
  case 1: {
    s->r301_cannon.flags |= 2u;
    gh_at_native_unit at;
    float center[4] = {0, 0, 0, 1};
    if (gh_scene_at_find_id_002c3118(&s->scene_at, 1, &at) || !at.bytes ||
        gh_scene_at_center_002c0e78(at, center)) {
      *pc = 0x2c0e78;
      return 1;
    }
    uint32_t xyz[3];
    memcpy(xyz, center, 12);
    const gh_title_player_view *aux = s->player_tail.active_child && s->player_tail.child_original_return
                                          ? &s->player_child.object.view
                                          : NULL;
    if (gh_title_player_set_script_position_0012ce60(&s->title_player.view, aux, xyz)) {
      *pc = 0x12ce60;
      return 1;
    }
    w32(s->title_player.view.bytes + 0x104, 0x40490fdb);
    break;
  }
  case 2:
    break;
  case 3:
    if (!(s->r301_cannon.flags & 4u))
      return 0;
    if (room_r301_fade(s, 10, 0, 0xff000000u, pc))
      return 1;
    break;
  case 4: {
    if (!s->b.fade) {
      *pc = 0x307718;
      return 1;
    }
    if (!(gh_screen_fade_status_00307718(s->b.fade) & 4u))
      return 0;
    if (room_r301_fade(s, 8, 0xff000000u, 0, pc))
      return 1;
    const float eye[4] = {-5.43f, 6.18f, 32.2f, 1}, target[4] = {-6.09f, 6.15f, 28.55f, 1};
    if (room_r301_camera_4010(s, eye, target, pc))
      return 1;
    break;
  }
  case 5:
    s->r301_cannon.timer = 30;
    break;
  case 6:
    if (s->r301_cannon.timer) {
      --s->r301_cannon.timer;
      return 0;
    }
    w32(sys + 0x5d8, u32(sys + 0x5d8) | 0xf8000000u);
    if (room_r301_cannon_id_49b0(s, 1, pc))
      return 1;
    break;
  case 7:
    if (!(u32(sys + 0x1a0) & 0xf0000000u))
      return 0;
    w32(sys + 0x5d8, u32(sys + 0x5d8) & ~0xf8000000u);
    if (!s->b.sound_control) {
      *pc = 0x2e5c;
      return 1;
    }
    s->b.sound_control->bgm_state_13c = 2;
    if (room_r301_cannon_id_49b0(s, 0, pc) || room_r301_cannon_id_44a8(s, 1, pc))
      return 1;
    break;
  case 8:
    if (!(s->r301_cannon_id.flags & 1u)) {
      s->r301_cannon.step = 0;
      s->r301_cannon.mode = 2;
      s->r301_cannon.flags = 0;
    }
    return 0;
  default:
    return 0;
  }
  ++s->r301_cannon.step;
  return 0;
}
