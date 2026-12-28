#include "game_actor_motion_r701_em26.h"
#include "game_actor_motion_r201_solo_attack.h"
#include "se_voice_em26_32.inc"
#include "se_voice_em26_recoil03.inc"
/*21CAD4's four original near/far EM26 calls share their own SES.
 *Keep the original variant draw and both normal/rank5 SEQs. */
static int r700_em0f_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || (!gh_r700_wave_owner(&m->b,1)&&!gh_r201_solo_unarmed_resource(&m->b)) ||
      model->enemy_entry->request.dependency_kind != 0x20f ||
      !v->source_owner || v->direct_request || v->part_index != -1 ||
      v->requested_bank != v->info.bank)
    return 0;
  const unsigned base=(uint16_t)v->requested_program, program=(uint16_t)v->info.program;
  const int local = v->info.bank > 0;
  /* Original EM0F local4 has one random successor, local5. The
   * SEQ/proof retains requested4 while the PCM descriptor selects4/5. */
  const unsigned variants = local && base == 4 ? 1u : 0u;
  if (v->variants != variants || program < base || program > base + variants)
    return 0;
  static const struct {
    unsigned local, program;
    uint64_t hash;
    uint32_t sample[4];
  } rows[] = {{1, 4, UINT64_C(0x431b4f8d5d16864b), {0x6850, 0x2b11, 0x5fcb80ff, 0}},
              {1, 5, UINT64_C(0xebdf16e4efcd37ab), {0x6d10, 0x2b11, 0x5fcb80ff, 0}},
              {1, 6, UINT64_C(0x14de870ef6093d2a), {0x76b0, 0x2b11, 0x5fcb80ff, 0}},
              {0, 131, UINT64_C(0xd8fd14e204d133ee), {0xa0690, 0x3e80, 0x5fc080ff, 0}},
              {0, 141, UINT64_C(0x9145ef4a3542c459), {0x95340, 0x3e80, 0x5fc080ff, 0}},
              {0, 174, UINT64_C(0xf3ace97749d8b408), {0x9a790, 0x36b0, 0x5fc080ff, 0}}};
  unsigned k;
  for (k = 0; k < sizeof(rows) / sizeof(*rows); k++)
    if (rows[k].local == (unsigned)local && rows[k].program == program)
      break;
  if (k == sizeof(rows) / sizeof(*rows))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(0x100000001b3);
  if (w(v->descriptor) != (program << 16 | (uint16_t)v->info.bank) || hash != rows[k].hash ||
      (sample && memcmp(sample, rows[k].sample, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *r = e->resource.bytes, *p = model->root.bytes;
  /* 23A094 binds the paired hold without the preceding 239EF4
   * approach mirror. The attack and approach still use 276468. */
  const unsigned expected_flags = h(p + 0x2f4) == 0x6400 ? 0u : 2u * p[0x17c3];
  if ((!gh_r700_wave_walk_binding(&m->b)&&!gh_r201_solo_attack_pair(m)) ||
      p[0x17c3] > 1 || p[0x2f7] || m->start_frame_bits ||
      m->flags != expected_flags)
    return 0;
  unsigned expected = 12;
  if (h(p + 0x2f4) == 0x1500 && p[0x2f6] == 1) {
    if (m->blend_frames != 10 || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
        m->motion.offset != w(r + 0xdb0) ||
        (m->sequence_offset != w(r + 0xdb4) && m->sequence_offset != w(r + 0xdb8)))
      return 0;
  } else if (h(p + 0x2f4) == 0x6300 && p[0x2f6] <= 7 && (p[0x2f6] & 1u)) {
    const unsigned row = 0x1034u + 8u * (p[0x2f6] >> 1);
    expected = p[0x2f6] == 3 ? 4u : p[0x2f6] == 5 ? 1u : 2u;
    if (m->blend_frames != (p[0x2f6] == 1 ? 5u : 3u) ||
        !gh_actor_motion_matches_enemy_call(e, m, 2, 0, 0) || m->motion.offset != w(r + row) ||
        m->sequence_offset != w(r + row + 4))
      return 0;
  } else if (h(p + 0x2f4) == 0x6400 && p[0x2f6] == 1) {
    expected = 2;
    if (m->blend_frames || m->flags || !gh_actor_motion_matches_enemy_call(e, m, 0, 0, 0) ||
        m->motion.offset != w(r + 0x1054) || m->sequence_offset != w(r + 0x1058))
      return 0;
  } else
    return 0;
  if (!o || v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->source_bank != local || o->bank != local ||
     o->source_program!=(int16_t)base||o->program!=(int16_t)base)return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) ||
      actual.resource!=o->resource||actual.resource_bytes!=o->resource_bytes||
      actual.sequence_offset!=o->sequence_offset||actual.record_index != o->record_index || o->record_index >= expected)
    return 0;
  const uint8_t *seq = r + m->sequence_offset;
  const size_t off = h(seq + 12) + (size_t)o->record_index * 12;
  return h(seq + 14) == expected && m->sequence_offset + off + 12 <= e->resource.file_extent &&
         !memcmp(m->pending_sound.sequence_record, seq + off, 12) && h(seq + off + 2) == base &&
         !w(seq + off + 4) && w(seq + off + 8) == (unsigned)local;
}
/*2367C0's four real SEQs: authored local variants and CORE64's
 * seven-sample descriptor keep their original random selection and lifetime. */
static int em0f_hold4f_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  /* EM71's own 1000 emits the same CORE7 at frame 29. The cue can
   * survive the escape debit and therefore retains its source epoch. */
  const int deck =
      m && m->b.model == model && !v->info.bank && v->requested_program == 7 &&
      gh_r603_attack_owner(&m->b) && m->b.work->room == 0x301 &&
      model->enemy_entry->request.entry_number == 2 && w(model->root.bytes + 0x564) == 0x271 &&
      (v->registered_finite_voice ||
       (model->root.bytes[0x2f6] == 7 && gh_r301_em71_pair_lender(model->enemy_entry, m->b.work)));
  if (!m || (!deck && !gh_em0f_hold4f_binding(&m->b)) || !v->source_owner || v->direct_request ||
      v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  const unsigned family =
      v->info.bank ? (model->enemy_entry->request.dependency_kind == 0x20f ? 0u : 1u) : 2u;
  const unsigned variants = family < 2 && base == 4 ? 1u : family == 2 && base == 100 ? 6u : 0u;
  if ((family < 2 ? (base != 4 && base != 6 && base != 12)
                  : (base != 7 && base != 100 && base != 141 && base != 174)) ||
      v->variants != variants || selected < base || selected > base + variants)
    return 0;
  static const struct {
    unsigned family, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0, 4, UINT64_C(0x431b4f8d5d16864b), {0x6850u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 5, UINT64_C(0xebdf16e4efcd37ab), {0x6d10u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 6, UINT64_C(0x14de870ef6093d2a), {0x76b0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {0, 12, UINT64_C(0x35631cc680a16ff6), {0xf7c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 4, UINT64_C(0xbec7c2fe8bd4071b), {0x6d50u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 5, UINT64_C(0x99c46d78cea3c39b), {0x7c50u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 6, UINT64_C(0x903e11e2e8930004), {0x88a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1, 12, UINT64_C(0x35631cc680a16ff6), {0xed10u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2, 7, UINT64_C(0xb35e4902b09f9b13), {0x40b70u, 0x4650u, 0x5fc080ffu, 0x0u}},
                  {2, 100, UINT64_C(0xc48bfe66196bcebb), {0x533b0u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {2, 101, UINT64_C(0x2e6f5eae3852c802), {0x86830u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {2, 102, UINT64_C(0xa28d69072c1c9eab), {0x82bc0u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {2, 103, UINT64_C(0x6d12af8077920c74), {0x841f0u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {2, 104, UINT64_C(0xda6e11d1b4f5687d), {0x54300u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {2, 105, UINT64_C(0xb4b16dd9f48ee17e), {0x878b0u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {2, 106, UINT64_C(0xf613662a6f2160cf), {0x88600u, 0x5622u, 0x5fc080ffu, 0x0u}},
                  {2, 141, UINT64_C(0x9145ef4a3542c459), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {2, 174, UINT64_C(0xf3ace97749d8b408), {0x9a790u, 0x36b0u, 0x5fc080ffu, 0x0u}}};
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].family == family && profiles[i].program == selected)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned k = 4; k < 48; k++)
    hash = (hash ^ v->descriptor[k]) * UINT64_C(0x100000001b3);
  if (w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) || hash != profiles[i].hash ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned phase = p[0x2f6], row = phase == 1   ? 0x100c
                                         : phase == 3 ? 0xff4
                                         : phase == 5 ? 0x1004
                                                      : 0xffc;
  if ((w(p + 0x2f4) & 65535u) != 0x4f00u || p[0x2f7] || (!deck && p[0x17c3]) ||
      (phase != 1 && phase != 3 && phase != 5 && phase != 7) || !m->bound || !m->complete ||
      !m->sequence_valid || m->start_frame_bits || m->flags || m->blend_frames != (phase >= 4 ? 3u : 0u) ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->motion.offset != w(r + row) ||
      m->sequence_offset != w(r + row + 4) || !o || v->request_key != &m->pending_sound ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->source_bank != (family < 2 ? 1 : 0) || o->bank != (family < 2 ? 1 : 0) ||
      o->source_program != (int16_t)base || o->program != (int16_t)base)
    return 0;
  const unsigned count = phase == 1 ? 1 : phase == 3 ? 19 : 3;
  if (m->sequence_offset > e->resource.file_extent || e->resource.file_extent - m->sequence_offset < 0x20)
    return 0;
  const uint8_t *seq = r + m->sequence_offset;
  const size_t offset = h(seq + 12) + (size_t)o->record_index * 12;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) ||
      actual.record_index != o->record_index || o->record_index >= count || h(seq + 14) != count ||
      m->sequence_offset > e->resource.file_extent ||
      offset > e->resource.file_extent - m->sequence_offset ||
      e->resource.file_extent - m->sequence_offset - offset < 12)
    return 0;
  const uint8_t *record = seq + offset;
  if (memcmp(record, m->pending_sound.sequence_record, 12) || h(record + 2) != base || w(record + 4) ||
      w(record + 8) != (family < 2 ? 1u : 0u))
    return 0;
  if (phase == 1)
    return !o->record_index && h(record) == 8 && base == 6;
  if (phase == 3) {
    static const uint8_t frames[] = {3,  6,  9,  12, 16, 18, 21, 24, 27, 30,
                                     33, 36, 38, 41, 46, 48, 51, 54, 58};
    return family == 2 && base == 100 && h(record) == frames[o->record_index];
  }
  static const uint8_t frames[2][3] = {{2, 4, 27}, {23, 6, 29}};
  static const uint8_t programs[2][3] = {{4, 141, 174}, {12, 141, 7}};
  return h(record) == frames[phase == 7][o->record_index] && base == programs[phase == 7][o->record_index];
}
/* PL00 11C988 borrows EM0F/26's four original paired SEQs. */
#include "se_voice_r700_em0f1a_hold.inc"
static int em0f_player0c_sequence_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                        const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!m || !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank)
    return 0;
  if(r700_em0f1a_sequence_voice(v,o,sample))return 1;
  const unsigned base = (uint16_t)v->requested_program, selected = (uint16_t)v->info.program;
  const unsigned bank = (base == 201 || base == 206) ? 3u : 0u;
  const unsigned actual = bank ? base - 200u : base, variants = base == 70 ? 1u : 0u;
  if ((base != 22 && base != 70 && base != 201 && base != 206) || v->info.bank != (int)bank ||
      v->variants != variants || selected < actual || selected > actual + variants)
    return 0;
  static const struct {
    unsigned bank, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {{0, 22, UINT64_C(0xf7df3397a63cc708), {0xbadf0, 0x4650, 0x5fc080ff, 0}},
                  {0, 70, UINT64_C(0xdc6414793993851d), {0x89480, 0x36b0, 0x5fc080ff, 0}},
                  {0, 71, UINT64_C(0x85f039da3bde9d51), {0x89af0, 0x36b0, 0x5fc080ff, 0}},
                  {3, 1, UINT64_C(0x007df477ce991800), {0x6790, 0x2b11, 0x5fcb80ff, 0}},
                  {3, 6, UINT64_C(0x33ff34beb8c41bce), {0xccf0, 0x2b11, 0x5fcb80ff, 0}}};
  unsigned i;
  for (i = 0; i < sizeof(profiles) / sizeof(*profiles); i++)
    if (profiles[i].bank == bank && profiles[i].program == selected)
      break;
  if (i == sizeof(profiles) / sizeof(*profiles))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned k = 4; k < 48; k++)
    hash = (hash ^ v->descriptor[k]) * UINT64_C(0x100000001b3);
  if (w(v->descriptor) != (selected << 16 | bank) || hash != profiles[i].hash ||
      (sample && memcmp(sample, profiles[i].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  /* Borrowed C1 owns the allocated resource span; the sequence proof
  * intentionally narrows that span to its original file extent. */
  if (!gh_r701_em26_pair_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags))
    return 0;
  const gh_enemy_entry *lender = m->b.borrowed_resource_entry;
  if (!lender || !lender->resource.file_extent_known || lender->resource.file_extent > m->b.resource_bytes)
    return 0;
  const size_t proof_bytes = lender->resource.file_extent;
  if (!model->work || (model->work->room != 0x101 && model->work->room != 0x301 && model->work->room != 0x700 && model->work->room != 0x701) || !m->bound ||
      !m->complete || !m->sequence_valid || !m->original_call.complete ||
      !m->original_call.release_previous || m->original_call.model != model ||
      m->original_call.work != m->b.work || m->original_call.resource != m->b.resource ||
      m->original_call.resource_bytes != m->b.resource_bytes ||
      m->original_call.motion_offset != m->motion.offset ||
      m->original_call.candidate_offset != m->sequence_offset ||
      m->original_call.start_frame_bits != m->start_frame_bits ||
      m->original_call.blend_frames != m->blend_frames || m->original_call.flags != m->flags ||
      !gh_r701_em26_pair_parameters(&m->b, m->motion.offset, m->sequence_offset, m->start_frame_bits,
                                    m->blend_frames, m->flags) ||
      !o || v->request_key != &m->pending_sound || o->model != model || o->resource != m->b.resource ||
      o->resource_bytes != proof_bytes || o->sequence_offset != m->sequence_offset || o->source_flags ||
      o->variations || o->source_bank || o->bank || o->source_program != (int16_t)base ||
      o->program != (int16_t)base)
    return 0;
  const unsigned phase = model->root.bytes[0x2f6];
  const unsigned count = phase == 3 ? 7 : phase == 5 ? 4 : phase == 7 ? 2 : 0;
  if (!count || o->record_index >= count || m->sequence_offset > proof_bytes ||
      proof_bytes - m->sequence_offset < 0x20)
    return 0;
  const uint8_t *seq = m->b.resource + m->sequence_offset;
  const size_t offset = h(seq + 12) + (size_t)o->record_index * 12;
  gh_sequence_sound_proof actual_proof;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual_proof) ||
      actual_proof.record_index != o->record_index || h(seq + 14) != count ||
      offset > proof_bytes - m->sequence_offset || proof_bytes - m->sequence_offset - offset < 12)
    return 0;
  const uint8_t *record = seq + offset;
  if (memcmp(record, m->pending_sound.sequence_record, 12) || h(record + 2) != base || w(record + 4) ||
      w(record + 8))
    return 0;
  static const uint8_t frames3[] = {6, 15, 6, 25, 39, 46, 52};
  static const uint8_t frames5[] = {2, 14, 21, 38}, programs5[] = {206, 70, 70, 70};
  static const uint8_t frames7[] = {3, 26}, programs7[] = {201, 22};
  return phase == 3   ? (base == 70 && h(record) == frames3[o->record_index])
         : phase == 5 ? (base == programs5[o->record_index] && h(record) == frames5[o->record_index])
                      : (base == programs7[o->record_index] && h(record) == frames7[o->record_index]);
}
/* The finite sound owns the immutable lender epoch independently of the
 * player's next C1. It never borrows the enemy-model-only finite route. */
static int em0f_player0c_sound_live(const struct voice *v, const uint8_t *data, size_t bytes)
{
  const gh_enemy_entry *e = v ? v->em0f_player0c_entry : NULL;
  const gh_actor_model *m = v ? v->model : NULL;
  void *registered = NULL;
  if (!e || !m || !v->source_owner || v->direct_request || v->part_index != -1 || !m->work ||
      (m->work->room != 0x101 && m->work->room != 0x301 && m->work->room != 0x700 && m->work->room != 0x701) || m->native_identity != m || !m->ready ||
      !m->parts_ready || m->enemy_entry || !m->root.bytes || m->root.bytes != v->em0f_player0c_root ||
      m->root.size < GH_TITLE_PLAYER_BYTES || m->root.original_vtable214 != 0x41d220 ||
      w(m->root.bytes + 0x214) != 0x41d220 || (w(m->root.bytes + 0x2fc) >> 16) != 0x100 ||
      !v->em0f_player0c_pools || !v->em0f_player0c_handle || e->b.pools != v->em0f_player0c_pools ||
      e->handle != v->em0f_player0c_handle ||
      gh_room_object_lookup(v->em0f_player0c_pools, v->em0f_player0c_handle, GH_ROOM_OBJECT_ENEMY, e,
                            &registered) ||
      registered != &e->object || !gh_r701_em26_pair_lender(e, m->work) || data != e->resource.bytes ||
      bytes != e->resource.file_extent || !e->resource.file_extent_known || bytes > e->resource.size ||
      !v->finite_source_known || !v->finite_source.owner ||
      gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, data, bytes))
    return 0;
  return 1;
}
#include "se_voice_r700_em0f_throw.inc"
#include "se_voice_r700_wave_body_reaction.inc"
#include "se_voice_r700_em0f_44.inc"
static int r701_em26_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                  const uint8_t *sample)
{
  if(em26_recoil03_voice(v,o,sample)||em26_32_recovery_voice(v,o,sample)||em26_32_voice(v,o,sample))return 1;
  if(r700_em0f_44_voice(v,o,sample))return 1;
  if(r700_wave_body_reaction_voice(v,o,sample))return 1;
  if(r700_em0f_throw_voice(v,o,sample))return 1;
  if(em0f_player0c_sequence_voice(v,o,sample))return 1;
  if (em0f_hold4f_voice(v, o, sample))
    return 1;
  if (r700_em0f_attack_voice(v, o, sample))
    return 1;
  const int r700_em0f = v && v->model && v->model->motion_owner &&
                        gh_r700_wave_walk_binding(&v->model->motion_owner->b) &&
                        v->model->enemy_entry->request.dependency_kind == 0x20f;
  if (!v || !v->model || !v->model->work ||
      (v->model->work->room != 0x701 &&
       !(v->model->motion_owner && gh_r700_em26_attack_resource(&v->model->motion_owner->b)) &&
       !r700_em0f) ||
      !v->model->enemy_entry || (v->model->enemy_entry->request.dependency_kind != 0x226 && !r700_em0f) ||
      !gh_enemy_stage7_is_cem00_entry(&v->model->enemy_entry->request, v->model->work->room) ||
      !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank != v->info.bank)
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
      /* FEC authors four COREAA footfalls before local4/5 and8E/B4.
       * Shared finite sequence PCM keeps its original duplicate/age. */
      {0,
       170,
       {0x21c0063u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x0100ff00u, 0x10000u, 0x30105u, 0x401u,
        0xffffu, 0},
       {0x89480u, 0x36b0u, 0x5fc080ffu, 0}},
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
  const int em0f_local = r700_em0f && bank && (selected == 4 || selected == 5);
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  if (em0f_local)
    for (unsigned k = 4; k < 48; k++)
      hash = (hash ^ v->descriptor[k]) * UINT64_C(0x100000001b3);
  static const uint32_t em0f_samples[2][4] = {{0x6850, 0x2b11, 0x5fcb80ff, 0},
                                              {0x6d10, 0x2b11, 0x5fcb80ff, 0}};
  if (i == sizeof(rows) / sizeof(rows[0]) ||
      w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
      (em0f_local ? hash!=(selected==4?UINT64_C(0x431b4f8d5d16864b):UINT64_C(0xebdf16e4efcd37ab))
                  : memcmp(v->descriptor + 4, rows[i].descriptor, 44)) ||
      (sample && memcmp(sample,em0f_local?em0f_samples[selected-4]:rows[i].sample,16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  /*23513C shares the same EM26 local4/5 bank. Its exact own
  *FEC/FF0 call also authors8E at53 and B4 at80. Keep its genuine
  *SEQ receipt rather than admitting a generic grab-state voice. */
  const int grab = e && m && (gh_r701_em26_resource(&m->b) || gh_r700_wave_walk_binding(&m->b)) &&
                   w(model->root.bytes + 0x2f4) == 0x14b00u &&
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
