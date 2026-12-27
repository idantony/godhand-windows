#include "game_actor_motion_r201_small_hurt.h"
static int r201_small_hurt_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (o || !e || !m->work || m->work->room != 0x201 || !v->source_owner || !v->direct_request ||
      v->part_index != -1 || e->request.object_kind != 0x208 || e->resource.kind != 0x208 ||
      e->resource.file_extent != 4093120u || m->root.bytes != e->object.view.bytes ||
      !((e->request.entry_number == 4 && e->request.dependency_kind == 0x202 &&
         e->initialize.model.occurrence == 1) ||
        (e->request.entry_number == 5 && e->request.dependency_kind == 0x200 &&
         !e->initialize.model.occurrence)) ||
      e->request.appearance || e->request.dependency_flags)
    return 0;
  const int local = v->requested_bank > 0 && v->requested_bank == v->info.bank && !v->requested_program &&
                    v->info.program >= 0 && v->info.program <= 1 && v->variants == 1;
  const int core = !v->requested_bank && !v->info.bank && v->requested_program == 0x8c &&
                   v->info.program == 0x8c && !v->variants;
  if (!local && !core)
    return 0;
  if (!v->registered_finite_voice) {
    if (!gh_enemy_r201_small_hurt_sound_request(m, v->request_key))
      return 0;
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 4093120u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  if (local) {
    int32_t actual = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, e->request.dependency_kind, &actual) ||
        actual != v->info.bank)
      return 0;
  }
  static const uint32_t profiles[5][16] = {
      {0x0u, 0x2280000u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10145u, 0x400u,
       0xffffu, 0x0u, 0x5530u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x2280001u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u, 0x400u,
       0xffffu, 0x0u, 0x5b00u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x2280000u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10145u, 0x400u,
       0xffffu, 0x0u, 0x5220u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x2280001u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u, 0x400u,
       0xffffu, 0x0u, 0x5970u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x20e005bu, 0x24bu, 0x200000u, 0x460046u, 0x5a0040u, 0x0u, 0x10000u, 0x5u, 0x1u, 0xffffu, 0x0u,
       0x80ad0u, 0x36b0u, 0x5fc080ffu, 0x0u}};
  const uint32_t *r =
      profiles[core ? 4u : (e->request.dependency_kind == 0x200 ? 0u : 2u) + (unsigned)v->info.program];
  return w(v->descriptor) == ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) &&
         !memcmp(v->descriptor + 4, r + 1, 44) && (!sample || !memcmp(sample, r + 12, 16));
}
