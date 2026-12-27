#include "game_actor_motion_r302_reinforcement_attack.h"
#include "game_actor_motion_r302_shield48.h"
#include "game_actor_motion_r302_recovery.h"
#include "game_enemy_move.h"
/* The authored DF1 MD1/MD2 models retain EM2B/EM1E logical banks.
 * Four slow/approach tracks plus every original15 normal/Heat pair. */
static int r302_reinforcement_move_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                         const uint8_t *sample)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (!e || !m || !v->source_owner || v->part_index != -1 ||
      !gh_r302_reinforcement_resource(&m->b) || v->info.bank != v->requested_bank)
    return 0;
  const unsigned stamp = e->request.entry_number, requested = (uint16_t)v->requested_program,
                 selected = (uint16_t)v->info.program;
  const int local = v->requested_bank > 0;
  const int terrain = !v->requested_bank && v->variants == 1 &&
                      core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
  if (local) {
    int32_t bank = -1;
    const int recovery = requested==10 || requested==11 || requested==16;
    const unsigned variants = recovery || (stamp == 2 && (requested == 6 || requested == 0x25)) ? 0u : 1u;
    if ((!recovery && requested != 4 && (stamp != 1 || requested != 6) &&
         (stamp != 2 || (requested != 6 && requested != 0x25))) ||
        v->variants != variants || selected < requested || selected > requested + variants ||
        gh_enemy_se_resolve_002cb418(e->b.banks, stamp == 1 ? 0x22b : 0x22f, &bank) || bank != v->info.bank)
      return 0;
  } else if (v->requested_bank ||
             (!terrain && (requested == 0xeb ? (v->variants != 1 || selected < 0xeb || selected > 0xec)
                                             : (v->variants || selected != requested))))
    return 0;
  static const struct {
    unsigned stamp, program;
    uint64_t hash;
    uint32_t pcm[4];
  } profiles[] = {
      {1u, 0xau, UINT64_C(0xde9bc749f0722d24), {0x15420u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 0xbu, UINT64_C(0x7e16d55cf71a8d17), {0x16f40u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 0x10u, UINT64_C(0x884a61642439e8c1), {0x18d30u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {2u, 0xau, UINT64_C(0x06107586e27bfc0d), {0xa190u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {2u, 0xbu, UINT64_C(0xde9bc749f0722d24), {0xc7b0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {2u, 0x10u, UINT64_C(0xd652f18452f2c48c), {0x14280u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0u, 0x8du, UINT64_C(0x9145ef4a3542c459), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 0x29u, UINT64_C(0x65176afab8f87389), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {1u, 0x4u, UINT64_C(0xed401101fc7fd458), {0x95f0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 0x5u, UINT64_C(0x6e80306633116438), {0xa050u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 0x6u, UINT64_C(0xddd0df905c1362b2), {0xa8a0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 0x7u, UINT64_C(0x5051a652b45dde92), {0xb770u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {2u, 0x4u, UINT64_C(0xed401101fc7fd458), {0x39f0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {2u, 0x5u, UINT64_C(0x6e80306633116438), {0x4960u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {2u, 0x6u, UINT64_C(0x83464212400a159f), {0x5640u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {2u, 0x25u, UINT64_C(0xf083a899c0a8c40b), {0x17c30u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
      {0u, 0xebu, UINT64_C(0x21302483456e69fe), {0xc9390u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 0xecu, UINT64_C(0x1c19783755dc7e3e), {0xca890u, 0x4650u, 0x5fc080ffu, 0x0u}},
      {0u, 0x82u, UINT64_C(0xb170add9e500380c), {0xa3bc0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 0x83u, UINT64_C(0xd8fd14e204d133ee), {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 0x85u, UINT64_C(0x124af32ff85d6b41), {0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 0x87u, UINT64_C(0x0c35c7af4193d21a), {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
  };
  unsigned ix = 0;
  while (ix < sizeof(profiles) / sizeof(*profiles) &&
         (profiles[ix].stamp != (local ? stamp : 0) || profiles[ix].program != selected))
    ++ix;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ v->descriptor[i]) * UINT64_C(0x100000001b3);
  if (!terrain && (ix == sizeof(profiles) / sizeof(*profiles) || hash != profiles[ix].hash ||
                   w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
                   (sample && memcmp(sample, profiles[ix].pcm, 16))))
    return 0;
  /* Issued finite samples retain the same actual resource generation;
  * no mutable old action/HP/C1 is required for their natural tail. */
  if (v->registered_finite_voice) {
    gh_object_source_witness now;
    return v->finite_source_known && v->finite_resource == e->resource.bytes &&
           v->finite_resource_bytes == 3859904u &&
           finite_resource_source(model, v->finite_resource, 3859904u, &now) &&
           same_finite_source(&now, &v->finite_source);
  }
  /* The real23C5F4/23D3E4 callback is synchronously published by
   *the Move. A finite tail only needs the already captured epoch above. */
  if (v->direct_request)
    return local && (requested == 10 || requested == 11) && !o && v->request_key &&
           gh_enemy_r302_recovery_sound_request(model, (const gh_motion_sound_request *)v->request_key);
  const unsigned row = gh_r302_recovery_row(m)                 ? gh_r302_recovery_row(m)
                       : gh_r302_shield48_row(m)               ? gh_r302_shield48_row(m)
                       : gh_r302_reinforcement_attack_row(m)   ? gh_r302_reinforcement_attack_row(m)
                       : gh_r302_reinforcement_creep_row(m)    ? gh_r302_reinforcement_creep_row(m)
                       : gh_r302_reinforcement_approach_row(m) ? gh_r302_reinforcement_approach_row(m)
                                                               : gh_r302_reinforcement_step_row(m);
  if (!row || !o || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != 3859904u || o->sequence_offset != m->sequence_offset ||
      v->request_key != &m->pending_sound || o->source_flags || o->variations ||
      o->program != (int)requested || o->bank != (local ? 1 : 0))
    return 0;
  const uint8_t *r = e->resource.bytes;
  const size_t se = m->sequence_offset, n = e->resource.file_extent;
  if (se > n || n - se < 0x20 || memcmp(r + se, "SEQ", 3))
    return 0;
  const unsigned off = h(r + se + 12), count = h(r + se + 14);
  if (off < 0x20 || off > n - se || count > (n - se - off) / 12 || o->record_index >= count)
    return 0;
  static const struct {
    uint16_t row;
    uint8_t delta, count;
    uint64_t hash;
  } tracks[] = {
      {0x3c4u, 4u, 1u, UINT64_C(0xa880c1ef5b55c28c)},  {0x3ccu, 4u, 1u, UINT64_C(0xee0bf922b1ed896e)},
      {0x3d4u, 4u, 2u, UINT64_C(0x93e848844265dced)},  {0x3dcu, 4u, 3u, UINT64_C(0x1f818d4bff9af53c)},
      {0x3e4u, 4u, 1u, UINT64_C(0x8a45c1c92dd95283)},  {0x3ecu, 4u, 3u, UINT64_C(0x7111c6d5776341fa)},
      {0x13e8u, 4u, 3u, UINT64_C(0x96243d497841bdb4)}, {0x13f0u, 4u, 1u, UINT64_C(0x338d067d23ebd28d)},
      {0x1170u, 4u, 7u, UINT64_C(0x4ad32414139e3f30)}, {0x1170u, 8u, 7u, UINT64_C(0x4ad32414139e3f30)},
      {0x1188u, 4u, 4u, UINT64_C(0xc5324922bf0f208e)}, {0x1188u, 8u, 4u, UINT64_C(0xc5324922bf0f208e)},
      {0xccu, 4u, 4u, UINT64_C(0xa6494a5b6725395b)},   {0xd4u, 4u, 4u, UINT64_C(0x3d7222f499c3024f)},
      {0x10e4u, 4u, 3u, UINT64_C(0xc8860ccb48da8851)}, {0x10ecu, 4u, 3u, UINT64_C(0x33dff201a9e5d26e)},
      {0xb0u, 4u, 4u, UINT64_C(0x645611b53de697a8)},   {0xc0u, 4u, 4u, UINT64_C(0x6384e6ed3fdfa9b5)},
      {0x10b0u, 4u, 4u, UINT64_C(0xf6e66aff25100522)}, {0x10c0u, 4u, 4u, UINT64_C(0xf4bf4694ff8aa124)},
      {0x12cu, 4u, 3u, UINT64_C(0xd19de2cd40e95d68)},  {0x12cu, 8u, 3u, UINT64_C(0x265b62cfb4e8b2e8)},
      {0x144u, 4u, 5u, UINT64_C(0x17e2ff8561a8ee71)},  {0x144u, 8u, 5u, UINT64_C(0x17e2ff8561a8ee71)},
      {0x150u, 4u, 2u, UINT64_C(0x8e0ef76937db100c)},  {0x150u, 8u, 2u, UINT64_C(0x9b71e0d15c9cf28c)},
      {0x18cu, 4u, 4u, UINT64_C(0x96219ca6aeaf7428)},  {0x18cu, 8u, 4u, UINT64_C(0x96219ca6aeaf7428)},
      {0x19cu, 4u, 5u, UINT64_C(0x45453aeaf0cedf5c)},  {0x19cu, 8u, 5u, UINT64_C(0x45453aeaf0cedf5c)},
      {0x1acu, 4u, 4u, UINT64_C(0x7b7c0928a95bf12f)},  {0x1acu, 8u, 4u, UINT64_C(0x8b9a0ef442a00daf)},
      {0x1134u, 4u, 4u, UINT64_C(0xe79cd3347bb4fc7a)}, {0x1134u, 8u, 4u, UINT64_C(0xe79cd3347bb4fc7a)},
      {0x114cu, 4u, 6u, UINT64_C(0x10198d9013be1362)}, {0x114cu, 8u, 6u, UINT64_C(0x10198d9013be1362)},
      {0x1158u, 4u, 3u, UINT64_C(0x9578104183fbf44f)}, {0x1158u, 8u, 3u, UINT64_C(0x9578104183fbf44f)},
      {0x1164u, 4u, 4u, UINT64_C(0x0d01c675de0602c6)}, {0x1164u, 8u, 4u, UINT64_C(0x0d01c675de0602c6)},
  };
  unsigned ti = 0;
  for (; ti < sizeof(tracks) / sizeof(*tracks); ti++)
    if (row == tracks[ti].row && m->motion.offset == w(r + row) && se == w(r + row + tracks[ti].delta))
      break;
  if (ti == sizeof(tracks) / sizeof(*tracks) || count != tracks[ti].count)
    return 0;
  hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 0; i < count * 12; i++)
    hash = (hash ^ r[se + off + i]) * UINT64_C(0x100000001b3);
  if (hash != tracks[ti].hash)
    return 0;
  const uint8_t *record = r + se + off + o->record_index * 12;
  const unsigned original = h(record + 2), bank = record[8];
  if (o->source_program != original || o->source_bank != bank ||
      (original == 0xaa ? (!terrain || local || bank)
                        : (terrain || original != requested || bank != (unsigned)local)))
    return 0;
  const uint32_t literal[3] = {w(record), w(record + 4), w(record + 8)};
  return literal_pending_sound_row_at(m, off, count, o->record_index, literal);
}
