#include "game_actor_motion_r300_wave245.h"
/* All16 literal SEQs of the original21CD78 MD2 attack family.
 * Logical245 owns EM45.SES; physical EM0B is not its voice bank. */
static int r300_245_melee_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  return v && v->registered_r300_245_melee && e && t && e->handle == v->r300_245_melee_handle &&
         gh_r300_245_resource(&t->b) && v->finite_source_known && v->finite_resource == e->resource.bytes &&
         v->finite_resource_bytes == e->resource.file_extent &&
         same_finite_source(&v->finite_source, &e->resource.source);
}
static int r300_245_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !v->source_owner || v->direct_request || v->part_index != -1)
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int local = v->requested_bank > 0;
  if (v->info.bank != v->requested_bank ||
      (local && base == 4 ? (v->variants != 1 || selected < 4 || selected > 5)
                          : (v->variants || selected != base)))
    return 0;
  if (local) {
    int32_t actual = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x245, &actual) || actual != v->info.bank)
      return 0;
  } else if (v->requested_bank)
    return 0;
  static const struct {
    unsigned local, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {
      {1u, 4u, UINT64_C(0x2a8638b1ee3d9f9d), {0xa2c0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 5u, UINT64_C(0x044efc03ff4ffec5), {0xad00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 6u, UINT64_C(0x23e141c01d0dd356), {0xb990u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 17u, UINT64_C(0xb0c409c87ebde024), {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {1u, 44u, UINT64_C(0x5f79867b577dc6e0), {0x1e260u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0u, 132u, UINT64_C(0x6a25ddc44c6fedbf), {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 133u, UINT64_C(0x124af32ff85d6b41), {0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 135u, UINT64_C(0x0c35c7af4193d21a), {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 245u, UINT64_C(0x94f487d5f0070f5f), {0x20540u, 0x4e20u, 0x5fc080ffu, 0x0u}},
  };
  unsigned ix = 0;
  for (; ix < sizeof(profiles) / sizeof(*profiles); ix++)
    if (profiles[ix].local == (unsigned)local && profiles[ix].program == selected)
      break;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(0x100000001b3);
  if (ix == sizeof(profiles) / sizeof(*profiles) || hash != profiles[ix].hash ||
      w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
      (sample && memcmp(sample, profiles[ix].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return r300_245_melee_voice_live(v);
  if (!o || !gh_r300_245_attack_bound(t) || w(m->root.bytes + 0x2f4) != 0x11500u ||
      v->request_key != &t->pending_sound || o->model != m || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != t->sequence_offset ||
      o->source_flags || o->variations)
    return 0;
  const uint8_t *r = e->resource.bytes, *seq = r + t->sequence_offset;
  const unsigned off = h(seq + 12), count = h(seq + 14);
  if (off < 0x20 || t->sequence_offset > e->resource.file_extent ||
      off > e->resource.file_extent - t->sequence_offset ||
      count > (e->resource.file_extent - t->sequence_offset - off) / 12 || o->record_index >= count)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t delta, count;
    uint64_t hash;
  } tracks[] = {
      {0x93cu, 4u, 4u, UINT64_C(0x95cc6471b9f2a93c)}, {0x93cu, 8u, 4u, UINT64_C(0x026eb6e290e011dd)},
      {0x8d8u, 4u, 7u, UINT64_C(0xc108480d6073df49)}, {0x8d8u, 8u, 7u, UINT64_C(0xd786c24a7ec5a3ac)},
      {0x918u, 4u, 5u, UINT64_C(0x3cbb166bb3e02003)}, {0x918u, 8u, 5u, UINT64_C(0x1f1a2da89e1861da)},
      {0x8ccu, 4u, 5u, UINT64_C(0xe7cc31ecf6bfa0d5)}, {0x8ccu, 8u, 5u, UINT64_C(0x3ef55b094cbaa1d7)},
      {0x924u, 4u, 6u, UINT64_C(0x25c6f8416ef8f256)}, {0x924u, 8u, 6u, UINT64_C(0x1143651702d515ff)},
      {0x930u, 4u, 6u, UINT64_C(0xcf6f67cc9c957cff)}, {0x930u, 8u, 6u, UINT64_C(0x672d81e7c7f5e37f)},
      {0x8f0u, 4u, 2u, UINT64_C(0xdbe053033a152209)}, {0x8f0u, 8u, 2u, UINT64_C(0xdd942d79df6d2ac8)},
      {0x8e4u, 4u, 7u, UINT64_C(0xd00a0b8d41131466)}, {0x8e4u, 8u, 7u, UINT64_C(0xb34544942b276f82)},
  };
  unsigned track = 0;
  for (; track < sizeof(tracks) / sizeof(*tracks); track++)
    if (t->motion.offset == w(r + tracks[track].row) &&
        t->sequence_offset == w(r + tracks[track].row + tracks[track].delta))
      break;
  if (track == sizeof(tracks) / sizeof(*tracks) || count != tracks[track].count)
    return 0;
  hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 0; j < count * 12u; j++)
    hash = (hash ^ seq[off + j]) * UINT64_C(0x100000001b3);
  if (hash != tracks[track].hash)
    return 0;
  const uint8_t *record = seq + off + 12u * o->record_index;
  const unsigned source = h(record + 2), source_bank = record[8];
  if (o->source_program != source || o->source_bank != source_bank || o->bank != (local ? 1 : 0) ||
      o->program != (int)base ||
      (source == 0xaa ? (!local || base != 17 || source_bank)
                      : (source != base || source_bank != (unsigned)local)))
    return 0;
  const uint32_t literal[3] = {w(record), w(record + 4), w(record + 8)};
  gh_sequence_sound_proof actual;
  return gh_actor_motion_sequence_sound_proof(&t->pending_sound, &actual) && actual.model == m &&
         actual.resource == o->resource && actual.resource_bytes == o->resource_bytes &&
         actual.sequence_offset == o->sequence_offset && actual.record_index == o->record_index &&
         literal_pending_sound_row(t, count, o->record_index, literal);
}
