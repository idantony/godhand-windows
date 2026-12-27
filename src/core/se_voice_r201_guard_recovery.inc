#include "game_actor_motion_r201_wave456.h"
static int r201_guard_recovery_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                     const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !m->work || m->work->room != 0x201 || !v->source_owner || v->part_index != -1 ||
      e->request.object_kind != 0x208 || e->resource.kind != 0x208 || e->resource.file_extent != 4093120u ||
      !((e->request.entry_number == 4 && e->request.dependency_kind == 0x202 &&
         e->initialize.model.occurrence == 1) ||
        (e->request.entry_number == 5 && e->request.dependency_kind == 0x200 &&
         !e->initialize.model.occurrence)) ||
      e->request.appearance || e->request.dependency_flags || v->info.bank != v->requested_bank ||
      v->info.program != v->requested_program || v->variants)
    return 0;
  if (!v->registered_finite_voice) {
    if (v->direct_request) {
      if (o || !gh_enemy_r201_guard_recovery_sound_request(m, v->request_key))
        return 0;
    } else {
      if (!o || !gh_r201_wave456_resource(&t->b) || !t->bound || !t->complete || !t->sequence_valid ||
          t->start_frame_bits || t->blend_frames != 10 || t->flags != 2u * m->root.bytes[0x17c3] ||
          !gh_actor_motion_matches_enemy_call(e, t, 2, 1, 0) || v->request_key != &t->pending_sound ||
          o->model != m || o->resource != t->b.resource || o->resource_bytes != t->b.resource_bytes ||
          o->sequence_offset != t->sequence_offset || o->source_flags || o->variations ||
          o->program != v->requested_program)
        return 0;
      static const struct {
        uint16_t row;
        uint8_t index, count, literal[12];
      } records[] = {{0x3c4, 0, 1, {2, 0, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0x3cc, 0, 1, {9, 0, 11, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0x3d4, 0, 2, {39, 0, 141, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0x3d4, 1, 2, {17, 0, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0x3dc, 0, 3, {6, 0, 11, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0x3dc, 1, 3, {8, 0, 141, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0x3dc, 2, 3, {21, 0, 141, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0x3e4, 0, 1, {7, 0, 16, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0x3ec, 0, 3, {4, 0, 10, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                     {0x3ec, 1, 3, {35, 0, 141, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                     {0x3ec, 2, 3, {51, 0, 141, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
      int found = 0;
      for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++) {
        const uint8_t *lit = records[i].literal;
        uint32_t words[3];
        memcpy(words, lit, 12);
        if (o->record_index == records[i].index && t->motion.offset == w(t->b.resource + records[i].row) &&
            t->sequence_offset == w(t->b.resource + records[i].row + 4) &&
            o->source_bank == (lit[8] & 15u) && o->source_program == h(lit + 2) &&
            literal_pending_sound_row(t, records[i].count, records[i].index, words))
          found = 1;
      }
      if (!found)
        return 0;
    }
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 4093120u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  const int local = v->requested_bank > 0 && (v->requested_program == 10 || v->requested_program == 11 ||
                                              v->requested_program == 16);
  const int core = !v->requested_bank && v->requested_program == 0x8d;
  if (!local && !core)
    return 0;
  if (local) {
    int32_t actual = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, e->request.dependency_kind, &actual) ||
        actual != v->info.bank)
      return 0;
  }
  static const uint32_t profiles[7][16] = {
      {0xa0001u, 0x22d0009u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x640000u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xff80u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0xb0001u, 0x22d000au, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x11bc0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x100001u, 0x22d000cu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
       0x400u, 0xffffu, 0x0u, 0x131a0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0xa0001u, 0x22d0008u, 0x255u, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xc9f0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0xb0001u, 0x22d0009u, 0x255u, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xe360u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x100001u, 0x22d000bu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
       0x400u, 0xffffu, 0x0u, 0x11010u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x8d0000u, 0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u,
       0x300u, 0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}};
  const unsigned at =
      core ? 6u
           : (e->request.dependency_kind == 0x200 ? 0u : 3u) + (v->info.program == 10   ? 0u
                                                                : v->info.program == 11 ? 1u
                                                                                        : 2u);
  const uint32_t *p = profiles[at];
  return w(v->descriptor) == ((p[0] & 0xffff0000u) | (uint16_t)v->info.bank) &&
         !memcmp(v->descriptor + 4, p + 1, 44) && (!sample || !memcmp(sample, p + 12, 16));
}
