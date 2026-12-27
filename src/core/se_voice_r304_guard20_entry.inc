#include "game_enemy_actor.h"
#include "game_enemy_row2.h"
/* R304 authored street guard20 is EM0B occurrence2, not an EM45 actor.
 * Original20FBB8 appearance24 opens BCC at frame7-(stamp&7)=3.
 * Its two literal COREAA records normalize through245 to local17. */
static int r304_guard20_entry_resource(const gh_actor_model *m)
{
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !m->work || m->work->room != 0x304 || e->b.work != m->work || m->pools != e->b.pools ||
      m->native_identity != m || m != &e->initialize.model.model || m->root.bytes != e->object.view.bytes ||
      m->root.size < 0x1978 || !m->parts_ready || !m->part_count ||
      !gh_enemy_entry_model_has_registered_resource(m) || e->request.object_kind != 0x20b ||
      e->request.dependency_kind != 0x245 || e->request.dependency_flags || e->request.entry_number != 20 ||
      e->request.appearance != 24 || e->request.flags ||
      !gh_enemy_stage3_is_cem00_entry(&e->request, 0x304) || e->initialize.model.occurrence != 2 ||
      e->resource.kind != 0x20b || !e->resource.file_extent_known || e->resource.file_extent != 5366464u ||
      e->resource.file_extent > e->resource.size || t->b.model != m || t->b.work != m->work ||
      t->b.resource != e->resource.bytes || t->b.resource_bytes != 5366464u ||
      t->b.borrowed_resource_owner || t->b.borrowed_resource_entry || t->b.borrowed_resource_pools ||
      t->b.borrowed_resource_handle || t->b.borrowed_resource_snapshot_known)
    return 0;
  const gh_enemy_actor *a = (const gh_enemy_actor *)(const void *)e;
  gh_bundle_entry md;
  if (a->stage != 13 || m->motion_owner != &a->motion.motion ||
      gh_enemy_bundle_find(e->resource.bytes, e->resource.file_extent, "MD", 2, &md) ||
      md.bytes != m->script.bytes || md.size != m->script.size)
    return 0;
  gh_model_mesh mesh;
  if (gh_model_mesh_at(&m->script, 0, &mesh) != GH_MODEL_OK || mesh.data_offset > m->script.size ||
      m->script.size - mesh.data_offset < 12 || m->part_count != m->script.bytes[mesh.data_offset + 8])
    return 0;
  const uint8_t *p = m->root.bytes;
  return h(p + 0x2fe) == 0x20b && w(p + 0x564) == 0x245 && h(p + 0x640) == 20 && p[0x1650] == 24 &&
         p[0x1651] == 20 && !w(p + 0x1644) && w(p + 0x1648) == 0x245 && !w(p + 0x164c);
}
static int r304_guard20_entry_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                    const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!v || !e || !t || !v->source_owner || v->direct_request || v->part_index != -1 ||
      !r304_guard20_entry_resource(m) || v->requested_program != 17 || v->info.program != 17 || v->variants)
    return 0;
  int32_t bank = -1;
  if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x245, &bank) || bank <= 0 || v->requested_bank != bank ||
      v->info.bank != bank)
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 5366464u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  } else {
    const uint8_t *p = m->root.bytes;
    if (!o || v->request_key != &t->pending_sound || o->model != m || o->resource != e->resource.bytes ||
        o->resource_bytes != 5366464u || o->sequence_offset != t->sequence_offset || o->source_bank ||
        o->source_program != 0xaa || o->bank != 1 || o->program != 17 || o->source_flags || o->variations ||
        o->borrowed_grab_impact || o->borrowed_r104_pair || o->record_index >= 2 ||
        w(p + 0x2f4) != 0x10100u || p[0x17c3] || !t->bound || !t->complete || !t->sequence_valid ||
        t->start_frame_bits != 0x40400000u || t->blend_frames || t->flags ||
        !gh_actor_motion_matches_enemy_call(e, t, 0, 1, 0x40400000u) ||
        t->motion.offset != w(e->resource.bytes + 0xbcc) ||
        t->sequence_offset != w(e->resource.bytes + 0xbd0) || t->motion.frames != 51)
      return 0;
    const uint32_t literal[] = {o->record_index ? 0xaa0026u : 0xaa000du, 0, 0};
    if (!literal_pending_sound_row(t, 2, o->record_index, literal))
      return 0;
  }
  static const uint8_t descriptor[44] = {12, 0,  30, 2,  60, 2,   0,   0,   0, 0, 32, 0, 90, 0, 90,
                                         0,  64, 0,  90, 0,  128, 255, 128, 0, 0, 0,  7, 0,  5, 0,
                                         5,  0,  0,  3,  0,  0,   255, 255, 0, 0, 0,  0, 0,  0},
                       pcm[16] = {224, 91, 0, 0, 128, 62, 0, 0, 255, 128, 203, 95, 0, 0, 0, 0};
  return w(v->descriptor) == (17u << 16 | (uint16_t)bank) && !memcmp(v->descriptor + 4, descriptor, 44) &&
         (!sample || !memcmp(sample, pcm, 16));
}
