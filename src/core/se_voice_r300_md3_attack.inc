#include "game_actor_motion_r300_md3_attack.h"
/* Original21BA1C four pairs, eight normal/Heat SEQs.
 * Local4 owns EM1E.SES; CORE AA retains the original terrain mapping. */
static int r300_md3_attack_voice_live(const struct voice *v)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  return v && v->registered_r300_md3_attack && e && t && e->handle == v->r300_md3_attack_handle &&
         gh_r300_md3_attack_resource(&t->b) && v->finite_source_known &&
         v->finite_resource == e->resource.bytes && v->finite_resource_bytes == e->resource.file_extent &&
         same_finite_source(&v->finite_source, &e->resource.source);
}
static int r300_md3_attack_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *m = v ? v->model : NULL;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  const gh_actor_motion *t = m ? m->motion_owner : NULL;
  if (!e || !t || !v->source_owner || v->direct_request || v->part_index != -1)
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int local = v->requested_bank > 0;
  const int terrain = !v->requested_bank &&
                      core_walk_sample_family(v->requested_program, v->info.program, v->descriptor, sample);
  if (v->info.bank != v->requested_bank ||
      (!terrain && (local && base == 4 ? (v->variants != 1 || selected < 4 || selected > 5)
                                       : (v->variants || selected != base))))
    return 0;
  if (local) {
    int32_t actual = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, w(m->root.bytes + 0x564), &actual) ||
        actual != v->info.bank)
      return 0;
  } else if (v->requested_bank)
    return 0;
 static const struct {unsigned local,program;uint64_t hash;uint32_t pcm[4];} profiles[]={
  {1u,6u,UINT64_C(0x83464212400a159f),{0x5640u,0x2b11u,0x5fcb80ffu,0x0u}},
      {1u, 4u, UINT64_C(0xed401101fc7fd458), {0x39f0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {1u, 5u, UINT64_C(0x6e80306633116438), {0x4960u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
      {0u, 130u, UINT64_C(0xb170add9e500380c), {0xa3bc0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 131u, UINT64_C(0xd8fd14e204d133ee), {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
      {0u, 135u, UINT64_C(0x0c35c7af4193d21a), {0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
  };
  unsigned ix = 0;
  for (; ix < sizeof(profiles) / sizeof(*profiles); ix++)
    if (profiles[ix].local == (unsigned)local && profiles[ix].program == selected)
      break;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(0x100000001b3);
  if (!terrain && (ix == sizeof(profiles) / sizeof(*profiles) || hash != profiles[ix].hash ||
                   w(v->descriptor) != (selected << 16 | (uint16_t)v->info.bank) ||
                   (sample && memcmp(sample, profiles[ix].pcm, 16))))
    return 0;
  if (v->registered_finite_voice)
    return r300_md3_attack_voice_live(v);
  if(!o||(!gh_r300_md3_attack_bound(t)&&!gh_r300_md3_combo_bound(t))||
    (w(m->root.bytes+0x2f4)!=0x11500u&&w(m->root.bytes+0x2f4)!=0x11600u)||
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
 static const struct {uint16_t row;uint8_t delta,count;uint64_t hash;} tracks[]={
  {0x11d0u,4u,10u,UINT64_C(0xdd385d62fc076431)},
  {0x11d0u,8u,10u,UINT64_C(0xdd385d62fc076431)},
      {0x1134u, 4u, 4u, UINT64_C(0xe79cd3347bb4fc7a)}, {0x1134u, 8u, 4u, UINT64_C(0xe79cd3347bb4fc7a)},
      {0x114cu, 4u, 6u, UINT64_C(0x10198d9013be1362)}, {0x114cu, 8u, 6u, UINT64_C(0x10198d9013be1362)},
      {0x1158u, 4u, 3u, UINT64_C(0x9578104183fbf44f)}, {0x1158u, 8u, 3u, UINT64_C(0x9578104183fbf44f)},
      {0x1164u, 4u, 4u, UINT64_C(0x0d01c675de0602c6)}, {0x1164u, 8u, 4u, UINT64_C(0x0d01c675de0602c6)},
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
      (source == 0xaa ? (!terrain || local || source_bank)
                      : (terrain || source != base || source_bank != (unsigned)local)))
    return 0;
  const uint32_t literal[3] = {w(record), w(record + 4), w(record + 8)};
  gh_sequence_sound_proof actual;
  return gh_actor_motion_sequence_sound_proof(&t->pending_sound, &actual) && actual.model == m &&
         actual.resource == o->resource && actual.resource_bytes == o->resource_bytes &&
         actual.sequence_offset == o->sequence_offset && actual.record_index == o->record_index &&
         literal_pending_sound_row(t, count, o->record_index, literal);
}
