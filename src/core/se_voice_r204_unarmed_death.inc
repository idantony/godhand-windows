#include "game_actor_motion_r204_unarmed_death.h"
static int r204_unarmed_death_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_object_source_witness now;
  return v && v->registered_r204_unarmed_death && v->source_owner && v->part_index == -1 && e &&
         e->b.work && e->b.work->room == 0x204 && e->request.object_kind == 0x205 &&
         gh_enemy205_is_r204_entry(&e->request, 0x204) &&
         ((e->request.entry_number == 5 && e->request.dependency_kind == 0x20a &&
           e->request.dependency_flags == 1) ||
          (e->request.entry_number == 6 && e->request.dependency_kind == 0x200 &&
           !e->request.dependency_flags) ||
          (e->request.entry_number == 7 && e->request.dependency_kind == 0x20c &&
           !e->request.dependency_flags)) &&
         e->resource.kind == 0x205 && e->resource.file_extent == 5064320u && v->finite_source_known &&
         finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
         same_finite_source(&v->finite_source, &now);
}
static int r204_unarmed_death_local_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !v->source_owner || !v->direct_request || v->part_index != -1 || v->requested_bank <= 0 ||
      v->requested_program != 8 || !gh_enemy_r204_unarmed_death_sound_request(m, v->request_key))
    return 0;
  int32_t actual = -1;
  return !gh_enemy_se_resolve_002cb418(e->b.banks, e->request.dependency_kind, &actual) &&
         actual == v->requested_bank;
}
static int r204_unarmed_death_b4_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  gh_sequence_sound_proof o = {0};
  if (!t || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank ||
      v->requested_program != 0xb4 || v->request_key != &t->pending_sound ||
      !gh_r204_unarmed_death_bound(t) || !gh_actor_motion_sequence_sound_proof(&t->pending_sound, &o) ||
      o.model != m || o.resource != t->b.resource || o.resource_bytes != t->b.resource_bytes ||
      o.sequence_offset != t->sequence_offset || o.source_bank || o.bank || o.source_program != 0xb4 ||
      o.program != 0xb4 || o.source_flags || o.variations)
    return 0;
  const unsigned row = gh_r204_unarmed_death_row(t), count = row == 0xad4 ? 2u : 1u;
  if (o.record_index >= count)
    return 0;
  unsigned frame = 0, high = 0;
  if (row == 0x338) {
    frame = 27;
    high = 128;
  } else if (row == 0x340)
    frame = 17;
  else if (row == 0xacc)
    frame = 28;
  else if (row == 0xad4)
    frame = o.record_index ? 42 : 21;
  else
    return 0;
  const uint32_t expected[3] = {0xb40000u | frame, 0, high << 8};
  return literal_pending_sound_row(t, count, o.record_index, expected);
}
static int r204_unarmed_death_local_profile(const struct voice *v, int16_t bank, int16_t program,
                                            const uint8_t *p, const uint8_t *sample)
{
  if (!r204_unarmed_death_voice_live(v) || !v->direct_request || v->requested_bank != bank || bank <= 0 ||
      v->requested_program != 8 || (program != 8 && program != 9))
    return 0;
  const unsigned dep = v->model->enemy_entry->request.dependency_kind;
  const unsigned at = dep == 0x200 ? 0u : dep == 0x20a ? 2u : 4u;
  static const uint32_t profiles[6][16] = {
      {0x80000u, 0x12e0007u, 0x25fu, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x0u, 0x10145u, 0x400u,
       0xffffu, 0x0u, 0x7b40u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x90000u, 0x12e0008u, 0x25fu, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x0u, 0x10045u, 0x400u,
       0xffffu, 0x0u, 0xa4c0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x80000u, 0x12e0006u, 0x25fu, 0x200000u, 0x7d007du, 0x5a0040u, 0x0u, 0x0u, 0x10145u, 0x400u, 0xffffu,
       0x0u, 0x10160u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x90000u, 0x12e0007u, 0x25fu, 0x200000u, 0x7d007du, 0x5a0040u, 0x0u, 0x0u, 0x10045u, 0x400u, 0xffffu,
       0x0u, 0x122f0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x80000u, 0x12e0006u, 0x25fu, 0x200000u, 0x780078u, 0x5a0040u, 0x0u, 0x0u, 0x10145u, 0x400u, 0xffffu,
       0x0u, 0x10840u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x90000u, 0x12e0007u, 0x25fu, 0x200000u, 0x780078u, 0x5a0040u, 0x0u, 0x0u, 0x10045u, 0x400u, 0xffffu,
       0x0u, 0x129e0u, 0x2b11u, 0x5fcb80ffu, 0x0u}};
  const uint32_t *r = profiles[at + (unsigned)(program - 8)];
  return w(p) == ((uint32_t)(uint16_t)program << 16 | (uint16_t)bank) && !memcmp(p + 4, r + 1, 44) &&
         (!sample || !memcmp(sample, r + 12, 16));
}
