/* R301 REL2098's final SeCall is after real Create/Init/SetMove/SetEffect.
 * A stable request survives a suspended native voice construction. */
int room_r301_ball_sound_2098(gh_game_services *s, gh_om_object *object, uint32_t *pc)
{
  if (!s || !object || !pc) {
    if (pc)
      *pc = 0x21e8;
    return 1;
  }
  *pc = 0x21e8;
  if (!s->b.work || s->b.work->room != 0x301 || !s->module.bound || s->module.room != 0x301 ||
      s->r301_init_stage != 12 || !s->r301_cannon.constructed ||
      (s->r301_ball_sound_owner && s->r301_ball_sound_owner != object))
    return 1;
  gh_actor_model *model = NULL;
  const gh_om_factory *factory = NULL;
  if (gh_om_factory_model_at(&s->om_factory, object->handle, &model) || !model ||
      gh_om_r301_ball_sound_owner(model, &factory) != object || factory != &s->om_factory ||
      object->resource.bytes != s->r301_ball_resource.bytes ||
      object->resource.file_extent != s->r301_ball_resource.file_extent ||
      object->resource.source.owner != s->r301_ball_resource.source.owner ||
      object->resource.source.owner_identity != s->r301_ball_resource.source.owner_identity ||
      object->resource.source.generation != s->r301_ball_resource.source.generation)
    return 1;
  if (object->r301_ball_sound_complete) {
    *pc = 0;
    return 0;
  }
  if (!s->r301_ball_sound_owner) {
    s->r301_ball_sound_call =
        (gh_motion_sound_request){.model = model, .actor = &object->view, .bank = 0, .program = 0x104};
    s->r301_ball_sound_owner = object;
  }
  if (s->r301_ball_sound_call.model != model || s->r301_ball_sound_call.actor != &object->view)
    return 1;
  object->r301_ball_sound_call = &s->r301_ball_sound_call;
  uint32_t handle = 0;
  gh_actor_motion_status status =
      gh_actor_attached_sound_motion(&s->enemy_sound, &s->r301_ball_sound_call, &handle, pc);
  object->r301_ball_sound_call = NULL;
  if (status) {
    if (!*pc)
      *pc = 0x2cba48;
    return 1;
  }
  object->r301_ball_sound_complete = 1;
  s->r301_ball_sound_owner = NULL;
  s->r301_ball_sound_call = (gh_motion_sound_request){0};
  *pc = 0;
  return 0;
}
