/*22ACE0/22B358: own EM76 MD2's five original throw SEQs.
 *All PCM travels through the existing finite sequence-voice consumer.*/
#include "game_actor_motion_r700_throw.h"
static int r700_em0f_throw_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r700_em0f_throw_binding(&m->b) || e->request.dependency_kind != 0x20f ||
      !v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank != v->info.bank)
    return 0;
  const unsigned base = (uint16_t)v->requested_program, pick = (uint16_t)v->info.program;
  const unsigned local = v->info.bank > 0, variants = local && base == 4;
  if (v->variants != variants || pick < base || pick > base + variants)
    return 0;
  static const struct {
    unsigned local, pick;
    uint64_t hash;
    uint32_t pcm[4];
  } rows[] = {{1, 4, UINT64_C(0x431b4f8d5d16864b), {0x6850, 0x2b11, 0x5fcb80ff, 0}},
              {1, 5, UINT64_C(0xebdf16e4efcd37ab), {0x6d10, 0x2b11, 0x5fcb80ff, 0}},
              {0, 132, UINT64_C(0x6a25ddc44c6fedbf), {0xa49a0, 0x3e80, 0x5fc080ff, 0}},
              {0, 141, UINT64_C(0x9145ef4a3542c459), {0x95340, 0x3e80, 0x5fc080ff, 0}},
              {0, 170, UINT64_C(0xe0881026bb7b9ff7), {0x89480, 0x36b0, 0x5fc080ff, 0}}};
  unsigned k;
  for (k = 0; k < sizeof(rows) / sizeof(*rows); k++)
    if (rows[k].local == local && rows[k].pick == pick)
      break;
  if (k == sizeof(rows) / sizeof(*rows))
    return 0;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  if (w(v->descriptor) != (pick << 16 | (uint16_t)v->info.bank) || hash != rows[k].hash ||
      (sample && memcmp(sample, rows[k].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const unsigned action = h(p + 0x2f4);
  if ((action != 0x3400 && action != 0x3600) || p[0x17c3] > 1 || m->flags != 2u * p[0x17c3] ||
      m->start_frame_bits || m->blend_frames != 3 || !gh_actor_motion_matches_enemy_call(e, m, 2, 0, 0) ||
      (action == 0x3400 ? (p[0x2f6] > 2 || p[0x2f7] > 1) : (p[0x2f6] > 5 || p[0x2f7])) || !o ||
      v->request_key != &m->pending_sound || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->source_bank != (int)local || o->bank != (int)local ||
      o->source_program != (int)base || o->program != (int)base)
    return 0;
  static const unsigned pairs[] = {0xdc4, 0xdd0, 0xddc, 0xde4, 0xdec};
  unsigned row = 0;
  for (unsigned i = 0; i < 5; i++) {
    if ((action == 0x3400) != (i < 2))
      continue;
    const unsigned n = pairs[i];
    if (m->motion.offset == w(r + n) &&
        (m->sequence_offset == w(r + n + 4) || (n == 0xdc4 && m->sequence_offset == w(r + n + 8)))) {
      row = n;
      break;
    }
  }
  if (!row)
    return 0;
  gh_sequence_sound_proof actual;
  if (!gh_actor_motion_sequence_sound_proof(&m->pending_sound, &actual) ||
      actual.record_index != o->record_index)
    return 0;
  const uint8_t *seq = r + m->sequence_offset;
  const unsigned count = h(seq + 14), expected = row == 0xdc4 ? 3 : row == 0xde4 ? 4 : row == 0xdec ? 0 : 2;
  const size_t off = h(seq + 12) + (size_t)o->record_index * 12;
  return count == expected && o->record_index < count &&
         m->sequence_offset + off + 12 <= e->resource.file_extent &&
         !memcmp(m->pending_sound.sequence_record, seq + off, 12) && h(seq + off + 2) == base &&
         !w(seq + off + 4) && w(seq + off + 8) == local;
}
