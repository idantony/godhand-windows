#include "game_actor_motion_r301_cannon_attack.h"
/* EM70 uses the real202/229 sound group (ELF3C30C0), hence EM02.SES.
 * Original six default wait rows have local10/11/16 and CORE8D. */
static int r301_cannon_wait_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  if (!e || !m->work || m->work->room != 0x301 || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->variants || v->info.bank != v->requested_bank ||
      v->info.program != v->requested_program)
    return 0;
  const int core = !v->requested_bank && v->requested_program == 0x8d;
  const int local = v->requested_bank > 0 && (v->requested_program == 10 || v->requested_program == 11 ||
                                              v->requested_program == 16);
  if (!core && !local)
    return 0;
  if (local) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x229, &bank) || bank != v->info.bank)
      return 0;
  }
  static const uint32_t profile[4][16] = {
      {0x0u, 0x22d0008u, 0x255u, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xc9f0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x22d0009u, 0x255u, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xe360u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x22d000bu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x11010u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x0u, 0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u,
       0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u},
  };
  const unsigned pi = core ? 3u : v->requested_program == 10 ? 0u : v->requested_program == 11 ? 1u : 2u;
  if (w(v->descriptor) != ((uint32_t)(uint16_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, profile[pi] + 1, 44) || (sample && memcmp(sample, profile[pi] + 12, 16)))
    return 0;
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return e->request.object_kind == 0x270 && e->request.dependency_kind == 0x202 &&
           e->request.dependency_flags == 1 &&
           (e->request.entry_number == 8 || e->request.entry_number == 9) &&
           e->initialize.model.occurrence == 3 && m->native_identity == m &&
           m == &e->initialize.model.model && e->resource.kind == 0x270 && v->finite_source_known &&
           v->finite_resource == e->resource.bytes && v->finite_resource_bytes == 5085312u &&
           finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  const gh_actor_motion *t = m->motion_owner;
  const uint8_t *p = m->root.bytes;
  if (!t || !gh_r301_cannon_wait_resource(&t->b) || !t->bound || !t->complete || !t->sequence_valid ||
      (h(p + 0x2f4) != 0x6b00 && h(p + 0x2f4) != 0x6c00) || p[0x2f6] != 1 || p[0x2f7] ||
      t->start_frame_bits || t->blend_frames != 10 || t->flags ||
      !gh_actor_motion_matches_enemy_call(e, t, 0, e->request.entry_number == 8, 0) || !o ||
      o->model != m || o->resource != e->resource.bytes || o->resource_bytes != 5085312u ||
      v->request_key != &t->pending_sound || o->sequence_offset != t->sequence_offset ||
      o->source_bank != (local ? 1 : 0) || o->source_program != v->requested_program || o->source_flags ||
      o->variations)
    return 0;
  if (e->request.entry_number == 8 &&
      (!gh_r301_cannon_armed_resource(&t->b) || t->motion.offset != w(t->b.resource + 0x3e4) ||
       t->sequence_offset != w(t->b.resource + 0x3e8)))
    return 0;
  static const uint32_t records[][6] = {
      {0x3c4u, 0x1u, 0x0u, 0xa0002u, 0x0u, 0x1u},  {0x3ccu, 0x1u, 0x0u, 0xb0009u, 0x0u, 0x1u},
      {0x3d4u, 0x2u, 0x0u, 0x8d0027u, 0x0u, 0x0u}, {0x3d4u, 0x2u, 0x1u, 0xa0011u, 0x0u, 0x1u},
      {0x3dcu, 0x3u, 0x0u, 0xb0006u, 0x0u, 0x1u},  {0x3dcu, 0x3u, 0x1u, 0x8d0008u, 0x0u, 0x0u},
      {0x3dcu, 0x3u, 0x2u, 0x8d0015u, 0x0u, 0x0u}, {0x3e4u, 0x1u, 0x0u, 0x100007u, 0x0u, 0x1u},
      {0x3ecu, 0x3u, 0x0u, 0xa0004u, 0x0u, 0x1u},  {0x3ecu, 0x3u, 0x1u, 0x8d0023u, 0x0u, 0x0u},
      {0x3ecu, 0x3u, 0x2u, 0x8d0033u, 0x0u, 0x0u},
  };
  for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); ++i) {
    const uint32_t *r = records[i];
    if (o->record_index != r[2] || t->motion.offset != w(t->b.resource + r[0]) ||
        t->sequence_offset != w(t->b.resource + r[0] + 4))
      continue;
    return literal_pending_sound_row(t, r[1], r[2], r + 3);
  }
  return 0;
}
