#include "game_om_r301_em70_projectile.h"
/* EM70 secondEFF/TBL1: subtype6/7/8/9/A maps to5/6/8/7/2.
 *Each is exactly one authored part0 ESP15 line with20 mode1 copies.
 * Birth uses the synchronous native launch call; retained consumers use
 * its captured object handle and EM70 DAT epoch, independent of shooterAI. */
static unsigned r301_em70_c807_member(gh_effect_view row)
{
  if (!row.bytes || row.size != 0x2f0)
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 0; i < 0x2f0; ++i)
    hash = (hash ^ row.bytes[i]) * UINT64_C(0x100000001b3);
  switch (hash) {
  case UINT64_C(0x6e002cfdfa692643):
    return 5;
  case UINT64_C(0x682cec9df12df9d3):
    return 6;
  case UINT64_C(0x378648c366ce1bb7):
    return 8;
  case UINT64_C(0x99695de31420591d):
    return 7;
  case UINT64_C(0x92a48f0b9ee5ef94):
    return 2;
  default:
    return 0;
  }
}
static unsigned r301_em70_projectile_member(unsigned type)
{
  switch (type) {
  case 6:
    return 5;
  case 7:
    return 6;
  case 8:
    return 8;
  case 9:
    return 7;
  case 10:
    return 2;
  default:
    return 0;
  }
}
static size_t r301_em70_c807_est(unsigned member)
{
  switch (member) {
  case 5:
    return 0x49b820;
  case 6:
    return 0x49bb20;
  case 8:
    return 0x49c120;
  case 7:
    return 0x49be20;
  case 2:
    return 0x498ed0;
  default:
    return 0;
  }
}
static int r301_em70_c807_record(gh_effect_view row)
{
  return r301_em70_c807_member(row) != 0;
}
static int r301_em70_c807_source(const gh_object_source_witness *source, gh_effect_view row)
{
  return source && source->owner && source->kind == 0x270 && source->bytes && source->size >= 5085312u &&
         !gh_game_objects_validate_source(source->owner, source, source->bytes, 5085312u) &&
         r301_em70_c807_member(row) &&
         row.bytes == source->bytes + r301_em70_c807_est(r301_em70_c807_member(row)) + 16;
}
static const gh_om_object *r301_em70_c807_object(const object_effect_owner *capture,
                                                 const gh_object_source_witness *source, gh_effect_view row)
{
  if (!capture || !object_owner_live(capture) || !r301_em70_c807_source(source, row))
    return NULL;
  const gh_om_factory *factory = NULL;
  const gh_om_object *o = gh_om3be_r301_em70_registered_owner(capture->model, &factory);
  if (!o || factory != capture->factory || o->handle != capture->handle ||
      r301_em70_projectile_member(w(o->view.bytes + 0x610)) != r301_em70_c807_member(row))
    return NULL;
  const gh_om3be_state *state = (const gh_om3be_state *)o->initialization;
  const gh_object_view *r = &state->em70_resource;
  return r->bytes == source->bytes && r->source.owner == source->owner &&
                 r->source.generation == source->generation && r->file_extent == 5085312u
             ? o
             : NULL;
}
static int r301_em70_c807_emitter(const gh_game_effects *e, const gh_effect_emitter_view *v,
                                  const emitter_metadata *m)
{
  if (!e || !e->native || e->native->owner != e || !m || m->sprite_projectile != 7 || !v || !v->payload ||
      v->payload_size != 0x260 || v->creator != e || v->creator_identity != e->native->identity ||
      !v->initialized || !m->associated || !m->initialized || m->quiesced || m->serial != v->serial ||
      m->record != v->record.bytes || !v->model || v->model != m->object.model || m->model != v->model ||
      !v->model->parts_ready || !v->model->part_count || v->part != v->model->parts || m->part_index ||
      m->part_handle != v->part->handle ||
      w(v->payload + 0x18c) != (r301_em70_c807_member(v->record) << 16 | 0xc8u) || w(v->payload + 0x110) ||
      v->payload[0x1ec] != 255 || (w(v->payload + 0x1e8) & ~2u))
    return 0;
  const gh_om_object *o = r301_em70_c807_object(&m->object, &m->source, v->record);
  const unsigned slot = (unsigned)(m - e->native->slots);
  return o && slot < 256 && v->actor == &o->view && v->selector == v->actor && m->actor == v->actor &&
         m->selector == v->selector &&
         (w(e->native->emitters + 0x26000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}
static int r301_em70_c807_esp(const gh_game_effects *e, const gh_effect_esp_view *v, const esp_metadata *m)
{
  if (!e || !e->native || e->native->owner != e || !m || m->sprite_projectile != 7 || !v || !v->payload ||
      v->payload_size != 0x400 || v->creator_identity != e->native->identity || !m->associated ||
      m->quiesced || m->serial != v->serial || m->type != 0x15 || v->type != 0x15 ||
      m->record.bytes != v->record.bytes || m->record.size != v->record.size ||
      m->object_profile != (r301_em70_c807_member(v->record) << 16 | 0xc8u) ||
      w(v->payload + 0x23a) != m->object_profile || w(v->payload + 0x10c))
    return 0;
  const gh_om_object *o = r301_em70_c807_object(&m->object, &m->source, v->record);
  const unsigned slot = (unsigned)(m - e->native->esps);
  return o && slot < 1024 && v->actor == &o->view && v->selector == v->actor && m->actor == v->actor &&
         m->selector == v->selector &&
         (w(e->native->esp + 0x100000 + (slot >> 5) * 4) & (UINT32_C(0x80000000) >> (slot & 31)));
}
