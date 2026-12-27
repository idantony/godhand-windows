/* R501 original EM17 rows2F60 and7CC, and their own EM17/EM16 SES.
 * Compare authored descriptor and SYS before the retained-source path. */
#include "se_voice_r501_em17_long_core.inc"
static int r501_em17_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  if(r501_em17_long_core_voice(v,o,sample))return 1;
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !gh_r501_em17_binding(&m->b) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank != v->info.bank || v->info.bank <= 0)
    return 0;
  const unsigned dep = e->request.dependency_kind;
  if (dep != 0x217 && dep != 0x216 && dep != 0x202 && dep != 0x203)
    return 0;
  const unsigned family = dep==0x217?0u:dep==0x216?1u:dep==0x202?2u:3u, base = (uint16_t)v->requested_program,
                 selected = (uint16_t)v->info.program;
  /*2363E8 shares the actual EM03 SES with its approach. The loop
   *7D8 uses4/5; release7E0 uses0/1; dead-player7F0 also uses6 and11. */
  const uint8_t *raw = model->root.bytes;
  const unsigned phase = raw[0x2f6];
  const int long_hold = h(raw + 0x2f4) == 0x4e00 && phase <= 7 && !raw[0x2f7] &&
                        gh_enemy_entry_model_is_long_grab_lender(model);
  /*A voice captured here retains its finite resource generation after
   *the actor leaves4E. Authenticate descriptor/SYS before that return. */
  const int long_profile = long_hold || v->registered_finite_voice;
  /* SES0 has two alternates in EM17/16, one in EM02/03.
   * Local6 retains EM03's real alternate even during the7F0 finisher. */
  const unsigned variants = base == 11    ? 0u
                            : base == 0   ? (family < 2 ? 2u : 1u)
                            : base == 4   ? 1u
                            : family == 3 ? 1u
                                          : 0u;
  if (((base != 4 && base != 6) && !(long_profile && (base == 0 || base == 11))) ||
      v->variants != variants || selected < base || selected > base + v->variants)
    return 0;
  static const struct {
    unsigned family, program;
    uint32_t descriptor[11], sample[4];
  } sounds[] = {{0,
                 0,
                 {0x2280000u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10245u,
                  0x400u, 0xffffu, 0x0u},
                 {0x196d0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0,
                 1,
                 {0x2280001u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u,
                  0x400u, 0xffffu, 0x0u},
                 {0x19e20u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0,
                 2,
                 {0x2280002u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u,
                  0x400u, 0xffffu, 0x0u},
                 {0x1a560u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0,
                 11,
                 {0x22b000bu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x80000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x27f70u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {1,
                 0,
                 {0x2280000u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10245u,
                  0x400u, 0xffffu, 0x0u},
                 {0x4530u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {1,
                 1,
                 {0x2280001u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u,
                  0x400u, 0xffffu, 0x0u},
                 {0x4ff0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {1,
                 2,
                 {0x2280002u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u,
                  0x400u, 0xffffu, 0x0u},
                 {0x5a00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {1,
                 11,
                 {0x22b000au, 0x255u, 0x200000u, 0x5f005fu, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0xf410u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {2,
                 0,
                 {0x2280000u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10145u,
                  0x400u, 0xffffu, 0x0u},
                 {0x5220u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {2,
                 1,
                 {0x2280001u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u,
                  0x400u, 0xffffu, 0x0u},
                 {0x5970u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {2,
                 11,
                 {0x22d0009u, 0x255u, 0x200000u, 0x730073u, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0xe360u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {3,
                 0,
                 {0x2280000u, 0x255u, 0x200000u, 0x6e006eu, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10145u,
                  0x400u, 0xffffu, 0x0u},
                 {0x8bf0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {3,
                 1,
                 {0x2280001u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x10000u, 0x10045u,
                  0x400u, 0xffffu, 0x0u},
                 {0x9230u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {3,
                 11,
                 {0x22d000au, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x10be0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0,
                 4,
                 {0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u,
                  0x400u, 0xffffu, 0x0u},
                 {0x14ea0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0,
                 5,
                 {0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x15ec0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {0,
                 6,
                 {0x22a0006u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x169c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {1,
                 4,
                 {0x22a0003u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u,
                  0x400u, 0xffffu, 0x0u},
                 {0x15e0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {1,
                 5,
                 {0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x1bf0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {1,
                 6,
                 {0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x23c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {2,
                 4,
                 {0x22a0003u, 0x250u, 0x200000u, 0x780078u, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u,
                  0x400u, 0xffffu, 0x0u},
                 {0x2c00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {2,
                 5,
                 {0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x32a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {2,
                 6,
                 {0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x3b80u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {3,
                 4,
                 {0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u,
                  0x400u, 0xffffu, 0x0u},
                 {0x4a20u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {3,
                 5,
                 {0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x5280u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {3,
                 6,
                 {0x22a0005u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u,
                  0x400u, 0xffffu, 0x0u},
                 {0x5b60u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                {3,
                 7,
                 {0x22a0006u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u,
                  0x400u, 0xffffu, 0x0u},
                 {0x7700u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  unsigned i;
  for (i = 0; i < sizeof(sounds) / sizeof(sounds[0]); i++)
    if (sounds[i].family == family && sounds[i].program == selected)
      break;
  if (i == sizeof(sounds) / sizeof(sounds[0]) ||
      w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, sounds[i].descriptor, 44) ||
      (sample && memcmp(sample, sounds[i].sample, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *r = e->resource.bytes;
  const unsigned row = base == 6 ? 0x7cc : 0x2f60;
  int pair = m->motion.offset == w(r + row) &&
             (m->sequence_offset == w(r + row + 4) || m->sequence_offset == w(r + row + 8));
  /*437150[216-202] ->21B1C8 uses MD1's own distance-selected
   *69C/6A4/6B0/6DC/6F4 attacks. Their literal local4/6 calls
   *retain exactly the same authentic EM16 SES and finite lifecycle. */
  if ((dep == 0x216 || dep == 0x202 || dep == 0x203) && h(model->root.bytes + 0x2f4) == 0x1500 && model->root.bytes[0x2f6] <= 1 &&
      !model->root.bytes[0x2f7]) {
    const unsigned rows[] = {0x69c, 0x6a4, 0x6b0, 0x6dc, 0x6f4};
    for (unsigned k = 0; k < sizeof(rows) / sizeof(rows[0]); k++)
      if (m->motion.offset == w(r + rows[k]) &&
          (m->sequence_offset == w(r + rows[k] + 4) || m->sequence_offset == w(r + rows[k] + 8)))
        pair = 1;
  }
  if (long_hold) {
    pair = 0;
    if (phase >= 2 && phase <= 3 && base == 4)
      pair = m->motion.offset == w(r + 0x7d8) && m->sequence_offset == w(r + 0x7dc);
    if (phase >= 4 && base == 0)
      pair = m->motion.offset == w(r + 0x7e0) && m->sequence_offset == w(r + 0x7e4);
    if ((phase == 4 || phase == 5) && (base == 4 || base == 6 || base == 11))
      pair = pair || (m->motion.offset == w(r + 0x7f0) && m->sequence_offset == w(r + 0x7f4));
  }
  const unsigned blend = long_hold ? (phase < 4 ? 0u : 3u) : 10u;
  if (m->start_frame_bits || m->blend_frames != blend || m->flags ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || !pair || !o ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->source_bank != 1 || o->bank != 1 ||
      o->source_program != (int16_t)base || o->program != (int16_t)base)
    return 0;
  gh_sequence_sound_proof actual;
  const uint8_t *record = m->pending_sound.sequence_record;
  return gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) &&
         actual.record_index == o->record_index && h(record + 2) == base && !w(record + 4) &&
         w(record + 8) == 1;
}
