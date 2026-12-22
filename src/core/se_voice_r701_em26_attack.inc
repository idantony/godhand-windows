#include "game_actor_motion_r701_em26.h"
/*21CAD4's four original near/far EM26 calls share their own SES.
 *Keep the original variant draw and both normal/rank5 SEQs. */
static int r701_em26_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  if (!v || !v->model || !v->model->work || v->model->work->room != 0x701 || !v->model->enemy_entry ||
      v->model->enemy_entry->request.dependency_kind != 0x226 ||
      !gh_enemy_stage7_is_cem00_entry(&v->model->enemy_entry->request, 0x701) || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  const unsigned variants = (base == 0 || base == 4) ? 1u : 0u, bank = v->info.bank > 0;
  if (v->variants != variants || selected < base || selected > base + variants)
    return 0;
  static const struct {
    unsigned bank, program;
    uint32_t descriptor[11], sample[4];
  } rows[] = {
      {1,
       0,
       {0x2280000u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10145u, 0x400u, 0xffffu,
        0x0u},
       {0x9800u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       1,
       {0x2280001u, 0x255u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u, 0x400u, 0xffffu,
        0x0u},
       {0xa0d0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       4,
       {0x22a0003u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10185u, 0x400u, 0xffffu,
        0x0u},
       {0x6d50u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       5,
       {0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x7c50u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1,
       6,
       {0x2a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10085u, 0x400u, 0xffffu,
        0x0u},
       {0x88a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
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
  /*23513C shares the same EM26 local4/5 bank. Its exact own
  *FEC/FF0 call also authors8E at53 and B4 at80. Keep its genuine
  *SEQ receipt rather than admitting a generic grab-state voice. */
  const int grab = e && m && gh_r701_em26_resource(&m->b) && w(model->root.bytes + 0x2f4) == 0x14b00u &&
                   m->blend_frames == 10 && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
                   m->motion.offset == w(e->resource.bytes + 0xfec) &&
                   m->sequence_offset == w(e->resource.bytes + 0xff0);
  const int attack = e && m && gh_r701_em26_attack_pair(m) && w(model->root.bytes + 0x2f4) == 0x11500u;
  if (!e || !m || (!attack && !grab) || model != m->b.model || model->root.bytes[0x2f7] ||
      model->root.bytes[0x17c3] || m->start_frame_bits || m->flags || !o ||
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
