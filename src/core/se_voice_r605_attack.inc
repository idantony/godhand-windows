#include "game_actor_motion_r605_em11.h"
/*21CAD4's four original near/far EM11 calls share their own SES.
 *Keep the original variant draw and both normal/rank5 SEQs. */
static int r605_em11_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  if (!v || !v->model || !v->model->work || v->model->work->room != 0x605 || !v->model->enemy_entry ||
      v->model->enemy_entry->request.dependency_kind != 0x211 || !v->model->motion_owner ||
      !gh_r605_em11_resource(&v->model->motion_owner->b) || !v->source_owner ||
      v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  const unsigned variants = v->info.bank > 0 ? ((base == 0 || base == 4) ? 3u : base==20 ? 4u : 0u) : 0u,
                 bank = v->info.bank > 0;
  if (v->variants != variants || selected < base || selected > base + variants)
    return 0;
  static const struct {
    unsigned bank, program;
    uint32_t descriptor[11], sample[4];
  } rows[] = {
      {1,
       10,
       {0x22b000au, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x80000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x256f0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       11,
       {0x22b000bu, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff38u, 0x80000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x27780u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       20,
       {0x22d000fu, 0x264u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff9cu, 0x50000u, 0x10445u, 0x400u, 0xffffu,
        0x0u},
       {0x11540u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       21,
       {0x22d0010u, 0x264u, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff9cu, 0x50000u, 0x10045u, 0x400u, 0xffffu,
        0x0u},
       {0x13ba0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       22,
       {0x22d0011u, 0x264u, 0x200000u, 0x780078u, 0x5a0040u, 0x64ff9cu, 0x50000u, 0x10045u, 0x400u, 0xffffu,
        0x0u},
       {0x148f0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       23,
       {0x22d0012u, 0x264u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff9cu, 0x50000u, 0x10045u, 0x400u, 0xffffu,
        0x0u},
       {0x15d20u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       24,
       {0x22d0013u, 0x264u, 0x200000u, 0x7f007fu, 0x5a0040u, 0x64ff9cu, 0x50000u, 0x10045u, 0x400u, 0xffffu,
        0x0u},
       {0x17100u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0,
       246,
       {0x4060078u, 0x50u, 0x210000u, 0x7f0078u, 0x5a0040u, 0x0u, 0xff0000u, 0x45u, 0x300u, 0xffffu, 0x0u},
       {0x76710u, 0x4650u, 0x5fc080ffu, 0x0u}},
      {0,
       247,
       {0x4060079u, 0x250u, 0x200000u, 0x5a005au, 0x5a0040u, 0x0u, 0x0u, 0x30005u, 0x0u, 0xffffu, 0x0u},
       {0x49c0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {1,
       0,
       {0x2280000u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10345u, 0x400u, 0xffffu,
        0x0u},
       {0x1b310u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       1,
       {0x2280001u, 0x255u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u, 0x400u, 0xffffu,
        0x0u},
       {0x1b9c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       2,
       {0x2280002u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u, 0x400u, 0xffffu,
        0x0u},
       {0x1bf90u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       3,
       {0x2280003u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u, 0x400u, 0xffffu,
        0x0u},
       {0x1cf00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       4,
       {0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10385u, 0x400u, 0xffffu,
        0x0u},
       {0x18470u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       5,
       {0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x189a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       6,
       {0x22a0006u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x196d0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       7,
       {0x22a0007u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x19fd0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0,
       180,
       {0x420006cu, 0x25au, 0x200000u, 0x640064u, 0x5a0040u, 0x80ff80u, 0x10000u, 0x60005u, 0x301u, 0xffffu,
        0x0u},
       {0xe6d0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       130,
       {0x20b0055u, 0x246u, 0x200000u, 0x410041u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa3bc0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       135,
       {0x20b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u, 0xffffu, 0x0u},
       {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       141,
       {0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u, 0xffffu,
        0x0u},
       {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       142,
       {0x20b005du, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u, 0x300u, 0xffffu,
        0x0u},
       {0x57420u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0,
       290,
       {0x1000094u, 0x64u, 0x230000u, 0x780078u, 0x5a0040u, 0x80ff80u, 0xff0000u, 0x60005u, 0x0u, 0xffffu,
        0x0u},
       {0x176d0u, 0x4e20u, 0x5fc080ffu, 0x0u}}};
  unsigned i;
  for (i = 0; i < sizeof(rows) / sizeof(rows[0]); i++)
    if (rows[i].bank == bank && rows[i].program == selected)
      break;
  if (i == sizeof(rows) / sizeof(rows[0]) ||
      w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, rows[i].descriptor, 44) || (sample && memcmp(sample, rows[i].sample, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const int attack = e && m && gh_r605_em11_attack_pair(m) && w(model->root.bytes + 0x2f4) == 0x11500u;
  const uint8_t *root = model ? model->root.bytes : NULL;
  const int wait = e && m && gh_r605_em11_wait_pair(m) && m->b.model->enemy_entry == e;
  if (v->direct_request) {
    const gh_motion_sound_request *request = (const gh_motion_sound_request *)v->request_key;
    const int air = e && m && gh_r605_em11_bound_air(m) && h(root + 0x2f4) == 0x901 &&
                    (base == 4 || base == 20 || (!bank && (base == 0xf6 || base == 0xf7)));
    return (air || (wait && bank && (base == 10 || base == 11))) && request && !o &&
           request->model == model && request->actor == &e->object.view &&
           request->bank == v->requested_bank && request->program == v->requested_program &&
           !request->other_actor && !request->part && !request->argument7 && !request->argument8 &&
           !request->sequence_owner && !request->sequence_record_index;
  }
  if (!e || !m || (!attack && !wait) || model != m->b.model || model->root.bytes[0x2f7] ||
      m->start_frame_bits || m->flags != 2u * model->root.bytes[0x17c3] || !o ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || (unsigned)o->source_bank != bank || (unsigned)o->bank != bank ||
      o->source_program != (int16_t)base || o->program != (int16_t)base)
    return 0;
  gh_sequence_sound_proof actual;
  const uint8_t *record = m->pending_sound.sequence_record;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) &&
         actual.record_index == o->record_index && h(record + 2) == base && !w(record + 4) &&
         w(record + 8) == bank;
}

#include "game_actor_motion_r701_walk.h"
/* R600's native MD0 jump keeps EM0D geometry but resolves runtime201
 * to EM01 SES. The two6/7 samples are not the EM0D external-AFS bank. */
static int r600_reinforcement_jump_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                         const uint8_t *sample)
{
  if (!v || !v->model || !v->model->motion_owner || !v->model->enemy_entry ||
      !gh_r600_reinforcement_binding(&v->model->motion_owner->b) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank != v->info.bank || v->variants != 1)
    return 0;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model->motion_owner;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  /* Actual TXE21A becomes runtime22C and resolves se/em2c.ses. */
  const int exchanged = e->request.dependency_kind == 0x21a && w(p + 0x564) == 0x22c;
  if (!exchanged && e->request.dependency_kind != 0x201)
    return 0;
  const unsigned base = exchanged ? 4u : 6u, row = exchanged ? 0x110cu : 0x104u;
  if ((unsigned)v->requested_program != base || (unsigned)v->info.program < base ||
      (unsigned)v->info.program > base + 1)
    return 0;
  static const struct {
    uint32_t descriptor[11], sample[4];
  } rows[] = {{{0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
                0xffffu, 0x0u},
               {0x9db0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {{0x22a0006u, 0x250u, 0x200000u, 0x730073u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
                0xffffu, 0x0u},
               {0xaba0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {{0x22a0003u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
                0xffffu, 0x0u},
               {0x2150u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
              {{0x22a0004u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
                0xffffu, 0x0u},
               {0x2800u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  const unsigned index = (unsigned)v->info.program - base + (exchanged ? 2u : 0u);
  if (w(v->descriptor) != ((unsigned)v->info.program << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, rows[index].descriptor, 44) ||
      (sample && memcmp(sample, rows[index].sample, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (!o || model != m->b.model || h(p + 0x2f4) != 0x7500 || p[0x2f6] < 1 || p[0x2f6] > 2 || p[0x2f7] ||
      !gh_r702_pair(&m->b, m->motion.offset, m->sequence_offset, row) || m->blend_frames != 3 ||
      m->start_frame_bits || m->flags || !gh_actor_motion_matches_enemy_call(e, m, 0, 1, 0) ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->source_bank != 1 || o->bank != 1 ||
      o->source_program != (int16_t)base || o->program != (int16_t)base)
    return 0;
  gh_sequence_sound_proof actual;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) &&
         actual.record_index == o->record_index;
}
