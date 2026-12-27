#include "game_actor_motion_r202_escort_death.h"
#include "game_actor_motion_r201_wave_death.h"
/* Keep the submitted PCM tied to the actual EM08 DAT epoch. Later C1,
 * state and HP changes do not reissue an old death sound's birth. */
static int r201_pair_death_live(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_object_source_witness now;
  return v && v->registered_r201_pair_death && v->source_owner && v->part_index == -1 && e && e->b.work &&
         e->b.work->room == 0x201 && e->request.object_kind == 0x208 && !e->request.dependency_flags &&
         gh_enemy_stage2_is_cem00_entry(&e->request, 0x201) &&
         ((e->request.dependency_kind==0x206&&e->request.entry_number==6&&!e->request.appearance&&
           !e->request.flags&&e->initialize.model.occurrence==4)||
          (e->request.dependency_kind == 0x205 && e->request.entry_number >= 2 &&
           e->request.entry_number <= 3 && e->request.appearance == 14 &&
           e->request.flags == 0x40020000u) ||
          (!e->request.appearance && e->request.flags == 0x40000000u &&
           ((e->request.entry_number == 4 && e->request.dependency_kind == 0x202 &&
             e->initialize.model.occurrence == 1) ||
            (e->request.entry_number == 5 && e->request.dependency_kind == 0x200 &&
             !e->initialize.model.occurrence)))) &&
         e->resource.kind == 0x208 && e->resource.file_extent == 4093120u && v->finite_source_known &&
         finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
         same_finite_source(&v->finite_source, &now);
}
static int r201_pair_death_local_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !v->source_owner || !v->direct_request || v->part_index != -1 || v->requested_bank<=0||v->requested_program!=8||
  !(gh_r201_pair205_death_model(m)||gh_r201_wave_death_bound(m->motion_owner))||
      !gh_enemy_r202_reaction_sound_request(m, v->request_key))
    return 0;
  int32_t actual = -1;
  return !gh_enemy_se_resolve_002cb418(e->b.banks,e->request.dependency_kind,&actual) && actual == v->requested_bank;
}
static int r201_pair_death_b4_birth(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  gh_sequence_sound_proof o = {0};
  if(!t||!((gh_r201_pair205_death_model(m)&&gh_r202_escort_bound_death(t))||gh_r201_wave_death_bound(t))||
      !gh_actor_motion_matches_enemy_call(m->enemy_entry, t, 0, 1, 0) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank || v->requested_program != 0xb4 ||
      v->request_key != &t->pending_sound || !gh_actor_motion_sequence_sound_proof(&t->pending_sound, &o) ||
      o.model != m || o.resource != t->b.resource || o.resource_bytes != t->b.resource_bytes ||
      o.sequence_offset != t->sequence_offset || o.source_bank || o.bank || o.source_program != 0xb4 ||
      o.program != 0xb4 || o.source_flags || o.variations || o.record_index)
    return 0;
  const int wave = gh_r201_wave_death_bound(t);
  const unsigned frame = wave ? (gh_r201_wave_death_row(t) == 0x338 ? 27u : 17u)
                         : t->sequence_offset == w(t->b.resource + 0x1764) ? 27u
                                                                           : 23u;
  const uint32_t literal[3] = {0xb40000u | frame, 0, wave && frame == 17 ? 0u : 0x8000u};
  return literal_pending_sound_row(t, 1, 0, literal);
}
static int r201_pair_death_profile(const struct voice *v, int16_t bank, int16_t program, const uint8_t *p,
                                   const uint8_t *sample)
{
  if (!r201_pair_death_live(v) || !v->direct_request || bank <= 0 || v->requested_bank != bank ||
      v->requested_program != 8 || (program != 8 && program != 9))
    return 0;
  static const uint32_t r[8][16] = {
      {0x0u, 0x12e0006u, 0x25fu, 0x200000u, 0x6e006eu, 0x5a0040u, 0x64ff38u, 0x0u, 0x10145u, 0x400u,
       0xffffu, 0x0u, 0x6940u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x12e0007u, 0x25fu, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x0u, 0x10045u, 0x400u,
       0xffffu, 0x0u, 0x8730u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x12e0006u, 0x25fu, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x0u, 0x10145u, 0x400u,
       0xffffu, 0x0u, 0x6cf0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x12e0007u, 0x25fu, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x0u, 0x10045u, 0x400u,
       0xffffu, 0x0u, 0x8ae0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x12e0007u, 0x25fu, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x0u, 0x10145u, 0x400u,
       0xffffu, 0x0u, 0x7b40u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x12e0008u, 0x25fu, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x0u, 0x10045u, 0x400u,
       0xffffu, 0x0u, 0xa4c0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u,0x12e0006u,0x25fu,0x200000u,0x690069u,0x5a0040u,0x64ff38u,0x0u,0x10145u,0x400u,0xffffu,0x0u,0x7290u,0x2b11u,0x5fcb80ffu,0x0u},
      {0x0u,0x12e0007u,0x25fu,0x200000u,0x7f007fu,0x5a0040u,0x64ff38u,0x0u,0x10045u,0x400u,0xffffu,0x0u,0x8290u,0x2b11u,0x5fcb80ffu,0x0u}};
  const unsigned dep = v->model->enemy_entry->request.dependency_kind;
  const uint32_t *x = r[(dep == 0x206 ? 6u : dep == 0x205 ? 0u : dep == 0x202 ? 2u : 4u) + (unsigned)(program - 8)];
  return w(p) == ((uint32_t)(uint16_t)program << 16 | (uint16_t)bank) && !memcmp(p + 4, x + 1, 44) &&
         (!sample || !memcmp(sample, x + 12, 16));
}
