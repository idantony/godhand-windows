#include "game_actor_motion_r607_3b7.h"
static int r607_3b7_voice_live(const gh_se_voice_engine *s, const struct voice *v)
{
  if (!v->registered_r607_3b7 || !v->registered_finite_voice || !v->finite_source_known ||
      v->finite_source.kind != 0x242 || v->finite_resource_bytes != 4803968u || !v->finite_source.owner ||
      gh_game_objects_validate_source(v->finite_source.owner, &v->finite_source, v->finite_resource,
                                      v->finite_resource_bytes))
    return 0;
  if (v->r607_3b7_detached)
    return !v->model;
  const gh_actor_model *m = v->model;
  const gh_enemy_entry *e = m ? m->enemy_entry : NULL;
  void *object = NULL;
  if (!e || !m->work || m->work->room != 0x607 || m != &e->initialize.model.model ||
      m->root.bytes != e->object.view.bytes || m->native_identity != m || e->handle != v->r607_3b7_handle ||
      e->request.object_kind != 0x242 || e->request.entry_number != 255 ||
      e->request.dependency_kind != 0x201 || e->request.dependency_flags ||
      e->request.flags != 0x44000020u || e->request.appearance || e->initialize.model.occurrence ||
      e->resource.bytes != v->finite_resource || e->resource.file_extent != v->finite_resource_bytes ||
      gh_room_object_lookup(e->b.pools, e->handle, GH_ROOM_OBJECT_ENEMY, e, &object) ||
      object != &e->object || e->resource.source.owner_identity != v->finite_source.owner_identity ||
      e->resource.source.generation != v->finite_source.generation)
    return 0;
  if (v->info.bank == 0 || v->info.bank == 2)
    return gh_audio_startup_ready(s->registry, NULL, NULL, NULL);
  int32_t bank = -1;
  return gh_enemy_se_banks_uses_registry(e->b.banks, s->registry) &&
         !gh_enemy_se_resolve_002cb418(e->b.banks, 0x201, &bank) && bank == v->info.bank;
}
static int r607_3b7_voice(const struct voice *v, const gh_sequence_sound_proof *o, const uint8_t *sample)
{
  if (!v->source_owner || v->direct_request || v->part_index != -1 || v->requested_bank < 0 ||
      v->info.bank != v->requested_bank)
    return 0;
  unsigned cue = (unsigned)v->info.program, requested = (unsigned)v->requested_program;
  const unsigned category = v->info.bank == 0 ? 0 : v->info.bank == 2 ? 2 : 1;
  if (category == 1) {
    if (!((requested==4&&v->variants==1&&cue>=4&&cue<=5)||
          (requested==16&&!v->variants&&cue==16)))
      return 0;
  } else if (v->variants || cue != requested)
    return 0;
  static const struct {
    unsigned category, cue;
    uint32_t words[15];
  } profiles[] = {{1,16,{0x022b000cu,0x255u,0x200000u,0x780078u,0x5a0040u,0x64ff38u,
                    0x30000u,0x10085u,0x400u,0xffffu,0,0x19690u,11025u,0x5fcb80ffu,0}},
                  {1,
                   0x4,
                   {0x22a0003u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u,
                    0x400u, 0xffffu, 0x0u, 0x8e00u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {1,
                   0x5,
                   {0x22a0004u, 0x250u, 0x200000u, 0x7d007du, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u,
                    0x400u, 0xffffu, 0x0u, 0x9570u, 0x2b11u, 0x5fcb80ffu, 0x0u}},
                  {2,
                   0x23,
                   {0x20b0004u, 0x246u, 0x200000u, 0x640064u, 0x5a0040u, 0x2000000u, 0x10000u, 0x5u, 0x300u,
                    0xffffu, 0x0u, 0x8390u, 0x3e80u, 0x5fc080ffu, 0x0u}},
                  {0,
                   0x11d,
                   {0x406008fu, 0x50u, 0x200000u, 0x6e006eu, 0x5a0040u, 0x100ff00u, 0x60000u, 0x30005u,
                    0x1u, 0xffffu, 0x0u, 0xcbcc0u, 0x4e20u, 0x5fc080ffu, 0x0u}},
                  {0,
                   0xaa,
                   {0x21c0063u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
                    0x401u, 0xffffu, 0x0u, 0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0,
                   0xac,
                   {0x21c0065u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
                    0x401u, 0xffffu, 0x0u, 0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0,
                   0xb9,
                   {0x21c0070u, 0x241u, 0x100000u, 0x500032u, 0x5a0040u, 0x1effe2u, 0x10000u, 0x30105u,
                    0x400u, 0xffffu, 0x0u, 0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0,
                   0xb6,
                   {0x21c006du, 0x23cu, 0x100000u, 0x500032u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
                    0x401u, 0xffffu, 0x0u, 0x9d3f0u, 0x36b0u, 0x5fc080ffu, 0x0u}},
                  {0,
                   0xb0,
                   {0x21c0069u, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
                    0x401u, 0xffffu, 0x0u, 0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u}}};
  unsigned p = 0;
  for (; p < sizeof(profiles) / sizeof(*profiles); ++p)
    if (profiles[p].category == category && profiles[p].cue == cue)
      break;
  if (p == sizeof(profiles) / sizeof(*profiles) ||
      w(v->descriptor) != (cue << 16 | (uint16_t)v->info.bank) ||
      memcmp(v->descriptor + 4, profiles[p].words, 44) ||
      (sample && memcmp(sample, profiles[p].words + 11, 16)))
    return 0;
  if (v->registered_finite_voice)
    return v->registered_r607_3b7 != 0;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  unsigned row = gh_r607_3b7_row(m);
  if (!o || !row || v->request_key != &m->pending_sound || o->model != model ||
      o->resource != m->b.resource || o->resource_bytes != m->b.resource_bytes ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->program != v->requested_program)
    return 0;
  static const struct {
    uint16_t row, delta, off, count, index;
    uint32_t words[3];
  } records[] = {
      {0x464, 4, 32, 4, 0, {0x00aa0013u, 0, 0}},          {0x464, 4, 32, 4, 1, {0x00aa002bu, 0, 0}},
      {0x464, 4, 32, 4, 2, {0x00aa0043u, 0, 0}},          {0x464, 4, 32, 4, 3, {0x00aa0060u, 0, 0}},
      {0x46c, 4, 32, 4, 0, {0x00aa000eu, 0, 0}},          {0x46c, 4, 32, 4, 1, {0x00aa002au, 0, 0}},
      {0x46c, 4, 32, 4, 2, {0x00aa0044u, 0, 0}},          {0x46c, 4, 32, 4, 3, {0x00aa005du, 0, 0}},
      {0x3e4, 4, 32, 1, 0, {0x00100007u, 0, 1}},          {0x45c, 4, 32, 4, 0, {0xaa0009u, 0x0u, 0x0u}},
      {0x45c, 4, 32, 4, 1, {0xaa001du, 0x0u, 0x0u}},      {0x45c, 4, 32, 4, 2, {0xaa0030u, 0x0u, 0x0u}},
      {0x45c, 4, 32, 4, 3, {0xaa0043u, 0x0u, 0x0u}},      {0x474, 4, 40, 11, 0, {0xaa0019u, 0x0u, 0x0u}},
      {0x474, 4, 40, 11, 1, {0xaa002bu, 0x0u, 0x0u}},     {0x474, 4, 40, 11, 2, {0xaa0039u, 0x0u, 0x0u}},
      {0x474, 4, 40, 11, 3, {0xaa0041u, 0x0u, 0x0u}},     {0x474, 4, 40, 11, 4, {0xaa004au, 0x0u, 0x0u}},
      {0x474, 4, 40, 11, 5, {0xaa0057u, 0x0u, 0x0u}},     {0x474, 4, 40, 11, 6, {0xaa0069u, 0x0u, 0x0u}},
      {0x474, 4, 40, 11, 7, {0xaa000au, 0x0u, 0x0u}},     {0x474, 4, 40, 11, 8, {0xaa0012u, 0x0u, 0x0u}},
      {0x474, 4, 40, 11, 9, {0x113001fu, 0x0u, 0x8000u}}, {0x474, 4, 40, 11, 10, {0x4001cu, 0x0u, 0x1u}},
      {0x4a4, 4, 32, 2, 0, {0x113000fu, 0x0u, 0x0u}},     {0x4a4, 4, 32, 2, 1, {0x4000au, 0x0u, 0x1u}},
      {0x4c0, 4, 32, 1, 0, {0x40007u, 0x0u, 0x1u}},       {0x4c0, 8, 40, 1, 0, {0x40007u, 0x0u, 0x1u}},
      {0x4cc, 4, 32, 4, 0, {0x1130001u, 0x0u, 0x0u}},     {0x4cc, 4, 32, 4, 1, {0x1130015u, 0x0u, 0x0u}},
      {0x4cc, 4, 32, 4, 2, {0x40001u, 0x0u, 0x1u}},       {0x4cc, 4, 32, 4, 3, {0x40015u, 0x0u, 0x1u}},
      {0x4e0, 4, 32, 4, 0, {0x4000cu, 0x0u, 0x1u}},       {0x4e0, 4, 32, 4, 1, {0x113000cu, 0x0u, 0x0u}},
      {0x4e0, 4, 32, 4, 2, {0xaa0032u, 0x0u, 0x0u}},      {0x4e0, 4, 32, 4, 3, {0x1110011u, 0x0u, 0x0u}},
      {0x4f4, 4, 32, 4, 0, {0xaa000bu, 0x0u, 0x0u}},      {0x4f4, 4, 32, 4, 1, {0xaa0014u, 0x0u, 0x0u}},
      {0x4f4, 4, 32, 4, 2, {0xaa001cu, 0x0u, 0x0u}},      {0x4f4, 4, 32, 4, 3, {0xaa0001u, 0x0u, 0x0u}}};
  for (unsigned i = 0; i < sizeof(records) / sizeof(*records); ++i) {
    if (records[i].row != row || records[i].index != o->record_index ||
        m->sequence_offset != w(m->b.resource + row + records[i].delta) ||
        !literal_pending_sound_row_at(m, records[i].off, records[i].count, records[i].index,
                                      records[i].words))
      continue;
    const uint32_t *a = records[i].words;
    if (o->source_program != (int)(a[0] >> 16) || o->source_bank != (int)(a[2] & 255))
      return 0;
    if (o->source_bank == 1) {
      int32_t bank = -1;
      return category == 1 && requested == o->source_program &&
             !gh_enemy_se_resolve_002cb418(model->enemy_entry->b.banks, 0x201, &bank) &&
             bank == v->requested_bank;
    }
    if (o->source_program == 0x113)
      return category == 2 && requested == 0x23;
    if (o->source_program == 0x111)
      return !category && requested == 0x11d;
    return !category && o->source_program == 0xaa &&
           gh_actor_sequence_core_footstep_base(o) == (int)requested;
  }
  return 0;
}
