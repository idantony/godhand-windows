#include "game_actor_motion_r301_armed_move.h"
static int r301_armed_move_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x301 || e->request.entry_number != 8 || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank || v->info.bank || v->variants != 1 ||
      !(v->requested_program == 0xaa || v->requested_program == 0xac || v->requested_program == 0xb9 ||
        v->requested_program == 0xb6 || v->requested_program == 0xb0) ||
      !core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample))
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return e->request.object_kind == 0x270 && e->request.dependency_kind == 0x202 &&
           e->request.dependency_flags == 1 && e->initialize.model.occurrence == 3 &&
           m->native_identity == m && m == &e->initialize.model.model && v->finite_source_known &&
           v->finite_resource == e->resource.bytes && v->finite_resource_bytes == 5085312u &&
           finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  const gh_actor_motion *t = m->motion_owner;
  if (!t || !gh_r301_armed_move_row(t) || !o || o->model != m || o->resource != e->resource.bytes ||
      o->resource_bytes != 5085312u || v->request_key != &t->pending_sound ||
      o->sequence_offset != t->sequence_offset || o->source_bank || o->source_program != 0xaa ||
      o->program != v->requested_program || o->source_flags || o->variations)
    return 0;
  static const uint32_t records[][5] = {
      {0x454u, 0x0u, 0xaa000cu, 0x0u, 0x0u}, {0x454u, 0x1u, 0xaa001fu, 0x0u, 0x0u},
      {0x454u, 0x2u, 0xaa0033u, 0x0u, 0x0u}, {0x454u, 0x3u, 0xaa0045u, 0x0u, 0x0u},
      {0x4b8u, 0x0u, 0xaa0006u, 0x0u, 0x0u}, {0x4b8u, 0x1u, 0xaa0010u, 0x0u, 0x0u},
      {0x4b8u, 0x2u, 0xaa0018u, 0x0u, 0x0u}, {0x4b8u, 0x3u, 0xaa0021u, 0x0u, 0x0u},
      {0x464u, 0x0u, 0xaa0013u, 0x0u, 0x0u}, {0x464u, 0x1u, 0xaa002bu, 0x0u, 0x0u},
      {0x464u, 0x2u, 0xaa0043u, 0x0u, 0x0u}, {0x464u, 0x3u, 0xaa0060u, 0x0u, 0x0u},
      {0x46cu, 0x0u, 0xaa000eu, 0x0u, 0x0u}, {0x46cu, 0x1u, 0xaa002au, 0x0u, 0x0u},
      {0x46cu, 0x2u, 0xaa0044u, 0x0u, 0x0u}, {0x46cu, 0x3u, 0xaa005du, 0x0u, 0x0u},
  };
  for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); ++i) {
    const uint32_t *r = records[i];
    if (o->record_index == r[1] && t->motion.offset == w(t->b.resource + r[0]) &&
        t->sequence_offset == w(t->b.resource + r[0] + 4))
      return literal_pending_sound_row(t, 4, r[1], r + 2);
  }
  return 0;
}
