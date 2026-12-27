/* Original card-slot helpers run after the current Blackjack Main handler. */
const gh_om_object *gh_om_card_registered_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  if (!m || m->native_identity != m || !m->ready || !m->pools || !m->work || !m->pools->initialized ||
      !m->pools->objects || m->pools->object_slots > m->pools->object_capacity)
    return NULL;
  for (size_t i = 0; i < m->pools->object_slots; i++) {
    const gh_room_object_binding *b = m->pools->objects + i;
    if (b->kind != GH_ROOM_OBJECT_OM || !b->object || !b->owner)
      continue;
    const gh_om_object *o = b->object;
    if (!gh_om_card_resource(o) || o->r007_card_factory != b->owner || o->handle != b->handle ||
        !o->r007_card_initialized || !o->initialization || &o->initialization->model != m ||
        m->root.bytes != o->view.bytes || m->root.alias_f0 != o->view.alias_f0 ||
        m->work != o->r007_card_factory->bindings.work)
      continue;
    if (factory)
      *factory = o->r007_card_factory;
    return o;
  }
  return NULL;
}
int gh_om_card_sound_request(const gh_actor_model *m, const gh_motion_sound_request *q)
{
  const gh_om_object *o = gh_om_card_registered_owner(m, NULL);
  return o && q && o->r007_card_sound == q && q->model == m && q->actor == &m->root && !q->other_actor &&
         !q->part && q->bank == 2 && (q->program == 0 || q->program == 1) && !q->argument7 &&
         !q->argument8 && !q->sequence_owner && !q->sequence_record_index &&
         !memcmp(q->sequence_record, (const uint8_t[12]){0}, 12) && !q->sequence_surface;
}

gh_scene_placement_status gh_blackjack_card_face_001d0c98(gh_blackjack_card_slot *s, int up, int animated)
{
  if (!s || !gh_om_card_resource(s->object) || !s->object->r007_card_initialized || (up != 0 && up != 1) ||
      (animated != 0 && animated != 1))
    return GH_PLACE_ARGUMENT;
  if (up) {
    if (s->flags & 6u)
      return GH_PLACE_OK;
    if (animated)
      s->flags |= 4u;
    else {
      put(s->object->view.bytes + 0x104, 0);
      s->flags |= 2u;
    }
  } else {
    if (!(s->flags & 2u) || (s->flags & 4u))
      return GH_PLACE_OK;
    if (animated)
      s->flags |= 4u;
    else {
      put(s->object->view.bytes + 0x104, 0x40490fdb);
      s->flags &= ~2u;
    }
  }
  return GH_PLACE_OK;
}
gh_scene_placement_status gh_blackjack_card_move_001d0ce8(gh_blackjack_card_slot *s)
{
  if (!s || !gh_om_card_resource(s->object) || !s->object->r007_card_initialized)
    return GH_PLACE_ARGUMENT;
  if (!(s->flags & 4u))
    return GH_PLACE_OK;
  uint8_t *p = s->object->view.bytes;
  float step;
  const uint32_t bits = 0x3e20d97c;
  memcpy(&step, &bits, 4);
  float angle = add(number(p + 0x104), step), normalized;
  if (!(s->flags & 2u)) {
    if (gh_id_angle_reference_001f7d48(angle, &normalized))
      return GH_PLACE_UNSUPPORTED;
    angle = normalized;
    if (angle >= 0) {
      angle = 0;
      s->flags = (s->flags | 2u) & ~4u;
    }
  } else {
    float pi;
    const uint32_t b = 0x40490fdb;
    memcpy(&pi, &b, 4);
    if (angle >= pi) {
      angle = pi;
      s->flags &= ~6u;
    }
    if (gh_id_angle_reference_001f7d48(angle, &normalized))
      return GH_PLACE_UNSUPPORTED;
    angle = normalized;
  }
  memcpy(p + 0x104, &angle, 4);
  return GH_PLACE_OK;
}
