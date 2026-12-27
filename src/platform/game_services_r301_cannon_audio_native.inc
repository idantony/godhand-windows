/* Original R301 countdown SeCall reads the same CamManager fixed eye that
 * REL4010 published. The issue marker exists only during the real callback. */
static int room_r301_cannon_id_live(gh_game_services *, uint32_t *);
static int room_r301_cannon_ball_live(gh_game_services *, unsigned);
int room_r301_cannon_id_sound(gh_game_services *, int16_t, uint32_t *);
#include "game_services_r301_cannon_mast_impact_audio_native.inc"
static int room_r301_cannon_mast_live(const gh_game_services *s, gh_om_object **out)
{
  void *same = NULL;
  gh_actor_model *model = NULL;
  if (out)
    *out = NULL;
  if (!s || !out || !s->r301_cannon.mast ||
      gh_room_object_lookup(&s->pools, s->r301_cannon.mast, GH_ROOM_OBJECT_OM, &s->om_factory, &same) ||
      !same)
    return 0;
  gh_om_object *o = same;
  if (o->runtime_created || !o->registered || o->source.type != 0x416 || !o->source.bytes ||
      o->source.size < 64 || o->source.version < 2 || memcmp(o->source.bytes + 0x30, "mast\0\0\0\0", 8) ||
      !o->view.bytes || o->view.size < 0x5b4 || !o->view.alias_f0 || !o->view.bytes[0x2f4] ||
      o->view.bytes[0x2f4] > 2 || gh_om_factory_model_at(&s->om_factory, o->handle, &model) || !model ||
      !o->initialization || &o->initialization->model != model || model->native_identity != model ||
      !model->ready || !model->parts_ready || model->work != s->b.work || model->pools != &s->pools ||
      model->root.bytes != o->view.bytes || !o->acquired || !o->resource_manager ||
      o->resource.kind != 0x416 || !o->resource.file_extent_known || o->resource.file_extent != 126816u ||
      o->resource.size < 126816u ||
      gh_game_objects_validate_source(o->resource_manager, &o->resource.source, o->resource.bytes, 126816u))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 126816u; i++)
    hash = (hash ^ o->resource.bytes[i]) * UINT64_C(1099511628211);
  if (hash != UINT64_C(0x0ad46d71ad653662))
    return 0;
  *out = o;
  return 1;
}
static int room_r301_cannon_sound_issued(const void *owner, int16_t program, const float position[4])
{
  const gh_game_services *s = owner;
  if (!s || !position || !s->r301_cannon_id.sound_active || s->r301_cannon_id.sound_program != program ||
      s->r301_cannon_id.sound != room_r301_cannon_id_sound || !s->b.work || s->b.work->room != 0x301 ||
      !s->module.bound || s->module.room != 0x301 || s->r301_init_stage != 12 ||
      !s->r301_cannon.constructed || memcmp(position, s->r301_cannon_id.sound_position, 16))
    return 0;
  if (program == 0x32) {
    gh_om_object *mast = NULL;
    return s->r301_cannon.mode == 3 && !s->r301_cannon.step && (s->r301_cannon.flags & 0x10u) &&
           s->r301_game.sound_call_pc == 0x3358 && room_r301_cannon_mast_live(s, &mast) &&
           !memcmp(position, mast->view.alias_f0, 16);
  }
  if (s->r301_cannon.camera != &s->fixed_camera || !s->fixed_camera.camera.constructed ||
      s->fixed_camera.camera.identity != &s->fixed_camera.identity ||
      u32(s->fixed_camera.camera.fields + 0x35c) != 0x41d8b8 ||
      memcmp(position, s->fixed_camera.camera.fields + 0x210, 16))
    return 0;
  /* REL31B4 is the actual selector4 decision, before the ball's bit4
  * acknowledgement. The game owns the stable cursor across retries. */
  if (program == 0xb2) {
    const unsigned pool = s->r301_game.sound_ball_index;
    return s->r301_cannon.mode == 2 && s->r301_game.phase == 4 && s->r301_game.sound_call_pc == 0x31b4 &&
           s->r301_game.sound_selector == 4 && s->r301_game.selector == 4 && pool < 5 &&
           s->r301_game.pool == pool && s->r301_game.cursor < 5 &&
           s->r301_game.cursor < s->r301_cannon.round_size &&
           s->r301_cannon.round_ball[s->r301_game.cursor] == pool &&
           !(s->r301_cannon.ball[pool].flags & 6u) &&
           room_r301_cannon_ball_live((gh_game_services *)s, pool);
  }
  const unsigned phase = s->r301_cannon_id.countdown_phase;
  const int16_t timer = (int16_t)s->r301_cannon_id.countdown_timer;
  return (s->r301_cannon_id.flags & 1u) && ((program == 0xb0 && phase >= 1 && phase <= 3 && timer == 15) ||
                                            (program == 0xb1 && phase == 4 && timer == 20));
}
int room_r301_cannon_id_sound(gh_game_services *s, int16_t program, uint32_t *pc)
{
  if (!room_r301_cannon_id_live(s, pc) || s->r301_cannon_id.sound_active)
    return 1;
  memcpy(s->r301_cannon_id.sound_position, s->fixed_camera.camera.fields + 0x210, 16);
  s->r301_cannon_id.sound_program = program;
  s->r301_cannon_id.sound_active = 1;
  uint32_t handle = 0;
  gh_actor_motion_status status = gh_actor_attached_sound_r301_cannon_positioned(
      &s->enemy_sound, s, room_r301_cannon_sound_issued, program, s->r301_cannon_id.sound_position, &handle,
      pc);
  s->r301_cannon_id.sound_active = 0;
  if (status) {
    if (!*pc)
      *pc = 0x2cb968;
    return 1;
  }
  *pc = 0;
  return 0;
}
/* REL3358: actual mast world position; never substitute the fixed eye. */
int room_r301_cannon_mast_sound(gh_game_services *s, uint32_t *pc)
{
  if (!room_r301_cannon_id_live(s, pc))
    return 1;
  gh_om_object *mast = NULL;
  if (s->r301_cannon_id.sound_active || !room_r301_cannon_mast_live(s, &mast)) {
    *pc = 0x3358;
    return 1;
  }
  gh_voice_status bound = gh_se_voice_bind_external_adx(
      s->b.voices, s->b.assets->dvd->disc, s->b.sound_control, s->b.boot_elf, s->b.boot_elf_bytes);
  if (bound) {
    *pc = gh_se_voice_frontier(s->b.voices);
    if (!*pc)
      *pc = 0x2ca34c;
    return 1;
  }
  memcpy(s->r301_cannon_id.sound_position, mast->view.alias_f0, 16);
  s->r301_cannon_id.sound_program = 0x32;
  s->r301_cannon_id.sound_active = 1;
  uint32_t handle = 0;
  gh_actor_motion_status status =
      gh_actor_attached_sound_r301_cannon_positioned(&s->enemy_sound, s, room_r301_cannon_sound_issued,
                                                     0x32, s->r301_cannon_id.sound_position, &handle, pc);
  s->r301_cannon_id.sound_active = 0;
  if (status) {
    if (!*pc)
      *pc = 0x2cb968;
    return 1;
  }
  *pc = 0;
  return 0;
}
