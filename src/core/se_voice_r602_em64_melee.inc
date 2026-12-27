#include "game_actor_motion_r602_em64_attack.h"
#include "game_actor_motion_r602_em64_grab.h"
#include "game_actor_motion_r602_em64_wait.h"
/* Original328C/32B8 normal and Heat SEQs have the same five sound records. */
static int r602_em64_melee_birth(const struct voice *v, const gh_sequence_sound_proof *o)
{
  const gh_actor_motion *m = v->model ? v->model->motion_owner : NULL;
  const unsigned hold = o ? gh_r602_em64_hold_row(m) : 0;
  if (hold) {
    static const uint32_t walk[3][3] = {{0x00270001, 0, 1}, {0x00040065, 0, 1}, {0x00aa000a, 0, 0}};
    static const uint32_t finish[2][3] = {{0x00270005, 0, 1}, {0x00aa0011, 0, 0}};
    const unsigned i = o->record_index, count = hold == 0x33cc ? 3u : 2u;
    if (i >= count || v->direct_request || v->part_index != -1 || v->request_key != &m->pending_sound ||
        o->model != v->model || o->resource != m->b.resource || o->resource_bytes != m->b.resource_bytes ||
        o->sequence_offset != m->sequence_offset || o->source_flags || o->variations || o->bank != 1 ||
        v->requested_bank != 1 || v->info.bank != 1 || o->program != v->requested_program)
      return 0;
    const uint32_t *r = hold == 0x33cc ? walk[i] : finish[i];
    if (!literal_pending_sound_row_at(m, 0x20, count, i, r) || o->source_bank != r[2] ||
        o->source_program != (r[0] >> 16))
      return 0;
    if (!r[2])
      return !h(v->model->root.bytes + 0x424) && v->requested_program == 17 && v->info.program == 17 &&
             !v->variants;
    return v->requested_program == o->source_program &&
           (v->requested_program == 4 ? (v->variants == 1 && (v->info.program == 4 || v->info.program == 5))
                                      : (!v->variants && v->info.program == v->requested_program));
  }
  if (o && gh_r602_em64_wait_row(m) && !v->direct_request && v->part_index == -1 &&
      v->request_key == &m->pending_sound && o->model == v->model && o->resource == m->b.resource &&
      o->resource_bytes == m->b.resource_bytes && o->sequence_offset == m->sequence_offset &&
      !o->source_flags && !o->variations && !o->record_index && o->source_bank == 1 && o->bank == 1 &&
      o->source_program == 4 && o->program == 4 && v->requested_bank == 1 && v->requested_program == 4 &&
      v->variants == 1 && v->info.bank == 1 && v->info.program >= 4 && v->info.program <= 5) {
    static const uint32_t literal[3] = {0x00040016, 0, 1};
    return literal_pending_sound_row_at(m, 0x20, 1, 0, literal);
  }
  if (o && gh_r602_em64_grab_row(m) && !v->direct_request && v->part_index == -1 &&
      v->request_key == &m->pending_sound && o->model == v->model && o->resource == m->b.resource &&
      o->resource_bytes == m->b.resource_bytes && o->sequence_offset == m->sequence_offset &&
      !o->source_flags && !o->variations && o->record_index < 4) {
    static const uint32_t rows[4][3] = {
        {0x00aa000d, 0, 0}, {0x00060005, 0, 1}, {0x00270019, 0, 1}, {0x00aa0024, 0, 0}};
    const uint32_t *r = rows[o->record_index];
    if (!literal_pending_sound_row_at(m, 0x28, 4, o->record_index, r) || o->source_bank != (int)r[2] ||
        o->source_program != (int)(r[0] >> 16))
      return 0;
    if (!r[2])
      return !h(v->model->root.bytes + 0x424) && o->bank == 1 && v->requested_bank == 1 &&
             v->requested_program == 17 && v->info.bank == 1 && v->info.program == 17 && !v->variants;
    return o->bank == 1 && o->program == (int)(r[0] >> 16) && v->requested_bank == 1 && v->info.bank == 1 &&
           v->requested_program == (int)(r[0] >> 16) && v->info.program == v->requested_program &&
           !v->variants;
  }
  const unsigned row = gh_r602_em64_attack_row(m);
 const unsigned turn=gh_r602_em64_turn_row(m);
 const unsigned rear=gh_r602_em64_reverse_row(m);
  if (!o || (!row && !turn && !rear) || v->direct_request || v->part_index != -1 || v->request_key != &m->pending_sound ||
      o->model != v->model || o->resource != m->b.resource || o->resource_bytes != m->b.resource_bytes ||
      o->sequence_offset != m->sequence_offset || o->source_flags || o->variations ||
      o->program != v->requested_program || o->record_index >= 5)
    return 0;
  if (turn) {
    const unsigned i = o->record_index;
    if (i >= 2)
      return 0;
    const uint32_t literal[3] = {
        0x00aa0000u | (i ? (turn == 0x327c ? 27u : 25u) : (turn == 0x327c ? 13u : 14u)), 0, 0};
    return literal_pending_sound_row_at(m, 0x20, 2, i, literal) && !o->source_bank &&
           o->source_program == 0xaa && !h(v->model->root.bytes + 0x424) && o->bank == 1 &&
           v->requested_bank == 1 && v->requested_program == 17 && v->info.program == 17 && !v->variants;
  }
  if (rear) {
    const unsigned i = o->record_index, count = rear == 0x32c4 ? 5u : 4u;
    if (i >= count)
      return 0;
    const unsigned hot = m->sequence_offset == w(m->b.resource + rear + 8), off = hot ? 0x28u : 0x20u;
    static const uint32_t c4[5][3] = {
        {0x011c001a, 0, 0}, {0x0123001a, 0, 0}, {0x00aa001a, 0, 0}, {0x00040002, 0, 1}, {0x00270013, 0, 1}};
    static const uint32_t d0[4][3] = {
        {0x011c001a, 0, 0}, {0x0123001a, 0, 0}, {0x00040003, 0, 1}, {0x00270012, 0, 1}};
    static const uint32_t e8[4][3] = {
        {0x00aa0017, 0, 0}, {0x00aa0020, 0, 0}, {0x00060002, 0, 1}, {0x0027000e, 0, 1}};
    static const uint32_t f4[4][3] = {
        {0x00aa0015, 0, 0}, {0x00aa001d, 0, 0}, {0x00060004, 0, 1}, {0x0027000e, 0, 1}};
    const uint32_t *source = rear == 0x32c4   ? c4[i]
                             : rear == 0x32d0 ? d0[i]
                             : rear == 0x32e8 ? e8[i]
                                              : f4[i];
    uint32_t literal[3];
    memcpy(literal, source, 12);
    if (rear == 0x32e8 && i == 2 && hot)
      literal[0] = 0x00060003;
    if (!literal_pending_sound_row_at(m, off, count, i, literal) || o->source_bank != (int)literal[2] ||
        o->source_program != (int)(literal[0] >> 16))
      return 0;
    if (!literal[2] && (literal[0] >> 16) == 0xaa)
      return !h(v->model->root.bytes + 0x424) && o->bank == 1 && v->requested_bank == 1 &&
             v->requested_program == 17 && v->info.program == 17 && !v->variants;
    if (literal[2])
      return o->bank == 1 && v->requested_bank == 1 && v->requested_program == (int)(literal[0] >> 16) &&
             ((v->requested_program == 4 && v->variants == 1 && v->info.program >= 4 &&
               v->info.program <= 5) ||
              (v->requested_program != 4 && !v->variants && v->info.program == v->requested_program));
    return !o->bank && !v->requested_bank && !v->info.bank &&
           v->requested_program == (int)(literal[0] >> 16) && v->info.program == v->requested_program &&
           !v->variants;
  }
  static const uint32_t a[5][3] = {
      {0x00aa0019, 0, 0}, {0x00aa0023, 0, 0}, {0x00040002, 0, 1}, {0x00230019, 0, 1}, {0x00270014, 0, 1}};
  static const uint32_t b[5][3] = {
      {0x011c0017, 0, 0}, {0x01230017, 0, 0}, {0x00aa0017, 0, 0}, {0x00040003, 0, 1}, {0x00270013, 0, 1}};
  const unsigned i = o->record_index;
  const uint32_t *r = row == 0x328c ? a[i] : b[i];
  const unsigned off = m->sequence_offset == w(m->b.resource + row + 8) ? 0x28u : 0x20u;
  if (!literal_pending_sound_row_at(m, off, 5, i, r) || o->source_bank != (int)r[2] ||
      o->source_program != (int)(r[0] >> 16))
    return 0;
  if (!r[2] && (r[0] >> 16) == 0xaa)
    return !h(v->model->root.bytes + 0x424) && o->bank == 1 && v->requested_bank == 1 &&
           v->requested_program == 17 && v->info.program == 17 && !v->variants;
  if (r[2])
    return o->bank == 1 && v->requested_bank == 1 && v->requested_program == (int)(r[0] >> 16) &&
           ((v->requested_program == 4 && v->variants == 1 && v->info.program >= 4 &&
             v->info.program <= 5) ||
            (v->requested_program != 4 && !v->variants && v->info.program == v->requested_program));
  return !o->bank && !v->requested_bank && !v->info.bank && v->requested_program == (int)(r[0] >> 16) &&
         v->info.program == v->requested_program && !v->variants;
}
static int r602_em64_melee_voice(const struct voice *v, const gh_sequence_sound_proof *o,
                                 const uint8_t *sample)
{
  const gh_actor_motion *m = v->model ? v->model->motion_owner : NULL;
  if (!m || !gh_r602_em64_attack_resource(&m->b) ||
      (v->registered_finite_voice ? !v->registered_r602_melee : !r602_em64_melee_birth(v, o)))
    return 0;
  static const struct {
    unsigned cue;
    uint64_t hash;
    uint32_t offset, rate, adsr;
  } local[] = {{4, UINT64_C(0x096b10a8c3d336d9), 0, 22050, 0x5fcb80ff},
               {5, UINT64_C(0x2c69fad05052f387), 0x4ad0, 22050, 0x5fcb80ff},
               {6, UINT64_C(0xa7f0285e341eaae4), 0xa400, 22050, 0x5fcb80ff},
               {17, UINT64_C(0xa6e2794439156cea), 0x2adb0, 20000, 0x5fcb80ff},
               {0x23, UINT64_C(0xf157e32acc8ffcb4), 0x12870, 22050, 0x5fcb80ff},
               {0x27, UINT64_C(0x1aa4460895efbd91), 0x27540, 22050, 0x5fcb80ff}};
  uint64_t hash = UINT64_C(14695981039346656037);
  for (unsigned j = 4; j < 48; j++)
    hash = (hash ^ v->descriptor[j]) * UINT64_C(1099511628211);
  if (v->requested_bank == 1 && v->info.bank == 1) {
    for (unsigned i = 0; i < sizeof(local) / sizeof(*local); i++)
      if (v->info.program == (int)local[i].cue)
        return w(v->descriptor) == (local[i].cue << 16 | 1u) && hash == local[i].hash &&
               (!sample || (w(sample) == local[i].offset && w(sample + 4) == local[i].rate &&
                            w(sample + 8) == local[i].adsr && !w(sample + 12)));
    return 0;
  }
  const int impact = v->info.program == 0x123;
  return !v->requested_bank && !v->info.bank && v->requested_program == v->info.program &&
         (impact || v->info.program == 0x11c) && !v->variants &&
         w(v->descriptor) == ((uint32_t)(uint16_t)v->info.program << 16) &&
         hash == (impact ? UINT64_C(0x13255d625073ad71) : UINT64_C(0xaf3d596ab918109f)) &&
         (!sample ||
          (w(sample) == (impact ? 0x35460u : 0xcde10u) && w(sample + 4) == (impact ? 18000u : 16000u) &&
           w(sample + 8) == 0x5fc080ffu && !w(sample + 12)));
}
