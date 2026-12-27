#include "game_actor_motion_r205_em1a_melee.h"
static int r205_em1a_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !v->source_owner || v->part_index != -1 || v->direct_request || !e->b.work ||
      e->b.work->room != 0x205 || e->request.object_kind != 0x201 || e->request.dependency_kind != 0x21a ||
      !((e->request.entry_number==4 && e->request.appearance==4 && !e->request.flags) ||
 ((e->request.entry_number==2 || e->request.entry_number==3) && !e->request.appearance && e->request.flags==8)) ||
 e->request.dependency_flags || e->initialize.model.occurrence != 3 ||
      !gh_enemy_stage2_is_cem00_entry(&e->request, 0x205) || e->resource.kind != 0x201 ||
      !e->resource.file_extent_known || e->resource.file_extent != 5101120u ||
      e->resource.file_extent > e->resource.size)
    return 0;
  if (!v->registered_finite_voice) {
    const unsigned row = gh_r205_em1a_melee_row(m);
    if (!row || !o || v->request_key != &m->pending_sound || o->model != model ||
        o->resource != e->resource.bytes || o->resource_bytes != e->resource.file_extent ||
        o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
        o->program != v->requested_program)
      return 0;
    static const struct {
      uint16_t row;
      uint8_t index, count, literal[12];
    } records[] = {{0x1134, 0, 4, {10, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x1134, 1, 4, {14, 0, 130, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1134, 2, 4, {17, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1134, 3, 4, {29, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x114c, 0, 6, {12, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x114c, 1, 6, {23, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x114c, 2, 6, {17, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x114c, 3, 6, {33, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x114c, 4, 6, {41, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x114c, 5, 6, {30, 0, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1158, 0, 3, {6, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x1158, 1, 3, {16, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1158, 2, 3, {25, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1164, 0, 4, {14, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x1164, 1, 4, {30, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x1164, 2, 4, {17, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1164, 3, 4, {34, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
    int found = 0;
    for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++) {
      const uint8_t *lit = records[i].literal;
      uint32_t words[3];
      memcpy(words, lit, 12);
      if (row == records[i].row && o->record_index == records[i].index &&
          o->source_bank == (lit[8] & 15u) && o->source_program == h(lit + 2) &&
          literal_pending_sound_row(m, records[i].count, records[i].index, words))
        found = 1;
    }
    if (!found)
      return 0;
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 5101120u ||
        !finite_resource_source(model, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  unsigned index;
  if (v->requested_bank) {
    int32_t actual = -1;
    if (v->requested_program != 4 || v->variants != 1 || v->info.program < 4 || v->info.program > 5 ||
        v->info.bank != v->requested_bank || !e->b.banks ||
        gh_enemy_se_resolve_002cb418(e->b.banks, 0x21a, &actual) || actual != v->requested_bank)
      return 0;
    index = (unsigned)v->info.program - 4;
  } else {
    if (v->info.bank)
      return 0;
    if (v->requested_program == 0x82)
      index = 2;
    else if (v->requested_program == 0x83)
      index = 3;
    else if (v->requested_program == 0x87)
      index = 4;
    else
      return v->variants <= 1 &&
             core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
    if (v->variants || v->info.program != v->requested_program)
      return 0;
  }
  static const uint32_t profiles[5][16] = {
      {0x40001u, 0x22a0003u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
       0xffffu, 0x0u, 0x2240u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x50001u, 0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x2a10u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x820000u, 0x20b0055u, 0x246u, 0x200000u, 0x410041u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa3bc0u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x830000u, 0x20b0056u, 0x246u, 0x200000u, 0x3c003cu, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x870000u, 0x20b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}};
  const uint32_t *d = profiles[index];
  return w(v->descriptor) == ((uint32_t)v->info.program << 16 | (uint16_t)v->info.bank) &&
         !memcmp(v->descriptor + 4, d + 1, 44) && (!sample || !memcmp(sample, d + 12, 16));
}
