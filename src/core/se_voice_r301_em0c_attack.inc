#include "game_actor_motion_r301_em0c_attack.h"
static int r301_em0c_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x301 ||
      (e->request.entry_number != 5 && e->request.entry_number != 6) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->info.bank != v->requested_bank)
    return 0;
  const int local = v->requested_bank > 0 && v->requested_program == 4;
  const int walk = v->requested_bank > 0 && v->requested_program == 17;
  const int core = !v->requested_bank && (v->requested_program == 0x84 || v->requested_program == 0x85);
  if (!local && !walk && !core)
    return 0;
  if (local || walk) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x20c, &bank) || bank != v->info.bank ||
        v->variants != local || v->info.program < v->requested_program ||
        v->info.program > v->requested_program + local)
      return 0;
  } else if (v->variants || v->info.program != v->requested_program)
    return 0;
  static const struct {
    unsigned program;
    uint32_t words[16];
  } profiles[] = {
      {4,
       {0x0u, 0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0x0u, 0x60000u, 0x10185u, 0x400u,
        0xffffu, 0x0u, 0xbbd0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {5,
       {0x0u, 0x22a0004u, 0x250u, 0x200000u, 0x730073u, 0x5a0040u, 0x0u, 0x60000u, 0x10085u, 0x400u,
        0xffffu, 0x0u, 0xc660u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {17,
       {0x0u, 0x223000au, 0x23cu, 0x200000u, 0x5a005au, 0x5a0040u, 0x80ff80u, 0x70000u, 0x50005u, 0x300u,
        0xffffu, 0x0u, 0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {132,
       {0x0u, 0x20b0057u, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu,
        0x0u, 0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {133,
       {0x0u, 0x20b0058u, 0x246u, 0x200000u, 0x460046u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u, 0xffffu,
        0x0u, 0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}},
  };
  unsigned found = 0;
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++) {
    if (profiles[i].program != (unsigned)v->info.program)
      continue;
    if (w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
        memcmp(v->descriptor + 4, profiles[i].words + 1, 44) ||
        (sample && memcmp(sample, profiles[i].words + 12, 16)))
      return 0;
    found = 1;
    break;
  }
  if (!found)
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return e->request.object_kind == 0x270 && e->request.dependency_kind == 0x20c &&
           !e->request.dependency_flags && e->initialize.model.occurrence == 2 && m->native_identity == m &&
           m == &e->initialize.model.model && v->finite_source_known &&
           v->finite_resource == e->resource.bytes && v->finite_resource_bytes == 5085312u &&
           finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  const gh_actor_motion *t = m->motion_owner;
  if (!gh_r301_em0c_attack_row(t) || !o || o->model != m || o->resource != e->resource.bytes ||
      o->resource_bytes != 5085312u || v->request_key != &t->pending_sound ||
      o->sequence_offset != t->sequence_offset || o->source_bank != (local ? 1 : 0) ||
      o->source_program != (walk ? 0xaa : v->requested_program) || o->bank != ((local || walk) ? 1 : 0) ||
      o->program != v->requested_program || o->source_flags || o->variations)
    return 0;
  static const uint32_t records[][7] = {
      {0x1ef0u, 0x4u, 0x4u, 0x0u, 0x4000au, 0x0u, 0x1u},
      {0x1ef0u, 0x4u, 0x4u, 0x1u, 0x840010u, 0x0u, 0x0u},
      {0x1ef0u, 0x4u, 0x4u, 0x2u, 0xaa000cu, 0x0u, 0x0u},
      {0x1ef0u, 0x4u, 0x4u, 0x3u, 0xaa001bu, 0x0u, 0x0u},
      {0x1ef0u, 0x8u, 0x4u, 0x0u, 0x4000au, 0x0u, 0x1u},
      {0x1ef0u, 0x8u, 0x4u, 0x1u, 0x840010u, 0x0u, 0x0u},
      {0x1ef0u, 0x8u, 0x4u, 0x2u, 0xaa000cu, 0x0u, 0x0u},
      {0x1ef0u, 0x8u, 0x4u, 0x3u, 0xaa0019u, 0x0u, 0x0u},
      {0x1f00u, 0x4u, 0x9u, 0x0u, 0x4000eu, 0x0u, 0x1u},
      {0x1f00u, 0x4u, 0x9u, 0x1u, 0x850015u, 0x0u, 0x0u},
      {0x1f00u, 0x4u, 0x9u, 0x2u, 0x85001eu, 0x0u, 0x0u},
      {0x1f00u, 0x4u, 0x9u, 0x3u, 0x840025u, 0x0u, 0x0u},
      {0x1f00u, 0x4u, 0x9u, 0x4u, 0xaa0010u, 0x0u, 0x0u},
      {0x1f00u, 0x4u, 0x9u, 0x5u, 0xaa0019u, 0x0u, 0x0u},
      {0x1f00u, 0x4u, 0x9u, 0x6u, 0xaa0023u, 0x0u, 0x0u},
      {0x1f00u, 0x4u, 0x9u, 0x7u, 0xaa002du, 0x0u, 0x0u},
      {0x1f00u, 0x4u, 0x9u, 0x8u, 0xaa0049u, 0x0u, 0x0u},
      {0x1f00u, 0x8u, 0x9u, 0x0u, 0x4000eu, 0x0u, 0x1u},
      {0x1f00u, 0x8u, 0x9u, 0x1u, 0x850015u, 0x0u, 0x0u},
      {0x1f00u, 0x8u, 0x9u, 0x2u, 0x85001eu, 0x0u, 0x0u},
      {0x1f00u, 0x8u, 0x9u, 0x3u, 0x840025u, 0x0u, 0x0u},
      {0x1f00u, 0x8u, 0x9u, 0x4u, 0xaa0011u, 0x0u, 0x0u},
      {0x1f00u, 0x8u, 0x9u, 0x5u, 0xaa0019u, 0x0u, 0x0u},
      {0x1f00u, 0x8u, 0x9u, 0x6u, 0xaa0022u, 0x0u, 0x0u},
      {0x1f00u, 0x8u, 0x9u, 0x7u, 0xaa002du, 0x0u, 0x0u},
      {0x1f00u, 0x8u, 0x9u, 0x8u, 0xaa0049u, 0x0u, 0x0u},
  };
  for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); i++) {
    const uint32_t *r = records[i];
    if (o->record_index == r[3] && t->motion.offset == w(t->b.resource + r[0]) &&
        t->sequence_offset == w(t->b.resource + r[0] + r[1]))
      return literal_pending_sound_row_at(t, r[1] == 8 ? 0x28 : 0x20, r[2], r[3], r + 4);
  }
  return 0;
}
