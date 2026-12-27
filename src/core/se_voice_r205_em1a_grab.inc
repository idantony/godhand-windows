#include "game_actor_motion_r200_em1a_pair.h"
static int r205_em1a_grab_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !m->work || m->work->room != 0x205 || !v->source_owner || v->direct_request ||
      v->part_index != -1 || !gh_r205_em1a_resource(&t->b) || v->requested_bank != v->info.bank)
    return 0;
  if (!v->registered_finite_voice) {
    const unsigned grab = gh_r200_em1a_combat_row(t, 1);
    const int hold = gh_r200_em1a_hold58_parameters(&t->b, t->motion.offset, t->sequence_offset,
                                                    t->start_frame_bits, t->blend_frames, t->flags) &&
                     t->bound && t->complete && t->sequence_valid &&
                     gh_actor_motion_matches_enemy_call(e, t, 0, 1, 0);
    const int far = t->bound && t->complete && t->sequence_valid && !t->start_frame_bits &&
                    !t->blend_frames && !t->flags && gh_actor_motion_matches_enemy_call(e, t, 0, 1, 0) &&
                    ((t->motion.offset == w(t->b.resource + 0x14a0) &&
                      t->sequence_offset == w(t->b.resource + 0x14a4)) ||
                     (t->motion.offset == w(t->b.resource + 0x14a8) &&
                      t->sequence_offset == w(t->b.resource + 0x14ac)));
    if (!o || (!grab && !hold && !far) || v->request_key != &t->pending_sound || o->model != m ||
        o->resource != t->b.resource || o->resource_bytes != t->b.resource_bytes ||
        o->sequence_offset != t->sequence_offset || o->variations || o->program != v->requested_program)
      return 0;
    static const struct {
      uint16_t row;
      uint8_t col, index, count, literal[12];
    } rows[] = {{0x1460, 4, 0, 8, {1, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x1460, 4, 1, 8, {28, 0, 134, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 4, 2, 8, {25, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x1460, 4, 3, 8, {21, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 4, 4, 8, {27, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 4, 5, 8, {48, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 4, 6, 8, {57, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 4, 7, 8, {64, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 8, 0, 8, {1, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x1460, 8, 1, 8, {28, 0, 134, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 8, 2, 8, {25, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x1460, 8, 3, 8, {21, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 8, 4, 8, {27, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 8, 5, 8, {48, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 8, 6, 8, {57, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1460, 8, 7, 8, {64, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1494, 4, 0, 4, {21, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x1494, 4, 1, 4, {2, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x1494, 4, 2, 4, {21, 0, 142, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1494, 4, 3, 4, {40, 0, 174, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1494, 8, 0, 4, {21, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x1494, 8, 1, 4, {2, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x1494, 8, 2, 4, {21, 0, 142, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x1494, 8, 3, 4, {40, 0, 174, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x146c, 4, 0, 10, {7, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x146c, 4, 1, 10, {14, 0, 246, 0, 0, 0, 0, 0, 0, 128, 0, 0}},
                {0x146c, 4, 2, 10, {17, 0, 246, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x146c, 4, 3, 10, {20, 0, 246, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x146c, 4, 4, 10, {22, 0, 246, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x146c, 4, 5, 10, {25, 0, 246, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x146c, 4, 6, 10, {28, 0, 246, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x146c, 4, 7, 10, {31, 0, 246, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x146c, 4, 8, 10, {33, 0, 246, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x146c, 4, 9, 10, {41, 0, 246, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x14a0, 4, 0, 6, {8, 0, 174, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x14a0, 4, 1, 6, {7, 0, 6, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x14a0, 4, 2, 6, {35, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x14a0, 4, 3, 6, {60, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x14a0, 4, 4, 6, {73, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x14a0, 4, 5, 6, {35, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x14a8, 4, 0, 5, {5, 0, 4, 0, 0, 0, 0, 0, 1, 0, 0, 0}},
                {0x14a8, 4, 1, 5, {5, 0, 131, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x14a8, 4, 2, 5, {8, 0, 36, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x14a8, 4, 3, 5, {30, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}},
                {0x14a8, 4, 4, 5, {43, 0, 170, 0, 0, 0, 0, 0, 0, 0, 0, 0}}};
    int found = 0;
    for (unsigned i = 0; i < sizeof(rows) / sizeof(*rows); i++) {
      const uint8_t *lit = rows[i].literal;
      uint32_t words[3];
      memcpy(words, lit, 12);
      if (o->record_index == rows[i].index && t->motion.offset == w(t->b.resource + rows[i].row) &&
          t->sequence_offset == w(t->b.resource + rows[i].row + rows[i].col) &&
          o->source_bank == (lit[8] & 15u) && o->source_program == h(lit + 2) &&
          o->source_flags == lit[9] && literal_pending_sound_row(t, rows[i].count, rows[i].index, words))
        found = 1;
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
  if (!v->requested_bank &&
      (v->requested_program == 0xaa || v->requested_program == 0xac || v->requested_program == 0xb9 ||
       v->requested_program == 0xb6 || v->requested_program == 0xb0))
    return v->variants == 1 &&
           core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
  if (v->requested_bank) {
    int32_t actual = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x21a, &actual) || actual != v->info.bank ||
        (v->requested_program != 4 && v->requested_program != 6) ||
        v->variants != (v->requested_program == 4 ? 3u : 0u) || v->info.program < v->requested_program ||
        v->info.program > v->requested_program + (int)v->variants)
      return 0;
  } else if (v->variants || v->info.program != v->requested_program)
    return 0;
  static const struct {
    unsigned bank, program;
    uint32_t data[16];
  } profiles[] = {{1,
                   4,
                   {0x40001u, 0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x30385u, 0x400u, 0xffffu, 0x0u, 0x42b0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1,
                   5,
                   {0x50001u, 0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x30085u, 0x400u, 0xffffu, 0x0u, 0x4b60u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1,
                   6,
                   {0x60001u, 0x22a0006u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x30085u, 0x400u, 0xffffu, 0x0u, 0x5140u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1,
                   7,
                   {0x70001u, 0x22a0007u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u,
                    0x85u, 0x400u, 0xffffu, 0x0u, 0x5fd0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0,
                   36,
                   {0x240000u, 0x406001bu, 0x50u, 0x110000u, 0x6e006eu, 0x5a0040u, 0x100ff00u, 0xff0000u,
                    0x5u, 0x0u, 0xffffu, 0x0u, 0x9e9a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {0,
                   131,
                   {0x830000u, 0x20b0056u, 0x246u, 0x200000u, 0x3c003cu, 0x5a0040u, 0x800080u, 0x0u, 0x4u,
                    0x301u, 0xffffu, 0x0u, 0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {0,
                   134,
                   {0x860000u, 0x20b0059u, 0x246u, 0x200000u, 0x460046u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u,
                    0x301u, 0xffffu, 0x0u, 0xa1290u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {0,
                   142,
                   {0x8e0000u, 0x20b005du, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x60000u,
                    0x30005u, 0x300u, 0xffffu, 0x0u, 0x57420u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {0,
                   174,
                   {0xae0000u, 0x21c0067u, 0x23cu, 0x100000u, 0x500050u, 0x5a0040u, 0x100ff00u, 0x30000u,
                    0x30005u, 0x401u, 0xffffu, 0x0u, 0x9a790u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0,
                   175,
                   {0xaf0000u, 0x21c0068u, 0x23cu, 0x100000u, 0x3c003cu, 0x5a0040u, 0x100ff00u, 0x30000u,
                    0x30005u, 0x401u, 0xffffu, 0x0u, 0x9ff70u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0,
                   187,
                   {0xbb0000u, 0x21c0072u, 0x241u, 0x100000u, 0x500050u, 0x5a0040u, 0x100ff00u, 0x30000u,
                    0x30005u, 0x400u, 0xffffu, 0x0u, 0x9c240u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0,
                   184,
                   {0xb80000u, 0x21c006fu, 0x23cu, 0x100000u, 0x3c003cu, 0x5a0040u, 0x100ff00u, 0x30000u,
                    0x30005u, 0x401u, 0xffffu, 0x0u, 0x9e000u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0,
                   178,
                   {0xb20000u, 0x21c006bu, 0x23cu, 0x100000u, 0x5a005au, 0x5a0040u, 0x100ff00u, 0x30000u,
                    0x30005u, 0x401u, 0xffffu, 0x0u, 0x99ee0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0,
                   246,
                   {0xf60000u, 0x4060078u, 0x50u, 0x210000u, 0x7f0078u, 0x5a0040u, 0x0u, 0xff0000u, 0x45u,
                    0x300u, 0xffffu, 0x0u, 0x76710u, 0x4650u, 0x5fc080ffu, 0x0u}}};
  for (unsigned i = 0; i < sizeof(profiles) / sizeof(*profiles); i++) {
    const uint32_t *p = profiles[i].data;
    if (profiles[i].bank != (v->requested_bank ? 1u : 0u) ||
        profiles[i].program != (unsigned)v->info.program)
      continue;
    if (w(v->descriptor) == ((uint32_t)v->info.program << 16 | (uint16_t)v->info.bank) &&
        !memcmp(v->descriptor + 4, p + 1, 44) && (!sample || !memcmp(sample, p + 12, 16)))
      return 1;
  }
  return 0;
}
