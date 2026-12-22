/* 437150's real20D group shares21CD78, with EM1E's own MD4 SEQs. */
#include "game_actor_motion_r702_native.h"
static int r702_md2_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || !gh_r702_md2_binding(&m->b) || model != m->b.model || !v->source_owner ||
      v->direct_request || v->part_index != -1)
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int core = base == 0xf5;
  if (core ? (v->requested_bank || v->info.bank || v->variants || selected != base)
           : (v->requested_bank < 1 || v->requested_bank != v->info.bank ||
              (base == 4 ? (v->variants != 1 || selected < 4 || selected > 5)
                         : (v->variants || selected != base))))
    return 0;
  static const struct {
    uint8_t program;
    uint64_t hash;
    uint32_t pcm[4];
  } descriptors[] = {{4, UINT64_C(0x2A8638B1EE3D9F9D), {0x9ef0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {5, UINT64_C(0x44EFC03FF4FFEC5), {0xa690u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {6, UINT64_C(0x23E141C01D0DD356), {0xb620u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {17, UINT64_C(0x16E54E9FC01549AD), {0x5be0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
                     {44, UINT64_C(0x956EB00086817521), {0x1d2e0u, 0x3e80u, 0x5fcb80ffu, 0x0u}},
                     {245, UINT64_C(0x94F487D5F0070F5F), {0x20540u, 0x4e20u, 0x5fc080ffu, 0x0u}}};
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
  const int rear = h(p + 0x2f4) == 0xa00 && p[0x2f6] == 1 && p[0x2f7] <= 1;
  /*232F90 issues the same own8F0 SEQ as the21CD78 attack. */
  const int wide=w(p+0x2f4)==0x14500u;
  if (!o || (!rear && !wide && w(p + 0x2f4) != 0x11500u) || p[0x17c3] > 1 || h(p + 0x424) ||
      v->request_key != &m->pending_sound ||
      !gh_actor_motion_matches_enemy_call(e, m, rear ? 0x42 : 2, 1, 0) ||
      m->flags != ((rear ? 0x40u : 0u) | 2u * p[0x17c3]) || m->blend_frames != (rear ? 3u : 10u) ||
      o->model != model || o->resource != r || o->resource_bytes != e->resource.file_extent ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->bank != (core ? 0 : 1) || o->program != v->requested_program)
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
      {0x86c, 31, 1, 0xaa, 0, 0},    {0x86c, 37, 2, 0xaa, 0, 0x8000u}, {0x93c, 15, 0, 0x4, 0, 0x1u},
      {0x93c, 29, 2, 0xaa, 0, 0x0u}, {0x93c, 36, 3, 0xaa, 0, 0x0u},    {0x93c, 15, 0, 0x4, 1, 0x1u},
      {0x93c, 28, 2, 0xaa, 1, 0x0u}, {0x93c, 36, 3, 0xaa, 1, 0x0u},    {0x8d8, 30, 0, 0x4, 0, 0x1u},
      {0x8d8, 36, 1, 0x2c, 0, 0x1u}, {0x8d8, 42, 2, 0xf5, 0, 0x0u},    {0x8d8, 7, 3, 0xaa, 0, 0x0u},
      {0x8d8, 17, 4, 0xaa, 0, 0x0u}, {0x8d8, 40, 5, 0xaa, 0, 0x0u},    {0x8d8, 87, 6, 0xaa, 0, 0x0u},
      {0x8d8, 30, 0, 0x4, 1, 0x1u},  {0x8d8, 34, 1, 0x2c, 1, 0x8001u}, {0x8d8, 42, 2, 0xf5, 1, 0x0u},
      {0x8d8, 6, 3, 0xaa, 1, 0x0u},  {0x8d8, 18, 4, 0xaa, 1, 0x0u},    {0x8d8, 40, 5, 0xaa, 1, 0x0u},
      {0x8d8, 86, 6, 0xaa, 1, 0x0u}, {0x918, 9, 0, 0x4, 0, 0x1u},      {0x918, 20, 2, 0xaa, 0, 0x0u},
      {0x918, 33, 3, 0xaa, 0, 0x0u}, {0x918, 40, 4, 0xaa, 0, 0x0u},    {0x918, 9, 0, 0x4, 1, 0x1u},
      {0x918, 19, 2, 0xaa, 1, 0x0u}, {0x918, 31, 3, 0xaa, 1, 0x0u},    {0x918, 40, 4, 0xaa, 1, 0x0u},
      {0x8cc, 15, 0, 0x2c, 0, 0x1u}, {0x8cc, 15, 1, 0x4, 0, 0x1u},     {0x8cc, 16, 2, 0xaa, 0, 0x0u},
      {0x8cc, 39, 3, 0xaa, 0, 0x0u}, {0x8cc, 53, 4, 0xaa, 0, 0x0u},    {0x8cc, 13, 0, 0x2c, 1, 0x1u},
      {0x8cc, 15, 1, 0x4, 1, 0x1u},  {0x8cc, 16, 2, 0xaa, 1, 0x0u},    {0x8cc, 39, 3, 0xaa, 1, 0x0u},
      {0x8cc, 53, 4, 0xaa, 1, 0x0u}, {0x924, 14, 1, 0x4, 0, 0x1u},     {0x924, 15, 2, 0xaa, 0, 0x0u},
      {0x924, 24, 3, 0xaa, 0, 0x0u}, {0x924, 38, 4, 0xaa, 0, 0x0u},    {0x924, 51, 5, 0xaa, 0, 0x0u},
      {0x924, 14, 1, 0x4, 1, 0x1u},  {0x924, 14, 2, 0xaa, 1, 0x0u},    {0x924, 23, 3, 0xaa, 1, 0x0u},
      {0x924, 38, 4, 0xaa, 1, 0x0u}, {0x924, 52, 5, 0xaa, 1, 0x0u},    {0x930, 25, 0, 0x4, 0, 0x1u},
      {0x930, 10, 2, 0xaa, 0, 0x0u}, {0x930, 23, 3, 0xaa, 0, 0x0u},    {0x930, 45, 4, 0xaa, 0, 0x0u},
      {0x930, 73, 5, 0xaa, 0, 0x0u}, {0x930, 25, 0, 0x4, 1, 0x1u},     {0x930, 10, 2, 0xaa, 1, 0x0u},
      {0x930, 23, 3, 0xaa, 1, 0x0u}, {0x930, 45, 4, 0xaa, 1, 0x8000u}, {0x930, 73, 5, 0xaa, 1, 0x0u},
      {0x8f0, 5, 0, 0x6, 0, 0x1u},   {0x8f0, 19, 1, 0x2c, 0, 0x1u},    {0x8f0, 5, 0, 0x6, 1, 0x1u},
      {0x8f0, 18, 1, 0x2c, 1, 0x1u}, {0x8e4, 13, 0, 0x2c, 0, 0x1u},    {0x8e4, 9, 1, 0x6, 0, 0x1u},
      {0x8e4, 28, 2, 0x2c, 0, 0x1u}, {0x8e4, 13, 3, 0xaa, 0, 0x0u},    {0x8e4, 29, 4, 0xaa, 0, 0x0u},
      {0x8e4, 51, 5, 0xaa, 0, 0x0u}, {0x8e4, 63, 6, 0xaa, 0, 0x0u},    {0x8e4, 11, 0, 0x2c, 1, 0x1u},
      {0x8e4, 9, 1, 0x6, 1, 0x1u},   {0x8e4, 28, 2, 0x2c, 1, 0x1u},    {0x8e4, 13, 3, 0xaa, 1, 0x0u},
      {0x8e4, 28, 4, 0xaa, 1, 0x0u}, {0x8e4, 49, 5, 0xaa, 1, 0x0u},    {0x8e4, 62, 6, 0xaa, 1, 0x0u}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if ((!wide || records[i].row==0x8f0) && records[i].program == source && records[i].index == o->record_index &&
        records[i].frame == h(record) && records[i].tail == w(record + 8) &&
        m->motion.offset == w(r + records[i].row) &&
        m->sequence_offset == w(r + records[i].row + 4 + 4 * records[i].hot))
      return 1;
  return 0;
}
