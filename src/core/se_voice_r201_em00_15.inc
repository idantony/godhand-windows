/* Native R201 EM08/MD0 uses the seven default15 and six6B/6C leaves.
 * Each request owns the full C1 and actual pending literal at birth. */
#include "game_actor_motion_r201_wave456.h"
static int r201_em00_15_resource(const struct voice *v)
{
  const gh_actor_model *model = v ? v->model : NULL;
  const gh_actor_motion *m = model ? model->motion_owner : NULL;
  if (m && model->work && (model->work->room == 0x300 || model->work->room == 0x304) && model->enemy_entry &&
      gh_enemy_entry_model_is_default_counter(model)) {
    const gh_enemy_entry *e = model->enemy_entry;
    return e->request.object_kind == 0x20b && e->request.dependency_kind == 0x200 &&
           !e->request.dependency_flags && e->initialize.model.occurrence == 0 &&
           m->b.resource == e->resource.bytes && m->b.resource_bytes == 5366464u &&
           (!v->registered_finite_voice || v->r300_md0_attack_handle == e->handle);
  }
  return m && gh_r201_wave456_resource(&m->b) && model->enemy_entry->request.dependency_kind == 0x200;
}
static int r201_em00_15_birth(const struct voice *v, const gh_sequence_sound_proof *o)
{
  if (!v || !v->source_owner || v->direct_request || v->part_index != -1 || !r201_em00_15_resource(v))
    return 0;
  const gh_actor_model *model = v->model;
  const gh_actor_motion *m = model->motion_owner;
  const gh_enemy_entry *e = model->enemy_entry;
  const uint8_t *p = model->root.bytes;
  if (!o || v->request_key != &m->pending_sound || o->model != model || o->resource != e->resource.bytes ||
      o->resource_bytes != e->resource.file_extent || o->sequence_offset != m->sequence_offset ||
      o->source_flags || o->variations || o->borrowed_grab_impact || o->borrowed_r104_pair ||
      (p[0x2f6] != 1 || p[0x2f7] ||
       (h(p + 0x2f4) != 0x1500 && h(p + 0x2f4) != 0x6b00 && h(p + 0x2f4) != 0x6c00)) ||
      p[0x17c3] > 1 || m->start_frame_bits || m->blend_frames != 10 || m->flags != 2u * p[0x17c3] ||
      !gh_actor_motion_matches_enemy_call(e, m, 2, 1, 0))
    return 0;
  static const unsigned rows[][2] = {{0x12c, 31}, {0x144, 43}, {0x150, 45}, {0x18c, 31},
                                     {0x19c, 34}, {0x1ac, 51}, {0x21c, 70}};
  int row_match = 0;
  for (unsigned i = 0; i < sizeof(rows) / sizeof(rows[0]); i++) {
    unsigned row = rows[i][0];
    if (m->motion.frames == rows[i][1] && m->motion.offset == w(e->resource.bytes + row) &&
        (m->sequence_offset == w(e->resource.bytes + row + 4) ||
         m->sequence_offset == w(e->resource.bytes + row + 8)))
      row_match = 1;
  }
  const int wait = h(p + 0x2f4) == 0x6b00 || h(p + 0x2f4) == 0x6c00;
  if (wait) {
    row_match = 0;
    static const unsigned waitrows[][2] = {{0x3c4, 26}, {0x3cc, 41}, {0x3d4, 51},
                                           {0x3dc, 36}, {0x3e4, 91}, {0x3ec, 73}};
    for (unsigned i = 0; i < sizeof(waitrows) / sizeof(waitrows[0]); i++) {
      unsigned row = waitrows[i][0];
      if (h(p + 0x2f4) == 0x6b00 && row == 0x3e4)
        continue;
      if (m->motion.frames == waitrows[i][1] && m->motion.offset == w(e->resource.bytes + row) &&
          m->sequence_offset == w(e->resource.bytes + row + 4))
        row_match = 1;
    }
  }
  if (!row_match)
    return 0;
  /* The R300 pack uses the same authored default MD0 family. Mint
   * its witness only from the literal that actually became pending,
   * including the original cold/hot sequence and normalized footsteps. */
  if (model->work->room == 0x300 || model->work->room == 0x304) {
    if (m->sequence_offset > e->resource.file_extent || e->resource.file_extent - m->sequence_offset < 0x20)
      return 0;
    const uint8_t *seq = e->resource.bytes + m->sequence_offset;
    const unsigned offset = h(seq + 0xc), count = h(seq + 0xe);
    if (o->record_index >= count || offset > e->resource.file_extent - m->sequence_offset ||
        (size_t)count * 12 > e->resource.file_extent - m->sequence_offset - offset)
      return 0;
    uint32_t literal[3];
    memcpy(literal, seq + offset + 12u * o->record_index, 12);
    if (!literal_pending_sound_row(m, count, o->record_index, literal))
      return 0;
  }
  if (v->requested_bank > 0) {
    int32_t bank = -1;
    if (gh_enemy_se_resolve_002cb418(e->b.banks, 0x200, &bank) || bank != v->requested_bank)
      return 0;
  }
  if (o->source_bank == 1)
    return o->bank == 1 &&
           (wait ? (o->source_program == 0xa || o->source_program == 0xb || o->source_program == 0x10)
                 : (o->source_program == 4 || o->source_program == 6)) &&
           o->program == o->source_program && v->requested_bank > 0 && v->requested_program == o->program;
  if (o->source_bank || o->bank || v->requested_bank)
    return 0;
  if (o->source_program == 0xaa)
    return gh_actor_sequence_core_footstep_base(o) == v->requested_program;
  return (wait ? o->source_program == 0x8d
               : (o->source_program == 0x83 || o->source_program == 0x84 || o->source_program == 0x85 ||
                  o->source_program == 0x87)) &&
         v->requested_program == o->source_program && o->program == o->source_program;
}
static int r201_em00_15_voice(const struct voice *v, const uint8_t *sample)
{
  if (!v || !v->registered_r201_em00_15 || !r201_em00_15_resource(v) || v->part_index != -1 ||
      !v->source_owner || v->direct_request || v->requested_bank != v->info.bank)
    return 0;
  const unsigned request = (unsigned)v->requested_program, program = (unsigned)v->info.program;
  if (v->requested_bank > 0) {
    int32_t bank=-1;
    if(gh_enemy_se_resolve_002cb418(v->model->enemy_entry->b.banks,0x200,&bank)||bank!=v->requested_bank)return 0;
    if (request == 4 || request == 6) {
      if ((program != request && program != request + 1) || v->variants != 1)
        return 0;
    } else if (request == 0xa || request == 0xb || request == 0x10) {
      if (program != request || v->variants)
        return 0;
    } else
      return 0;
  } else if (!v->requested_bank) {
    if (request == 0x83 || request == 0x84 || request == 0x85 || request == 0x87 || request == 0x8d) {
      if (program != request || v->variants)
        return 0;
    } else if (request == 0xaa || request == 0xac || request == 0xb9 || request == 0xb6 ||
               request == 0xb0) {
      if ((program != request && program != request + 1) || v->variants != 1)
        return 0;
    } else
      return 0;
  } else
    return 0;
  static const uint32_t original[][16] = {
      {0xa0008u, 0x22d0009u, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x640000u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0xff80u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0xb0008u, 0x22d000au, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x11bc0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x100008u, 0x22d000cu, 0x255u, 0x200000u, 0x7d007du, 0x5a0040u, 0x64ff38u, 0x30000u, 0x10085u,
       0x400u, 0xffffu, 0x0u, 0x131a0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x8d0000u, 0x20b005cu, 0x246u, 0x200000u, 0x500050u, 0x5a0040u, 0x800080u, 0x60000u, 0x30005u,
       0x300u, 0xffffu, 0x0u, 0x95340u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x40008u, 0x22a0003u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
       0xffffu, 0x0u, 0x22e0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x50008u, 0x22a0004u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x2c90u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x60008u, 0x22a0005u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10185u, 0x400u,
       0xffffu, 0x0u, 0x3430u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x70008u, 0x22a0006u, 0x250u, 0x200000u, 0x7f007fu, 0x5a0040u, 0xc8ff38u, 0x60000u, 0x10085u, 0x400u,
       0xffffu, 0x0u, 0x40f0u, 0x2b11u, 0x5fcb80ffu, 0x0u},
      {0x830000u, 0x20b0056u, 0x246u, 0x200000u, 0x3c003cu, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa0690u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x840000u, 0x20b0057u, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa49a0u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x850000u, 0x20b0058u, 0x246u, 0x200000u, 0x460046u, 0x5a0040u, 0x80ff80u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa2f60u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0x870000u, 0x20b005au, 0x246u, 0x200000u, 0x5a005au, 0x5a0040u, 0x800080u, 0x0u, 0x4u, 0x301u,
       0xffffu, 0x0u, 0xa1ed0u, 0x3e80u, 0x5fc080ffu, 0x0u},
      {0xaa0000u, 0x21c0063u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x89480u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xab0000u, 0x21c0064u, 0x23cu, 0x100000u, 0x370019u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x89af0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xac0000u, 0x21c0065u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xad0000u, 0x21c0066u, 0x23cu, 0x100000u, 0x4b002du, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x89df0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb90000u, 0x21c0070u, 0x241u, 0x100000u, 0x500032u, 0x5a0040u, 0x1effe2u, 0x10000u, 0x30105u,
       0x400u, 0xffffu, 0x0u, 0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xba0000u, 0x21c0071u, 0x241u, 0x100000u, 0x500032u, 0x5a0040u, 0x1effe2u, 0x10000u, 0x30005u,
       0x400u, 0xffffu, 0x0u, 0x9b9b0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb60000u, 0x21c006du, 0x23cu, 0x100000u, 0x500032u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x9d3f0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb70000u, 0x21c006eu, 0x23cu, 0x100000u, 0x500032u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x9d9a0u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb00000u, 0x21c0069u, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30105u,
       0x401u, 0xffffu, 0x0u, 0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u},
      {0xb10000u, 0x21c006au, 0x23cu, 0x100000u, 0x500028u, 0x5a0040u, 0x100ff00u, 0x10000u, 0x30005u,
       0x401u, 0xffffu, 0x0u, 0x9cf00u, 0x36b0u, 0x5fc080ffu, 0x0u}};
  for (unsigned i = 0; i < sizeof(original) / sizeof(original[0]); i++) {
    const uint32_t *expected = original[i];
    /* Only the local bank slot differs between the acquired rooms;
     * original program, all other48-byte descriptor words and SYS stay exact. */
    if (((expected[0]&0xffff0000u)|((expected[0]&65535u)?(uint16_t)v->info.bank:0u)) != w(v->descriptor))
      continue;
    for (unsigned j = 1; j < 12; j++)
      if (w(v->descriptor + 4 * j) != expected[j])
        return 0;
    if (sample)
      for (unsigned j = 0; j < 4; j++)
        if (w(sample + 4 * j) != expected[12 + j])
          return 0;
    return 1;
  }
  return 0;
}
