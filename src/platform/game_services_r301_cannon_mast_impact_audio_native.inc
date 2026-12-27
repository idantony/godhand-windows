/* Original REL3510/35B4: reflected ball -> mast, before counters/debit.
 * This source does not depend on the countdown or on the later broken mast. */
static int room_r301_mast_impact_issued(const void *owner, int16_t program, const float position[4])
{
  const gh_game_services *s = owner;
  if (!s || program != 0x5b || !position || !s->b.work || s->b.work->room != 0x301 || !s->module.bound ||
      s->module.room != 0x301 || s->r301_init_stage != 12 || !s->r301_cannon.constructed ||
      s->r301_cannon.mode != 2 || s->r301_game.phase != 14 || s->r301_game.mast_impact_stage != 1 ||
      s->r301_game.sound_call_pc != 0x35b4 || !s->r301_cannon_id.sound_active ||
      s->r301_cannon_id.sound_program != program ||
      memcmp(position, s->r301_cannon_id.sound_position, 16) ||
      memcmp(position, s->r301_game.impact_position, 12) || position[3] != 1.0f)
    return 0;
  const unsigned pool = s->r301_game.pool, cursor = s->r301_game.cursor;
  if (pool >= 5 || cursor >= 5 || cursor >= s->r301_cannon.round_size ||
      s->r301_cannon.round_ball[cursor] != pool || !(s->r301_cannon.ball[pool].flags & 0x10u))
    return 0;
  const gh_om_object *ball = s->r301_cannon.ball[pool].object;
  gh_actor_model *bm = NULL, *mm = NULL;
  const gh_om_factory *factory = NULL;
  void *same = NULL;
  if (!ball || gh_om_factory_model_at(&s->om_factory, ball->handle, &bm) || !bm ||
      gh_om_r301_ball_sound_owner(bm, &factory) != ball || factory != &s->om_factory ||
      !s->r301_cannon.mast ||
      gh_room_object_lookup(&s->pools, s->r301_cannon.mast, GH_ROOM_OBJECT_OM, &s->om_factory, &same) ||
      !same)
    return 0;
  const gh_om_object *mast = same;
  if (mast->runtime_created || !mast->registered || mast->source.type != 0x416 || !mast->source.bytes ||
      mast->source.size < 64 || mast->source.version < 2 ||
      memcmp(mast->source.bytes + 0x30, "mast\0\0\0\0", 8) ||
      gh_om_factory_model_at(&s->om_factory, mast->handle, &mm) || !mm || !mast->initialization ||
      &mast->initialization->model != mm || mm->native_identity != mm || !mm->ready || !mm->parts_ready ||
      mm->work != s->b.work || mm->pools != &s->pools || mm->root.bytes != mast->view.bytes ||
      !mast->view.alias_f0 || !ball->view.alias_f0 || !mast->acquired || !mast->resource_manager ||
      mast->resource.kind != 0x416 || !mast->resource.file_extent_known ||
      mast->resource.file_extent != 126816u || mast->resource.size < 126816u ||
      gh_game_objects_validate_source(mast->resource_manager, &mast->resource.source, mast->resource.bytes,
                                      126816u))
    return 0;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (size_t i = 0; i < 126816u; i++)
    hash = (hash ^ mast->resource.bytes[i]) * UINT64_C(1099511628211);
  return hash == UINT64_C(0x0ad46d71ad653662) && !memcmp(position, mast->view.alias_f0, 4) &&
         !memcmp(position + 1, ball->view.alias_f0 + sizeof(float), sizeof(float)) &&
         !memcmp(position + 2, mast->view.alias_f0 + 2 * sizeof(float), sizeof(float));
}
int room_r301_cannon_mast_impact_sound(gh_game_services *s, uint32_t *pc)
{
  if (!s || !pc)
    return 1;
  *pc = 0x35b4;
  if (s->r301_cannon_id.sound_active)
    return 1;
  memcpy(s->r301_cannon_id.sound_position, s->r301_game.impact_position, 12);
  s->r301_cannon_id.sound_position[3] = 1.0f;
  s->r301_cannon_id.sound_program = 0x5b;
  s->r301_cannon_id.sound_active = 1;
  uint32_t handle = 0;
  gh_actor_motion_status status =
      gh_actor_attached_sound_r301_cannon_positioned(&s->enemy_sound, s, room_r301_mast_impact_issued, 0x5b,
                                                     s->r301_cannon_id.sound_position, &handle, pc);
  s->r301_cannon_id.sound_active = 0;
  if (status) {
    if (!*pc)
      *pc = 0x2cb968;
    return 1;
  }
  *pc = 0;
  return 0;
}
