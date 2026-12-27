#include "game_actor_motion_r301_cannon_grab.h"
static int r301_cannon_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x301 ||
      (e->request.entry_number != 8 && e->request.entry_number != 9) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->info.bank != v->requested_bank)
    return 0;
  const int local = v->requested_bank > 0 && v->requested_program == 6;
  const int walk = !v->requested_bank && (v->requested_program == 0xaa || v->requested_program == 0xac ||
                                          v->requested_program == 0xb9 || v->requested_program == 0xb6 ||
                                          v->requested_program == 0xb0);
  const int core = !v->requested_bank && v->requested_program == 0x8d;
  if (!local && !walk && !core)
    return 0;
  if (walk) {
    if (v->variants != 1 ||
        !core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample))
      return 0;
  } else {
    static const uint32_t profiles[2][16] = {
        {0x0u, 0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
         0xffffu, 0x0u, 0x3b80u, 0x2b11u, 0x5fcb80ffu, 0x0u},
        {0x0u, 0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u,
         0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u},
    };
    const uint32_t *p = profiles[core ? 1 : 0];
    if (v->variants || v->info.program != v->requested_program ||
        w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
        memcmp(v->descriptor + 4, p + 1, 44) || (sample && memcmp(sample, p + 12, 16)))
      return 0;
  }
  if (local) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x229, &bank) || bank != v->info.bank)
      return 0;
  }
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
  if (!t || !gh_r301_cannon_grab_bound(t) || !o || o->model != m || o->resource != e->resource.bytes ||
      o->resource_bytes != 5085312u || v->request_key != &t->pending_sound ||
      o->sequence_offset != t->sequence_offset || o->source_bank != (local ? 1 : 0) ||
      o->source_program != (local  ? 6
                            : walk ? 0xaa
                                   : 0x8d) ||
      o->program != v->requested_program || o->source_flags || o->variations)
    return 0;
  static const uint32_t records[][5] = {
      {0x4u, 0x0u, 0x60006u, 0x0u, 0x1u},  {0x4u, 0x1u, 0x8d0014u, 0x0u, 0x0u},
      {0x4u, 0x2u, 0xaa001bu, 0x0u, 0x0u}, {0x4u, 0x3u, 0xaa0020u, 0x0u, 0x0u},
      {0x8u, 0x0u, 0x60006u, 0x0u, 0x1u},  {0x8u, 0x1u, 0x8d0014u, 0x0u, 0x0u},
      {0x8u, 0x2u, 0xaa001bu, 0x0u, 0x0u}, {0x8u, 0x3u, 0xaa0020u, 0x0u, 0x0u},
  };
  for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); ++i) {
    const uint32_t *r = records[i];
    if (o->record_index == r[1] && t->sequence_offset == w(t->b.resource + 0x7cc + r[0]))
      return literal_pending_sound_row(t, 4, r[1], r + 2);
  }
  return 0;
}
