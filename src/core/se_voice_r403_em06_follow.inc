#include "game_actor_motion_r403_em06.h"
/* REL3BC's three real mode3 followers use the same four original AA
 *records;20B normalizes them to EM0B local11,208/21C retain terrain CORE. */
static int r403_em06_follow_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !v->source_owner || v->direct_request || v->part_index != -1 ||
      !gh_r403_em06_resource(&m->b, 0) || v->requested_bank != v->info.bank)
    return 0;
  const unsigned dep = e->request.dependency_kind;
  if (dep == 0x20b) {
    int32_t bank = -1;
    uint64_t hash = UINT64_C(0xcbf29ce484222325);
    for (unsigned i = 4; i < 48; i++)
      hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
    if (gh_enemy_se_resolve_002cb418(e->b.banks, dep, &bank) || bank != v->info.bank ||
        v->requested_program != 0x11 || v->info.program != 0x11 || v->variants ||
        w(v->descriptor) != (0x110000u | (uint16_t)bank) || hash != UINT64_C(0x5f35425d985df8ee) ||
        (sample && (w(sample) || w(sample + 4) != 16000 || w(sample + 8) != 0x5fcb80ffu || w(sample + 12))))
      return 0;
  } else if (v->requested_bank || v->variants != 1 ||
             !core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample))
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return v->finite_source_known && v->finite_resource == e->resource.bytes &&
           v->finite_resource_bytes == 3746112u &&
           finite_resource_source(model, v->finite_resource, 3746112u, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  unsigned row = gh_r403_em06_follow_row(m);
  int approach = 0;
  const unsigned approach_row = dep == 0x20b ? 0x840 : dep == 0x208 ? 0x1578 : 0x10c0;
  const unsigned approach_frames = dep == 0x20b ? 47u : dep == 0x208 ? 30u : 36u;
  if (!row && h(model->root.bytes + 0x2f4) == 0x600 && model->root.bytes[0x2f6] <= 1 &&
      !model->root.bytes[0x2f7] && m->bound && m->complete && m->sequence_valid && !m->start_frame_bits &&
      m->blend_frames == 10 && m->motion.frames == approach_frames &&
      m->flags == 2u * model->root.bytes[0x17c3] && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
      gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, approach_row)) {
    row = approach_row;
    approach = 1;
  }
  if (!row || !o || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != 3746112u || o->sequence_offset != m->sequence_offset ||
      v->request_key != &m->pending_sound || o->source_program != 0xaa || o->source_bank ||
      o->source_flags || o->variations || o->program != v->requested_program ||
      o->bank != (dep == 0x20b ? 1 : 0) || o->record_index >= 4)
    return 0;
  static const uint8_t frames[3][4] = {{12, 31, 51, 70}, {13, 27, 47, 59}, {14, 30, 44, 59}};
  const unsigned index = dep == 0x20b ? 0 : dep == 0x208 ? 1 : 2;
  static const uint8_t approach_times[3][4]={{8,20,31,43},{8,15,23,29},{8,17,26,34}};
  const uint32_t literal[3] = {0x00aa0000u |
    (approach?approach_times[index][o->record_index]:frames[index][o->record_index]),0,0};
  return literal_pending_sound_row_at(m, 0x20, 4, o->record_index, literal);
}
