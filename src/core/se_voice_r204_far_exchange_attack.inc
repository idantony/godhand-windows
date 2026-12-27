#include "game_actor_motion_r204_far_exchange.h"
static int r204_far_attack_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  gh_object_source_witness now;
  return v && v->registered_r204_far_attack && e && v->source_owner && v->part_index == -1 && e->b.work &&
         e->b.work->room == 0x204 && e->request.object_kind == 0x205 &&
         e->request.dependency_kind == 0x200 && e->request.entry_number == 12 &&
         e->request.dependency_flags == 1 && !e->initialize.model.occurrence && e->resource.kind == 0x205 &&
         gh_enemy205_is_r204_entry(&e->request, 0x204) && e->resource.file_extent == 5064320u &&
         v->finite_source_known &&
         finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) &&
         same_finite_source(&v->finite_source, &now);
}
static int r204_far_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *m = v->model;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!t || !v->source_owner || v->direct_request || v->part_index != -1)
    return 0;
  if (!v->registered_r204_far_attack) {
    if (!o || !gh_r204_far_exchange_attack_bound(t) || v->request_key != &t->pending_sound ||
        o->model != m || o->resource != t->b.resource || o->resource_bytes != t->b.resource_bytes ||
        o->sequence_offset != t->sequence_offset || o->source_flags || o->variations ||
        o->program != v->requested_program)
      return 0;
    if (o->bank == 1) {
      int32_t actual = -1;
      if (gh_enemy_se_resolve_002cb418(m->enemy_entry->b.banks, 0x227, &actual) ||
          actual != v->requested_bank)
        return 0;
    } else if (o->bank != v->requested_bank)
      return 0;
    static const struct {
      uint16_t row;
      uint8_t delta, index, literal[12];
    } records[] = {{0x12c, 4, 0, {18, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x12c, 4, 1, {19, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x12c, 4, 2, {14, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x12c, 8, 0, {18, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x12c, 8, 1, {19, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x12c, 8, 2, {14, 0, 4, 0, 0, 0, 0, 0, 1, 128, 0, 0}},
                   {0x144, 4, 0, {19, 0, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 4, 1, {26, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 4, 2, {5, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x144, 4, 3, {14, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 4, 4, {20, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 8, 0, {19, 0, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 8, 1, {26, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 8, 2, {5, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x144, 8, 3, {14, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x144, 8, 4, {20, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x150, 4, 0, {20, 0, 135, 0, 0, 0, 0, 0, 0, 128, 0, 0}},
                   {0x150, 4, 1, {7, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x150, 8, 0, {20, 0, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x150, 8, 1, {7, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x18c, 4, 0, {15, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 4, 1, {20, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 4, 2, {27, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 4, 3, {7, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x18c, 8, 0, {15, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 8, 1, {20, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 8, 2, {27, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x18c, 8, 3, {7, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x19c, 4, 0, {15, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 4, 1, {14, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x19c, 4, 2, {29, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 4, 3, {22, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 4, 4, {20, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 8, 0, {15, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 8, 1, {14, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x19c, 8, 2, {29, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 8, 3, {22, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x19c, 8, 4, {20, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 4, 0, {24, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 4, 1, {39, 0, 170, 0, 0, 0, 0, 0, 0, 128, 0, 0}},
                   {0x1ac, 4, 2, {22, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x1ac, 4, 3, {45, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 8, 0, {24, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 8, 1, {39, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x1ac, 8, 2, {22, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x1ac, 8, 3, {45, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 4, 0, {15, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x21c, 4, 1, {34, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x21c, 4, 2, {16, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 4, 3, {35, 0, 132, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 4, 4, {53, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 4, 5, {64, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 8, 0, {15, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x21c, 8, 1, {34, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x21c, 8, 2, {16, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 8, 3, {35, 0, 132, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 8, 4, {53, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x21c, 8, 5, {64, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 0, {13, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 1, {22, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 2, {30, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 3, {40, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 4, {48, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 5, {56, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 6, {6, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x6b8, 8, 7, {70, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 8, {66, 0, 35, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x6b8, 8, 9, {79, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 10, {86, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 11, {95, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 12, {104, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b8, 8, 13, {113, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
    int found = 0;
    for (unsigned i = 0; i < sizeof(records) / sizeof(records[0]); i++) {
      const unsigned row = records[i].row, delta = records[i].delta;
      if (records[i].index == o->record_index && t->motion.offset == w(t->b.resource + row) &&
          t->sequence_offset == w(t->b.resource + row + delta) &&
          (unsigned)o->source_bank == (records[i].literal[8] & 15u) &&
          (unsigned)o->source_program == h(records[i].literal + 2) &&
          !memcmp(t->pending_sound.sequence_record, records[i].literal, 12))
        found = 1;
    }
    if (!found)
      return 0;
  } else if (!r204_far_attack_voice_live(v))
    return 0;
  const int selected = (int)v->info.program - v->requested_program;
  if (v->info.bank != v->requested_bank || selected < 0 || selected > (int)v->variants)
    return 0;
  static const uint32_t profiles[][16] = {
      {0x40001u, 0x22a0003u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
       0xffffu, 0x0u, 0x87d0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x50001u, 0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x9010u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x60001u, 0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
       0xffffu, 0x0u, 0x97a0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x70001u, 0x22a0006u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xaa40u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x230001u, 0x226000fu, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x0u, 0x3c0085u, 0x400u,
       0xffffu, 0x0u, 0x0u, 0x3e80u, 0x5fcb80ffu, 0x0u},
      {0x830000u, 0x20b0056u, 0x246u, 0x200000u, 0x3c003cu, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x840000u, 0x20b0057u, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x850000u, 0x20b0058u, 0x246u, 0x200000u, 0x460046u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x870000u, 0x20b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0xaa0000u, 0x21c0063u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xab0000u, 0x21c0064u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x89af0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xac0000u, 0x21c0065u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xad0000u, 0x21c0066u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb00000u, 0x21c0069u, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb10000u, 0x21c006au, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb60000u, 0x21c006du, 0x23cu, 0x100000u, 0x500032u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x9d3f0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb70000u, 0x21c006eu, 0x23cu, 0x100000u, 0x500032u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x9d9a0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb90000u, 0x21c0070u, 0x241u, 0x100000u, 0x500032u, 0x5a0040u, 0x1effe2u, 0x10000u, 0x30105u,
       0x400u, 0xffffu, 0x0u, 0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xba0000u, 0x21c0071u, 0x241u, 0x100000u, 0x500032u, 0x5a0040u, 0x1effe2u, 0x10000u, 0x30005u,
       0x400u, 0xffffu, 0x0u, 0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u}};
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(profiles[0]); i++) {
    if (i < 5) {
      if (v->info.bank <= 0 ||
          w(v->descriptor) != ((profiles[i][0] & 0xffff0000u) | (uint16_t)v->info.bank))
        continue;
      if (!memcmp(v->descriptor + 4, profiles[i] + 1, 44) &&
          (!sample || !memcmp(sample, profiles[i] + 12, 16)))
        return 1;
    } else if (!memcmp(v->descriptor, profiles[i], 48) &&
               (!sample || !memcmp(sample, profiles[i] + 12, 16)))
      return 1;
  }
  return 0;
}
