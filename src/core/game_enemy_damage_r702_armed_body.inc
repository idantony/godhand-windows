/* R702 #3's real6C weapon recovery can be struck by #4's falling
 * Give2E. This is an enemy body hit, not a second playerTake19. */
static int r702_armed6c_body_take(const gh_enemy_actor *enemy, const gh_hitarea_object *body,
                                  const gh_title_player_view *source)
{
  if (!enemy || !source || body != &enemy->hitareas.units[0] || !enemy->hitareas.created[0] ||
      !body->bytes || body->size < 0x64 || body->fallback || body->group != 2 ||
      body->state != enemy->entry.b.init || word(body->bytes + 0x44) != 0x002e0000u ||
      word(body->bytes + 0x4c) != 10 || word(body->bytes + 0x40) != UINT32_MAX ||
      word(body->bytes + 0x60) != 3)
    return 0;
  const gh_enemy_entry *e = &enemy->entry;
  const gh_actor_motion *m = &enemy->motion.motion;
  const uint8_t *p = e->object.view.bytes;
  const gh_enemy_weapon_init *held = gh_enemy_timers_held_weapon(&enemy->timers);
  gh_object_view weapon;
  if (enemy->stage != 13 || !gh_r702_armed_binding(&m->b) || m->b.model != &e->initialize.model.model ||
      e->initialize.model.model.motion_owner != m || !owned_reaction_invocation(enemy) || !held ||
      !gh_registered_equipment_owner(e, held, 0x361) ||
      !gh_registered_equipment_resource(held->weapon, &weapon) || enemy->timers.loose ||
      enemy->timers.room_weapon_handle || enemy->timers.room_weapon_factory || m->start_frame_bits ||
      m->blend_frames != 10 || m->flags || p[0x17c3] ||
      !gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, 0x3e4) ||
      !arena_motion_sample(m, p, 0x3e4, 10, 0, 0) ||
      !((word(p + 0x2f4) == 0x16c00u && half(p + 0x54a) > 0 && half(p + 0x54a) <= 10) ||
        (word(p + 0x2f4) == 2 && !half(p + 0x54a) && word(p + 0x17ac) > 0 && word(p + 0x17ac) <= 10 &&
         word(p + 0x17b4) == 10)))
    return 0;
  gh_title_player_view *owner = NULL;
  const gh_title_player_view *last = NULL;
  if (gh_hitarea_object_actor(body, &owner) || owner != &e->object.view ||
      gh_hitarea_object_last_hit_actor(body, &last) || last != source)
    return 0;
  const gh_enemy_entry *sender = registered_body_sender(e, source);
  if (!sender || sender == e || sender->resource.bytes != e->resource.bytes ||
      sender->request.dependency_kind != 0x225 || sender->request.entry_number != 4 ||
      source->size < 0x1978 || word(source->bytes + 0x2f4) != 0x10301u)
    return 0;
  const gh_actor_model *model = &sender->initialize.model.model;
  const gh_actor_motion *a = model->motion_owner;
  if (!a || a->b.model != model || !gh_r702_em25_binding(&a->b) || !gh_r702_19_bound_recoil(a) ||
      !gh_actor_motion_matches_enemy_call(sender, a, 2, 1, 0))
    return 0;
  const gh_enemy_actor *from = (const gh_enemy_actor *)sender;
  if (from->stage != 13 || &from->motion.motion != a ||
      !gh_enemy_late_boss_19_retained(from, from->late19.source) || !from->hitareas.created[5])
    return 0;
  const gh_hitarea_object *give = &from->hitareas.units[5];
  gh_title_player_view *giver = NULL;
  return give->bytes && give->size >= 0x50 && !give->fallback && give->group == 1 &&
         give->state == body->state && !gh_hitarea_object_actor(give, &giver) && giver == source &&
         word(give->bytes + 0x44) == 0x002e0000u && word(give->bytes + 0x4c) == 10 &&
         word(give->bytes + 0x40) == UINT32_MAX;
}
