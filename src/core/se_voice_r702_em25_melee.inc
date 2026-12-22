/* 437150's real20D group shares21CD78, with EM1E's own MD4 SEQs. */
#include "game_actor_motion_r702_em25.h"
/*Same EM25/24D SES and authored action rows in stage7's EM1D MD1.
 *The resource/model remains distinct from R702 EM1E and keeps its epoch. */
static int r701_em25_melee_binding(const gh_actor_model *model, const gh_actor_motion *m)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || !model->work || model->work->room != 0x701 || e->b.work != model->work ||
      e->request.object_kind != 0x21d || e->request.dependency_kind != 0x225 ||
      e->request.dependency_flags > 1 || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      e->initialize.model.occurrence != 1 || model->part_count != 30 ||
      model->root.bytes != e->object.view.bytes || m != model->motion_owner || m->b.model != model ||
      !e->resource.file_extent_known || e->resource.file_extent != 5155392u ||
      e->resource.file_extent > e->resource.size || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = model->root.bytes;
  return w(p + 0x564) == (e->request.dependency_flags ? 0x24du : 0x225u) &&
         h(p + 0x640) == e->request.entry_number && p[0x1650] == e->request.appearance &&
         p[0x1651] == e->request.entry_number && w(p + 0x1648) == e->request.dependency_kind &&
         w(p + 0x164c) == e->request.dependency_flags;
}
static int r702_em25_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!m || !e || (!gh_r702_em25_binding(&m->b)&&!r701_em25_melee_binding(model,m)) ||
      model != m->b.model || !v->source_owner ||
      v->direct_request || v->part_index != -1)
    return 0;
  const unsigned base = (unsigned)v->requested_program, selected = (unsigned)v->info.program;
  const int core = base >= 0x80 || base == 0x24;
  const unsigned family = w(model->root.bytes + 0x564) == 0x24d;
  if (core ? (v->requested_bank || v->info.bank || v->variants || selected != base)
           : (v->requested_bank < 1 || v->requested_bank != v->info.bank ||
              (base == 4 ? (v->variants != 1 || selected < 4 || selected > 5)
                         : (v->variants || selected != base))))
    return 0;
  static const struct {
    uint8_t family, program;
    uint64_t hash;
    uint32_t pcm[4];
  } descriptors[] = {
 {0,0x24,UINT64_C(0xa1e797f8d64c6519),{0x9e9a0u,0x3e80u,0x5fc080ffu,0}},
 {1,0x24,UINT64_C(0xa1e797f8d64c6519),{0x9e9a0u,0x3e80u,0x5fc080ffu,0}},
 {0,0x8e,UINT64_C(0x7cec6230372c7280),{0x57420u,0x3e80u,0x5fc080ffu,0x0u}},
 {1,0x8e,UINT64_C(0x7cec6230372c7280),{0x57420u,0x3e80u,0x5fc080ffu,0x0u}},{0, 4, UINT64_C(0x6721afa6ac569588), {0xf0d0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {0, 5, UINT64_C(0xc09ad9d2543ad848), {0xf810u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {0, 6, UINT64_C(0x83464212400a159f), {0x2640u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {0, 131, UINT64_C(0xd8fd14e204d133ee), {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {0, 132, UINT64_C(0x6a25ddc44c6fedbf), {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {1, 4, UINT64_C(0x6721afa6ac569588), {0x2510u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {1, 5, UINT64_C(0x6e80306633116438), {0x30d0u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {1, 6, UINT64_C(0x1146cb173bb9012f), {0x3910u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                     {1, 131, UINT64_C(0xd8fd14e204d133ee), {0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                     {1, 132, UINT64_C(0x6a25ddc44c6fedbf), {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}}};
  unsigned which = 0;
  for (; which < sizeof(descriptors) / sizeof(*descriptors); which++)
    if (descriptors[which].program == selected && descriptors[which].family == family)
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
  const int far59=h(p+0x2f4)==0x5900&&(p[0x2f6]==1||p[0x2f6]==3)&&!p[0x2f7];
  if (!o || (!far59&&((h(p+0x2f4)!=0x1500&&(h(p+0x2f4)!=0x4b00||p[0x2f7]!=1))||p[0x2f6]!=1||p[0x2f7]>1)) || p[0x17c3] > 1 || h(p + 0x424) ||
      v->request_key != &m->pending_sound || !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) ||
      m->flags != (far59 ? 0 : 2u * p[0x17c3]) || m->blend_frames != (far59 ? 0u : 10u) || o->model != model || o->resource != r ||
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
 {0x14a0,7,1,6,0,1},{0x14a0,35,2,0x83,0,0},{0x14a0,35,5,4,0,1},
 {0x14a8,5,0,4,0,1},{0x14a8,5,1,0x83,0,0},{0x14a8,8,2,0x24,0,0},
      {0x1494, 21, 0, 0x6, 0, 0x1u},  {0x1494, 2, 1, 0x4, 0, 0x1u},   {0x1494, 21, 2, 0x8e, 0, 0x0u},
      {0x1494, 21, 0, 0x6, 1, 0x1u},  {0x1494, 2, 1, 0x4, 1, 0x1u},   {0x1494, 21, 2, 0x8e, 1, 0x0u},
      {0x3cc8, 10, 0, 0x6, 0, 0x1u},  {0x3cc8, 19, 1, 0x84, 0, 0x0u}, {0x3cc8, 31, 2, 0x84, 0, 0x0u},
      {0x3cc8, 31, 3, 0x4, 0, 0x1u},  {0x3cc8, 10, 0, 0x6, 1, 0x1u},  {0x3cc8, 19, 1, 0x84, 1, 0x0u},
      {0x3cc8, 31, 2, 0x84, 1, 0x0u}, {0x3cc8, 31, 3, 0x4, 1, 0x1u},  {0x3cd4, 10, 0, 0x6, 0, 0x1u},
      {0x3cd4, 18, 1, 0x84, 0, 0x0u}, {0x3cd4, 32, 2, 0x84, 0, 0x0u}, {0x3cd4, 31, 3, 0x4, 0, 0x1u},
      {0x3cd4, 46, 6, 0x6, 0, 0x1u},  {0x3cd4, 54, 7, 0x84, 0, 0x0u}, {0x3cd4, 10, 0, 0x6, 1, 0x1u},
      {0x3cd4, 18, 1, 0x84, 1, 0x0u}, {0x3cd4, 32, 2, 0x84, 1, 0x0u}, {0x3cd4, 31, 3, 0x4, 1, 0x1u},
      {0x3cd4, 46, 6, 0x6, 1, 0x1u},  {0x3cd4, 54, 7, 0x84, 1, 0x0u}, {0x3d10, 9, 0, 0x6, 0, 0x1u},
      {0x3d10, 18, 1, 0x83, 0, 0x0u}, {0x3d10, 9, 0, 0x6, 1, 0x1u},   {0x3d10, 18, 1, 0x83, 1, 0x0u},
      {0x3d1c, 19, 0, 0x83, 0, 0x0u}, {0x3d1c, 36, 1, 0x83, 0, 0x0u}, {0x3d1c, 57, 2, 0x83, 0, 0x0u},
      {0x3d1c, 60, 3, 0x83, 0, 0x0u}, {0x3d1c, 9, 4, 0x6, 0, 0x1u},   {0x3d1c, 33, 5, 0x4, 0, 0x1u},
      {0x3d1c, 54, 6, 0x6, 0, 0x1u},  {0x3d1c, 19, 0, 0x83, 1, 0x0u}, {0x3d1c, 36, 1, 0x83, 1, 0x0u},
      {0x3d1c, 57, 2, 0x83, 1, 0x0u}, {0x3d1c, 60, 3, 0x83, 1, 0x0u}, {0x3d1c, 9, 4, 0x6, 1, 0x1u},
      {0x3d1c, 33, 5, 0x4, 1, 0x1u},  {0x3d1c, 54, 6, 0x6, 1, 0x1u}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if (records[i].program == source && records[i].index == o->record_index &&
        records[i].frame == h(record) && records[i].tail == w(record + 8) &&
        m->motion.offset == w(r + records[i].row) &&
        m->sequence_offset == w(r + records[i].row + 4 + 4 * records[i].hot))
      return 1;
  return 0;
}
