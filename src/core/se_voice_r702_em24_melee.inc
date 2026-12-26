/* Original21C2A4 three attacks, with both EM1E authored Heat SEQs. */
#include "game_actor_motion_r702_native.h"
#include "se_voice_r700_em24_wide45.inc"
#include "se_voice_r700_em24_action11.inc"
/*Stage7 EM24 keeps the same SES and authored melee/grab rows in EM1D MD3. */
static int r701_em24_melee_binding(const gh_actor_model *model, const gh_actor_motion *m)
{
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  if (!e || !m || !model->work || model->work->room != 0x701 || e->b.work != model->work ||
      e->request.object_kind != 0x21d || e->request.dependency_kind != 0x224 ||
      e->request.dependency_flags > 1 || !gh_enemy_stage7_is_cem00_entry(&e->request, 0x701) ||
      model != &e->initialize.model.model || !gh_enemy_entry_model_has_registered_resource(model) ||
      e->initialize.model.occurrence != 3 || model->part_count != 30 ||
      model->root.bytes != e->object.view.bytes || m != model->motion_owner || m->b.model != model ||
      !e->resource.file_extent_known || e->resource.file_extent != 5155392u ||
      e->resource.file_extent > e->resource.size || m->b.resource != e->resource.bytes ||
      m->b.resource_bytes != e->resource.file_extent || m->b.borrowed_resource_owner ||
      m->b.borrowed_resource_entry || m->b.borrowed_resource_pools || m->b.borrowed_resource_handle ||
      m->b.borrowed_resource_snapshot_known)
    return 0;
  const uint8_t *p = model->root.bytes;
  return w(p + 0x564) == 0x224 && h(p + 0x640) == e->request.entry_number &&
         p[0x1650] == e->request.appearance && p[0x1651] == e->request.entry_number &&
         w(p + 0x1648) == e->request.dependency_kind && w(p + 0x164c) == e->request.dependency_flags;
}
static int r702_em24_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  if(r700_em24_0d_voice(v,o,sample))return 1;
  if(r700_em24_11_voice(v,o,sample))return 1;
  if(r700_em24_wide45_voice(v,o,sample))return 1;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  const gh_enemy_entry *e = model ? model->enemy_entry : NULL;
  /* R700 EM76/MD1 retains runtime224, the same21C2A4/234DE0
   * SEQ sound rows and shared EM24 SES. Keep its exact native EMS
   * source/parts/resource epoch proof through finite playback. */
  if (!m || !e ||
      (!gh_r702_em24_binding(&m->b) && !r701_em24_melee_binding(model, m) &&
       !gh_r700_em24_recovery_binding(&m->b)) ||
      model != m->b.model || !v->source_owner || v->direct_request || v->part_index != -1)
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
                     {132, UINT64_C(0x6a25ddc44c6fedbf), {0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u}},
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
  const int jump=gh_r700_em24_0c_owner(&m->b)&&h(p+0x2f4)==0xc00&&
      !p[0x2f7]&&(p[0x2f6]==3||p[0x2f6]==7);
  const int combo=gh_r700_em24_recovery_binding(&m->b)&&h(p+0x2f4)==0x2b00&&
      (p[0x2f6]==1||p[0x2f6]==3)&&gh_r202_escort_combo(model,&e->object.view,p[0x2f6]==3);
  if (!o || ((h(p + 0x2f4) != 0x1500 && h(p + 0x2f4) != 0x4b00 && !hold && !combo && !jump) || (!combo&&!jump&&p[0x2f6] != 1) || p[0x2f7] > 1) ||
      p[0x17c3] > 1 || h(p + 0x424) || v->request_key != &m->pending_sound ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0) || m->flags != (hold?0:2u*p[0x17c3]) ||
      m->blend_frames != (hold?0u:jump?3u:combo?(p[0x2f6]==3?1u:3u):10u) || o->model != model || o->resource != r ||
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
      {0x1624,1,1,4,0,1},{0x1634,2,0,6,0,1},
      {0x15f8, 9, 0, 4, 0, 1},         {0x15f8, 15, 1, 0x83, 0, 0},    {0x15f8, 9, 0, 4, 1, 1},
      {0x15f8, 15, 1, 0x83, 1, 0},     {0x1604, 13, 0, 6, 0, 1},       {0x1604, 15, 1, 0x84, 0, 0},
      {0x1604, 11, 0, 4, 1, 1},        {0x1604, 15, 1, 0x84, 1, 0},    {0x518, 5, 0, 0x8d, 0, 0},
      {0x518, 2, 1, 4, 0, 1},          {0x518, 25, 2, 6, 0, 1},        {0x518, 29, 3, 0x1d, 0, 0},
      {0x518, 61, 4, 0x8d, 0, 0},      {0x50c, 6, 0, 6, 0, 1},         {0x50c, 20, 1, 0x8d, 0, 0},
      {0x50c, 6, 0, 6, 1, 1},          {0x50c, 20, 1, 0x8d, 1, 0},     {0x1610, 2, 0, 0x6, 0, 0x1u},
      {0x1610, 19, 1, 0x4, 0, 0x1u},   {0x1610, 39, 2, 0x4, 0, 0x1u},  {0x1610, 59, 3, 0x4, 0, 0x1u},
      {0x1610, 6, 4, 0x8d, 0, 0x0u},   {0x1610, 19, 5, 0x83, 0, 0x0u}, {0x1610, 40, 6, 0x83, 0, 0x0u},
      {0x1610, 60, 7, 0x83, 0, 0x0u},  {0x1610, 30, 8, 0x8d, 0, 0x0u}, {0x1610, 50, 9, 0x8d, 0, 0x0u},
      {0x1610, 72, 16, 0x8d, 0, 0x0u}, {0x1610, 2, 0, 0x6, 1, 0x1u},   {0x1610, 19, 1, 0x4, 1, 0x1u},
      {0x1610, 39, 2, 0x4, 1, 0x1u},   {0x1610, 59, 3, 0x4, 1, 0x1u},  {0x1610, 6, 4, 0x8d, 1, 0x0u},
      {0x1610, 19, 5, 0x83, 1, 0x0u},  {0x1610, 40, 6, 0x83, 1, 0x0u}, {0x1610, 60, 7, 0x83, 1, 0x0u},
      {0x1610, 30, 8, 0x8d, 1, 0x0u},  {0x1610, 50, 9, 0x8d, 1, 0x0u}, {0x1610, 72, 16, 0x8d, 1, 0x0u},
      {0x18c4, 5, 0, 0x8d, 0, 0x0u},   {0x18c4, 13, 1, 0x82, 0, 0x0u}, {0x18c4, 13, 2, 0x4, 0, 0x1u},
      {0x18c4, 44, 3, 0x8d, 0, 0x0u},  {0x18c4, 5, 0, 0x8d, 1, 0x0u},  {0x18c4, 13, 1, 0x82, 1, 0x0u},
      {0x18c4, 13, 2, 0x4, 1, 0x1u},   {0x18c4, 44, 3, 0x8d, 1, 0x0u}, {0x18d0, 3, 0, 0x4, 0, 0x1u},
      {0x18d0, 7, 1, 0x82, 0, 0x0u},   {0x18d0, 3, 0, 0x4, 1, 0x1u},   {0x18d0, 7, 1, 0x82, 1, 0x0u}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); i++)
    if (records[i].program == source && records[i].index == o->record_index &&
        records[i].frame == h(record) && records[i].tail == w(record + 8) &&
        m->motion.offset == w(r + records[i].row) &&
        m->sequence_offset == w(r + records[i].row + 4 + 4 * records[i].hot))
      return 1;
  return 0;
}
