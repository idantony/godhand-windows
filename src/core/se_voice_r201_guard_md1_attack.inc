#include "game_actor_motion_r201_guard_attack.h"
static int r201_guard_md1_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                       const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!t || !e || !m->work || m->work->room != 0x201 || !v->source_owner || v->direct_request ||
      v->part_index != -1 || e->request.object_kind != 0x208 || e->request.entry_number != 4 ||
      e->request.dependency_kind != 0x202 || e->request.appearance || e->request.dependency_flags ||
      e->initialize.model.occurrence != 1 || e->resource.kind != 0x208 ||
      e->resource.file_extent != 4093120u || m->root.bytes != e->object.view.bytes)
    return 0;
  if (!v->registered_finite_voice) {
    if (!o || !gh_r201_guard_attack_row(t) || v->request_key != &t->pending_sound || o->model != m ||
        o->resource != t->b.resource || o->resource_bytes != t->b.resource_bytes ||
        o->sequence_offset != t->sequence_offset || o->source_flags || o->variations ||
        o->program != v->requested_program)
      return 0;
    if (o->bank == 1) {
      int32_t actual = -1;
      if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x202, &actual) || actual != v->requested_bank)
        return 0;
    } else if (o->bank != v->requested_bank)
      return 0;
    static const struct {
      uint16_t row;
      uint8_t col, index, count, literal[12];
    } records[] = {{0x69c, 4, 0, 14, {18, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x69c, 4, 1, 14, {10, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 2, 14, {33, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 3, 14, {43, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 4, 14, {52, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 5, 14, {58, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 6, 14, {78, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 7, 14, {60, 0, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 8, 14, {89, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 9, 14, {110, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 10, 14, {127, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 11, 14, {133, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 12, 14, {28, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x69c, 4, 13, 14, {44, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6a4, 4, 0, 3, {30, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6a4, 4, 1, 3, {16, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x6a4, 4, 2, 3, {31, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6a4, 8, 0, 3, {30, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6a4, 8, 1, 3, {16, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x6a4, 8, 2, 3, {31, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 0, 12, {46, 0, 135, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 1, 12, {3, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x6b0, 4, 2, 12, {29, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 3, 12, {37, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 4, 12, {41, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 5, 12, {56, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 6, 12, {62, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 7, 12, {64, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 8, 12, {69, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 9, 12, {73, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 10, 12, {102, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6b0, 4, 11, 12, {46, 0, 160, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 4, 0, 7, {5, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 4, 1, 7, {14, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 4, 2, 7, {21, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 4, 3, 7, {10, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x6dc, 4, 4, 7, {38, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 4, 5, 7, {53, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 4, 6, 7, {70, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 8, 0, 7, {5, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 8, 1, 7, {14, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 8, 2, 7, {21, 0, 133, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 8, 3, 7, {10, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                   {0x6dc, 8, 4, 7, {38, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 8, 5, 7, {53, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6dc, 8, 6, 7, {70, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6f4, 4, 0, 4, {19, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6f4, 4, 1, 4, {23, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6f4, 4, 2, 4, {36, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6f4, 4, 3, 4, {49, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6f4, 8, 0, 4, {19, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6f4, 8, 1, 4, {23, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6f4, 8, 2, 4, {36, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                   {0x6f4, 8, 3, 4, {49, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
    int found = 0;
    for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++) {
      const uint8_t *lit = records[i].literal;
      uint32_t words[3];
      memcpy(words, lit, 12);
      if (o->record_index == records[i].index && t->motion.offset == w(t->b.resource + records[i].row) &&
          t->sequence_offset == w(t->b.resource + records[i].row + records[i].col) &&
          o->source_bank == (lit[8] & 15u) && o->source_program == h(lit + 2) &&
          literal_pending_sound_row(t, records[i].count, records[i].index, words))
        found = 1;
    }
    if (!found)
      return 0;
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 4093120u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  const int selected = (int)v->info.program - v->requested_program;
  if (v->info.bank != v->requested_bank || selected < 0 || selected > (int)v->variants)
    return 0;
  static const uint32_t profiles[][16] = {
      {0x40001u, 0x22a0003u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
       0xffffu, 0x0u, 0x2c00u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x50001u, 0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x32a0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x60001u, 0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x3b80u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x830000u, 0x20b0056u, 0x246u, 0x200000u, 0x3c003cu, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x850000u, 0x20b0058u, 0x246u, 0x200000u, 0x460046u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x870000u, 0x20b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0xa00000u, 0x20b0062u, 0x25au, 0x200000u, 0x780078u, 0x5a0040u, 0x80ff80u, 0x60000u, 0x30005u,
       0x300u, 0xffffu, 0x0u, 0x6f7d0u, 0x3e80u, 0x5fc080ffu, 0x0u},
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
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(*profiles); i++) {
    const uint32_t *p = profiles[i];
    if (i < 3) {
      if (v->info.bank <= 0 || w(v->descriptor) != ((p[0] & 0xffff0000u) | (uint16_t)v->info.bank))
        continue;
    } else if (w(v->descriptor) != p[0])
      continue;
    if (!memcmp(v->descriptor + 4, p + 1, 44) && (!sample || !memcmp(sample, p + 12, 16)))
      return 1;
  }
  return 0;
}
