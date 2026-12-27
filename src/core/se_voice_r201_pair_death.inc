#include "game_actor_motion_r202_escort_death.h"
/* Keep the submitted PCM tied to the actual EM08 DAT epoch. Later C1,
 * state and HP changes do not reissue an old death sound's birth. */
static int r201_pair_death_live(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_object_source_witness now;
  return v && v->registered_r201_pair_death && v->source_owner && v->part_index == -1 && e && e->b.work &&
         e->b.work->room == 0x201 && e->request.object_kind == 0x208 &&
         e->request.dependency_kind == 0x205 && !e->request.dependency_flags &&
         e->request.entry_number >= 2 && e->request.entry_number <= 3 && e->request.appearance == 14 &&
         e->request.flags == 0x40020000u && e->resource.kind == 0x208 &&
         e->resource.file_extent == 4093120u && v->finite_source_known &&
         finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
         same_finite_source(&v->finite_source, &now);
}
static int r201_pair_death_local_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !v->source_owner || !v->direct_request || v->part_index != -1 || v->requested_bank <= 0 ||
      v->requested_program != 8 || !gh_r201_pair205_death_model(m) ||
      !gh_enemy_r202_reaction_sound_request(m, v->request_key))
    return 0;
  int32_t actual = -1;
  return !gh_enemy_se_resolve_002cb418(e->b.banks, 0x205, &actual) && actual == v->requested_bank;
}
static int r201_pair_death_b4_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  gh_sequence_sound_proof o = {0};
  if (!t || !gh_r201_pair205_death_model(m) || !gh_r202_escort_bound_death(t) ||
      !gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 0, 1, 0) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank || v->requested_program != 0xb4 ||
      v->request_key != &t->pending_sound || !gh_actor_motion_sequence_sound_proof(&t->pending_sound, &o) ||
      o.model != m || o.resource != t->b.resource || o.resource_bytes != t->b.resource_bytes ||
      o.sequence_offset != t->sequence_offset || o.source_bank || o.bank || o.source_program != 0xb4 ||
      o.program != 0xb4 || o.source_flags || o.variations || o.record_index)
    return 0;
  const unsigned frame = t->sequence_offset == w(t->b.resource + 0x1764) ? 27u : 23u;
  const uint32_t literal[3] = {0xb40000u | frame, 0, 0x8000};
  return literal_pending_sound_row(t, 1, 0, literal);
}
static int r201_pair_death_profile(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p,
                                   const uint8_t *sample)
{
  if (!r201_pair_death_live(v) || !v->direct_request || bank <= 0 || v->requested_bank != bank ||
      v->requested_program != 8 || (program != 8 && program != 9))
    return 0;
  static const uint32_t r[2][16] = {{0, 0x12e0006, 0x25f, 0x200000, 0x6e006e, 0x5a0040, 0x64ff38, 0,
                                     0x10145, 0x400, 0xffff, 0, 0x6940, 0x2b11, 0x5fcb80ff, 0},
                                    {0, 0x12e0007, 0x25f, 0x200000, 0x7d007d, 0x5a0040, 0x64ff38, 0,
                                     0x10045, 0x400, 0xffff, 0, 0x8730, 0x2b11, 0x5fcb80ff, 0}};
  const uint32_t *x = r[program - 8];
  return w(p) == ((uint32_t)(uint16_t)program << 16 | (uint16_t)bank) && !memcmp(p + 4, x + 1, 44) &&
         (!sample || !memcmp(sample, x + 12, 16));
}
