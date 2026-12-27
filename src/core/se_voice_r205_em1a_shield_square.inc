#include "game_actor_motion_r205_em1a_shield_square.h"
static int r205_em1a_shield_death_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                        const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !v->source_owner || v->part_index != -1 || !v->direct_request || o || v->requested_bank < 1 ||
      v->info.bank != v->requested_bank || v->requested_program != 8 || v->variants != 1 ||
      v->info.program < 8 || v->info.program > 9 || !e->b.work || e->b.work->room != 0x205 ||
      e->request.object_kind != 0x201 || e->request.dependency_kind != 0x21a ||
      !(((e->request.entry_number == 2 || e->request.entry_number == 3) && !e->request.appearance &&
         e->request.flags == 8) ||
        (e->request.entry_number == 4 && e->request.appearance == 4 && !e->request.flags)) ||
      e->request.dependency_flags || e->initialize.model.occurrence != 3 || e->resource.kind != 0x201 ||
      !e->resource.file_extent_known || e->resource.file_extent != 5101120u ||
      e->resource.file_extent > e->resource.size || !gh_enemy_stage2_is_cem00_entry(&e->request, 0x205))
    return 0;
  if (!v->registered_finite_voice) {
    if (!gh_enemy_r205_em1a_shield_death_sound_request(m, v->request_key))
      return 0;
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 5101120u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  int32_t bank = -1;
  if (!e->b.banks || gh_enemy_se_resolve_002cb418(e->b.banks, 0x21a, &bank) || bank != v->requested_bank)
    return 0;
  static const uint32_t profiles[2][16] = {
      {0x80001u, 0x12e0006u, 0x25fu, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x0u, 0x10145u, 0x400u,
       0xffffu, 0x0u, 0x5b00u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x90001u, 0x12e0007u, 0x25fu, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x0u, 0x10045u, 0x400u,
       0xffffu, 0x0u, 0x88c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}};
  const uint32_t *d = profiles[(unsigned)v->info.program - 8];
  return w(v->descriptor) == ((uint32_t)v->info.program << 16 | (uint16_t)v->info.bank) &&
         !memcmp(v->descriptor + 4, d + 1, 44) && (!sample || !memcmp(sample, d + 12, 16));
}
