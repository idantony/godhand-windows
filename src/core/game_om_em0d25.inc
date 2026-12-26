#include "game_actor_motion_r700_em0d25.h"
/*227898/227B78 publish selector9 only from the actual marker interval. */
int gh_om3be_em0d25_launch_source(const gh_enemy_entry *e)
{
  const gh_actor_model *model = e ? &e->initialize.model.model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !gh_r700_em0d25_owner(&m->b) || m->b.model != model || !isfinite(m->sequence_time) ||
      !isfinite(m->sequence_window) || m->sequence_window <= 0 || m->sequence_stage || m->sequence_pending)
    return 0;
  const unsigned row = gh_r700_em0d25_issued_row(m);
  if (row != 0x1f18 && row != 0x1f34)
    return 0;
  const uint8_t *p = e->object.view.bytes;
  if (!(w(p + 0x3ac) & 1u) || memcmp(p + 0x41c, &m->sequence_time, 4))
    return 0;
  const size_t seq = m->sequence_offset, n = e->resource.file_extent;
  if (seq > n || n - seq < 32)
    return 0;
  const uint8_t *s = e->resource.bytes + seq;
  uint16_t off, count;
  memcpy(&off, s + 0x10, 2);
  memcpy(&count, s + 0x12, 2);
  if (memcmp(s, "SEQ", 4) || s[0x1b] != 1 || off < 32 || off > n - seq || count > (n - seq - off) / 8)
    return 0;
  const unsigned mask =
      gh_actor_sequence_interval_mask(s + off, count, m->sequence_time, m->sequence_window);
  return (mask & 1u) && (w(p + 0x3ac) & 65535u) == mask;
}
const gh_om_object *gh_om3be_em0d25_registered_owner(const gh_actor_model *m, const gh_om_factory **factory)
{
  if (factory)
    *factory = NULL;
  const gh_om_factory *f = NULL;
  const gh_om_object *o = registered_3be_model(m, &f);
  if (!o)
    return NULL;
  const gh_om3be_state *s = (const gh_om3be_state *)o->initialization;
  const gh_object_view *r = &s->em0d25_resource;
  if (!s->em0d25_issued || s->stage < 7 || m->work->room != 0x700 || !m->parts_ready ||
      o->resource.kind != 0x3be || w(o->view.bytes + 0x610) != 0x13 || !s->em0d25_shooter ||
      s->shooter != &s->em0d25_shooter->object.view || r->kind != 0x276 || !r->file_extent_known ||
      r->file_extent != 5777856u || r->file_extent > r->size || !r->source.owner ||
      gh_game_objects_validate_source(r->source.owner, &r->source, r->bytes, r->file_extent))
    return NULL;
  const gh_effect_create_call *call = &s->launch_effect;
  if (!call->active || call->request.actor != &o->view || call->request.bank != 0x58 ||
      call->request.index != 0x40 || call->request.mode || call->request.selector != -1 ||
      (s->stage == 9 && !call->complete))
    return NULL;
  if (factory)
    *factory = f;
  return o;
}
gh_scene_placement_status gh_om3be_launch_em0d25_001bb548(gh_om3be_state *s, const gh_enemy_entry *e,
                                                          const float origin[3], const float velocity[3],
                                                          unsigned heat,
                                                          const gh_effect_create_bindings *effects)
{
  if (!s || !e || !effects || s->stage < 6 || s->stage > 9)
    return GH_PLACE_ARGUMENT;
  if (!s->em0d25_issued) {
    if (s->stage != 6 || !gh_om3be_em0d25_launch_source(e) || s->common.model.work != e->b.work ||
        s->common.model.pools != e->b.pools ||
        registered_3be_model(&s->common.model, NULL) != s->common.object)
      return GH_PLACE_ARGUMENT;
    s->em0d25_resource = e->resource;
    s->em0d25_shooter = e;
    s->em0d25_issued = 1;
  } else if (s->em0d25_shooter != e || !s->em0d25_resource.source.owner ||
             gh_game_objects_validate_source(s->em0d25_resource.source.owner, &s->em0d25_resource.source,
                                             s->em0d25_resource.bytes, s->em0d25_resource.file_extent))
    return GH_PLACE_ARGUMENT;
  return gh_om3be_launch_001bb548(s, &e->object.view, origin, velocity, heat, 0x13, effects);
}
