#include "game_actor_motion_r205_carrier_combo.h"
static int r205_carrier_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                     const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !m->work || m->work->room != 0x205 || !v->source_owner || v->direct_request ||
      v->part_index != -1 || e->request.object_kind != 0x201 || e->resource.kind != 0x201 ||
      !e->resource.file_extent_known || e->resource.file_extent != 5101120u ||
      e->resource.file_extent > e->resource.size || e->request.entry_number > 1 || e->request.appearance ||
      e->request.dependency_flags != 1 ||
      e->request.dependency_kind != (e->request.entry_number ? 0x201u : 0x202u) ||
      e->request.flags != (e->request.entry_number ? 0x40000000u : 0x40000010u) ||
      e->initialize.model.occurrence != (e->request.entry_number ? 1u : 4u) ||
      v->info.bank != v->requested_bank)
    return 0;
  if (!v->registered_finite_voice) {
    if (!o || (!gh_r205_carrier_attack_row(t) && !gh_r205_carrier_combo_row(t)) ||
        t->flags != 2u * m->root.bytes[0x17c3] || v->request_key != &t->pending_sound || o->model != m ||
        o->resource != t->b.resource || o->resource_bytes != t->b.resource_bytes ||
        o->sequence_offset != t->sequence_offset || o->source_flags || o->variations ||
        o->program != v->requested_program)
      return 0;
    /* The left/right sequence columns often share the same ordered cues.
     * Preserve each original slot (including non-monotonic frame numbers).
     * The exact trigger words are checked against the live, user-loaded row. */
    static const struct {
      uint16_t row;
      uint8_t col, first, count;
    } routes[] = {
        {0x12c, 4, 0, 3},  {0x12c, 8, 3, 3},  {0x144, 4, 6, 5},    {0x144, 8, 6, 5},    {0x150, 4, 11, 2},
        {0x150, 8, 13, 2}, {0x18c, 4, 15, 4}, {0x18c, 8, 15, 4},   {0x19c, 4, 19, 5},   {0x19c, 8, 19, 5},
        {0x1ac, 4, 24, 4}, {0x1ac, 8, 28, 4}, {0x21c, 4, 32, 6},   {0x21c, 8, 32, 6},   {0x22c, 4, 38, 6},
        {0x22c, 8, 38, 6}, {0x1fc, 4, 44, 6}, {0x1fc, 8, 44, 6},   {0x174, 4, 50, 22},  {0x174, 8, 50, 22},
        {0x730, 4, 72, 9}, {0x730, 8, 72, 9}, {0x6f4, 4, 81, 4},   {0x6f4, 8, 81, 4},   {0x69c, 4, 85, 14},
        {0x6dc, 4, 99, 7}, {0x6dc, 8, 99, 7}, {0x6c4, 4, 106, 18}, {0x6c4, 8, 106, 18},
    };
    static const struct {
      uint8_t frame, program;
      uint16_t flags;
    } cues[] = {
        {18, 0xaa, 0x0000},  {19, 0x85, 0x0000}, {14, 0x04, 0x0001},  {18, 0xaa, 0x0000},
        {19, 0x85, 0x0000},  {14, 0x04, 0x8001}, {19, 0x87, 0x0000},  {26, 0xaa, 0x0000},
        {5, 0x06, 0x0001},   {14, 0xaa, 0x0000}, {20, 0xaa, 0x0000},  {20, 0x87, 0x8000},
        {7, 0x04, 0x0001},   {20, 0x87, 0x0000}, {7, 0x04, 0x0001},   {15, 0x85, 0x0000},
        {20, 0xaa, 0x0000},  {27, 0xaa, 0x0000}, {7, 0x06, 0x0001},   {15, 0x83, 0x0000},
        {14, 0x06, 0x0001},  {29, 0xaa, 0x0000}, {22, 0xaa, 0x0000},  {20, 0x83, 0x0000},
        {24, 0x83, 0x0000},  {39, 0xaa, 0x8000}, {22, 0x04, 0x0001},  {45, 0xaa, 0x0000},
        {24, 0x83, 0x0000},  {39, 0xaa, 0x0000}, {22, 0x04, 0x0001},  {45, 0xaa, 0x0000},
        {15, 0x04, 0x0001},  {34, 0x06, 0x0001}, {16, 0x83, 0x0000},  {35, 0x84, 0x0000},
        {53, 0xaa, 0x0000},  {64, 0xaa, 0x0000}, {12, 0x04, 0x0001},  {29, 0x04, 0x0001},
        {14, 0x83, 0x0000},  {31, 0x83, 0x0000}, {48, 0xaa, 0x0000},  {70, 0xaa, 0x0000},
        {9, 0x06, 0x0001},   {14, 0x8d, 0x0000}, {22, 0x8f, 0x0000},  {19, 0xaa, 0x0000},
        {36, 0xaa, 0x0000},  {55, 0xaa, 0x0000}, {8, 0x04, 0x0001},   {23, 0x05, 0x0001},
        {36, 0x04, 0x0001},  {43, 0x04, 0x0001}, {56, 0x04, 0x0001},  {77, 0x06, 0x0001},
        {10, 0x83, 0x0000},  {24, 0x84, 0x0000}, {37, 0x83, 0x0000},  {44, 0x83, 0x0000},
        {59, 0x84, 0x0000},  {84, 0x84, 0x0000}, {77, 0x8d, 0x0000},  {18, 0xaa, 0x0000},
        {34, 0xaa, 0x0000},  {49, 0xaa, 0x0000}, {54, 0xaa, 0x0000},  {72, 0xaa, 0x0000},
        {88, 0xaa, 0x0000},  {95, 0xaa, 0x0000}, {118, 0xaa, 0x0000}, {107, 0x8d, 0x0000},
        {11, 0x04, 0x0001},  {37, 0x06, 0x0001}, {17, 0x85, 0x0000},  {39, 0x84, 0x0000},
        {10, 0xaa, 0x0000},  {27, 0xaa, 0x0000}, {35, 0xaa, 0x0000},  {37, 0xaa, 0x0000},
        {53, 0xaa, 0x0000},  {19, 0xaa, 0x0000}, {23, 0x83, 0x0000},  {36, 0xaa, 0x0000},
        {49, 0xaa, 0x0000},  {18, 0x06, 0x0001}, {10, 0xaa, 0x0000},  {33, 0xaa, 0x0000},
        {43, 0xaa, 0x0000},  {52, 0xaa, 0x0000}, {58, 0xaa, 0x0000},  {78, 0xaa, 0x0000},
        {60, 0x87, 0x0000},  {89, 0xaa, 0x0000}, {110, 0xaa, 0x0000}, {127, 0xaa, 0x0000},
        {133, 0xaa, 0x0000}, {28, 0x83, 0x0000}, {44, 0x83, 0x0000},  {5, 0xaa, 0x0000},
        {14, 0xaa, 0x0000},  {21, 0x85, 0x0000}, {10, 0x06, 0x0001},  {38, 0xaa, 0x0000},
        {53, 0xaa, 0x0000},  {70, 0xaa, 0x0000}, {12, 0x85, 0x0000},  {23, 0x85, 0x0000},
        {35, 0x85, 0x0000},  {49, 0x84, 0x0000}, {17, 0xaa, 0x0000},  {20, 0xaa, 0x0000},
        {31, 0xaa, 0x0000},  {33, 0xaa, 0x0000}, {42, 0xaa, 0x0000},  {46, 0xaa, 0x0000},
        {69, 0xaa, 0x0000},  {78, 0xaa, 0x0000}, {89, 0xaa, 0x0000},  {105, 0xaa, 0x0000},
        {11, 0x04, 0x0001},  {23, 0x04, 0x0001}, {35, 0x04, 0x0001},  {49, 0x06, 0x0001},
    };
    int found = 0;
    for (unsigned i = 0; i < sizeof(routes) / sizeof(*routes); ++i) {
      const uint8_t *row = t->b.resource + routes[i].row;
      if (o->record_index >= routes[i].count || t->motion.offset != w(row) ||
          t->sequence_offset != w(row + routes[i].col))
        continue;
      const unsigned k = routes[i].first + o->record_index;
      const uint32_t words[3] = {cues[k].frame | ((uint32_t)cues[k].program << 16), 0, cues[k].flags};
      if (o->source_bank == (cues[k].flags & 15u) && o->source_program == cues[k].program &&
          literal_pending_sound_row(t, routes[i].count, o->record_index, words)) {
        found = 1;
        break;
      }
    }
    if (!found)
      return 0;
  } else {
    gh_object_source_witness now;
    if (!v->finite_source_known || v->finite_resource != e->resource.bytes ||
        v->finite_resource_bytes != 5101120u ||
        !finite_resource_source(m, v->finite_resource, v->finite_resource_bytes, &now) ||
        !same_finite_source(&v->finite_source, &now))
      return 0;
  }
  if (!v->requested_bank) {
    if (v->requested_program == 0xaa || v->requested_program == 0xac || v->requested_program == 0xb9 ||
        v->requested_program == 0xb6 || v->requested_program == 0xb0)
      return v->variants == 1 &&
             core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
    if (v->variants || v->info.program != v->requested_program)
      return 0;
  } else {
    int32_t actual = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, e->request.dependency_kind, &actual) ||
        actual != v->info.bank)
      return 0;
    const unsigned base = (unsigned)v->requested_program;
    if (base != 4 && base != 5 && base != 6)
      return 0;
    const unsigned variants = base == 4 || (e->request.entry_number && base == 6) ? 1u : 0u;
    if (v->variants != variants || v->info.program < v->requested_program ||
        v->info.program > v->requested_program + (int)variants)
      return 0;
  }
  static const struct {
    unsigned stamp, program;
    uint32_t data[16];
  } profiles[] = {{1,
                   4,
                   {0x40001u, 0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x10185u, 0x400u, 0xffffu, 0x0u, 0x8e00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1,
                   5,
                   {0x50001u, 0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x10085u, 0x400u, 0xffffu, 0x0u, 0x9570u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1,
                   6,
                   {0x60001u, 0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x10185u, 0x400u, 0xffffu, 0x0u, 0x9db0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1,
                   7,
                   {0x70001u, 0x22a0006u, 0x250u, 0x200000u, 0x730073u, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x10085u, 0x400u, 0xffffu, 0x0u, 0xaba0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0,
                   4,
                   {0x40001u, 0x22a0003u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x10185u, 0x400u, 0xffffu, 0x0u, 0x2c00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0,
                   5,
                   {0x50001u, 0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x10085u, 0x400u, 0xffffu, 0x0u, 0x32a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0,
                   6,
                   {0x60001u, 0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x10085u, 0x400u, 0xffffu, 0x0u, 0x3b80u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2,
                   131,
                   {0x830000u, 0x20b0056u, 0x246u, 0x200000u, 0x3c003cu, 0x5a0040u, 0x800080u, 0x0u, 0x4u,
                    0x301u, 0xffffu, 0x0u, 0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {2,
                   132,
                   {0x840000u, 0x20b0057u, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u,
                    0x301u, 0xffffu, 0x0u, 0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {2,
                   133,
                   {0x850000u, 0x20b0058u, 0x246u, 0x200000u, 0x460046u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u,
                    0x301u, 0xffffu, 0x0u, 0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {2,
                   135,
                   {0x870000u, 0x20b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u,
                    0x301u, 0xffffu, 0x0u, 0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {2,
                   141,
                   {0x8d0000u, 0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u,
                    0x30005u, 0x300u, 0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {2,
                   143,
                   {0x8f0000u, 0x20b005eu, 0x246u, 0x200000u, 0x640064u, 0x5a0040u, 0x1000100u, 0x0u, 0x5u,
                    0x300u, 0xffffu, 0x0u, 0x92400u, 0x4650u, 0x5fc080ffu, 0x0u}}};
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(*profiles); i++) {
    const uint32_t *p = profiles[i].data;
    if (profiles[i].stamp != (v->requested_bank ? e->request.entry_number : 2u) ||
        profiles[i].program != (unsigned)v->info.program)
      continue;
    if (w(v->descriptor) == ((p[0] & 0xffff0000u) | (uint16_t)v->info.bank) &&
        !memcmp(v->descriptor + 4, p + 1, 44) && (!sample || !memcmp(sample, p + 12, 16)))
      return 1;
  }
  return 0;
}
