#include "game_actor_motion_r700_em0f_reverse44.h"
/* EM06's original208 leaf has three literal sounds and no FX. Local2C
 * exceeds EM08.SES's32 entries and retains the native missing-program result. */
static int r203_em08_reverse44_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                     const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !m->work || m->work->room != 0x203 || v->direct_request || !v->source_owner ||
      v->part_index != -1 || e->request.object_kind != 0x206 || e->resource.kind != 0x206 ||
      e->request.dependency_kind != 0x208 || e->request.entry_number != 1 || e->request.appearance != 12 ||
      e->request.dependency_flags || e->request.flags != 0x10000000u ||
      e->initialize.model.occurrence != 1 || !e->resource.file_extent_known ||
      e->resource.file_extent != 3746112u || e->resource.file_extent > e->resource.size ||
      v->requested_bank != v->info.bank)
    return 0;
  if (!v->registered_finite_voice) {
    if (!o || !gh_actor_motion_r203_em08_binding(&t->b) || !gh_r700_em0f_reverse44_clip(t) ||
        w(m->root.bytes + 0x2f4) != 0x14400u || v->request_key != &t->pending_sound || o->model != m ||
        o->resource != t->b.resource || o->resource_bytes != t->b.resource_bytes ||
        o->sequence_offset != t->sequence_offset || o->source_flags || o->variations ||
        o->program != v->requested_program || o->record_index > 2)
      return 0;
    static const uint8_t rows[3][12] = {{5, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                                        {15, 0, 44, 0, 0, 0, 0, 0, 1, 0, 0, 0},
                                        {32, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}};
    const uint8_t *lit = rows[o->record_index];
    uint32_t words[3];
    memcpy(words, lit, 12);
    if (o->source_bank != (lit[8] & 15u) || o->source_program != h(lit + 2) ||
        !literal_pending_sound_row(t, 3, o->record_index, words))
      return 0;
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 3746112u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  if (!v->requested_bank)
    return v->variants == 1 &&
           (v->requested_program == 0xaa || v->requested_program == 0xac || v->requested_program == 0xb9 ||
            v->requested_program == 0xb6 || v->requested_program == 0xb0) &&
           core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
  int32_t actual = -1;
  if (v->requested_program != 4 || v->variants != 3 || v->info.program < 4 || v->info.program > 7 ||
      gh_enemy_se_resolve_002cb418(e->b.banks, 0x208, &actual) || actual != v->info.bank)
    return 0;
  static const uint32_t profiles[4][16] = {
      {0x40001u, 0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x30385u, 0x400u,
       0xffffu, 0x0u, 0x42b0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x50001u, 0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x30085u, 0x400u,
       0xffffu, 0x0u, 0x4b60u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x60001u, 0x22a0006u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x30085u, 0x400u,
       0xffffu, 0x0u, 0x5140u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x70001u, 0x22a0007u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x85u, 0x400u,
       0xffffu, 0x0u, 0x5fd0u, 0x2b11u, 0x5fcb80ffu, 0x0u}};
  const uint32_t *p = profiles[v->info.program - 4];
  return w(v->descriptor) == ((uint32_t)v->info.program << 16 | (uint16_t)v->info.bank) &&
         !memcmp(v->descriptor + 4, p + 1, 44) && (!sample || !memcmp(sample, p + 12, 16));
}
