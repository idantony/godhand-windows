/* Original21C2A4 three attacks, with both EM1E authored Heat SEQs. */
#include "game_actor_motion_r702_native.h"
static int r702_em24_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r702_em24_binding(&m->b) || model != m->b.model || !v->source_owner ||
      v->direct_request || v->part_index != -1)
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int core = base >= 0x80 || base == 0x1d;
  if (core ? (v->requested_bank || v->info.bank || v->variants || selected != base)
           : (v->requested_bank < 1 || v->requested_bank != v->info.bank ||
              (base == 4 ? (v->variants != 1 || selected < 4 || selected > 5)
                         : (v->variants || selected != base))))
    return 0;
  static const struct {
    uint8_t program;
    uint64_t hash;
    uint32_t pcm[4];
  } descriptors[] = {{29, UINT64_C(0x45fd818a6e522fe7), {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {4, UINT64_C(0xed401101fc7fd458), {0x2980u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {5, UINT64_C(0x6e80306633116438), {0x3190u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {6, UINT64_C(0xf9843ef0a0b814d1), {0x39f0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {130, UINT64_C(0xb170add9e500380c), {0xa3bc0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {131, UINT64_C(0xd8fd14e204d133ee), {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {141, UINT64_C(0x9145ef4a3542c459), {0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u}}};
  unsigned which = 0;
  for (; which < sizeof(descriptors) / sizeof(*descriptors); which++)
    if (descriptors[which].program == selected)
      break;
  const uint8_t *d = v->descriptor;
  uint64_t hash = UINT64_C(0xcbf29ce484222325);
  for (unsigned i = 4; i < 48; i++)
    hash = (hash ^ d[i]) * UINT64_C(0x100000001b3);
  if (which == sizeof(descriptors) / sizeof(*descriptors) ||
      w(d) != (selected << 16 | (uint16_t)v->info.bank) || hash != descriptors[which].hash ||
      (sample && memcmp(sample, descriptors[which].pcm, 16)))
    return 0;
  if (v->registered_finite_voice)
    return 1;
  const uint8_t *p = model->root.bytes, *r = e->resource.bytes;
  const int hold=h(p+0x2f4)==0x4d00;
  if (!o || ((h(p + 0x2f4) != 0x1500 && h(p + 0x2f4) != 0x4b00 && !hold) || p[0x2f6] != 1 || p[0x2f7] > 1) ||
      p[0x17c3] > 1 || h(p + 0x424) || v->request_key != &m->pending_sound ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->flags != (hold?0:2u*p[0x17c3]) ||
      m->blend_frames != (hold?0u:10u) || o->model != model || o->resource != r ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->bank != (core ? 0 : 1) || o->program != v->requested_program)
    return 0;
  const unsigned source = base == 17 ? 0xaa : base;
  const uint8_t *record = m->pending_sound.sequence_record;
  if (o->source_program != source || o->source_bank != ((base == 17 || core) ? 0 : 1) ||
      h(record + 2) != source || w(record + 4))
    return 0;
  static const struct {
    uint16_t row, frame;
    uint8_t index, program, hot;
    uint32_t tail;
  } records[] = {
      {0x518,5,0,0x8d,0,0},{0x518,2,1,4,0,1},{0x518,25,2,6,0,1},
      {0x518,29,3,0x1d,0,0},{0x518,61,4,0x8d,0,0},
      {0x50c, 6, 0, 6, 0, 1},         {0x50c, 20, 1, 0x8d, 0, 0},      {0x50c, 6, 0, 6, 1, 1},
      {0x50c, 20, 1, 0x8d, 1, 0},     {0x1610, 2, 0, 0x6, 0, 0x1u},    {0x1610, 19, 1, 0x4, 0, 0x1u},
      {0x1610, 39, 2, 0x4, 0, 0x1u},  {0x1610, 59, 3, 0x4, 0, 0x1u},   {0x1610, 6, 4, 0x8d, 0, 0x0u},
      {0x1610, 19, 5, 0x83, 0, 0x0u}, {0x1610, 40, 6, 0x83, 0, 0x0u},  {0x1610, 60, 7, 0x83, 0, 0x0u},
      {0x1610, 30, 8, 0x8d, 0, 0x0u}, {0x1610, 50, 9, 0x8d, 0, 0x0u},  {0x1610, 72, 16, 0x8d, 0, 0x0u},
      {0x1610, 2, 0, 0x6, 1, 0x1u},   {0x1610, 19, 1, 0x4, 1, 0x1u},   {0x1610, 39, 2, 0x4, 1, 0x1u},
      {0x1610, 59, 3, 0x4, 1, 0x1u},  {0x1610, 6, 4, 0x8d, 1, 0x0u},   {0x1610, 19, 5, 0x83, 1, 0x0u},
      {0x1610, 40, 6, 0x83, 1, 0x0u}, {0x1610, 60, 7, 0x83, 1, 0x0u},  {0x1610, 30, 8, 0x8d, 1, 0x0u},
      {0x1610, 50, 9, 0x8d, 1, 0x0u}, {0x1610, 72, 16, 0x8d, 1, 0x0u}, {0x18c4, 5, 0, 0x8d, 0, 0x0u},
      {0x18c4, 13, 1, 0x82, 0, 0x0u}, {0x18c4, 13, 2, 0x4, 0, 0x1u},   {0x18c4, 44, 3, 0x8d, 0, 0x0u},
      {0x18c4, 5, 0, 0x8d, 1, 0x0u},  {0x18c4, 13, 1, 0x82, 1, 0x0u},  {0x18c4, 13, 2, 0x4, 1, 0x1u},
      {0x18c4, 44, 3, 0x8d, 1, 0x0u}, {0x18d0, 3, 0, 0x4, 0, 0x1u},    {0x18d0, 7, 1, 0x82, 0, 0x0u},
      {0x18d0, 3, 0, 0x4, 1, 0x1u},   {0x18d0, 7, 1, 0x82, 1, 0x0u}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if (records[i].program == source && records[i].index == o->record_index &&
        records[i].frame == h(record) && records[i].tail == w(record + 8) &&
        m->motion.offset == w(r + records[i].row) &&
        m->sequence_offset == w(r + records[i].row + 4 + 4 * records[i].hot))
      return 1;
  return 0;
}
