#include "game_actor_motion_r506_entry.h"
/*247588's literal room2:32, frame1, survives its original entrance C1.
 *Keep the room-bank PCM separate from the EM13 local sound bank. */
static int r506_entry_room_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r506_native_resource(&m->b) || e->request.entry_number != 2 || !v->source_owner ||
      v->direct_request || v->part_index != -1 || v->requested_bank != 2 || v->info.bank != 2 ||
      v->requested_program != 0x32 || v->info.program != 0x32 || v->variants)
    return 0;
  static const uint32_t d[11] = {0x01300000u, 0x64u,    0x220000u, 0x7f007fu, 0x5a0040u, 0,
                                 0,           0x30004u, 0,         0,         0};
  if (w(v->descriptor) != 0x00320002u || memcmp(v->descriptor + 4, d, 44) ||
      (sample &&
       (w(sample) != 0x23a0u || w(sample + 4) != 16000 || w(sample + 8) != 0x5fc080ffu || w(sample + 12))))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  if (!o || !gh_r506_entry_bound(m) || v->request_key != &m->pending_sound ||
      model->root.bytes[0x2f6] != 1 || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->record_index || o->source_flags || o->variations || o->source_bank != 2 || o->bank != 2 ||
      o->source_program != 0x32 || o->program != 0x32)
    return 0;
  const uint8_t *s = m->b.resource + m->sequence_offset, *r = m->pending_sound.sequence_record;
  return s[0xc] == 0x20 && !s[0xd] && s[0xe] == 1 && !s[0xf] && s[0x1a] == 1 && w(r) == 0x00320001u &&
         !w(r + 4) && w(r + 8) == 2 && !memcmp(s + 0x20, r, 12);
}

/* R506 original four EMS rows: literal SEQ, CORE-AA mapping, and the
 * synchronous 27436C cue keep separate birth proofs over shared SES data. */
#include "game_actor_motion_r702_lethal19_death.h"
/* Original EM17/EM0E/EM13 SES8/9 issued by25E600 after the
 * registered R506 standing-death C1. Preserve SES variation and age. */
static int r506_death_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (o || !e || !m || !gh_r506_native_resource(&m->b) || !v->source_owner || !v->direct_request ||
      v->part_index != -1 || v->requested_bank <= 0 || v->requested_bank != v->info.bank ||
      v->requested_program != 8 || v->variants != 1 || (v->info.program != 8 && v->info.program != 9))
    return 0;
  const unsigned dep = e->request.dependency_kind,
                 family = dep == 0x20e   ? 0
                          : dep == 0x213 ? 1
                                         : 2,
                 second = v->info.program == 9;
  const uint8_t *d = v->descriptor;
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(1099511628211);
  static const uint64_t hashes[2][2] = {{UINT64_C(0x21BDFC37A4091157), UINT64_C(0xC43102163F92BEBD)},
                                        {UINT64_C(0xFEB819F366BE2E2F), UINT64_C(0x9E8335EB9562D3A9)}};
  static const uint32_t offsets[3][2] = {{0x1e580, 0x20640}, {0xd320, 0x10860}, {0x1c120, 0x1f580}};
  if (w(d) != ((uint32_t)v->info.program << 16 | (uint16_t)v->info.bank) ||
      hash != hashes[family != 0][second] ||
      (sample && (w(sample) != offsets[family][second] || w(sample + 4) != 11025 ||
                  w(sample + 8) != 0x5fcb80ffu || w(sample + 12))))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_enemy202_move *s = e->reaction_move;
  return s && s->enemy && s->runtime.entry == e && s->runtime.motion == m && s->death_phase == 4 &&
         v->request_key == &s->reaction_sound && s->reaction_sound.model == model &&
         s->reaction_sound.actor == &e->object.view && s->reaction_sound.bank == 1 &&
         s->reaction_sound.program == 8 && gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) &&
         gh_r702_body_death_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                       m->blend_frames, m->flags);
}

#include "se_voice_r506_md2_grab.inc"
static int r506_family_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  if(r506_md2_grab_voice(v,o,sample))return 1;
  const gh_actor_model *model = v->model;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !model->work || model->work->room != 0x506 || e->b.work != model->work ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      model->root.bytes != e->object.view.bytes || e->request.object_kind != 0x213 ||
      e->request.entry_number > 3 || e->request.flags != 0x440a0000u || e->request.dependency_flags ||
      !e->resource.file_extent_known || e->resource.file_extent != 4078464u ||
      e->resource.file_extent > e->resource.size || !v->source_owner || v->part_index != -1 ||
      v->requested_bank < 1 || v->requested_bank != v->info.bank)
    return 0;
  static const unsigned deps[] = {0x217, 0x20e, 0x213, 0x213}, apps[] = {0, 0, 31, 0};
  const unsigned stamp = e->request.entry_number, dep = deps[stamp],
                 family = dep == 0x20e   ? 0u
                          : dep == 0x213 ? 1u
                                         : 2u;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes, *d = v->descriptor;
  if (e->request.dependency_kind != dep || e->request.appearance != apps[stamp] ||
      model->part_count != (family == 0   ? 32u
                            : family == 1 ? 29u
                                          : 30u) ||
      h(p + 0x2fe) != 0x213 || w(p + 0x564) != dep || h(p + 0x640) != stamp || p[0x1650] != apps[stamp] ||
      p[0x1651] != stamp || w(p + 0x1648) != dep || w(p + 0x164c) ||
      !gh_enemy_placement_flags_match(e->request.flags, w(p + 0x1644)))
    return 0;
  const unsigned base = (unsigned)v->requested_program, program = (unsigned)v->info.program;
  if (base != 4 && base != 6 && base != 10 && base != 11 && base != 17)
    return 0;
  const unsigned variants = base == 4 ? (family ? 1u : 2u) : 0u;
  if (v->variants != variants || program < base || program > base + variants)
    return 0;
  const unsigned index = program <= 6 ? program - 4 : program == 10 ? 3 : program == 11 ? 4 : 5;
  static const uint64_t descriptors[3][6] = {
      {UINT64_C(0x287493CAB1039F8E), UINT64_C(0x0A8EDBBA50C8886D), UINT64_C(0x9AD8FD60F662A16A),
       UINT64_C(0x25F7F796314C4FC4), UINT64_C(0xC422DC3FA08B223D), UINT64_C(0xBF68376A240D6A4E)},
      {UINT64_C(0xDC4E393298DF8A67), UINT64_C(0x1D21F731CFD191A1), UINT64_C(0xB58EDB14DABC3F02),
       UINT64_C(0xF9E8A567F62B5560), UINT64_C(0xDD32461E36991A69), UINT64_C(0xFC5CA9FD8FC7E6DB)},
      {UINT64_C(0xDC4E393298DF8A67), UINT64_C(0x1D21F731CFD191A1), UINT64_C(0xB58EDB14DABC3F02),
       UINT64_C(0xF9E8A567F62B5560), UINT64_C(0xDD32461E36991A69), UINT64_C(0xFC5CA9FD8FC7E6DB)}};
  static const uint32_t samples[3][6][4] = {{{0x16d70u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x17ad0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x18a50u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x26390u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x299d0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0xbca0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
                                            {{0x7130u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x78b0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x8150u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x182e0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x15e70u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0xa2c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                                            {{0x14ea0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x15ec0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x169c0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x25d70u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x27f70u, 0x2b11u, 0x5fcb80ffu, 0x0u},
                                             {0x196d0u, 0x2b11u, 0x5fcb80ffu, 0x0u}}};
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ d[j]) * UINT64_C(0x100000001b3);
  if (w(d) != ((program << 16) | (uint16_t)v->info.bank) || hash != descriptors[family][index] ||
      (sample && memcmp(sample, samples[family][index], 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_motion *m = model->motion_owner;
  const unsigned state = h(p + 0x2f4), mirror = p[0x17c3];
  /* 234E24 selects 7CC/7D0 or 7CC/7D4. Both SEQs carry local 6
   * at frame 6, CORE 8D at 20 and mapped footsteps at 27 and 32. */
  const int grab = (dep == 0x213 || dep == 0x217) && state == 0x4b00;
  const int attack = state == 0x1500 || grab, recovery = state == 0x6b00 || state == 0x6c00;
  if (!m || mirror > 1 || h(p + 0x424) || p[0x2f6] != 1 || p[0x2f7] || m->blend_frames != 10 ||
      m->flags != 2u * mirror || (!attack && !recovery))
    return 0;
  if (o) {
    if (v->direct_request || v->request_key != &m->pending_sound ||
        !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || o->model != model ||
        o->resource != r || o->resource_bytes != e->resource.file_extent ||
        o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->bank != 1 ||
        o->program != (int16_t)base || o->source_bank != (base == 17 ? 0u : 1u) ||
        o->source_program != (base == 17 ? 0xaau : base))
      return 0;
    const uint8_t *record = m->pending_sound.sequence_record;
    if (h(record + 2) != (base == 17 ? 0xaau : base) || w(record + 4))
      return 0;
    if (grab) {
      if ((mirror && dep != 0x213) || m->motion.offset != w(r + 0x7cc) ||
          (m->sequence_offset != w(r + 0x7d0) && m->sequence_offset != w(r + 0x7d4)))
        return 0;
      return (base == 6 && o->record_index == 0 && h(record) == 6 && w(record + 8) == 1) ||
             (base == 17 && !w(record + 8) &&
              ((o->record_index == 2 && h(record) == 27) || (o->record_index == 3 && h(record) == 32)));
    }
    static const struct {
      uint16_t row;
      uint8_t attack, base, index, frame;
    } clips[] = {{0x2fd4, 1, 4, 3, 4},   {0x2fe0, 1, 4, 0, 11},  {0x2fe0, 1, 4, 1, 19},
                 {0x2fe0, 1, 6, 2, 28},  {0x3000, 1, 4, 0, 15},  {0x3000, 1, 4, 1, 30},
                 {0x3000, 1, 6, 2, 46},  {0x2fd4, 1, 17, 0, 6},  {0x2fd4, 1, 17, 1, 13},
                 {0x2fd4, 1, 17, 2, 35}, {0x2fbc, 0, 10, 0, 23}, {0x2fc4, 0, 11, 0, 26},
                 {0x2f60, 1, 4, 0, 7},   {0x2fa4, 0, 17, 0, 35}, {0x2fa4, 0, 17, 1, 58},
                 {0x2fa4, 0, 17, 2, 75}, {0x2fa4, 0, 17, 3, 97}, {0x2fa4, 0, 17, 4, 117}};
    for (unsigned i = 0; i < sizeof(clips) / sizeof(*clips); i++) {
      const unsigned row = clips[i].row;
      const int md2 = row == 0x2f60 || row == 0x2fa4;
      if ((family != 0) != md2 || clips[i].attack != attack || clips[i].base != base ||
          clips[i].index != o->record_index || h(record) != clips[i].frame)
        continue;
      if (m->motion.offset == w(r + row) &&
          (m->sequence_offset == w(r + row + 4) || (attack && m->sequence_offset == w(r + row + 8)))) {
        /* Normal3000 alone authors bank word8001 for local6; Heat uses1. */
        const uint32_t bank_word = base == 17 ? 0u
                                   : (row == 0x3000 && base == 6 && m->sequence_offset == w(r + row + 4))
                                       ? 0x8001u
                                       : 1u;
        return w(record + 8) == bank_word;
      }
    }
    return 0;
  }
  const gh_enemy202_move *s = e->reaction_move;
  if (!v->direct_request || (base != 10 && base != 11) || !recovery || !s || !s->enemy ||
      &s->enemy->entry != e || s->runtime.entry != e || s->runtime.motion != m ||
      s->substate67_stage != 109 || v->request_key != &s->reaction_sound ||
      s->reaction_sound.model != model || s->reaction_sound.bank != 1 ||
      s->reaction_sound.program != (int16_t)base || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      !(h(p + 0x3ac) & 3u) || w(p + 0x5f0) ||
      !((state == 0x6b00 && s->pending_ai_pc == 0x23b968 && s->substate67_phase == 0x6b) ||
        (state == 0x6c00 && s->pending_ai_pc == 0x23c620 && s->substate67_phase == 0x6c)))
    return 0;
  const unsigned first = family ? 0x2fa4 : 0x2fbc, count = family ? 2 : 3;
  for (unsigned i = 0; i < count; i++) {
    const unsigned row = first + 8 * i;
    if (m->motion.offset == w(r + row) && m->sequence_offset == w(r + row + 4))
      return 1;
  }
  return 0;
}
